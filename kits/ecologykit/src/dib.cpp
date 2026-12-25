// EcologyKit.exe: DIB-section bitmap surface used for the wallpaper, the cover picture and the two maps (shared
// library code, the same as OwnerKit.exe's, plus the Blend / Darken members only this kit has). Class declaration: src/dib.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00403aa0)
// RE_HOOK(~Dib, 0x00403ac0)
// RE_HOOK(LoadBmp, 0x00403ad0)
// (not paired in EcologyKit.exe: SaveBmp, OwnerKit.exe 0x00403140)
// RE_HOOK(Create, 0x00404050)
// RE_HOOK(UpdateLayout, 0x004042d0)
// RE_HOOK(Destroy, 0x00404450)
// RE_HOOK(Paint, 0x00404490)
// RE_HOOK(FillRect, 0x004045f0)
// (not paired in OwnerKit.exe: DrawLine, BreedersKit.exe 0x00403e80)
// (not paired in OwnerKit.exe: BlitTo, BreedersKit.exe 0x00403f20)
// (not paired in OwnerKit.exe: DrawLine16, BreedersKit.exe 0x00404010)
// (not paired in OwnerKit.exe: DrawLine24, BreedersKit.exe 0x00404110)
// (not paired in OwnerKit.exe: CopyFrom, BreedersKit.exe 0x004039a0)
// RE_HOOK(IsValid, 0x00404430)  // from ObservationKit.exe
// RE_HOOK(Tint, 0x004049c0)  // from ObservationKit.exe
// RE_HOOK(LoadBmp, 0x00403e00)  // from HealthKit.exe
// RE_HOOK(CopyFrom, 0x00404280)  // from BreedersKit.exe
// RE_HOOK(BlitTo, 0x004048d0)  // from BreedersKit.exe
// RE_HOOK(Blend, 0x00404760)
// RE_HOOK(Darken, 0x00404c90)
// RE_HOOK(DarkenClipped, 0x00404d00)

// Dib::format values.
enum {
    DIB_FORMAT_UNKNOWN = 0,
    DIB_FORMAT_1BIT = 1,
    DIB_FORMAT_4BIT = 2,
    DIB_FORMAT_8BIT = 3,
    DIB_FORMAT_RGB555 = 4,
    DIB_FORMAT_RGB565 = 5,
    DIB_FORMAT_RGB24 = 6,
    DIB_FORMAT_RGB32 = 7
};

// String resources.
static const UINT IDS_ERROR_READING_FILE = 6344;       // "Error reading from file \"%s\""
static const UINT IDS_ERROR_ALLOCATING_MEMORY = 6346;  // "Error allocating memory"

static const WORD BITMAP_FILE_TYPE = 0x4d42;  // 'BM'

// BI_BITFIELDS colour masks.
static const DWORD RGB555_RED_MASK = 0x7c00;
static const DWORD RGB555_GREEN_MASK = 0x03e0;
static const DWORD RGB565_RED_MASK = 0xf800;
static const DWORD RGB565_GREEN_MASK = 0x07e0;
static const DWORD RGB16_BLUE_MASK = 0x001f;

// Constructor: an empty surface.
// 0x00403aa0
Dib::Dib()
{
    hBitmap = NULL;
    bits = NULL;
    info = NULL;
    origin = NULL;
    infoSize = 0;
    format = DIB_FORMAT_UNKNOWN;
    pitch = 0;
    bytesPerPixel = 0;
}

// Destructor: a single jump to Destroy().
// 0x00403ac0
Dib::~Dib()
{
    Destroy();
}

