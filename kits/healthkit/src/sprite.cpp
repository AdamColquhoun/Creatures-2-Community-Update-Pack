// HealthKit.exe S16 sprite image (shared kit code, as in Hatchery.exe).
// One image of a Creatures .s16 file: 16-bit pixels (RGB565 or RGB555), an optional
// transparency mask, and blitters into a 24-bit DIB section.
// Class declaration: src/sprite.h (Dib: src/dib.h).
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "sprite.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Sprite)
// RE_HOOK(~Sprite, 0x0040c7a0)
// RE_HOOK(Create, 0x0040c7e0)
// (not paired in HealthKit.exe: IsOpaque, Hatchery.exe 0x00405510)
// RE_HOOK(BuildMask, 0x0040c8c0)
// RE_HOOK(InitColourTables, 0x0040c990)
// RE_HOOK(ClipToDib, 0x0040ca00)
// RE_HOOK(DrawOpaque, 0x0040ce20)
// RE_HOOK(Draw, 0x0040d040)
// RE_HOOK(DrawBlended, 0x0040caa0)  // from Hatchery.exe

// Dib::format of a 24-bit BGR surface (src/dib.cpp); the only format the converting blitters handle.
enum { DIB_FORMAT_RGB24 = 6 };

// colour-expansion tables, built once by InitColourTables (one address each: a comment binds only the next line)
static BYTE g_expand6To8[64]; // 0x00417970 i * 255 / 63
static BYTE g_expand5To8[32]; // 0x004179b0 i * 255 / 31
static BOOL g_colourTablesReady; // 0x004179d0

// Frees the pixels and the mask.
// 0x0040c7a0
Sprite::~Sprite()
{
    delete[] pixels;
    pixels = NULL;
    delete[] mask;
    mask = NULL;
}

