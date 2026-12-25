// Hatchery.exe S16 sprite image: one image of a Creatures .s16 file (16-bit RGB565 or RGB555 pixels), its
// transparency mask, and blitters into a 24-bit DIB section. Used for the eggs, their shadows, the nest scenery and
// the hover icons. Declaration: sprite.h; loaded by sprite_file.cpp; draws into dib.h surfaces.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "sprite.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Sprite)
// RE_HOOK(~Sprite, 0x004053f0)
// RE_HOOK(Create, 0x00405430)
// RE_HOOK(IsOpaque, 0x00405510)
// RE_HOOK(BuildMask, 0x00405560)
// RE_HOOK(InitColourTables, 0x00405630)
// RE_HOOK(ClipToDib, 0x004056a0)
// RE_HOOK(DrawBlended, 0x00405740)
// RE_HOOK(DrawOpaque, 0x00405ac0)
// RE_HOOK(Draw, 0x00405ce0)

// Dib::format of a 24-bit BGR surface (src/dib.cpp); the only format the converting blitters handle.
enum { DIB_FORMAT_RGB24 = 6 };

// Colour-expansion tables (5- or 6-bit channel to 8 bits), built once by InitColourTables (one address each: a comment binds only the next line)
static BYTE g_expand6To8[64]; // 0x0040c800 i * 255 / 63
static BYTE g_expand5To8[32]; // 0x0040c840 i * 255 / 31
static BOOL g_colourTablesReady; // 0x0040c860

// Frees the pixels and mask.
// 0x004053f0
Sprite::~Sprite()
{
    delete[] pixels;
    pixels = NULL;
    delete[] mask;
    mask = NULL;
}

