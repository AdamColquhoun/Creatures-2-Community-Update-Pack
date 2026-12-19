// Creatures 2 DIB-section bitmap: loading a .bmp file into a writable Windows bitmap, working out its row layout,
// and tinting part of it. The same library code as Hatchery.exe / ChroniclesKit.exe's src/dib.cpp.
// Class declaration and description: src/dib.h. Error messages are thrown as CKitException (src/kit.h).
#include <windows.h>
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
// ORIGINAL BUG: the pixel data is read with the size "file length minus header offset", which is never checked
// against the size of the DIB section that CreateDIBSection allocated. A .bmp file with extra bytes after the
// image would be read past the end of the bitmap memory. Likewise, a malformed file whose bfOffBits leaves room for
// less than a BITMAPINFOHEADER makes the biBitCount / biCompression checks read past the end of `info`.
// 0x00401680
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512];  // the error message is built here, then thrown as a 512-byte CKitException
    BITMAPFILEHEADER header;

    try {
        CFile file(path, CFile::modeRead);
        DWORD length = file.GetLength();

        if (file.Read(&header, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER))
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);
        if (header.bfType != BITMAP_FILE_TYPE)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        // Everything between the file header and the pixel data: BITMAPINFOHEADER + masks / palette.
        infoSize = header.bfOffBits - sizeof(BITMAPFILEHEADER);
        info = (BITMAPINFO*)GlobalAlloc(ALLOC_FIXED, infoSize);
        if (info == NULL)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY);

        if (file.Read(info, infoSize) != (UINT)infoSize)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        // Palettized bitmaps are not supported.
        if (info->bmiHeader.biBitCount <= 8)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != COMPRESSION_NONE && compression != COMPRESSION_BITFIELDS)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        hBitmap = CreateDIBSection(NULL, info, COLOURS_RGB, &bits, NULL, 0);
        if (hBitmap == NULL)
            throw *(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed");

        UINT dataSize = length - header.bfOffBits;
        if (file.Read(bits, dataSize) != dataSize) {
            DeleteObject(hBitmap);
            hBitmap = NULL;
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);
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
        throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);
    }
}

