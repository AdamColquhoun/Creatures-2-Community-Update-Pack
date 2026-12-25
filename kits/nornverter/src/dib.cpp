// NornVerter.exe DIB-section surface: loads a bitmap resource into a DIB section for the dialog background, works out
// its pixel layout and can tint it. The same library code as Hatchery.exe / ChroniclesKit.exe's src/dib.cpp, except that
// LoadBmp reads a resource instead of a file. Class declaration: src/dib.h.
#include <windows.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00401130)
// RE_HOOK(~Dib, 0x00401150)
// RE_HOOK(LoadBmp, 0x00401160)
// RE_HOOK(UpdateLayout, 0x004013b0)
// RE_HOOK(Destroy, 0x00401510)
// RE_HOOK(Tint, 0x00401560)

// Creates an empty surface (nothing loaded).
// 0x00401130
Dib::Dib()
{
    hBitmap = NULL;       // +0x10
    bits = NULL;          // +0x14
    info = NULL;          // +0x18
    infoSize = 0;         // +0x1c
    format = 0;           // +0x0c
    pitch = 0;            // +0x04
    bytesPerPixel = 0;    // +0x00
    origin = NULL;        // +0x08
}

// Frees the surface (the same work as Destroy).
// 0x00401150 (jmp to Destroy 0x00401510)
Dib::~Dib()
{
    Destroy();
}

// Loads bitmap resource `resourceId` into a new DIB section.
// 0x00401160
// NornVerter.exe's version loads a bitmap resource of the executable (Creatures2.exe's reads a .bmp file): the header and
// colour table are copied into a GlobalAlloc'ed BITMAPINFO, the pixels into a new DIB section. Every failure throws a
// CKitException.
// FIXED (was ORIGINAL QUIRK): clean up on failure after GlobalAlloc, use FormatString for the allocation error (since
// string resource 0x18ca does not exist in NornVerter.exe), and validate sizes against resourceSize.
void Dib::LoadBmp(UINT resourceId)
{
    char buffer[512];

    Destroy();

    HRSRC resource = FindResource(NULL, MAKEINTRESOURCE(resourceId), RT_BITMAP);
    if (resource == NULL)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: FindResource() failed"));
    HGLOBAL handle = LoadResource(NULL, resource);
    if (handle == NULL)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: LoadResource() failed"));
    const BITMAPINFO* header = (const BITMAPINFO*)LockResource(handle);
    if (header == NULL)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: LockResource() failed"));
    DWORD resourceSize = SizeofResource(NULL, resource);
    if (resourceSize < sizeof(BITMAPINFOHEADER))
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource is truncated"));

    if (header->bmiHeader.biWidth <= 0 || header->bmiHeader.biHeight == 0 ||
        header->bmiHeader.biHeight == (LONG)0x80000000L || header->bmiHeader.biBitCount == 0)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));

    DWORD colourTableSize;
    if (header->bmiHeader.biCompression == BI_RGB) {
        if (header->bmiHeader.biBitCount <= 8) {
            DWORD maxColours = 1UL << header->bmiHeader.biBitCount;
            DWORD colours = header->bmiHeader.biClrUsed;
            if (colours == 0)
                colours = maxColours;
            if (colours > 256UL)
                throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
            colourTableSize = colours * sizeof(RGBQUAD);
        } else {
            colourTableSize = 0;
        }
    } else {
        if (header->bmiHeader.biCompression != BI_BITFIELDS)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
        colourTableSize = 3 * sizeof(DWORD);  // the red, green and blue masks
    }

    DWORD headerAndTable = (DWORD)sizeof(BITMAPINFOHEADER) + colourTableSize;
    if (headerAndTable > resourceSize)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource is truncated"));

    DWORD absHeight = (DWORD)(header->bmiHeader.biHeight > 0 ? header->bmiHeader.biHeight : -header->bmiHeader.biHeight);
    DWORD width = (DWORD)header->bmiHeader.biWidth;
    DWORD bpp = (DWORD)header->bmiHeader.biBitCount;
    if (width > (0xffffffffUL - 31UL) / bpp)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
    DWORD stride = ((width * bpp + 31UL) / 32UL) * 4UL;
    if (stride == 0 || absHeight > 0x7fffffffUL / stride)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
    DWORD dibSize = stride * absHeight;

    infoSize = (int)headerAndTable;
    info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, infoSize);
    if (info == NULL)
        throw CKitException(*(CKitException*)FormatString(buffer, "Error allocating memory"));
    memcpy(info, header, infoSize);

    hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL) {
        Destroy();
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));
    }

    // an uncompressed DIB may leave biSizeImage 0: the pixels are then the rest of the resource
    DWORD avail = resourceSize - (DWORD)infoSize;
    DWORD pixelSize;
    if (info->bmiHeader.biCompression == BI_RGB && info->bmiHeader.biSizeImage == 0)
        pixelSize = avail;
    else
        pixelSize = info->bmiHeader.biSizeImage;
    if (pixelSize > avail)
        pixelSize = avail;
    if (pixelSize > dibSize)
        pixelSize = dibSize;
    memcpy(bits, (const BYTE*)header + infoSize, pixelSize);

    UpdateLayout();
}

