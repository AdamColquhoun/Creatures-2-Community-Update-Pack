// ChroniclesKit.exe S16 sprite image: one image of a Creatures .s16 file, with 16-bit pixels (RGB565 or
// RGB555), an optional transparency mask, and blitters into a DIB section (24-bit with colour expansion,
// or 16-bit by plain copy). Byte-identical to Hatchery.exe.
// Class declaration: src/sprite.h (Dib: src/dib.h).
#include <windows.h>
#include "sprite.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Sprite)
// RE_HOOK(~Sprite, 0x00406fb0)
// RE_HOOK(Create, 0x00406ff0)
// (not linked into ChroniclesKit.exe: IsOpaque, Hatchery.exe 0x00405510)
// RE_HOOK(BuildMask, 0x004070d0)
// RE_HOOK(InitColourTables, 0x004071a0)
// RE_HOOK(ClipToDib, 0x00407210)
// (not linked into ChroniclesKit.exe: DrawBlended, Hatchery.exe 0x00405740)
// RE_HOOK(DrawOpaque, 0x004072b0)
// RE_HOOK(Draw, 0x004074d0)

// colour-expansion tables, built once by InitColourTables (one address each: a comment binds only the next line)
static BYTE g_expand6To8[64]; // 0x00411800 i * 255 / 63
static BYTE g_expand5To8[32]; // 0x00411840 i * 255 / 31
static BOOL g_colourTablesReady; // 0x00411860

// Frees the pixel and mask arrays.
// 0x00406fb0
Sprite::~Sprite()
{
    if (pixels != NULL) {
        delete[] pixels;
        pixels = NULL;
    }
    if (mask != NULL) {
        delete[] mask;
        mask = NULL;
    }
}

