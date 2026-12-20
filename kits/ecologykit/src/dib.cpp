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

    try {
        CFile file(path, CFile::modeRead);
        DWORD length = file.GetLength();

        if (file.Read(&header, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER))
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        if (header.bfType != BITMAP_FILE_TYPE)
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

        hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
        if (hBitmap == NULL)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));

        UINT dataSize = length - header.bfOffBits;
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

    int colourTableSize;
    if (header->bmiHeader.biCompression == BI_RGB) {
        if (header->bmiHeader.biBitCount <= 8) {
            int colours = header->bmiHeader.biClrUsed;
            if (colours == 0)
                colours = 1 << header->bmiHeader.biBitCount;
            colourTableSize = colours * sizeof(RGBQUAD);
        } else {
            colourTableSize = 0;
        }
    } else {
        if (header->bmiHeader.biCompression != BI_BITFIELDS)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));
        colourTableSize = 3 * sizeof(DWORD);  // the red, green and blue masks
    }

    infoSize = sizeof(BITMAPINFOHEADER) + colourTableSize;
    info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, infoSize);
    if (info == NULL)
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    memcpy(info, header, infoSize);

    hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (hBitmap == NULL)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));

    // an uncompressed DIB may leave biSizeImage 0: the pixels are then the rest of the resource
    DWORD pixelSize;
    if (info->bmiHeader.biCompression == BI_RGB && info->bmiHeader.biSizeImage == 0)
        pixelSize = resourceSize - colourTableSize - sizeof(BITMAPINFOHEADER);
    else
        pixelSize = info->bmiHeader.biSizeImage;
    memcpy(bits, (const BYTE*)header + infoSize, pixelSize);

    UpdateLayout();
}

// Creates a blank (black) surface of the given size and pixel format.
// 0x00404050
void Dib::Create(int width, int height, int format)
{
    char buffer[512];

    if (format == DIB_FORMAT_RGB565 || format == DIB_FORMAT_RGB555) {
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
        info->bmiHeader.biSizeImage = width * height * 2;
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
        info->bmiHeader.biSizeImage = width * height * 3;
        info->bmiHeader.biXPelsPerMeter = 0;
        info->bmiHeader.biYPelsPerMeter = 0;
        info->bmiHeader.biClrUsed = 0;
        info->bmiHeader.biClrImportant = 0;
    }

    hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));

    UpdateLayout();

    // Clear the new surface to black.
    FillRect(0, 0, info->bmiHeader.biWidth, abs(info->bmiHeader.biHeight), 0);
}

// Makes this surface the same size and format as another, optionally copying its pixels.
// 0x00404280
void Dib::CopyFrom(const Dib* source, BOOL copyPixels)
{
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
        const DWORD* masks = (const DWORD*)info->bmiColors;
        if (masks[0] == RGB555_RED_MASK && masks[1] == RGB555_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
            format = DIB_FORMAT_RGB555;
        else if (masks[0] == RGB565_RED_MASK && masks[1] == RGB565_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
            format = DIB_FORMAT_RGB565;
        else
            format = DIB_FORMAT_UNKNOWN;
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
    format = DIB_FORMAT_UNKNOWN;
    pitch = 0;
    bytesPerPixel = 0;
}

// Draws part of the surface onto a device context. W / h of -1 mean the whole bitmap.
// ORIGINAL BUG: nothing checks that a bitmap is loaded; with w or h of -1 an empty surface (e.g. a map whose
// SmallBackground.bmp failed to load) dereferences a NULL header.
// 0x00404490
void Dib::Paint(CDC* pDC, int x, int y, int srcX, int srcY, int w, int h)
{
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
    if (x < 0) {
        w += x;
        x = 0;
    }
    int width = info->bmiHeader.biWidth;
    if (x + w > width)
        w = width - x;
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
            BYTE blue = p[0];
            p[0] = (BYTE)((3 * blue + GetBValue(colour)) >> 2);
            // ORIGINAL BUG: green and red are blended from the blue byte + 1 / + 2 (wrapping at 256), not from p[1] / p[2]
            p[1] = (BYTE)((3 * (BYTE)(blue + 1) + GetGValue(colour)) >> 2);
            p[2] = (BYTE)((3 * (BYTE)(blue + 2) + GetRValue(colour)) >> 2);
        }
    }
}

// Copies a block of pixels into another surface.
// Copies a block into `dest` (same pixel format, no clipping); w / h of -1 mean
// as much as fits in both surfaces.
// 0x004048d0
void Dib::BlitTo(Dib* dest, int destX, int destY, int srcX, int srcY, int w, int h)
{
    if (w == -1) {
        w = info->bmiHeader.biWidth - srcX;
        int destAvail = dest->info->bmiHeader.biWidth - destX;
        if (destAvail < w)
            w = destAvail;
    }
    if (h == -1) {
        h = abs(info->bmiHeader.biHeight) - srcY;
        int destAvail = abs(dest->info->bmiHeader.biHeight) - destY;
        if (destAvail < h)
            h = destAvail;
    }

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
    DWORD local565;
    DWORD local555;
    DWORD v;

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
                                // ORIGINAL BUG: 16-bit channels (0..31 / 0..63) are used as if they were 0..255
                                WORD px = *(WORD*)(origin + pitch * y + bytesPerPixel * col);
                                v = RGB((px >> 10) & 0x1f, (px >> 5) & 0x1f, px & 0x1f);
                            } else if (format == 5) {
                                WORD px = *(WORD*)(origin + pitch * y + bytesPerPixel * col);
                                v = RGB((px >> 11) & 0x1f, (px >> 5) & 0x3f, px & 0x1f);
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
                                // ORIGINAL BUG: the 16-bit paths pack the uninitialised local565 / local555 instead of r, g, b,
                                // so a 16-bit wallpaper is filled with garbage (24-bit files, the usual case, are fine).
                                if (format == 5) {
                                    local565 = (((GetRValue(local565) & 0xf8) << 8) |
                                                ((GetGValue(local565) & 0xfc) << 3) |
                                                (GetBValue(local565) >> 3));
                                    out = (WORD)local565;
                                } else {
                                    local555 = (((GetRValue(local555) & 0xf8) << 7) |
                                                ((GetGValue(local555) & 0xf8) << 2) |
                                                (GetBValue(local555) >> 3));
                                    out = (WORD)local555;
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
    BYTE* row = origin + pitch * y + bytesPerPixel * x;
    // ORIGINAL QUIRK: a row is always w * 3 bytes (24-bit), while the start column is scaled by bytesPerPixel
    int rowBytes = w * 3;
    for (int i = 0; i < h; i++, row += pitch) {
        BYTE* p = row;
        for (int k = 0; k < rowBytes; k++, p++)
            *p = (BYTE)(*p >> shift);
    }
}