// Makes the sprite from a block of 16-bit pixels.
// 0x0040c7e0
// Copies srcPixels (if any) and builds the mask with the first pixel as the transparent colour.
void Sprite::Create(const WORD* srcPixels, int srcWidth, int srcHeight, BOOL srcRgb565, BOOL buildMask)
{
    char text[1024];
    try {
        delete[] pixels;
        pixels = NULL;
        delete[] mask;
        mask = NULL;
        width = 0;
        height = 0;
        rgb565 = srcRgb565;
        if (srcWidth <= 0 || srcHeight <= 0)
            return;
        if ((UINT)srcWidth > 0x7FFFFFFFU / sizeof(WORD) / (UINT)srcHeight)
            throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
        UINT count = (UINT)srcWidth * (UINT)srcHeight;
        pixels = new WORD[count];
        height = srcHeight;
        width = srcWidth;
        if (srcPixels != NULL)
            memcpy(pixels, srcPixels, count * sizeof(WORD));
        else
            memset(pixels, 0, count * sizeof(WORD));
        if (buildMask && count > 0)
            BuildMask(pixels[0]);
    }
    catch (CMemoryException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
}

// Builds the transparency mask.
// 0x0040c8c0
// Mask byte 0 where the pixel is `transparent`, 0xff elsewhere.
void Sprite::BuildMask(WORD transparent)
{
    char text[1024];
    try {
        delete[] mask;
        mask = NULL;
        if (pixels == NULL || width <= 0 || height <= 0)
            return;
        UINT count = (UINT)width * (UINT)height;
        mask = new BYTE[count];
        for (UINT i = 0; i < count; i++)
            mask[i] = (pixels[i] == transparent) ? 0 : 0xff;
    }
    catch (CMemoryException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
}

// Builds the 5- and 6-bit to 8-bit colour tables once.
// 0x0040c990
void Sprite::InitColourTables()
{
    if (!g_colourTablesReady) {
        for (int i = 0; i < 32; i++)
            g_expand5To8[i] = (BYTE)(i * 255 / 31);
        for (int i = 0; i < 64; i++)
            g_expand6To8[i] = (BYTE)(i * 255 / 63);
        g_colourTablesReady = TRUE;
    }
}

// Clips a block to a Dib.
// 0x0040ca00
// Clips a w x h block drawn at (x, y) to the DIB, moving srcX / srcY along;
// w / h become 0 when nothing is left.
void __stdcall Sprite::ClipToDib(const Dib* dib, int* x, int* y, int* srcX, int* srcY, int* w, int* h)
{
    if (*x < 0) {
        *srcX -= *x;
        *w += *x;
        *x = 0;
    }
    int dibWidth = dib->info->bmiHeader.biWidth;
    if (*x + *w > dibWidth)
        *w = dibWidth - *x;
    if (*w < 0)
        *w = 0;

    if (*y < 0) {
        *srcY -= *y;
        *h += *y;
        *y = 0;
    }
    int dibHeight = abs(dib->info->bmiHeader.biHeight);
    if (*y + *h > dibHeight)
        *h = dibHeight - *y;
    if (*h < 0)
        *h = 0;
}

// Draws the sprite semi-transparently.
// 0x0040caa0
// Alpha-blends the opaque pixels into a 24-bit DIB (alpha 255 = sprite only).
void Sprite::DrawBlended(const Dib* dib, int x, int y, BYTE alpha)
{
    if (pixels == NULL || dib == NULL || !dib->IsValid())
        return;
    int w = width;
    int h = height;
    BYTE invAlpha = 255 - alpha;  // LOGIC NOTE: the blend divides by 256 (>> 8), so even alpha 255 darkens slightly
    int srcX = 0;
    int srcY = 0;
    ClipToDib(dib, &x, &y, &srcX, &srcY, &w, &h);
    if (w <= 0 || h <= 0 || dib->format != DIB_FORMAT_RGB24)
        return;

    if (!g_colourTablesReady)
        InitColourTables();

    const WORD* srcRow = pixels + srcY * width + srcX;
    const BYTE* maskRow = mask != NULL ? mask + srcY * width + srcX : NULL;
    if (rgb565 == TRUE) {
        for (int row = 0; row < h; row++, srcRow += width, maskRow = maskRow != NULL ? maskRow + width : NULL) {
            BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
            for (int col = 0; col < w; col++, d += 3) {
                if (maskRow == NULL || maskRow[col] != 0) {
                    WORD p = srcRow[col];
                    d[0] = (BYTE)((g_expand5To8[p & 0x1f] * alpha + d[0] * invAlpha) >> 8);
                    d[1] = (BYTE)((g_expand6To8[(p >> 5) & 0x3f] * alpha + d[1] * invAlpha) >> 8);
                    d[2] = (BYTE)((g_expand5To8[p >> 11] * alpha + d[2] * invAlpha) >> 8);
                }
            }
        }
    } else {
        for (int row = 0; row < h; row++, srcRow += width, maskRow = maskRow != NULL ? maskRow + width : NULL) {
            BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
            for (int col = 0; col < w; col++, d += 3) {
                if (maskRow == NULL || maskRow[col] != 0) {
                    WORD p = srcRow[col];
                    d[0] = (BYTE)((g_expand5To8[p & 0x1f] * alpha + d[0] * invAlpha) >> 8);
                    d[1] = (BYTE)((g_expand5To8[(p >> 5) & 0x1f] * alpha + d[1] * invAlpha) >> 8);
                    d[2] = (BYTE)((g_expand5To8[(p >> 10) & 0x1f] * alpha + d[2] * invAlpha) >> 8);
                }
            }
        }
    }
}

// Draws the sprite without transparency.
// 0x0040ce20
// Draws every pixel. A 24-bit DIB gets the pixels expanded to BGR, any other
// format gets the raw 16-bit pixels copied.
void Sprite::DrawOpaque(const Dib* dib, int x, int y)
{
    if (pixels == NULL || dib == NULL || !dib->IsValid())
        return;
    int w = width;
    int h = height;
    int srcX = 0;
    int srcY = 0;
    ClipToDib(dib, &x, &y, &srcX, &srcY, &w, &h);
    if (w <= 0 || h <= 0)
        return;

    const WORD* srcRow = pixels + srcY * width + srcX;
    if (dib->format == DIB_FORMAT_RGB24) {
        if (!g_colourTablesReady)
            InitColourTables();

        if (rgb565 == TRUE) {
            for (int row = 0; row < h; row++, srcRow += width) {
                BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
                for (int col = 0; col < w; col++, d += 3) {
                    WORD p = srcRow[col];
                    d[0] = g_expand5To8[p & 0x1f];
                    d[1] = g_expand6To8[(p >> 5) & 0x3f];
                    d[2] = g_expand5To8[p >> 11];
                }
            }
        } else {
            for (int row = 0; row < h; row++, srcRow += width) {
                BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
                for (int col = 0; col < w; col++, d += 3) {
                    WORD p = srcRow[col];
                    d[0] = g_expand5To8[p & 0x1f];
                    d[1] = g_expand5To8[(p >> 5) & 0x1f];
                    d[2] = g_expand5To8[(p >> 10) & 0x1f];
                }
            }
        }
    } else {
        for (int row = 0; row < h; row++, srcRow += width) {
            BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
            memcpy(d, srcRow, w * sizeof(WORD));
        }
    }
}

// Draws the sprite with transparency.
// 0x0040d040
// Draws the opaque pixels (all of them when there is no mask).
void Sprite::Draw(const Dib* dib, int x, int y)
{
    if (pixels == NULL || dib == NULL || !dib->IsValid())
        return;
    if (mask == NULL) {
        DrawOpaque(dib, x, y);
        return;
    }
    int w = width;
    int h = height;
    int srcX = 0;
    int srcY = 0;
    ClipToDib(dib, &x, &y, &srcX, &srcY, &w, &h);
    if (w <= 0 || h <= 0)
        return;

    const BYTE* maskRow = mask + srcY * width + srcX;
    const WORD* srcRow = pixels + srcY * width + srcX;
    if (dib->format == DIB_FORMAT_RGB24) {
        if (!g_colourTablesReady)
            InitColourTables();

        if (rgb565 == TRUE) {
            for (int row = 0; row < h; row++, srcRow += width, maskRow += width) {
                BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
                for (int col = 0; col < w; col++, d += 3) {
                    if (maskRow[col] != 0) {
                        WORD p = srcRow[col];
                        d[0] = g_expand5To8[p & 0x1f];
                        d[1] = g_expand6To8[(p >> 5) & 0x3f];
                        d[2] = g_expand5To8[p >> 11];
                    }
                }
            }
        } else {
            for (int row = 0; row < h; row++, srcRow += width, maskRow += width) {
                BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
                for (int col = 0; col < w; col++, d += 3) {
                    if (maskRow[col] != 0) {
                        WORD p = srcRow[col];
                        d[0] = g_expand5To8[p & 0x1f];
                        d[1] = g_expand5To8[(p >> 5) & 0x1f];
                        d[2] = g_expand5To8[(p >> 10) & 0x1f];
                    }
                }
            }
        }
    } else {
        for (int row = 0; row < h; row++, srcRow += width, maskRow += width) {
            WORD* d = (WORD*)(dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel);
            for (int col = 0; col < w; col++) {
                if (maskRow[col] != 0)
                    d[col] = srcRow[col];
            }
        }
    }
}