// Takes a copy of an image's pixels and, if asked, builds its mask using the top-left pixel as the transparent colour.
// 0x00406ff0
void Sprite::Create(const WORD* srcPixels, int srcWidth, int srcHeight, BOOL srcRgb565, BOOL buildMask)
{
    delete[] pixels;
    pixels = NULL;
    delete[] mask;
    mask = NULL;
    width = 0;
    height = 0;
    rgb565 = srcRgb565;

    if (srcWidth <= 0 || srcHeight <= 0) {
        return;
    }

    char text[1024];
    if ((unsigned int)srcWidth > 0x3fffffffU / (unsigned int)srcHeight) {
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
    unsigned int pixelCount = (unsigned int)srcWidth * (unsigned int)srcHeight;
    try {
        WORD* dst = new WORD[pixelCount];
        height = srcHeight;
        pixels = dst;
        width = srcWidth;
        if (srcPixels != NULL) {
            memcpy(dst, srcPixels, pixelCount * sizeof(WORD));
        } else {
            memset(dst, 0, pixelCount * sizeof(WORD));
        }
        if (buildMask != 0) {
            BuildMask(*pixels);
        }
    } catch (CMemoryException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
}

// TRUE if the point is inside the image and not transparent.
// Hatchery.exe 0x00405510
bool Sprite::IsOpaque(int x, int y)
{
    if (mask != NULL && -1 < x && -1 < y && x < width && y < height) {
        return mask[x + width * y] != 0;
    }
    return false;
}

// Builds the transparency mask: 0 where a pixel equals `transparent`, 0xff elsewhere.
// 0x004070d0
void Sprite::BuildMask(WORD transparent)
{
    char text[1024];
    try {
    if (mask != NULL) {
        delete[] mask;
        mask = NULL;
    }
    if (pixels == NULL || width <= 0 || height <= 0) {
        return;
    }
    unsigned int count = (unsigned int)height * (unsigned int)width;
    BYTE* dst = new BYTE[count];
    mask = dst;
    const WORD* src = pixels;
    while (count != 0) {
        WORD pixel = *src;
        src++;
        if (pixel == transparent) {
            *dst = 0;
            dst++;
            count--;
        } else {
            *dst = 0xff;
            dst++;
            count--;
        }
    }
    } catch (CMemoryException* e) {
        e->Delete();
        throw CKitException(*(CKitException*)FormatString(text, "Error allocating memory"));
    }
}

// Fills the 5-bit and 6-bit to 8-bit colour lookup tables the first time it is called.
// 0x004071a0
void Sprite::InitColourTables()
{
    if (g_colourTablesReady == 0) {
        int i = 0;
        int v = 0;
        int next;
        do {
            next = v + 0xff;
            g_expand5To8[i] = (BYTE)(v / 0x1f);
            i = i + 1;
            v = next;
        } while (next < 0x1fe0);

        i = 0;
        v = 0;
        do {
            next = v + 0xff;
            g_expand6To8[i] = (BYTE)(v / 0x3f);
            i = i + 1;
            v = next;
        } while (next < 0x3fc0);

        g_colourTablesReady = 1;
    }
}

// Clips a draw rectangle to the surface, moving the source offset to match; w/h become 0 if nothing is left.
// 0x00407210
void __stdcall Sprite::ClipToDib(const Dib* dib, int* x, int* y, int* srcX, int* srcY, int* w, int* h)
{
    if (dib == NULL || !dib->IsValid()) {
        *w = 0;
        *h = 0;
        return;
    }
    if (*x < 0) {
        *srcX = *srcX - *x;
        *w = *w + *x;
        *x = 0;
    }
    int dibWidth = dib->info->bmiHeader.biWidth;
    if (dibWidth < *w + *x) {
        *w = dibWidth - *x;
    }
    if (*w < 1) {
        *w = 0;
    }
    if (*y < 0) {
        *srcY = *srcY - *y;
        *h = *h + *y;
        *y = 0;
    }
    int rawHeight = dib->info->bmiHeader.biHeight;
    int sign = rawHeight >> 31;
    int dibHeight = (rawHeight ^ sign) - sign;
    if (dibHeight < *h + *y) {
        *h = dibHeight - *y;
    }
    if (*h < 1) {
        *h = 0;
    }
}

// Draws the image mixed with what is underneath (alpha 0..255); only onto 24-bit surfaces.
// Hatchery.exe 0x00405740
void Sprite::DrawBlended(const Dib* dib, int x, int y, BYTE alpha)
{
    if (pixels == NULL || mask == NULL || dib == NULL || !dib->IsValid()) {
        return;
    }
    int w = this->width;
    int h = this->height;
    BYTE invAlpha = (BYTE)(-1 - alpha);
    int srcX = 0;
    int srcY = 0;
    ClipToDib(dib, &x, &y, &srcX, &srcY, &w, &h);
    if (w > 0 && h > 0) {
        BYTE* maskBase = this->mask;
        int offset = this->width * srcY + srcX;
        WORD* pixelBase = this->pixels;
        if (dib->format == 6) {
            if (g_colourTablesReady == 0) {
                InitColourTables();
            }
            int row = 0;
            if (this->rgb565 == 1) {
                const WORD* srcRow = pixelBase + offset;
                const BYTE* maskRow = maskBase + offset;
                if (0 < h) {
                    do {
                        int stride = this->width;
                        int col = 0;
                        const WORD* nextRow = srcRow + stride;
                        BYTE* d = dib->origin + (y + row) * dib->pitch + dib->bytesPerPixel * x;
                        const BYTE* m = maskRow;
                        if (0 < w) {
                            do {
                                if (*m != 0) {
                                    WORD p = *srcRow;
                                    unsigned int a = alpha;
                                    unsigned int ia = invAlpha;
                                    unsigned int g = g_expand6To8[(p >> 5) & 0x3f];
                                    unsigned int r = g_expand5To8[p >> 11];
                                    d[0] = (BYTE)((g_expand5To8[p & 0x1f] * a + d[0] * ia) >> 8);
                                    d[1] = (BYTE)((g * a + d[1] * ia) >> 8);
                                    d[2] = (BYTE)((r * a + d[2] * ia) >> 8);
                                }
                                d += 3;
                                srcRow++;
                                col++;
                                m++;
                            } while (col < w);
                        }
                        row++;
                        srcRow = nextRow;
                        maskRow += stride;
                    } while (row < h);
                    return;
                }
            } else {
                const WORD* srcRow = pixelBase + offset;
                const BYTE* maskRow = maskBase + offset;
                if (0 < h) {
                    do {
                        int stride = this->width;
                        int col = 0;
                        const WORD* nextRow = srcRow + stride;
                        BYTE* d = dib->origin + (y + row) * dib->pitch + dib->bytesPerPixel * x;
                        const BYTE* m = maskRow;
                        if (0 < w) {
                            do {
                                if (*m != 0) {
                                    WORD p = *srcRow;
                                    unsigned int a = alpha;
                                    unsigned int ia = invAlpha;
                                    unsigned int g = g_expand5To8[(p >> 5) & 0x1f];
                                    unsigned int r = g_expand5To8[(p >> 10) & 0x1f];
                                    d[0] = (BYTE)((g_expand5To8[p & 0x1f] * a + d[0] * ia) >> 8);
                                    d[1] = (BYTE)((g * a + d[1] * ia) >> 8);
                                    d[2] = (BYTE)((r * a + d[2] * ia) >> 8);
                                }
                                d += 3;
                                srcRow++;
                                col++;
                                m++;
                            } while (col < w);
                        }
                        row++;
                        srcRow = nextRow;
                        maskRow += stride;
                    } while (row < h);
                }
            }
        }
    }
    return;
}

// Draws the whole image, ignoring transparency.
// LOGIC NOTE: on a 16-bit surface the pixels are copied unchanged, so an RGB565 sprite on an RGB555 surface gets wrong colours.
// 0x004072b0
void Sprite::DrawOpaque(const Dib* dib, int x, int y)
{
    if (pixels == NULL || dib == NULL || !dib->IsValid()) {
        return;
    }
    int row = 0;
    int w = width;
    int h = height;
    int srcY = 0;
    int srcX = 0;
    ClipToDib(dib, &x, &y, &srcX, &srcY, &w, &h);
    if (w > 0 && h > 0) {
        WORD* src = pixels + srcY * width + srcX;
        if (dib->format == 6) {
            if (g_colourTablesReady == 0) {
                InitColourTables();
            }
            if (rgb565 == 1) {
                if (h > 0) {
                    do {
                        int stride = width;
                        int col = 0;
                        BYTE* dst = dib->origin + (y + row) * dib->pitch + dib->bytesPerPixel * x;
                        WORD* s = src;
                        if (w > 0) {
                            do {
                                dst[0] = g_expand5To8[(BYTE)*s & 0x1f];
                                dst[1] = g_expand6To8[*s >> 5 & 0x3f];
                                col++;
                                dst[2] = g_expand5To8[*s >> 11];
                                dst += 3;
                                s++;
                            } while (col < w);
                        }
                        row++;
                        src += stride;
                    } while (row < h);
                    return;
                }
            } else if (h > 0) {
                do {
                    int stride = width;
                    int col = 0;
                    BYTE* dst = dib->origin + (y + row) * dib->pitch + dib->bytesPerPixel * x;
                    WORD* s = src;
                    if (w > 0) {
                        do {
                            dst[0] = g_expand5To8[(BYTE)*s & 0x1f];
                            dst[1] = g_expand5To8[*s >> 5 & 0x1f];
                            col++;
                            dst[2] = g_expand5To8[*s >> 10 & 0x1f];
                            dst += 3;
                            s++;
                        } while (col < w);
                    }
                    row++;
                    src += stride;
                } while (row < h);
                return;
            }
        } else if (dib->bytesPerPixel == 2 && h > 0) {
            do {
                WORD* s = src;
                BYTE* dst = dib->origin + (row + y) * dib->pitch + dib->bytesPerPixel * x;
                for (unsigned int n = ((unsigned int)w & 0x7fffffff) >> 1; n != 0; n--) {
                    *(DWORD*)dst = *(const DWORD*)s;
                    s += 2;
                    dst += 4;
                }
                row++;
                const BYTE* sb = (const BYTE*)s;
                for (unsigned int n = (unsigned int)w * 2 & 3; n != 0; n--) {
                    *dst = *sb;
                    sb++;
                    dst++;
                }
                src += width;
            } while (row < h);
        }
    }
}

// Draws the image, skipping transparent pixels (or opaquely if it has no mask).
// 0x004074d0
void Sprite::Draw(const Dib* dib, int x, int y)
{
    if (pixels == NULL || dib == NULL || !dib->IsValid()) {
        return;
    }
    if (mask == NULL) {
        DrawOpaque(dib, x, y);
        return;
    }
    int w = width;
    int h = height;
    int srcX = 0;
    int srcY = 0;
    ClipToDib(dib, &x, &y, &srcX, &srcY, &w, &h);
    if (0 < w && 0 < h) {
        int offset = srcY * width;
        const BYTE* maskPtr = mask + offset + srcX;
        const WORD* src = pixels + offset + srcX;
        if (dib->format == 6) {
            if (g_colourTablesReady == 0) {
                InitColourTables();
            }
            if (rgb565 == 1) {
                int row = 0;
                if (0 < h) {
                    do {
                        BYTE* dst = dib->origin + (row + y) * dib->pitch + dib->bytesPerPixel * x;
                        const BYTE* nextMask = maskPtr + width;
                        int col = 0;
                        const WORD* nextSrc = src + width;
                        if (0 < w) {
                            do {
                                BYTE m = *maskPtr;
                                maskPtr++;
                                if (m != 0) {
                                    dst[0] = g_expand5To8[(BYTE)*src & 0x1f];
                                    dst[1] = g_expand6To8[*src >> 5 & 0x3f];
                                    dst[2] = g_expand5To8[*src >> 0xb];
                                }
                                src++;
                                dst += 3;
                                col++;
                            } while (col < w);
                        }
                        row++;
                        maskPtr = nextMask;
                        src = nextSrc;
                    } while (row < h);
                    return;
                }
            } else {
                int row = 0;
                if (0 < h) {
                    do {
                        BYTE* dst = dib->origin + (row + y) * dib->pitch + dib->bytesPerPixel * x;
                        const BYTE* nextMask = maskPtr + width;
                        int col = 0;
                        const WORD* nextSrc = src + width;
                        if (0 < w) {
                            do {
                                BYTE m = *maskPtr;
                                maskPtr++;
                                if (m != 0) {
                                    dst[0] = g_expand5To8[(BYTE)*src & 0x1f];
                                    dst[1] = g_expand5To8[*src >> 5 & 0x1f];
                                    dst[2] = g_expand5To8[*src >> 10 & 0x1f];
                                }
                                src++;
                                dst += 3;
                                col++;
                            } while (col < w);
                        }
                        row++;
                        maskPtr = nextMask;
                        src = nextSrc;
                    } while (row < h);
                    return;
                }
            }
        } else if (dib->bytesPerPixel == 2) {
            int row = 0;
            const WORD* cur = src;
            if (0 < h) {
                do {
                    WORD* dst = (WORD*)(dib->origin + (y + row) * dib->pitch + dib->bytesPerPixel * x);
                    int col = 0;
                    const BYTE* nextMask = maskPtr + width;
                    const WORD* nextSrc = cur + width;
                    if (0 < w) {
                        do {
                            BYTE m = *maskPtr;
                            maskPtr++;
                            if (m != 0) {
                                *dst = *cur;
                            }
                            dst++;
                            cur++;
                            col++;
                        } while (col < w);
                    }
                    row++;
                    maskPtr = nextMask;
                    cur = nextSrc;
                } while (row < h);
            }
        }
    }
    return;
}
