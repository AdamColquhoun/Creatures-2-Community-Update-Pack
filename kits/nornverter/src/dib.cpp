// NornVerter.exe DIB-section surface: loads a bitmap resource into a DIB section for the dialog background, works out
// its pixel layout and can tint it. The same library code as Hatchery.exe / ChroniclesKit.exe's src/dib.cpp, except that
// LoadBmp reads a resource instead of a file. Class declaration: src/dib.h.
#include <windows.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

static const UINT IDS_ERROR_ALLOCATING_MEMORY = 0x18ca;  // the kit library's "Error allocating memory" (not in NornVerter.exe's table)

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
    // Stores follow the binary's order. origin (+0x8) is intentionally not written.
    hBitmap = NULL;       // +0x10
    bits = NULL;          // +0x14
    info = NULL;          // +0x18
    infoSize = 0;         // +0x1c
    format = 0;           // +0x0c
    pitch = 0;            // +0x04
    bytesPerPixel = 0;    // +0x00
}

// Frees the surface (the same work as Destroy).
// 0x00401150 (jmp to Destroy 0x00401510)
Dib::~Dib()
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

// Loads bitmap resource `resourceId` into a new DIB section.
// 0x00401160
// NornVerter.exe's version loads a bitmap resource of the executable (Creatures2.exe's reads a .bmp file): the header and
// colour table are copied into a GlobalAlloc'ed BITMAPINFO, the pixels into a new DIB section. Every failure throws a
// CKitException; nothing is cleaned up first.
// ORIGINAL QUIRK: a failure after GlobalAlloc leaves info allocated until Destroy; the string resource 0x18ca for
// the allocation error does not exist in NornVerter.exe, so that message would be empty.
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

// Works out the pixel format, bytes per pixel, row pitch and top-row address from the header.
// 0x004013b0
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
    if (format == 1) {
        rowBytes = (int)(bmi->bmiHeader.biWidth + (bmi->bmiHeader.biWidth >> 31 & 7U)) >> 3;
    } else if (format == 2) {
        rowBytes = bmi->bmiHeader.biWidth / 2;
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
}

// Shifts each channel of the pixels in a rectangle (clipped to the surface) by colour - 0x80, clamped to 0..255.
// 0x00401560
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    // ORIGINAL BUG: local565 / local555 are function-scope locals that are never given a starting value. The 16-bit
    // store packs the new pixel from these themselves instead of from the tinted channels c0..c2, so on a 16-bit
    // image the tint is thrown away and each pixel is overwritten with uninitialised stack data. Only 24-bit works.
    UINT local565;
    UINT local555;

    UINT pixel = (UINT)x;
    if (x < 0) {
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
        int sign = height >> 31;
        int absHeight = (height ^ sign) - sign;
        if (absHeight < y + h) {
            h = absHeight - y;
        }
        if (0 < h && y < y + h) {
            int xEnd = w + x;
            pixel = (UINT)x;
            int row = y;
            do {
                if (x < xEnd) {
                    int col = x;
                    do {
                        if (format == 6) {
                            BYTE* p = origin + pitch * row + bytesPerPixel * col;
                            pixel = (UINT)(((UINT)p[0] << 16) | ((UINT)p[1] << 8) | (UINT)p[2]);
                        } else if (format == 4) {
                            WORD v = *(WORD*)(origin + pitch * row + bytesPerPixel * col);
                            UINT lo = (v >> 5 & 0x1f) | (UINT)(v & 0x1f) << 8;
                            pixel = lo << 8 | ((UINT)(v >> 10) & 0x1f);
                        } else if (format == 5) {
                            WORD v = *(WORD*)(origin + pitch * row + bytesPerPixel * col);
                            UINT lo = (v >> 5 & 0x3f) | (UINT)(v & 0x1f) << 8;
                            pixel = lo << 8 | ((UINT)(v >> 11) & 0x1f);
                        }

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