// Loads a 16/24/32-bit .bmp file into a new DIB section; throws CKitException on any error.
// 0x00403ad0
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512];
    BITMAPFILEHEADER header;

    Destroy();
    if (path == NULL)
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, ""));
    try {
        CFile file(path, CFile::modeRead);
        DWORD length = file.GetLength();

        if (file.Read(&header, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER))
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        if (header.bfType != BITMAP_FILE_TYPE)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        if (header.bfOffBits < sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) || header.bfOffBits > length)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        // Everything between the file header and the pixel data: BITMAPINFOHEADER + masks / palette.
        infoSize = header.bfOffBits - sizeof(BITMAPFILEHEADER);
        info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, infoSize);
        if (info == NULL)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));

        if (file.Read(info, infoSize) != (UINT)infoSize)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        // Palettized bitmaps are not supported.
        if (info->bmiHeader.biBitCount <= 8)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != BI_RGB && compression != BI_BITFIELDS)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        if (compression == BI_BITFIELDS && infoSize < (int)(sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD)))
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        int bmpWidth = info->bmiHeader.biWidth;
        int rawHeight = info->bmiHeader.biHeight;
        int bpp = info->bmiHeader.biBitCount;
        if (bmpWidth <= 0 || rawHeight == 0 || rawHeight == (-2147483647 - 1) || (bpp != 16 && bpp != 24 && bpp != 32))
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        int bmpHeight = abs(rawHeight);
        DWORD stride = ((DWORD)bmpWidth * (DWORD)(bpp / 8) + 3U) & ~3U;
        if (stride == 0 || (DWORD)bmpHeight > 0x7fffffffU / stride)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        DWORD dibSize = stride * (DWORD)bmpHeight;

        hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
        if (hBitmap == NULL || bits == NULL)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));

        UINT dataSize = length - header.bfOffBits;
        if (dataSize > dibSize)
            dataSize = dibSize;
        if (file.Read(bits, dataSize) != dataSize) {
            DeleteObject(hBitmap);
            hBitmap = NULL;
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }

        UpdateLayout();
    }
    catch (CKitException& e) {
        Destroy();
        throw e;
    }
    catch (CFileException* e) {
        e->Delete();
        Destroy();
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
    }
}

// Loads a bitmap resource of the program into a new DIB section (used for the colour key).
// NornVerter.exe's version loads a bitmap resource of the executable (Creatures2.exe's reads a .bmp file): the header and
// colour table are copied into a GlobalAlloc'ed BITMAPINFO, the pixels into a new DIB section. Every failure throws a
// CKitException; nothing is cleaned up first.
// 0x00403e00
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
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));

    DWORD colourTableSize;
    if (header->bmiHeader.biCompression == BI_RGB) {
        if (header->bmiHeader.biBitCount == 1 || header->bmiHeader.biBitCount == 4 || header->bmiHeader.biBitCount == 8) {
            DWORD maxColours = 1U << header->bmiHeader.biBitCount;
            DWORD colours = header->bmiHeader.biClrUsed;
            if (colours == 0 || colours > maxColours)
                colours = maxColours;
            colourTableSize = colours * sizeof(RGBQUAD);
        } else {
            colourTableSize = 0;
        }
    } else {
        if (header->bmiHeader.biCompression != BI_BITFIELDS)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
        colourTableSize = 3 * sizeof(DWORD);  // the red, green and blue masks
    }

    DWORD totalInfoSize = sizeof(BITMAPINFOHEADER) + colourTableSize;
    if (totalInfoSize > resourceSize)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));

    int bmpWidth = header->bmiHeader.biWidth;
    int rawHeight = header->bmiHeader.biHeight;
    WORD bpp = header->bmiHeader.biBitCount;
    if (bmpWidth <= 0 || rawHeight == 0 || rawHeight == (-2147483647 - 1) ||
        (bpp != 1 && bpp != 4 && bpp != 8 && bpp != 16 && bpp != 24 && bpp != 32))
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
    DWORD rowBits = (DWORD)bmpWidth * (DWORD)bpp;
    DWORD stride = ((rowBits + 31U) >> 5) * 4U;
    DWORD absHeight = (DWORD)abs(rawHeight);
    if (stride == 0 || absHeight > 0x7fffffffU / stride)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
    DWORD dibSize = stride * absHeight;

    infoSize = (int)totalInfoSize;
    info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, infoSize);
    if (info == NULL) {
        infoSize = 0;
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    }
    memcpy(info, header, infoSize);

    hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL) {
        Destroy();
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));
    }

    // an uncompressed DIB may leave biSizeImage 0: the pixels are then the rest of the resource
    DWORD availPixels = resourceSize - totalInfoSize;
    DWORD pixelSize;
    if (info->bmiHeader.biCompression == BI_RGB && info->bmiHeader.biSizeImage == 0)
        pixelSize = availPixels;
    else
        pixelSize = info->bmiHeader.biSizeImage;
    if (pixelSize > availPixels)
        pixelSize = availPixels;
    if (pixelSize > dibSize)
        pixelSize = dibSize;
    memcpy(bits, (const BYTE*)header + infoSize, pixelSize);

    UpdateLayout();
}

