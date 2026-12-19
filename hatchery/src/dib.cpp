// Hatchery.exe DIB-section surface: loads the window's background .bmp, creates blank surfaces, fills, copies
// blocks between surfaces and paints to the screen. Declaration: dib.h. The loader is the same library as in the
// other kits; Create, Paint, FillRect and BlitTo are Hatchery's own additions. Sprites (sprite.cpp) draw into it.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x004012e0)
// RE_HOOK(~Dib, 0x00401300)
// RE_HOOK(LoadBmp, 0x00401310)
// RE_HOOK(Create, 0x00401640)
// RE_HOOK(UpdateLayout, 0x00401870)
// RE_HOOK(Destroy, 0x004019d0)
// RE_HOOK(Paint, 0x00401a10)
// RE_HOOK(FillRect, 0x00401b70)
// RE_HOOK(BlitTo, 0x00401d10)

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

// Creates an empty surface (nothing loaded).
// 0x004012e0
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

// Frees the surface. The destructor is a single jump to Destroy().
// 0x00401300
Dib::~Dib()
{
    Destroy();
}

// Loads a 16/24/32-bit .bmp file into a new DIB section; any failure throws a CKitException after freeing what
// was loaded.
// 0x00401310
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
        // ORIGINAL BUG: infoSize is never checked against sizeof(BITMAPINFOHEADER); a malformed file with a small
        // bfOffBits makes this and the following reads run past the end of the info block.
        if (info->bmiHeader.biBitCount <= 8)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != BI_RGB && compression != BI_BITFIELDS)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
        if (hBitmap == NULL)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));

        // ORIGINAL BUG: the pixel read size is the rest of the file, not the DIB section's size; a .bmp with trailing
        // bytes after the pixels writes past the end of the section's memory.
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

// Creates a blank (black) surface of the given size in RGB555, RGB565 or 24-bit format.
// 0x00401640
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

    // LOGIC NOTE: any other format leaves info unset, so CreateDIBSection fails and the throw below reports it.
    hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL)
        throw CKitException(*(CKitException*)FormatString(buffer, "Internal error - CreateDIBSection() failed"));

    UpdateLayout();

    // Clear the new surface to black.
    FillRect(0, 0, info->bmiHeader.biWidth, abs(info->bmiHeader.biHeight), 0);
}

// Works out the pixel format, bytes per pixel, row pitch and top-row address from the header.
// 0x00401870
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

// Releases the header block and the DIB section and resets the layout fields.
// 0x004019d0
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

// Copies part of the surface to a device context (the window, in OnPaint). W / h of -1 mean the whole bitmap.
// 0x00401a10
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
// 0x00401b70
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
        // ORIGINAL QUIRK: 32-bit surfaces also get 16-bit words (never happens: Hatchery's surfaces are 24-bit)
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

// Copies a block into `dest` (same pixel format, no clipping); w / h of -1 mean
// as much as fits in both surfaces.
// 0x00401d10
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
