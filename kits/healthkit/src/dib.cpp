// HealthKit.exe DIB-section surface (shared kit code, as in Hatchery.exe, plus the line drawing the medicine shelf uses):
// loading, creating, copying and drawing 16- and 24-bit bitmaps. Class declaration: src/dib.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00402c90)
// RE_HOOK(~Dib, 0x00402cb0)
// RE_HOOK(LoadBmp, 0x00402cc0)
// RE_HOOK(Create, 0x00403240)
// RE_HOOK(UpdateLayout, 0x004034c0)
// RE_HOOK(Destroy, 0x00403640)
// RE_HOOK(Paint, 0x00403680)
// RE_HOOK(FillRect, 0x004037e0)
// RE_HOOK(DrawLine, 0x00403980)
// RE_HOOK(BlitTo, 0x00403a20)
// RE_HOOK(DrawLine16, 0x00403b10)
// RE_HOOK(DrawLine24, 0x00403c10)
// RE_HOOK(CopyFrom, 0x00403470)  // from ChroniclesKit.exe
// RE_HOOK(IsValid, 0x00403620)  // from ObservationKit.exe
// RE_HOOK(Tint, 0x00403d30)  // from ObservationKit.exe
// RE_HOOK(LoadBmp, 0x00402ff0)  // from NornVerter.exe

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

// An empty surface.
// 0x00402c90
Dib::Dib()
{
    hBitmap = NULL;
    bits = NULL;
    info = NULL;
    infoSize = 0;
    format = DIB_FORMAT_UNKNOWN;
    origin = NULL;
    pitch = 0;
    bytesPerPixel = 0;
}

// Frees the bitmap.
// 0x00402cb0
// The destructor is a single jump to Destroy().
Dib::~Dib()
{
    Destroy();
}

// Loads a 16-, 24- or 32-bit .bmp file; throws CKitException on any error (the surface is left empty).
// 0x00402cc0
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512];
    BITMAPFILEHEADER header;

    try {
        Destroy();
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
        if (info->bmiHeader.biBitCount <= 8 || info->bmiHeader.biWidth <= 0 ||
            info->bmiHeader.biHeight == 0 || info->bmiHeader.biHeight == (LONG)0x80000000)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != BI_RGB && compression != BI_BITFIELDS)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        if (info->bmiHeader.biBitCount == 16 && compression == BI_BITFIELDS &&
            (UINT)infoSize < sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD))
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
        if (hBitmap == NULL || bits == NULL)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));

        UpdateLayout();
        ULONGLONG dibBytes = (ULONGLONG)(DWORD)abs(pitch) * (ULONGLONG)(DWORD)abs(info->bmiHeader.biHeight);
        UINT dataSize = length - header.bfOffBits;
        if ((ULONGLONG)dataSize > dibBytes)
            dataSize = (UINT)dibBytes;
        if (file.Read(bits, dataSize) != dataSize) {
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }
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

// 0x00402ff0
// NornVerter.exe's version loads a bitmap resource of the executable (Creatures2.exe's reads a .bmp file): the header and
// colour table are copied into a GlobalAlloc'ed BITMAPINFO, the pixels into a new DIB section. Every failure throws a
// CKitException; nothing is cleaned up first.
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
    if (resourceSize < sizeof(BITMAPINFOHEADER) || header->bmiHeader.biWidth <= 0 ||
        header->bmiHeader.biHeight == 0 || header->bmiHeader.biHeight == (LONG)0x80000000)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));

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

    if (colourTableSize < 0 || sizeof(BITMAPINFOHEADER) + (DWORD)colourTableSize > resourceSize)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: Dib resource has unsupported format"));

    infoSize = sizeof(BITMAPINFOHEADER) + colourTableSize;
    info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, infoSize);
    if (info == NULL)
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    memcpy(info, header, infoSize);

    hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL) {
        Destroy();
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));
    }

    UpdateLayout();
    ULONGLONG dibBytes = (ULONGLONG)(DWORD)abs(pitch) * (ULONGLONG)(DWORD)abs(info->bmiHeader.biHeight);
    DWORD availBytes = resourceSize - (DWORD)infoSize;
    // an uncompressed DIB may leave biSizeImage 0: the pixels are then the rest of the resource
    DWORD pixelSize;
    if (info->bmiHeader.biCompression == BI_RGB && info->bmiHeader.biSizeImage == 0)
        pixelSize = availBytes;
    else
        pixelSize = info->bmiHeader.biSizeImage;
    if (pixelSize > availBytes)
        pixelSize = availBytes;
    if ((ULONGLONG)pixelSize > dibBytes)
        pixelSize = (DWORD)dibBytes;
    memcpy(bits, (const BYTE*)header + infoSize, pixelSize);
}