// Works out the pixel format code, bytes per pixel, row pitch and top-row address from the loaded header. Rows are
// padded to a multiple of 4 bytes. For bottom-up bitmaps (positive height, the usual case) the top row is the last
// one in memory and the pitch is negative, so "origin + pitch * row" always walks down the picture.
// 0x004019b0
void Dib::UpdateLayout()
{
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
        // 16-bit: the three DWORD colour masks that follow the header tell 5-5-5 from 5-6-5.
        // ORIGINAL BUG: the masks are read whether or not the file uses BI_BITFIELDS. A plain 16-bit BI_RGB file
        // (which is 5-5-5 by definition) has no masks, so these reads go 12 bytes past the end of `info` and the
        // format normally ends up as 0 ("other") instead of 4.
        if (((DWORD*)bmi->bmiColors)[0] == 0x7c00 &&
            ((DWORD*)bmi->bmiColors)[1] == 0x3e0 &&
            ((DWORD*)bmi->bmiColors)[2] == 0x1f) {
            format = 4;
            bytesPerPixel = 2;
        } else if (((DWORD*)bmi->bmiColors)[0] == 0xf800 &&
                   ((DWORD*)bmi->bmiColors)[1] == 0x7e0 &&
                   ((DWORD*)bmi->bmiColors)[2] == 0x1f) {
            format = 5;
            bytesPerPixel = 2;
        } else {
            format = 0;
            bytesPerPixel = 2;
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
    // ORIGINAL QUIRK: for 1 and 4-bit images the row size is rounded down rather than up, which would give a wrong
    // pitch for widths that are not a multiple of 8 (or 2). It does not matter: LoadBmp refuses images of 8 bits
    // or fewer, so these branches are never used.
    if (format == 1) {
        rowBytes = (int)(bmi->bmiHeader.biWidth + (bmi->bmiHeader.biWidth >> 31 & 7U)) >> 3;
    } else if (format == 2) {
        rowBytes = bmi->bmiHeader.biWidth / 2;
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
    format = 0;
    pitch = 0;
    bytesPerPixel = 0;
}

// Tints the rectangle (x, y, w, h), clipped to the bitmap. Each colour channel of `colour` is an offset with 0x80
// meaning "no change": a pixel channel becomes pixel + colour - 0x80, clamped to 0..255.
// Only 24-bit images (format 6) are tinted correctly; see the bug notes below for 16-bit and other formats.
// 0x00401b50
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    // ORIGINAL BUG: local565 / local555 are function-scope locals that are never given a starting value. The 16-bit
    // store packs the new pixel from these themselves instead of from the tinted channels c0..c2, so the tint
    // result is thrown away and each 16-bit pixel is overwritten with a value made from uninitialised stack data
    // (and then from the previous pixel's garbage). Tinting a 16-bit image therefore scrambles it.
    UINT local565;
    UINT local555;

    // ORIGINAL BUG: `pixel` is only loaded for formats 4, 5 and 6. For any other format (such as 32-bit, format 7) it
    // keeps a stale value, and the 16-bit store below writes a WORD into a pixel of a different size.
    UINT pixel = (UINT)x;
    if (x < 0) {  // clip the left edge: shorten w by the part left of column 0
        x = 0;
        w = w + pixel;
    }
    int limit = info->bmiHeader.biWidth;
    if (limit < x + w) {
        w = limit - x;
    }
    if (0 < w) {
        if (y < 0) {
            h = h + y;
            y = 0;
        }
        int height = info->bmiHeader.biHeight;
        int sign = height >> 31;  // abs(height): bottom-up DIBs have a positive height, top-down a negative one
        int absHeight = (height ^ sign) - sign;
        if (absHeight < y + h) {
            h = absHeight - y;
        }
        if (0 < h && y < y + h) {  // ORIGINAL QUIRK: the second test repeats the first
            int xEnd = w + x;
            pixel = (UINT)x;
            int row = y;
            do {
                if (x < xEnd) {
                    int col = x;
                    do {
                        // Read the pixel into 0x00bbggrr form (channel 0 = red).
                        if (format == 6) {
                            BYTE* p = origin + pitch * row + bytesPerPixel * col;  // stored as blue, green, red
                            pixel = (UINT)(((UINT)p[0] << 16) | ((UINT)p[1] << 8) | (UINT)p[2]);
                        // ORIGINAL QUIRK: the 16-bit channels are not scaled up to 8 bits (they stay 0..31 or
                        // 0..63), so "- 0x80" would push them to 0. Harmless only because the result is unused.
                        } else if (format == 4) {
                            WORD v = *(WORD*)(origin + pitch * row + bytesPerPixel * col);
                            UINT lo = (v >> 5 & 0x1f) | (UINT)(v & 0x1f) << 8;
                            pixel = lo << 8 | ((UINT)(v >> 10) & 0x1f);
                        } else if (format == 5) {
                            WORD v = *(WORD*)(origin + pitch * row + bytesPerPixel * col);
                            UINT lo = (v >> 5 & 0x3f) | (UINT)(v & 0x1f) << 8;
                            pixel = lo << 8 | ((UINT)(v >> 11) & 0x1f);
                        }

                        // Apply the tint to red (c0), green (c1) and blue (c2), clamping each to 0..255.
                        int c0 = ((int)(pixel & 0xff) - 0x80) + (int)(colour & 0xff);
                        if (c0 < 0) {
                            c0 = 0;
                        } else if (0xff < c0) {
                            c0 = 0xff;
                        }
                        int c1 = ((int)(pixel >> 8 & 0xff) - 0x80) + (int)(colour >> 8 & 0xff);
                        if (c1 < 0) {
                            c1 = 0;
                        } else if (0xff < c1) {
                            c1 = 0xff;
                        }
                        int c2 = ((int)(pixel >> 16 & 0xff) - 0x80) + (int)(colour >> 16 & 0xff);
                        if (c2 < 0) {
                            c2 = 0;
                        } else if (0xff < c2) {
                            c2 = 0xff;
                        }

                        if (format == 6) {
                            BYTE* p = origin + pitch * row + bytesPerPixel * col;
                            p[0] = (BYTE)c2;
                            p[2] = (BYTE)c0;
                            p[1] = (BYTE)c1;
                        } else {
                            WORD out;
                            if (format == 5) {
                                local565 = (UINT)((BYTE)((char)(local565 >> 8) >> 7) >> 3) |
                                           ((local565 >> 8 & 0xfc | (local565 & 0xf8) << 5) << 3);
                                out = (WORD)local565;
                            } else {
                                local555 = (UINT)((BYTE)((char)(local555 >> 8) >> 7) >> 3) |
                                           ((local555 >> 8 & 0xf8 | (local555 & 0xf8) << 5) << 2);
                                out = (WORD)local555;
                            }
                            *(WORD*)(origin + pitch * row + bytesPerPixel * col) = out;
                        }
                        col++;
                    } while (col < xEnd);
                }
                row++;
            } while (row < y + h);
        }
    }
}
