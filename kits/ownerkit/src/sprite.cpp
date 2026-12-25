// OwnerKit.exe S16 sprite image (the same library as in the other kits, byte-identical to Hatchery.exe's).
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
// RE_HOOK(~Sprite, 0x0040b120)
// RE_HOOK(Create, 0x0040b160)
// RE_HOOK(Load, 0x0040b240)
// (not paired in OwnerKit.exe: IsOpaque, Hatchery.exe 0x00405510)
// RE_HOOK(BuildMask, 0x0040b400)
// RE_HOOK(InitColourTables, 0x0040b4d0)
// RE_HOOK(ClipToDib, 0x0040b540)
// RE_HOOK(DrawOpaque, 0x0040b5e0)
// (not paired in OwnerKit.exe: Draw, BreedersKit.exe 0x0040c250)
// (not paired in OwnerKit.exe: DrawBlended, BreedersKit.exe 0x0040bcb0)

// Dib::format of a 24-bit BGR surface (src/dib.cpp); the only format the converting blitters handle.
enum { DIB_FORMAT_RGB24 = 6 };

// colour-expansion tables, built once by InitColourTables (one address each: a comment binds only the next line)
static BYTE g_expand6To8[64]; // 0x004169c4 i * 255 / 63
static BYTE g_expand5To8[32]; // 0x00416a04 i * 255 / 31
static BOOL g_colourTablesReady; // 0x00416a24

// Frees the pixels and the mask.
// 0x0040b120
Sprite::~Sprite()
{
    delete[] pixels;
    pixels = NULL;
    delete[] mask;
    mask = NULL;
}

// Makes the image from 16-bit pixel data, optionally with a transparency mask.
// 0x0040b160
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

// .s16 file layout (src/sprite_file.cpp): DWORD flags (bit 0: RGB565), WORD count, then count entries of
// { DWORD offset; WORD width; WORD height; }.
static const LONG S16_ENTRY_SIZE = 8;  // sizeof(S16Entry) in src/sprite_file.cpp
static const DWORD S16_FLAG_RGB565 = 1;

// Loads one picture from a .s16 file (the film-strip frame, for instance).
// 0x0040b240: reads image `index` of a .s16 file (the table entry, then its pixels) without loading the others
void Sprite::Load(LPCSTR path, int index, BOOL buildMask)
{
    char text[512];
    try {
        // FIXED (was ORIGINAL QUIRK): free any previously held pixels/mask before loading.
        delete[] pixels;
        pixels = NULL;
        delete[] mask;
        mask = NULL;
        width = 0;
        height = 0;

        CFile file(path, CFile::modeRead);
        DWORD fileSize = file.GetLength();
        DWORD flags;
        WORD count;
        // FIXED (was ORIGINAL QUIRK): validate read counts, index against `count`, and offset/dimensions against fileSize.
        if (file.Read(&flags, sizeof(flags)) != sizeof(flags) ||
            file.Read(&count, sizeof(count)) != sizeof(count) ||
            index < 0 || index >= count) {
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        }
        if (index > 0)
            file.Seek(index * S16_ENTRY_SIZE, CFile::current);

        DWORD offset;
        WORD imageWidth;
        WORD imageHeight;
        if (file.Read(&offset, sizeof(offset)) != sizeof(offset) ||
            file.Read(&imageWidth, sizeof(imageWidth)) != sizeof(imageWidth) ||
            file.Read(&imageHeight, sizeof(imageHeight)) != sizeof(imageHeight)) {
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        }

        ULONGLONG pixelBytes = (ULONGLONG)imageWidth * (ULONGLONG)imageHeight * sizeof(WORD);
        if (offset > fileSize || pixelBytes > (ULONGLONG)(fileSize - offset)) {
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        }

        UINT pixelCount = (UINT)imageWidth * (UINT)imageHeight;
        pixels = new WORD[pixelCount];
        file.Seek(offset, CFile::begin);
        if (file.Read(pixels, (UINT)pixelBytes) != (UINT)pixelBytes) {
            delete[] pixels;
            pixels = NULL;
            throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
        }
        rgb565 = flags & S16_FLAG_RGB565;
        width = imageWidth;
        height = imageHeight;
        mask = NULL;
        if (buildMask && pixelCount > 0)
            BuildMask(pixels[0]);
    }
    catch (CFileException* e) {
        delete[] pixels;
        pixels = NULL;
        delete[] mask;
        mask = NULL;
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error reading file \"%s\"", path));
    }
    catch (CMemoryException* e) {
        delete[] pixels;
        pixels = NULL;
        delete[] mask;
        mask = NULL;
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
}

// Builds the transparency mask.
// 0x0040b400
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
// 0x0040b4d0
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
// 0x0040b540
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

// Copies the image into a Dib with no transparency (the photo album's pictures and film-strip frame).
// 0x0040b5e0
// Draws every pixel. A 24-bit DIB gets the pixels expanded to BGR, any other
// format gets the raw 16-bit pixels copied.
void Sprite::DrawOpaque(const Dib* dib, int x, int y)
{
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