// Copies srcPixels (if any) and builds the mask with the first pixel as the transparent colour.
// 0x00405430
void Sprite::Create(const WORD* srcPixels, int srcWidth, int srcHeight, BOOL srcRgb565, BOOL buildMask)
{
    char text[1024];
    delete[] pixels;
    pixels = NULL;
    delete[] mask;
    mask = NULL;
    width = 0;
    height = 0;

    if (srcWidth < 0 || srcHeight < 0)
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    ULONGLONG count64 = (ULONGLONG)(UINT)srcWidth * (ULONGLONG)(UINT)srcHeight;
    if (count64 > 0x10000000ULL)
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    UINT count = (UINT)count64;
    try {
        pixels = new WORD[count];
        height = srcHeight;
        rgb565 = srcRgb565;
        width = srcWidth;
        if (srcPixels != NULL && count > 0)
            memcpy(pixels, srcPixels, count * sizeof(WORD));
        if (buildMask && count > 0)
            BuildMask(pixels[0]);
    }
    catch (CMemoryException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
}

// TRUE when (x, y), relative to the sprite's top left, is an opaque pixel: used to find the egg under the mouse.
// 0x00405510
bool Sprite::IsOpaque(int x, int y)
{
    if (mask != NULL && x >= 0 && y >= 0 && x < width && y < height)
        return mask[y * width + x] != 0;
    return false;
}

// Builds the transparency mask: byte 0 where the pixel is `transparent`, 0xff elsewhere.
// 0x00405560
void Sprite::BuildMask(WORD transparent)
{
    char text[1024];
    if (pixels == NULL || width <= 0 || height <= 0)
        return;
    try {
        delete[] mask;
        mask = NULL;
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

// Fills the 5- and 6-bit to 8-bit expansion tables on first use.
// 0x00405630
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

// Clips a w x h block drawn at (x, y) to the DIB, moving srcX / srcY along;
// w / h become 0 when nothing is left.
// 0x004056a0
void __stdcall Sprite::ClipToDib(const Dib* dib, int* x, int* y, int* srcX, int* srcY, int* w, int* h)
{
    if (dib == NULL || dib->info == NULL || *w <= 0 || *h <= 0) {
        *w = 0;
        *h = 0;
        return;
    }
    if (*x < 0) {
        if (*w <= -(*x)) {
            *w = 0;
            *h = 0;
            return;
        }
        *srcX -= *x;
        *w += *x;
        *x = 0;
    }
    int dibWidth = dib->info->bmiHeader.biWidth;
    if (*x >= dibWidth) {
        *w = 0;
    } else if (*w > dibWidth - *x) {
        *w = dibWidth - *x;
    }
    if (*w < 0)
        *w = 0;

    if (*y < 0) {
        if (*h <= -(*y)) {
            *w = 0;
            *h = 0;
            return;
        }
        *srcY -= *y;
        *h += *y;
        *y = 0;
    }
    int dibHeight = abs(dib->info->bmiHeader.biHeight);
    if (*y >= dibHeight) {
        *h = 0;
    } else if (*h > dibHeight - *y) {
        *h = dibHeight - *y;
    }
    if (*h < 0)
        *h = 0;
}

// Alpha-blends the opaque pixels into a 24-bit DIB (alpha 255 = sprite only); used for the shadows and the
// half-transparent scenery. Other surface formats are left untouched.
// LOGIC NOTE: the blend divides by 256 (>> 8), not 255, so even alpha 255 darkens each channel by one step.
// 0x00405740
void Sprite::DrawBlended(const Dib* dib, int x, int y, BYTE alpha)
{
    if (pixels == NULL || mask == NULL || dib == NULL || dib->origin == NULL)
        return;
    int w = width;
    int h = height;
    BYTE invAlpha = 255 - alpha;
    int srcX = 0;
    int srcY = 0;
    ClipToDib(dib, &x, &y, &srcX, &srcY, &w, &h);
    if (w <= 0 || h <= 0 || dib->format != DIB_FORMAT_RGB24)
        return;

    if (!g_colourTablesReady)
        InitColourTables();

    const WORD* srcRow = pixels + srcY * width + srcX;
    const BYTE* maskRow = mask + srcY * width + srcX;
    if (rgb565 == TRUE) {
        for (int row = 0; row < h; row++, srcRow += width, maskRow += width) {
            BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
            for (int col = 0; col < w; col++, d += 3) {
                if (maskRow[col] != 0) {
                    WORD p = srcRow[col];
                    d[0] = (BYTE)((g_expand5To8[p & 0x1f] * alpha + d[0] * invAlpha) >> 8);
                    d[1] = (BYTE)((g_expand6To8[(p >> 5) & 0x3f] * alpha + d[1] * invAlpha) >> 8);
                    d[2] = (BYTE)((g_expand5To8[p >> 11] * alpha + d[2] * invAlpha) >> 8);
                }
            }
        }
    } else {
        for (int row = 0; row < h; row++, srcRow += width, maskRow += width) {
            BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
            for (int col = 0; col < w; col++, d += 3) {
                if (maskRow[col] != 0) {
                    WORD p = srcRow[col];
                    d[0] = (BYTE)((g_expand5To8[p & 0x1f] * alpha + d[0] * invAlpha) >> 8);
                    d[1] = (BYTE)((g_expand5To8[(p >> 5) & 0x1f] * alpha + d[1] * invAlpha) >> 8);
                    d[2] = (BYTE)((g_expand5To8[(p >> 10) & 0x1f] * alpha + d[2] * invAlpha) >> 8);
                }
            }
        }
    }
}

// Draws every pixel. A 24-bit DIB gets the pixels expanded to BGR, any other
// format gets the raw 16-bit pixels copied.
// 0x00405ac0
void Sprite::DrawOpaque(const Dib* dib, int x, int y)
{
    if (pixels == NULL || dib == NULL || dib->origin == NULL)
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
    } else if (dib->bytesPerPixel == (int)sizeof(WORD)) {
        for (int row = 0; row < h; row++, srcRow += width) {
            BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
            memcpy(d, srcRow, w * sizeof(WORD));
        }
    }
}

// Draws the opaque pixels (all of them when there is no mask).
// 0x00405ce0
void Sprite::Draw(const Dib* dib, int x, int y)
{
    if (pixels == NULL || dib == NULL || dib->origin == NULL)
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
    } else if (dib->bytesPerPixel == (int)sizeof(WORD)) {
        for (int row = 0; row < h; row++, srcRow += width, maskRow += width) {
            WORD* d = (WORD*)(dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel);
            for (int col = 0; col < w; col++) {
                if (maskRow[col] != 0)
                    d[col] = srcRow[col];
            }
        }
    }
}