// Creates a blank (black) surface of the given size and pixel format.
// 0x00404050
void Dib::Create(int width, int height, int format)
{
    char buffer[512];

    Destroy();
    if (width <= 0 || height == 0 || height == (-2147483647 - 1))
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));
    DWORD absHeight = (DWORD)abs(height);

    if (format == DIB_FORMAT_RGB565 || format == DIB_FORMAT_RGB555) {
        DWORD stride = ((DWORD)width * 2U + 3U) & ~3U;
        if (absHeight > 0x7fffffffU / stride)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));
        // BI_BITFIELDS: the header is followed by the red, green and blue masks.
        infoSize = sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD);
        info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD));
        if (info == NULL)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));

        info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info->bmiHeader.biWidth = width;
        info->bmiHeader.biHeight = height;
        info->bmiHeader.biPlanes = 1;
        info->bmiHeader.biBitCount = 16;
        info->bmiHeader.biCompression = BI_BITFIELDS;
        info->bmiHeader.biSizeImage = stride * absHeight;
        info->bmiHeader.biXPelsPerMeter = 0;
        info->bmiHeader.biYPelsPerMeter = 0;
        info->bmiHeader.biClrUsed = 0;
        info->bmiHeader.biClrImportant = 0;

        DWORD* masks = (DWORD*)info->bmiColors;
        if (format == DIB_FORMAT_RGB555) {
            masks[0] = RGB555_RED_MASK;
            masks[1] = RGB555_GREEN_MASK;
        } else {
            masks[0] = RGB565_RED_MASK;
            masks[1] = RGB565_GREEN_MASK;
        }
        masks[2] = RGB16_BLUE_MASK;
    } else if (format == DIB_FORMAT_RGB24) {
        DWORD stride = ((DWORD)width * 3U + 3U) & ~3U;
        if (absHeight > 0x7fffffffU / stride)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));
        infoSize = sizeof(BITMAPINFOHEADER);
        info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, sizeof(BITMAPINFOHEADER));
        if (info == NULL)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));

        info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info->bmiHeader.biWidth = width;
        info->bmiHeader.biHeight = height;
        info->bmiHeader.biPlanes = 1;
        info->bmiHeader.biBitCount = 24;
        info->bmiHeader.biCompression = BI_RGB;
        info->bmiHeader.biSizeImage = stride * absHeight;
        info->bmiHeader.biXPelsPerMeter = 0;
        info->bmiHeader.biYPelsPerMeter = 0;
        info->bmiHeader.biClrUsed = 0;
        info->bmiHeader.biClrImportant = 0;
    } else {
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));
    }

    hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL) {
        Destroy();
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));
    }

    UpdateLayout();

    // Clear the new surface to black.
    FillRect(0, 0, info->bmiHeader.biWidth, abs(info->bmiHeader.biHeight), 0);
}

// Makes this surface the same size and format as another, optionally copying its pixels.
// 0x00404280
void Dib::CopyFrom(const Dib* source, BOOL copyPixels)
{
    if (source == NULL || !source->IsValid())
        return;
    int height = source->info->bmiHeader.biHeight;
    int sign = height >> 31;
    Create(source->info->bmiHeader.biWidth, (height ^ sign) - sign, source->format);
    if (copyPixels != 0) {
        ((Dib*)source)->BlitTo(this, 0, 0, 0, 0, -1, -1);
    }
}