// Creates a blank (black) surface of the given size and format (RGB555, RGB565 or 24-bit only).
// 0x00403240
void Dib::Create(int width, int height, int format)
{
    char buffer[512];
    Destroy();

    if (width <= 0 || height == 0 || height == (int)0x80000000)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));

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
    } else {
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - unsupported DIB format"));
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

// Creates a surface of the same size and format as another, optionally copying its pixels.
// 0x00403470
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

// Works out the pixel format, bytes per pixel, row pitch and top-row address from the header.
// 0x004034c0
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

// TRUE when the surface holds a bitmap.
// 0x00403620
BOOL Dib::IsValid() const
{
    if (info != NULL && hBitmap != NULL) {
        return 1;
    }
    return 0;
}

// Frees the bitmap and its header.
// 0x00403640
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
    origin = NULL;
    pitch = 0;
    bytesPerPixel = 0;
}

// Copies part of the surface to a window's DC.
// 0x00403680
// W / h of -1 mean the whole bitmap.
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

// Fills a rectangle with one colour.
// 0x004037e0
// Fills a rectangle (clipped to the surface) with an RGB colour.
// 24-bit surfaces get the colour as is, every other format gets it packed to RGB565 / RGB555.
void Dib::FillRect(int x, int y, int w, int h, COLORREF colour)
{
    if (!IsValid() || origin == NULL)
        return;
    if (format != DIB_FORMAT_RGB24 && format != DIB_FORMAT_RGB565 && format != DIB_FORMAT_RGB555)
        return;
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

// Draws a one-pixel line in an RGB colour.
// 0x00403980 (not in every kit)
// Draws a line from (x1, y1) to (x2, y2), both ends included, in an RGB colour: 24-bit surfaces get the colour's
// bytes, every other format gets it packed to RGB565 / RGB555 (as FillRect). The ends are not clipped.
void Dib::DrawLine(int x1, int y1, int x2, int y2, COLORREF colour)
{
    if (!IsValid() || origin == NULL)
        return;
    if (format == DIB_FORMAT_RGB24) {
        DrawLine24(x1, y1, x2, y2, GetRValue(colour), GetGValue(colour), GetBValue(colour));
        return;
    }
    if (format != DIB_FORMAT_RGB565 && format != DIB_FORMAT_RGB555)
        return;

    BYTE red = GetRValue(colour);
    BYTE green = GetGValue(colour);
    BYTE blue = GetBValue(colour);
    WORD pixel;
    if (format == DIB_FORMAT_RGB565)
        pixel = (WORD)(((red & 0xf8) << 8) | ((green & 0xfc) << 3) | (blue >> 3));
    else
        pixel = (WORD)(((red & 0xf8) << 7) | ((green & 0xf8) << 2) | (blue >> 3));
    DrawLine16(x1, y1, x2, y2, pixel);
}

// Copies a block to another surface.
// 0x00403a20
// Copies a block into `dest` (same pixel format, clipped to both surfaces); w / h of -1 mean
// as much as fits in both surfaces.
void Dib::BlitTo(Dib* dest, int destX, int destY, int srcX, int srcY, int w, int h)
{
    if (!IsValid() || dest == NULL || !dest->IsValid() || origin == NULL || dest->origin == NULL)
        return;
    if (bytesPerPixel <= 0 || bytesPerPixel != dest->bytesPerPixel)
        return;
    int srcW = info->bmiHeader.biWidth;
    int srcH = abs(info->bmiHeader.biHeight);
    int dstW = dest->info->bmiHeader.biWidth;
    int dstH = abs(dest->info->bmiHeader.biHeight);

    if (w == -1) {
        w = srcW - srcX;
        int destAvail = dstW - destX;
        if (destAvail < w)
            w = destAvail;
    }
    if (h == -1) {
        h = srcH - srcY;
        int destAvail = dstH - destY;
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
    if (srcX + w > srcW)
        w = srcW - srcX;
    if (destX + w > dstW)
        w = dstW - destX;
    if (srcY + h > srcH)
        h = srcH - srcY;
    if (destY + h > dstH)
        h = dstH - destY;
    if (w <= 0 || h <= 0)
        return;

    UINT rowBytes = (UINT)bytesPerPixel * (UINT)w;
    BYTE* srcRow = origin + srcY * pitch + srcX * bytesPerPixel;
    BYTE* dstRow = dest->origin + destY * dest->pitch + destX * dest->bytesPerPixel;

    for (int i = 0; i < h; i++) {
        memcpy(dstRow, srcRow, rowBytes);
        srcRow += pitch;
        dstRow += dest->pitch;
    }
}

// Draws a line on a 16-bit surface.
// 0x00403b10 (not in every kit)
// Bresenham line of 16-bit pixels from (x1, y1) to (x2, y2), both ends included: one pixel per step
// along the longer axis, the error term starting at half that length, clipped to surface bounds.
void Dib::DrawLine16(int x1, int y1, int x2, int y2, WORD pixel)
{
    if (!IsValid() || origin == NULL)
        return;
    int width = info->bmiHeader.biWidth;
    int height = abs(info->bmiHeader.biHeight);
    int dx = x2 - x1;
    int dy = y2 - y1;
    int lengthX = abs(dx);
    int lengthY = abs(dy);
    int incX = dx > 0 ? 1 : -1;
    int incY = dy > 0 ? 1 : -1;
    int curX = x1;
    int curY = y1;

    if (curX >= 0 && curX < width && curY >= 0 && curY < height)
        *(WORD*)(origin + curY * pitch + curX * bytesPerPixel) = pixel;
    if (lengthX >= lengthY) {
        int error = lengthX / 2;
        for (int i = 0; i < lengthX; i++) {
            error += lengthY;
            if (error >= lengthX) {
                error -= lengthX;
                curY += incY;
            }
            curX += incX;
            if (curX >= 0 && curX < width && curY >= 0 && curY < height)
                *(WORD*)(origin + curY * pitch + curX * bytesPerPixel) = pixel;
        }
    } else {
        int error = lengthY / 2;
        for (int i = 0; i < lengthY; i++) {
            error += lengthX;
            if (error >= lengthY) {
                error -= lengthY;
                curX += incX;
            }
            curY += incY;
            if (curX >= 0 && curX < width && curY >= 0 && curY < height)
                *(WORD*)(origin + curY * pitch + curX * bytesPerPixel) = pixel;
        }
    }
}

// Draws a line on a 24-bit surface.
// 0x00403c10 (not in every kit)
// DrawLine16 for 24-bit surfaces: each pixel is stored as blue, green, red.
void Dib::DrawLine24(int x1, int y1, int x2, int y2, BYTE red, BYTE green, BYTE blue)
{
    if (!IsValid() || origin == NULL)
        return;
    int width = info->bmiHeader.biWidth;
    int height = abs(info->bmiHeader.biHeight);
    int dx = x2 - x1;
    int dy = y2 - y1;
    int lengthX = abs(dx);
    int lengthY = abs(dy);
    int incX = dx > 0 ? 1 : -1;
    int incY = dy > 0 ? 1 : -1;
    int curX = x1;
    int curY = y1;

    if (curX >= 0 && curX < width && curY >= 0 && curY < height) {
        BYTE* p = origin + curY * pitch + curX * bytesPerPixel;
        p[0] = blue;
        p[1] = green;
        p[2] = red;
    }
    if (lengthX >= lengthY) {
        int error = lengthX / 2;
        for (int i = 0; i < lengthX; i++) {
            error += lengthY;
            if (error >= lengthX) {
                error -= lengthX;
                curY += incY;
            }
            curX += incX;
            if (curX >= 0 && curX < width && curY >= 0 && curY < height) {
                BYTE* p = origin + curY * pitch + curX * bytesPerPixel;
                p[0] = blue;
                p[1] = green;
                p[2] = red;
            }
        }
    } else {
        int error = lengthY / 2;
        for (int i = 0; i < lengthY; i++) {
            error += lengthX;
            if (error >= lengthY) {
                error -= lengthY;
                curX += incX;
            }
            curY += incY;
            if (curX >= 0 && curX < width && curY >= 0 && curY < height) {
                BYTE* p = origin + curY * pitch + curX * bytesPerPixel;
                p[0] = blue;
                p[1] = green;
                p[2] = red;
            }
        }
    }
}

// Tints a rectangle: each channel moves by (colour - 128), clamped (used to tint the wallpaper to the dialog colour).
// 0x00403d30
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    if (info == NULL || bits == NULL) {
        return;
    }
    if (format != DIB_FORMAT_RGB24 && format != DIB_FORMAT_RGB555 && format != DIB_FORMAT_RGB565) {
        return;
    }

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
                do {
                    if (x < w + x) {
                        int col = x;
                        do {
                            DWORD v = 0;
                            if (format == DIB_FORMAT_RGB24) {
                                BYTE* p = origin + pitch * y + bytesPerPixel * col;
                                v = RGB(p[2], p[1], p[0]);
                            } else if (format == DIB_FORMAT_RGB555) {
                                WORD px = *(WORD*)(origin + pitch * y + bytesPerPixel * col);
                                v = RGB(((px >> 10) & 0x1f) << 3, ((px >> 5) & 0x1f) << 3, (px & 0x1f) << 3);
                            } else if (format == DIB_FORMAT_RGB565) {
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

                            if (format == DIB_FORMAT_RGB24) {
                                BYTE* p = origin + pitch * y + bytesPerPixel * col;
                                p[0] = (BYTE)b;
                                p[2] = (BYTE)r;
                                p[1] = (BYTE)g;
                            } else {
                                // FIXED (was ORIGINAL BUG): pack the clamped r, g, b channels instead of uninitialised
                                // local565 / local555, and scale 16-bit channels to 8-bit when reading above.
                                WORD out;
                                if (format == DIB_FORMAT_RGB565) {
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

