// Creatures 2 DIB-section bitmap: loading a .bmp file into a writable Windows bitmap, working out its row layout,
// and tinting part of it. The same library code as Hatchery.exe / ChroniclesKit.exe's src/dib.cpp.
// Class declaration and description: src/dib.h. Error messages are thrown as CKitException (src/kit.h).
#include <windows.h>
#include <string.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

static const UINT IDS_ERROR_READING_FILE = 0x18c8;       // 'Error reading from file "%s"'
static const UINT IDS_ERROR_ALLOCATING_MEMORY = 0x18ca;  // "Error allocating memory"
static const WORD BITMAP_FILE_TYPE = 0x4d42;              // "BM"
// windows.h values (the test build's stand-in header does not define them)
static const UINT ALLOC_FIXED = 0;                        // GMEM_FIXED
static const DWORD COMPRESSION_NONE = 0;                  // BI_RGB
static const DWORD COMPRESSION_BITFIELDS = 3;             // BI_BITFIELDS
static const UINT COLOURS_RGB = 0;                        // DIB_RGB_COLORS

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00401650)
// RE_HOOK(~Dib, 0x00401670)
// RE_HOOK(LoadBmp, 0x00401680)
// RE_HOOK(UpdateLayout, 0x004019b0)
// RE_HOOK(Destroy, 0x00401b10)
// RE_HOOK(Tint, 0x00401b50)

// Starts empty: no bitmap, no header, no format.
// 0x00401650
Dib::Dib()
{
    // RECONSTRUCTION NOTE: stores follow the binary's order. origin (+0x8) is intentionally not written; it is
    // garbage until UpdateLayout runs, but nothing reads it before then.
    hBitmap = NULL;       // +0x10
    bits = NULL;          // +0x14
    info = NULL;          // +0x18
    infoSize = 0;         // +0x1c
    origin = NULL;        // +0x08
    format = 0;           // +0x0c
    pitch = 0;            // +0x04
    bytesPerPixel = 0;    // +0x00
}

// Frees everything the bitmap owns.
// 0x00401670 (jmp to Destroy 0x00401b10)
Dib::~Dib()
{
    Destroy();
}

// Loads a 16, 24 or 32-bit .bmp file into a new DIB section. On any failure everything is freed and a
// CKitException carrying a readable error message is thrown.
// FIXED (was ORIGINAL BUG): validate bfOffBits against BITMAPFILEHEADER + BITMAPINFOHEADER and file length,
// validate BITMAPINFOHEADER fields, and clamp the pixel read size to the allocated DIB section size.
// 0x00401680
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512];  // the error message is built here, then thrown as a 512-byte CKitException
    BITMAPFILEHEADER header;
    const char* safePath = (path != NULL) ? path : "";

    Destroy();

    try {
        if (path == NULL)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);
        CFile file(path, CFile::modeRead);
        DWORD length = file.GetLength();

        if (file.Read(&header, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER))
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);
        if (header.bfType != BITMAP_FILE_TYPE)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);

        // Everything between the file header and the pixel data: BITMAPINFOHEADER + masks / palette.
        if (header.bfOffBits < sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) || header.bfOffBits > length)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);
        infoSize = (int)(header.bfOffBits - sizeof(BITMAPFILEHEADER));
        info = (BITMAPINFO*)GlobalAlloc(ALLOC_FIXED, infoSize);
        if (info == NULL)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY);

        if (file.Read(info, infoSize) != (UINT)infoSize)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);

        // Palettized bitmaps are not supported.
        if (info->bmiHeader.biBitCount <= 8)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != COMPRESSION_NONE && compression != COMPRESSION_BITFIELDS)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);

        if (info->bmiHeader.biWidth <= 0 || info->bmiHeader.biHeight == 0)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);

        DWORD absHeight = info->bmiHeader.biHeight < 0 ? (DWORD)(-(__int64)info->bmiHeader.biHeight)
                                                       : (DWORD)info->bmiHeader.biHeight;
        unsigned __int64 rowBits = (unsigned __int64)(DWORD)info->bmiHeader.biWidth * (unsigned __int64)(DWORD)info->bmiHeader.biBitCount;
        if (rowBits == 0 || rowBits > 0x7fffffffULL * 8ULL)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);
        DWORD stride = (DWORD)(((rowBits + 31ULL) / 32ULL) * 4ULL);
        if (stride == 0 || absHeight > 0x7fffffffU / stride)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);
        UINT dibSize = (UINT)(stride * absHeight);

        hBitmap = CreateDIBSection(NULL, info, COLOURS_RGB, &bits, NULL, 0);
        if (hBitmap == NULL || bits == NULL)
            throw *(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed");

        UINT dataSize = length - header.bfOffBits;
        if (dataSize > dibSize)
            dataSize = dibSize;
        if (dataSize > 0 && file.Read(bits, dataSize) != dataSize) {
            DeleteObject(hBitmap);
            hBitmap = NULL;
            bits = NULL;
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);
        }
        if (dataSize < dibSize) {
            memset((BYTE*)bits + dataSize, 0, dibSize - dataSize);
        }

        UpdateLayout();
    }
    // LOGIC NOTE: this handler also catches the CKitExceptions thrown in the try block above; it frees what was
    // allocated and throws the same message on to the caller.
    catch (CKitException error) {
        Destroy();
        throw error;
    }
    // The file could not be opened or read (MFC error): reported as the same "error reading file" message.
    catch (CFileException* e) {
        e->Delete();
        Destroy();
        throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, safePath);
    }
}