// Works out the pixel format, row stride and top-row address from the bitmap header.
// 0x004042d0
void Dib::UpdateLayout()
{
    BITMAPINFOHEADER& header = info->bmiHeader;

    switch (header.biBitCount) {
    case 1:
        format = DIB_FORMAT_1BIT;
        bytesPerPixel = 0;
        break;
    case 4:
        format = DIB_FORMAT_4BIT;
        bytesPerPixel = 0;
        break;
    case 8:
        format = DIB_FORMAT_8BIT;
        bytesPerPixel = 1;
        break;
    case 16: {
        if (header.biCompression == BI_RGB) {
            format = DIB_FORMAT_RGB555;
        } else if (infoSize >= (int)(sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD))) {
            const DWORD* masks = (const DWORD*)info->bmiColors;
            if (masks[0] == RGB555_RED_MASK && masks[1] == RGB555_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
                format = DIB_FORMAT_RGB555;
            else if (masks[0] == RGB565_RED_MASK && masks[1] == RGB565_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
                format = DIB_FORMAT_RGB565;
            else
                format = DIB_FORMAT_UNKNOWN;
        } else {
            format = DIB_FORMAT_UNKNOWN;
        }
        bytesPerPixel = 2;
        break;
    }
    case 24:
        format = DIB_FORMAT_RGB24;
        bytesPerPixel = 3;
        break;
    case 32:
        format = DIB_FORMAT_RGB32;
        bytesPerPixel = 4;
        break;
    default:
        format = DIB_FORMAT_UNKNOWN;
        bytesPerPixel = 0;
        break;
    }

    int rowBytes;
    if (format == DIB_FORMAT_1BIT)
        rowBytes = header.biWidth / 8;
    else if (format == DIB_FORMAT_4BIT)
        rowBytes = header.biWidth / 2;
    else
        rowBytes = header.biWidth * bytesPerPixel;

    // DIB rows are padded to a DWORD boundary.
    unsigned int stride = (rowBytes + 3) & ~3;

    if (header.biHeight > 0) {
        // Bottom-up DIB: the top row is stored last.
        origin = (BYTE*)bits + (header.biHeight - 1) * stride;
        pitch = -(int)stride;
    } else {
        origin = (BYTE*)bits;
        pitch = stride;
    }
}

// TRUE once a bitmap is loaded.
// 0x00404430
BOOL Dib::IsValid() const
{
    if (info != NULL && hBitmap != NULL) {
        return 1;
    }
    return 0;
}

// Frees the header and the bitmap.
// 0x00404450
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
    origin = NULL;
    format = DIB_FORMAT_UNKNOWN;
    pitch = 0;
    bytesPerPixel = 0;
}

// Draws part of the surface onto a device context. W / h of -1 mean the whole bitmap.
// FIXED (was ORIGINAL BUG): return early when no bitmap is loaded or pDC is NULL to avoid NULL dereference of info.
// 0x00404490
void Dib::Paint(CDC* pDC, int x, int y, int srcX, int srcY, int w, int h)
{
    if (!IsValid() || pDC == NULL)
        return;
    CBitmap bitmap;
    {
        CDC dc;
        if (dc.CreateCompatibleDC(pDC)) {
            bitmap.Attach(hBitmap);

            if (w == -1)
                w = info->bmiHeader.biWidth;
            if (h == -1)
                h = info->bmiHeader.biHeight;

            CBitmap* oldBitmap = dc.SelectObject(&bitmap);
            pDC->BitBlt(x, y, w, abs(h), &dc, srcX, srcY, SRCCOPY);
            if (oldBitmap != NULL)
                dc.SelectObject(oldBitmap);

            bitmap.Detach();
        }
    }
}

