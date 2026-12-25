// GraveyardKit.exe: one image of a Creatures .s16 sprite file (shared kit code; this copy came from InjectorKit.exe).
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
// RE_HOOK(~Sprite, 0x00409620)
// RE_HOOK(Create, 0x00409660)
// (not paired in GraveyardKit.exe: Load, OwnerKit.exe 0x0040b240)
// (not paired in GraveyardKit.exe: IsOpaque, Hatchery.exe 0x00405510)
// RE_HOOK(BuildMask, 0x00409740)
// RE_HOOK(InitColourTables, 0x00409810)
// RE_HOOK(ClipToDib, 0x00409880)
// RE_HOOK(DrawOpaque, 0x00409920)
// (not paired in GraveyardKit.exe: DrawBlended, InjectorKit.exe 0x00409cb0)
// (not paired in GraveyardKit.exe: Draw, BreedersKit.exe 0x0040c250)

// Dib::format of a 24-bit BGR surface (src/dib.cpp); the only format the converting blitters handle.
enum { DIB_FORMAT_RGB24 = 6 };

// colour-expansion tables, built once by InitColourTables (one address each: a comment binds only the next line)
static BYTE g_expand6To8[64]; // 0x004127f4 i * 255 / 63
static BYTE g_expand5To8[32]; // 0x00412834 i * 255 / 31
static BOOL g_colourTablesReady; // 0x00412854

// Frees the pixels and the mask.
// 0x00409620
Sprite::~Sprite()
{
    delete[] pixels;
    pixels = NULL;
    delete[] mask;
    mask = NULL;
}

// Makes the image from 16-bit pixel data, optionally with a transparency mask.
// 0x00409660
// Copies srcPixels (if any) and builds the mask with the first pixel as the transparent colour.
void Sprite::Create(const WORD* srcPixels, int srcWidth, int srcHeight, BOOL srcRgb565, BOOL buildMask)
{
    delete[] pixels;
    pixels = NULL;
    delete[] mask;
    mask = NULL;
    width = 0;
    height = 0;
    rgb565 = srcRgb565;

    if (srcWidth <= 0 || srcHeight <= 0)
        return;

    char text[1024];
    if ((UINT)srcWidth > 0x3fffffffU / (UINT)srcHeight)
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));

    UINT count = (UINT)srcWidth * (UINT)srcHeight;
    try {
        pixels = new WORD[count];
        height = srcHeight;
        width = srcWidth;
        if (srcPixels != NULL)
            memcpy(pixels, srcPixels, count * sizeof(WORD));
        else
            memset(pixels, 0, count * sizeof(WORD));
        if (buildMask)
            BuildMask(pixels[0]);
    }
    catch (CMemoryException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
}

// Builds the transparency mask.
// 0x00409740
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

// Builds the 5-bit and 6-bit to 8-bit colour lookup tables (once).
// 0x00409810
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

// Shared clipping helper for the blitters.
// 0x00409880
// Clips a w x h block drawn at (x, y) to the DIB, moving srcX / srcY along;
// w / h become 0 when nothing is left.
void __stdcall Sprite::ClipToDib(const Dib* dib, int* x, int* y, int* srcX, int* srcY, int* w, int* h)
{
    if (dib == NULL || !dib->IsValid()) {
        *w = 0;
        *h = 0;
        return;
    }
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

// Copies the image into a Dib with no transparency (used for gravestone photos).
// 0x00409920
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
    } else if (dib->bytesPerPixel == 2) {
        for (int row = 0; row < h; row++, srcRow += width) {
            BYTE* d = dib->origin + (y + row) * dib->pitch + x * dib->bytesPerPixel;
            memcpy(d, srcRow, w * sizeof(WORD));
        }
    }
}