// Works out the pixel format code, bytes per pixel, row pitch and top-row address from the loaded header. Rows are
// padded to a multiple of 4 bytes. For bottom-up bitmaps (positive height, the usual case) the top row is the last
// one in memory and the pitch is negative, so "origin + pitch * row" always walks down the picture.
// 0x004019b0
void Dib::UpdateLayout()
{
    BITMAPINFO* bmi = info;
    if (bmi == NULL || bits == NULL) {
        return;
    }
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
        // 16-bit: plain BI_RGB is 5-5-5 by definition; BI_BITFIELDS provides three DWORD colour masks.
        // FIXED (was ORIGINAL BUG): only read bmiColors masks when biCompression == BI_BITFIELDS and infoSize is large
        // enough; treat plain 16-bit BI_RGB directly as 5-5-5 (format 4).
        bytesPerPixel = 2;
        if (bmi->bmiHeader.biCompression == COMPRESSION_NONE) {
            format = 4;
        } else if (bmi->bmiHeader.biCompression == COMPRESSION_BITFIELDS &&
                   infoSize >= (int)(sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD))) {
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
    // FIXED (was ORIGINAL QUIRK): round up row byte counts for 1-bit and 4-bit formats.
    if (format == 1) {
        rowBytes = (bmi->bmiHeader.biWidth + 7) / 8;
    } else if (format == 2) {
        rowBytes = (bmi->bmiHeader.biWidth + 1) / 2;
    } else {
        rowBytes = bmi->bmiHeader.biWidth * bytesPerPixel;
    }

    unsigned int stride = (rowBytes + 3U) & 0xfffffffc;
    pitch = stride;
    if (bmi->bmiHeader.biHeight < 1) {
        origin = (BYTE*)bits;
        return;
    }
    origin = (BYTE*)bits + (bmi->bmiHeader.biHeight - 1) * stride;
    pitch = -(int)stride;
}

// Frees the header and the bitmap and resets the format fields; safe to call more than once.
// 0x00401b10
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
    format = 0;
    pitch = 0;
    bytesPerPixel = 0;
}

// Tints the rectangle (x, y, w, h), clipped to the bitmap. Each colour channel of `colour` is an offset with 0x80
// meaning "no change": a pixel channel becomes pixel + colour - 0x80, clamped to 0..255.
// 0x00401b50
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    // FIXED (was ORIGINAL BUG): removed uninitialized local565/local555 packing, added proper 32-bit (format 7)
    // support and early exit for unsupported formats, and scale 16-bit channels to 8-bit before tinting and pack
    // from the tinted c0..c2 channels.
    if (info == NULL || origin == NULL || w <= 0 || h <= 0) {
        return;
    }
    if (format != 4 && format != 5 && format != 6 && format != 7) {
        return;
    }
    if (x < 0) {  // clip the left edge: shorten w by the part left of column 0
        w += x;
        x = 0;
    }
    int limit = info->bmiHeader.biWidth;
    if (x >= limit) {
        return;
    }
    if (w > limit - x) {
        w = limit - x;
    }
    if (0 < w) {
        if (y < 0) {
            h += y;
            y = 0;
        }
        int height = info->bmiHeader.biHeight;
        int absHeight = height < 0 ? -height : height;
        if (y >= absHeight) {
            return;
        }
        if (h > absHeight - y) {
            h = absHeight - y;
        }
        if (0 < h) {  // FIXED (was ORIGINAL QUIRK): removed redundant `y < y + h` check
            int xEnd = w + x;
            for (int row = y; row < y + h; row++) {
                for (int col = x; col < xEnd; col++) {
                    BYTE* p = origin + pitch * row + bytesPerPixel * col;
                    int r = 0, g = 0, b = 0;
                    if (format == 6 || format == 7) {
                        b = p[0];
                        g = p[1];
                        r = p[2];
                    } else if (format == 4) {
                        // FIXED (was ORIGINAL QUIRK): scale 5-bit channels up to 8 bits before tinting.
                        WORD v = *(WORD*)p;
                        int r5 = (v >> 10) & 0x1f;
                        int g5 = (v >> 5) & 0x1f;
                        int b5 = v & 0x1f;
                        r = (r5 << 3) | (r5 >> 2);
                        g = (g5 << 3) | (g5 >> 2);
                        b = (b5 << 3) | (b5 >> 2);
                    } else if (format == 5) {
                        WORD v = *(WORD*)p;
                        int r5 = (v >> 11) & 0x1f;
                        int g6 = (v >> 5) & 0x3f;
                        int b5 = v & 0x1f;
                        r = (r5 << 3) | (r5 >> 2);
                        g = (g6 << 2) | (g6 >> 4);
                        b = (b5 << 3) | (b5 >> 2);
                    }

                    // Apply the tint to red (c0), green (c1) and blue (c2), clamping each to 0..255.
                    int c0 = (r - 0x80) + (int)(colour & 0xff);
                    if (c0 < 0) c0 = 0;
                    else if (c0 > 0xff) c0 = 0xff;

                    int c1 = (g - 0x80) + (int)((colour >> 8) & 0xff);
                    if (c1 < 0) c1 = 0;
                    else if (c1 > 0xff) c1 = 0xff;

                    int c2 = (b - 0x80) + (int)((colour >> 16) & 0xff);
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
    }
}