// Fills a rectangle (clipped to the surface) with an RGB colour.
// 24-bit surfaces get the colour as is, every other format gets it packed to RGB565 / RGB555.
// 0x004045f0
void Dib::FillRect(int x, int y, int w, int h, COLORREF colour)
{
    if (!IsValid() || (format != DIB_FORMAT_RGB24 && format != DIB_FORMAT_RGB565 && format != DIB_FORMAT_RGB555))
        return;
    if (x < 0) {
        w += x;
        x = 0;
    }
    int width = info->bmiHeader.biWidth;
    if (x >= width)
        return;
    if (w > width - x)
        w = width - x;
    if (w <= 0)
        return;

    if (y < 0) {
        h += y;
        y = 0;
    }
    int height = abs(info->bmiHeader.biHeight);
    if (y >= height)
        return;
    if (h > height - y)
        h = height - y;
    if (h <= 0)
        return;

    BYTE red = GetRValue(colour);
    BYTE green = GetGValue(colour);
    BYTE blue = GetBValue(colour);
    BYTE* row = origin + y * pitch + x * bytesPerPixel;

    if (format == DIB_FORMAT_RGB24) {
        for (int i = 0; i < h; i++, row += pitch) {
            BYTE* p = row;
            for (int col = 0; col < w; col++, p += 3) {
                p[0] = blue;
                p[1] = green;
                p[2] = red;
            }
        }
    } else {
        WORD pixel;
        if (format == DIB_FORMAT_RGB565)
            pixel = (WORD)(((red & 0xf8) << 8) | ((green & 0xfc) << 3) | (blue >> 3));
        else
            pixel = (WORD)(((red & 0xf8) << 7) | ((green & 0xf8) << 2) | (blue >> 3));

        for (int i = 0; i < h; i++, row += pitch) {
            WORD* p = (WORD*)row;
            for (int col = 0; col < w; col++)
                p[col] = pixel;
        }
    }
}

// Moves each pixel of the (clipped) rectangle a quarter of the way to `colour`: (3 * pixel + colour) / 4 per channel.
// 24-bit surfaces only.
// 0x00404760
void Dib::Blend(int x, int y, int w, int h, COLORREF colour)
{
    if (!IsValid())
        return;
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (x + w > info->bmiHeader.biWidth)
        w = info->bmiHeader.biWidth - x;
    if (w <= 0)
        return;
    if (y < 0) {
        h += y;
        y = 0;
    }
    int height = abs(info->bmiHeader.biHeight);
    if (y + h > height)
        h = height - y;
    if (h <= 0 || format != DIB_FORMAT_RGB24)
        return;

    BYTE* row = origin + pitch * y + bytesPerPixel * x;
    for (int i = 0; i < h; i++, row += pitch) {
        BYTE* p = row;
        for (int col = 0; col < w; col++, p += 3) {
            // FIXED (was ORIGINAL BUG): blend green and red from p[1] and p[2] instead of (blue + 1) and (blue + 2)
            p[0] = (BYTE)((3 * p[0] + GetBValue(colour)) >> 2);
            p[1] = (BYTE)((3 * p[1] + GetGValue(colour)) >> 2);
            p[2] = (BYTE)((3 * p[2] + GetRValue(colour)) >> 2);
        }
    }
}