// Works out the pixel format, bytes per pixel, row pitch and top-row address from the header.
// 0x004013b0
void Dib::UpdateLayout()
{
    if (info == NULL || bits == NULL)
        return;
    BITMAPINFO* bmi = info;
    switch (bmi->bmiHeader.biBitCount) {
    case 1:
        format = 1;
        goto common;
    default:
        format = 0;
        goto common;
    case 4:
        format = 2;
    common:
        bytesPerPixel = 0;
        break;
    case 8:
        format = 3;
        bytesPerPixel = 1;
        break;
    case 0x10:
        if (bmi->bmiHeader.biCompression == BI_RGB) {
            format = 4;
        } else if (bmi->bmiHeader.biCompression == BI_BITFIELDS &&
                   (size_t)infoSize >= sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD)) {
            if (((DWORD*)bmi->bmiColors)[0] == 0x7c00 &&
                ((DWORD*)bmi->bmiColors)[1] == 0x3e0 &&
                ((DWORD*)bmi->bmiColors)[2] == 0x1f) {
                format = 4;
            } else if (((DWORD*)bmi->bmiColors)[0] == 0xf800 &&
                       ((DWORD*)bmi->bmiColors)[1] == 0x7e0 &&
                       ((DWORD*)bmi->bmiColors)[2] == 0x1f) {
                format = 5;
            } else {
                format = 0;
            }
        } else {
            format = 0;
        }
        bytesPerPixel = 2;
        break;
    case 0x18:
        format = 6;
        bytesPerPixel = 3;
        break;
    case 0x20:
        format = 7;
        bytesPerPixel = 4;
        break;
    }

    int rowBytes;
    if (format == 1) {
        rowBytes = (bmi->bmiHeader.biWidth + 7) / 8;
    } else if (format == 2) {
        rowBytes = (bmi->bmiHeader.biWidth + 1) / 2;
    } else {
        rowBytes = bmi->bmiHeader.biWidth * bytesPerPixel;
    }

    unsigned int stride = (rowBytes + 3U) & 0xfffffffc;  // DIB rows are padded to a DWORD boundary
    pitch = stride;
    if (bmi->bmiHeader.biHeight < 1) {
        origin = (BYTE*)bits;
        return;
    }
    origin = (BYTE*)bits + (bmi->bmiHeader.biHeight - 1) * stride;
    pitch = -(int)stride;
}

// Releases the header block and the DIB section and resets the layout fields.
// 0x00401510
void Dib::Destroy()
{
    if (info != NULL) {
        GlobalFree(info);
        info = NULL;
        infoSize = 0;
    }
    if (hBitmap != NULL) {
        DeleteObject(hBitmap);
        hBitmap = NULL;
        bits = NULL;
    }
    format = 0;
    pitch = 0;
    bytesPerPixel = 0;
    origin = NULL;
}

// Shifts each channel of the pixels in a rectangle (clipped to the surface) by colour - 0x80, clamped to 0..255.
// 0x00401560
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    // FIXED (was ORIGINAL BUG): removed uninitialised local565 / local555 variables; properly expand 16-bit
    // RGB555/RGB565 pixels to 8-bit channels before tinting and pack the tinted c0..c2 channels back into 16-bit.
    if (info == NULL || origin == NULL)
        return;
    if (format != 4 && format != 5 && format != 6 && format != 7)
        return;

    if (w <= 0 || h <= 0)
        return;

    int limit = info->bmiHeader.biWidth;
    if (x < 0) {
        if (w <= -x)
            return;
        w += x;
        x = 0;
    }
    if (x >= limit)
        return;
    if (w > limit - x)
        w = limit - x;

    int height = info->bmiHeader.biHeight;
    if (height == (LONG)0x80000000L)
        return;
    int absHeight = height < 0 ? -height : height;
    if (y < 0) {
        if (h <= -y)
            return;
        h += y;
        y = 0;
    }
    if (y >= absHeight)
        return;
    if (h > absHeight - y)
        h = absHeight - y;

    int xEnd = x + w;
    int yEnd = y + h;
    int rDelta = (int)(colour & 0xff) - 0x80;
    int gDelta = (int)((colour >> 8) & 0xff) - 0x80;
    int bDelta = (int)((colour >> 16) & 0xff) - 0x80;

    for (int row = y; row < yEnd; row++) {
        for (int col = x; col < xEnd; col++) {
            int c0 = 0, c1 = 0, c2 = 0;
            BYTE* p = origin + pitch * row + bytesPerPixel * col;
            if (format == 6 || format == 7) {
                c2 = p[0];
                c1 = p[1];
                c0 = p[2];
            } else if (format == 4) {
                WORD v = *(WORD*)p;
                int r5 = (v >> 10) & 0x1f;
                int g5 = (v >> 5) & 0x1f;
                int b5 = v & 0x1f;
                c0 = (r5 << 3) | (r5 >> 2);
                c1 = (g5 << 3) | (g5 >> 2);
                c2 = (b5 << 3) | (b5 >> 2);
            } else if (format == 5) {
                WORD v = *(WORD*)p;
                int r5 = (v >> 11) & 0x1f;
                int g6 = (v >> 5) & 0x3f;
                int b5 = v & 0x1f;
                c0 = (r5 << 3) | (r5 >> 2);
                c1 = (g6 << 2) | (g6 >> 4);
                c2 = (b5 << 3) | (b5 >> 2);
            }

            c0 += rDelta;
            if (c0 < 0) c0 = 0;
            else if (c0 > 0xff) c0 = 0xff;

            c1 += gDelta;
            if (c1 < 0) c1 = 0;
            else if (c1 > 0xff) c1 = 0xff;

            c2 += bDelta;
            if (c2 < 0) c2 = 0;
            else if (c2 > 0xff) c2 = 0xff;

            if (format == 6 || format == 7) {
                p[0] = (BYTE)c2;
                p[1] = (BYTE)c1;
                p[2] = (BYTE)c0;
            } else if (format == 5) {
                *(WORD*)p = (WORD)(((c0 & 0xf8) << 8) | ((c1 & 0xfc) << 3) | (c2 >> 3));
            } else {
                *(WORD*)p = (WORD)(((c0 & 0xf8) << 7) | ((c1 & 0xf8) << 2) | (c2 >> 3));
            }
        }
    }
}