// Copies a block of pixels into another surface.
// Copies a block into `dest` (same pixel format, no clipping); w / h of -1 mean
// as much as fits in both surfaces.
// 0x004048d0
void Dib::BlitTo(Dib* dest, int destX, int destY, int srcX, int srcY, int w, int h)
{
    if (!IsValid() || dest == NULL || !dest->IsValid() || bytesPerPixel <= 0 || bytesPerPixel != dest->bytesPerPixel)
        return;
    int srcWidth = info->bmiHeader.biWidth;
    int srcHeight = abs(info->bmiHeader.biHeight);
    int dstWidth = dest->info->bmiHeader.biWidth;
    int dstHeight = abs(dest->info->bmiHeader.biHeight);

    if (w == -1) {
        w = srcWidth - srcX;
        int destAvail = dstWidth - destX;
        if (destAvail < w)
            w = destAvail;
    }
    if (h == -1) {
        h = srcHeight - srcY;
        int destAvail = dstHeight - destY;
        if (destAvail < h)
            h = destAvail;
    }
    if (srcX < 0) {
        w += srcX;
        destX -= srcX;
        srcX = 0;
    }
    if (destX < 0) {
        w += destX;
        srcX -= destX;
        destX = 0;
    }
    if (srcY < 0) {
        h += srcY;
        destY -= srcY;
        srcY = 0;
    }
    if (destY < 0) {
        h += destY;
        srcY -= destY;
        destY = 0;
    }
    if (srcX >= srcWidth || destX >= dstWidth || srcY >= srcHeight || destY >= dstHeight)
        return;
    if (w > srcWidth - srcX)
        w = srcWidth - srcX;
    if (w > dstWidth - destX)
        w = dstWidth - destX;
    if (h > srcHeight - srcY)
        h = srcHeight - srcY;
    if (h > dstHeight - destY)
        h = dstHeight - destY;
    if (w <= 0 || h <= 0)
        return;

    UINT rowBytes = bytesPerPixel * w;
    BYTE* srcRow = origin + srcY * pitch + srcX * bytesPerPixel;
    BYTE* dstRow = dest->origin + destY * dest->pitch + destX * dest->bytesPerPixel;

    for (int i = 0; i < h; i++) {
        memcpy(dstRow, srcRow, rowBytes);
        srcRow += pitch;
        dstRow += dest->pitch;
    }
}

// Tints a rectangle towards a colour (0x80 per channel is neutral); used to tint the wallpaper to the dialog colour.
// 0x004049c0
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    if (!IsValid() || (format != DIB_FORMAT_RGB24 && format != DIB_FORMAT_RGB555 && format != DIB_FORMAT_RGB565))
        return;
    DWORD v = 0;

    if (x < 0) {
        w = w + x;
        x = 0;
    }
    int width = info->bmiHeader.biWidth;
    if (width < w + x) {
        w = width - x;
    }
    if (0 < w) {
        if (y < 0) {
            h = h + y;
            y = 0;
        }
        int height = info->bmiHeader.biHeight;
        int sign = height >> 31;
        int absHeight = (height ^ sign) - sign;
        if (absHeight < y + h) {
            h = absHeight - y;
        }
        if (0 < h) {
            int endY = y + h;
            if (y < endY) {
                v = x;
                do {
                    if (x < w + x) {
                        int col = x;
                        do {
                            if (format == 6) {
                                BYTE* p = origin + pitch * y + bytesPerPixel * col;
                                v = RGB(p[2], p[1], p[0]);
                            } else if (format == 4) {
                                // FIXED (was ORIGINAL BUG): scale 5-bit RGB555 channels to 8-bit before tinting
                                WORD px = *(WORD*)(origin + pitch * y + bytesPerPixel * col);
                                v = RGB(((px >> 10) & 0x1f) << 3, ((px >> 5) & 0x1f) << 3, (px & 0x1f) << 3);
                            } else if (format == 5) {
                                // FIXED (was ORIGINAL BUG): scale 5/6-bit RGB565 channels to 8-bit before tinting
                                WORD px = *(WORD*)(origin + pitch * y + bytesPerPixel * col);
                                v = RGB(((px >> 11) & 0x1f) << 3, ((px >> 5) & 0x3f) << 2, (px & 0x1f) << 3);
                            }

                            int r = (GetRValue(v) - 0x80) + GetRValue(colour);
                            if (r < 0) {
                                r = 0;
                            } else if (r > 0xff) {
                                r = 0xff;
                            }
                            int g = (GetGValue(v) - 0x80) + GetGValue(colour);
                            if (g < 0) {
                                g = 0;
                            } else if (g > 0xff) {
                                g = 0xff;
                            }
                            int b = (GetBValue(v) - 0x80) + GetBValue(colour);
                            if (b < 0) {
                                b = 0;
                            } else if (b > 0xff) {
                                b = 0xff;
                            }

                            if (format == 6) {
                                BYTE* p = origin + pitch * y + bytesPerPixel * col;
                                p[0] = (BYTE)b;
                                p[2] = (BYTE)r;
                                p[1] = (BYTE)g;
                            } else {
                                WORD out;
                                // FIXED (was ORIGINAL BUG): pack the clamped r, g, b values instead of uninitialised local565 / local555
                                if (format == 5) {
                                    out = (WORD)(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
                                } else {
                                    out = (WORD)(((r & 0xf8) << 7) | ((g & 0xf8) << 2) | (b >> 3));
                                }
                                *(WORD*)(origin + pitch * y + bytesPerPixel * col) = out;
                            }
                            col++;
                        } while (col < w + x);
                    }
                    y++;
                } while (y < endY);
            }
        }
    }
}

// Darkens the (clipped) rectangle: every byte shifted right by `shift`.
// 0x00404c90
void Dib::Darken(int x, int y, int w, int h, int shift)
{
    if (!IsValid() || shift <= 0)
        return;
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (x + w > info->bmiHeader.biWidth)
        w = info->bmiHeader.biWidth - x;
    if (w <= 0)
        return;
    if (y < 0) {
        h += y;
        y = 0;
    }
    int height = abs(info->bmiHeader.biHeight);
    if (y + h > height)
        h = height - y;
    if (h <= 0)
        return;
    DarkenClipped(x, y, w, h, shift);
}

// Darken's worker: no clipping.
// 0x00404d00
void Dib::DarkenClipped(int x, int y, int w, int h, int shift)
{
    if (!IsValid() || shift <= 0)
        return;
    if (x < 0) {
        w += x;
        x = 0;
    }
    int width = info->bmiHeader.biWidth;
    if (x >= width)
        return;
    if (w > width - x)
        w = width - x;
    if (w <= 0)
        return;
    if (y < 0) {
        h += y;
        y = 0;
    }
    int height = abs(info->bmiHeader.biHeight);
    if (y >= height)
        return;
    if (h > height - y)
        h = height - y;
    if (h <= 0)
        return;
    BYTE* row = origin + pitch * y + bytesPerPixel * x;
    // FIXED (was ORIGINAL QUIRK): handle pixel formats by bytesPerPixel / channel layout instead of assuming 3 bytes per pixel
    if (format == DIB_FORMAT_RGB24 || format == DIB_FORMAT_RGB32) {
        int rowBytes = w * bytesPerPixel;
        for (int i = 0; i < h; i++, row += pitch) {
            BYTE* p = row;
            for (int k = 0; k < rowBytes; k++, p++)
                *p = (shift >= 8) ? 0 : (BYTE)(*p >> shift);
        }
    } else if (format == DIB_FORMAT_RGB565) {
        for (int i = 0; i < h; i++, row += pitch) {
            WORD* p = (WORD*)row;
            for (int col = 0; col < w; col++) {
                WORD px = p[col];
                int r = (shift >= 5) ? 0 : (((px >> 11) & 0x1f) >> shift);
                int g = (shift >= 6) ? 0 : (((px >> 5) & 0x3f) >> shift);
                int b = (shift >= 5) ? 0 : ((px & 0x1f) >> shift);
                p[col] = (WORD)((r << 11) | (g << 5) | b);
            }
        }
    } else if (format == DIB_FORMAT_RGB555) {
        for (int i = 0; i < h; i++, row += pitch) {
            WORD* p = (WORD*)row;
            for (int col = 0; col < w; col++) {
                WORD px = p[col];
                int r = (shift >= 5) ? 0 : (((px >> 10) & 0x1f) >> shift);
                int g = (shift >= 5) ? 0 : (((px >> 5) & 0x1f) >> shift);
                int b = (shift >= 5) ? 0 : ((px & 0x1f) >> shift);
                p[col] = (WORD)((r << 10) | (g << 5) | b);
            }
        }
    }
}
