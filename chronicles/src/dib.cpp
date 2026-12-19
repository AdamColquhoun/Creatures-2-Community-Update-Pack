// ChroniclesKit.exe DIB-section surface: loading .bmp files, creating blank surfaces, filling, copying,
// tinting and painting them. Shared library code, byte-identical to Hatchery.exe up to the
// "ChroniclesKit.exe only" section. Class declaration: src/dib.h.
#include <windows.h>
#include <stdlib.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00402eb0)
// RE_HOOK(~Dib, 0x00402ed0)
// RE_HOOK(LoadBmp, 0x00402ee0)
// RE_HOOK(Create, 0x00403210)
// RE_HOOK(UpdateLayout, 0x00403490)
// RE_HOOK(Destroy, 0x00403610)
// RE_HOOK(Paint, 0x00403650)
// RE_HOOK(FillRect, 0x004037b0)
// RE_HOOK(BlitTo, 0x00403950)
// RE_HOOK(CopyFrom, 0x00403440)
// RE_HOOK(IsValid, 0x004035f0)
// RE_HOOK(Tint, 0x00403a40)

// An empty surface: nothing loaded.
// 0x00402eb0
Dib::Dib()
{
    hBitmap = NULL;
    bits = NULL;
    info = NULL;
    infoSize = 0;
    format = 0;
    pitch = 0;
    bytesPerPixel = 0;
}

// Frees the header and bitmap (the same body as Destroy).
// 0x00402ed0 (jmp to Destroy, as in Hatchery.exe)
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

// Loads a 16-, 24- or 32-bit .bmp file into a new DIB section; throws CKitException with a readable message on any error.
// ORIGINAL BUG: it reads everything after the header into the bitmap, so a file with extra bytes after the pixels overruns the DIB section.
// 0x00402ee0
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512];
    BITMAPFILEHEADER header;

    try {
        CFile file(path, CFile::modeRead);

        DWORD length = file.GetLength();

        if (file.Read(&header, 0xe) != 0xe) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }
        if (header.bfType != 0x4d42) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        infoSize = header.bfOffBits - 0xe;
        info = (BITMAPINFO*)GlobalAlloc(0, infoSize);
        if (info == NULL) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18ca);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        if (file.Read(info, infoSize) != (UINT)infoSize) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        if (info->bmiHeader.biBitCount < 9) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != 0 && compression != 3) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        hBitmap = CreateDIBSection(NULL, info, 0, &bits, NULL, 0);
        if (hBitmap == NULL) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error: CreateDibSection() failed");
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        UINT dataSize = length - header.bfOffBits;
        if (file.Read(bits, dataSize) != dataSize) {
            DeleteObject(hBitmap);
            hBitmap = NULL;
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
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
        CKitException exception;
        const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
        DWORD* dst = (DWORD*)&exception;
        for (int n = 0x80; n != 0; n--) {
            *dst++ = *src++;
        }
        throw exception;
    }
}

// Creates a blank surface of the given size and format (4 = RGB555, 5 = RGB565, 6 = 24-bit) and clears it to black.
// LOGIC NOTE: any previous header and bitmap are not freed first, and another format leaves `info` unset.
// 0x00403210
void Dib::Create(int width, int height, int format)
{
    char buffer[512];
    CKitException exception;

    if (format == 5 || format == 4) {
        infoSize = 0x34;
        info = (BITMAPINFO*)GlobalAlloc(0, 0x34);
        if (info == NULL) {
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18ca);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }
        info->bmiHeader.biWidth = width;
        info->bmiHeader.biSize = 0x28;
        info->bmiHeader.biHeight = height;
        info->bmiHeader.biPlanes = 1;
        info->bmiHeader.biBitCount = 0x10;
        info->bmiHeader.biCompression = 3;
        info->bmiHeader.biSizeImage = width * height * 2;
        info->bmiHeader.biXPelsPerMeter = 0;
        info->bmiHeader.biYPelsPerMeter = 0;
        info->bmiHeader.biClrUsed = 0;
        info->bmiHeader.biClrImportant = 0;

        // 0x28 header + 3 DWORD bitfield masks (red, green, blue) = 0x34 bytes
        DWORD* masks = (DWORD*)((BYTE*)info + 0x28);
        if (format == 4) {
            masks[0] = 0x7c00;
            masks[1] = 0x3e0;
        } else {
            masks[0] = 0xf800;
            masks[1] = 0x7e0;
        }
        masks[2] = 0x1f;
    } else if (format == 6) {
        infoSize = 0x28;
        info = (BITMAPINFO*)GlobalAlloc(0, 0x28);
        if (info == NULL) {
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18ca);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }
        info->bmiHeader.biWidth = width;
        info->bmiHeader.biHeight = height;
        info->bmiHeader.biSize = 0x28;
        info->bmiHeader.biPlanes = 1;
        info->bmiHeader.biBitCount = 0x18;
        info->bmiHeader.biCompression = 0;
        info->bmiHeader.biSizeImage = width * height * 3;
        info->bmiHeader.biXPelsPerMeter = 0;
        info->bmiHeader.biYPelsPerMeter = 0;
        info->bmiHeader.biClrUsed = 0;
        info->bmiHeader.biClrImportant = 0;
    }

    hBitmap = CreateDIBSection(NULL, info, 0, &bits, NULL, 0);
    if (hBitmap == NULL) {
        const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error - CreateDIBSection() failed");
        DWORD* dst = (DWORD*)&exception;
        for (int n = 0x80; n != 0; n--) {
            *dst++ = *src++;
        }
        throw exception;
    }
    if (bits == NULL) {
        const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error - CreateDIBSection() failed");
        DWORD* dst = (DWORD*)&exception;
        for (int n = 0x80; n != 0; n--) {
            *dst++ = *src++;
        }
        throw exception;
    }

    UpdateLayout();

    int h = info->bmiHeader.biHeight;
    int sign = h >> 31;
    FillRect(0, 0, info->bmiHeader.biWidth, (h ^ sign) - sign, 0);
    return;
}

// Works out the pixel format, bytes per pixel, row pitch and top-row address from the header.
// 0x00403490
void Dib::UpdateLayout()
{
    BITMAPINFO* bmi = info;

    switch (bmi->bmiHeader.biBitCount) {
    case 1:
        format = 1;
        goto done_format;
    default:
        format = 0;
        goto done_format;
    case 4:
        format = 2;
done_format:
        bytesPerPixel = 0;
        break;
    case 8:
        format = 3;
        bytesPerPixel = 1;
        break;
    case 16: {
        DWORD* masks = (DWORD*)bmi->bmiColors;
        if (masks[0] == 0x7c00 && masks[1] == 0x3e0 && masks[2] == 0x1f) {
            format = 4;
            bytesPerPixel = 2;
        } else if (masks[0] == 0xf800 && masks[1] == 0x7e0 && masks[2] == 0x1f) {
            format = 5;
            bytesPerPixel = 2;
        } else {
            format = 0;
            bytesPerPixel = 2;
        }
        break;
    }
    case 24:
        format = 6;
        bytesPerPixel = 3;
        break;
    case 32:
        format = 7;
        bytesPerPixel = 4;
        break;
    }

    int rowBytes;
    if (format == 1) {
        rowBytes = bmi->bmiHeader.biWidth / 8;
    } else {
        rowBytes = bmi->bmiHeader.biWidth;
        if (format == 2) {
            rowBytes = rowBytes / 2;
        } else {
            rowBytes = rowBytes * bytesPerPixel;
        }
    }

    unsigned int stride = (rowBytes + 3U) & 0xfffffffc;
    pitch = stride;

    int height = bmi->bmiHeader.biHeight;
    if (height > 0) {
        origin = (BYTE*)bits + (height - 1) * stride;
        pitch = -(int)stride;
        return;
    }
    origin = (BYTE*)bits;
}

// Frees the header and bitmap and resets the layout.
// 0x00403610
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

// Copies part of the surface (w/h of -1 mean the full size) to a device context.
// 0x00403650
void Dib::Paint(CDC* pDC, int x, int y, int srcX, int srcY, int w, int h)
{
    CBitmap bitmap;

    {
        CDC dc;

        HDC hdc = ::CreateCompatibleDC(pDC ? pDC->m_hDC : NULL);
        if (!dc.Attach(hdc)) {
            // Attach failed: only the CDC is torn down before the shared bitmap cleanup.
        } else {
            bitmap.Attach(hBitmap);

            if (w == -1) {
                w = info->bmiHeader.biWidth;
            }
            if (h == -1) {
                h = info->bmiHeader.biHeight;
            }

            CGdiObject* oldObject = CDC::SelectGdiObject(dc.m_hDC, bitmap.m_hObject);

            int sign = h >> 31;
            ::BitBlt(pDC->m_hDC, x, y, w, (h ^ sign) - sign, dc.m_hDC, srcX, srcY, SRCCOPY);

            HGDIOBJ oldHandle = NULL;
            if (oldObject != NULL) {
                oldHandle = oldObject->m_hObject;
            }
            CDC::SelectGdiObject(dc.m_hDC, oldHandle);

            bitmap.Detach();
        }
    }
}

// Fills a rectangle, clipped to the surface, with an RGB colour converted to the surface's pixel format.
// 0x004037b0
void Dib::FillRect(int x, int y, int w, int h, COLORREF colour)
{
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
        UINT rawHeight = info->bmiHeader.biHeight;
        UINT sign = (int)rawHeight >> 0x1f;
        int height = (rawHeight ^ sign) - sign;
        if (height < y + h) {
            h = height - y;
        }
        if (0 < h) {
            BYTE green = (BYTE)(colour >> 8);
            if (format == 6) {
                BYTE* row = origin + bytesPerPixel * x + y * pitch;
                if (0 < h) {
                    do {
                        BYTE* p = row;
                        int n = w;
                        if (0 < w) {
                            do {
                                *p = (BYTE)(colour >> 0x10);
                                p[1] = green;
                                p[2] = (BYTE)colour;
                                n = n - 1;
                                p = p + 3;
                            } while (n != 0);
                        }
                        row = row + pitch;
                        h = h - 1;
                    } while (h != 0);
                    return;
                }
            } else {
                WORD pixel;
                if (format == 5) {
                    // red goes to the top bits, then green; & binds before |, as intended (the compiler's warning is a false alarm)
                    pixel = (WORD)((green & 0xfffffffc | (colour & 0xf8) << 5) << 3);
                } else {
                    pixel = (WORD)((green & 0xfffffff8 | (colour & 0xf8) << 5) << 2);
                }
                pixel = pixel | (BYTE)(colour >> 0x13) & 0x1f;
                WORD* row = (WORD*)(origin + bytesPerPixel * x + y * pitch);
                colour = h;
                if (0 < h) {
                    do {
                        if (0 < w) {
                            WORD* p = row;
                            for (UINT n = (UINT)w >> 1; n != 0; n = n - 1) {
                                *(DWORD*)p = ((DWORD)pixel << 16) | pixel;
                                p = p + 2;
                            }
                            for (UINT n = (UINT)((w & 1U) != 0); n != 0; n = n - 1) {
                                *p = pixel;
                                p = p + 1;
                            }
                        }
                        row = (WORD*)((BYTE*)row + pitch);
                        colour = colour - 1;
                    } while (colour != 0);
                }
            }
        }
    }
}

// Copies a block of pixels to another surface of the same format (w/h of -1: as much as fits). No clipping otherwise.
// 0x00403950
void Dib::BlitTo(Dib* dest, int destX, int destY, int srcX, int srcY, int w, int h)
{
    if (w == -1) {
        int destAvail = dest->info->bmiHeader.biWidth - destX;
        w = info->bmiHeader.biWidth - srcX;
        if (destAvail <= w) {
            w = destAvail;
        }
    }
    if (h == -1) {
        int destHeight = dest->info->bmiHeader.biHeight;
        int destSign = destHeight >> 31;
        int destAvail = ((destHeight ^ destSign) - destSign) - destY;
        int srcHeight = info->bmiHeader.biHeight;
        int srcSign = srcHeight >> 31;
        h = ((srcHeight ^ srcSign) - srcSign) - srcY;
        if (destAvail <= h) {
            h = destAvail;
        }
    }

    unsigned int rowBytes = bytesPerPixel * w;
    BYTE* srcRow = origin + pitch * srcY + bytesPerPixel * srcX;
    BYTE* dstRow = dest->origin + dest->pitch * destY + destX * dest->bytesPerPixel;

    if (0 < h) {
        int rows = h;
        do {
            BYTE* s = srcRow;
            BYTE* d = dstRow;
            for (unsigned int n = rowBytes >> 2; n != 0; n--) {
                *(DWORD*)d = *(DWORD*)s;
                s += 4;
                d += 4;
            }
            for (unsigned int n = rowBytes & 3; n != 0; n--) {
                *d = *s;
                s++;
                d++;
            }
            srcRow += pitch;
            dstRow += dest->pitch;
            rows--;
        } while (rows != 0);
    }
}

// ---- ChroniclesKit.exe only -------------------------------------------------------------------

// Pixel formats (Dib::format) the ChroniclesKit members test.
enum { kFormatRgb555 = 4, kFormatRgb565 = 5, kFormatRgb24 = 6 };
static const int kTintNeutral = 0x80;  // a colour channel of 0x80 leaves the pixel's channel unchanged

// Makes this surface a copy of another one.
// 0x00403440: re-creates this surface with the source's size (height made positive) and format, copying the pixels
// when copyPixels is set
void Dib::CopyFrom(const Dib* source, BOOL copyPixels)
{
    Create(source->info->bmiHeader.biWidth, abs(source->info->bmiHeader.biHeight), source->format);
    if (copyPixels)
        const_cast<Dib*>(source)->BlitTo(this, 0, 0, 0, 0, -1, -1);  // -1 x -1: the whole image
}

// TRUE once a picture is loaded or created.
// 0x004035f0
BOOL Dib::IsValid() const
{
    return info != NULL && hBitmap != NULL;
}

// Tint's per-channel shift: channel + (shift - 0x80), clamped to 0..255.
static int TintChannel(int channel, int shift)
{
    int value = channel - kTintNeutral + shift;
    if (value < 0)
        return 0;
    if (value > 0xff)
        return 0xff;
    return value;
}

// The 16-bit packing Tint applies to its stale locals, as compiled: GetBValue of the 16-bit value is an arithmetic
// 16-bit shift by 16, so the blue field is 0x1f when bit 15 is set and 0 otherwise.
static WORD PackStale565(WORD stale)
{
    return (WORD)(((stale & 0xf8) << 8) | (((stale >> 8) & 0xfc) << 3) | ((stale & 0x8000) ? 0x1f : 0));
}

static WORD PackStale555(WORD stale)
{
    return (WORD)(((stale & 0xf8) << 7) | (((stale >> 8) & 0xf8) << 2) | ((stale & 0x8000) ? 0x1f : 0));
}

// Tints a rectangle of the picture towards a colour (used for highlighting).
// 0x00403a40: shifts each channel of the pixels in the rectangle (clipped to the image) by colour - 0x80, clamped to
// 0..255. Only the 24-bit format is really tinted (see the ORIGINAL BUG below).
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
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

    // ORIGINAL BUG: the 16-bit formats store a value packed from a stale local instead of the tinted colour
    // ORIGINAL QUIRK: those locals are uninitialised in the original (the stack decides); zero here, as in the test
    WORD stale565 = 0;
    WORD stale555 = 0;
    // ORIGINAL QUIRK: a format other than 4 / 5 / 6 tints the left edge x as a colour (the result is unused)
    COLORREF pixel = x;
    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            BYTE* p = origin + pitch * row + bytesPerPixel * col;
            // ORIGINAL QUIRK: the 5- and 6-bit channels of a 16-bit pixel are not scaled to 8 bits
            if (format == kFormatRgb24) {
                pixel = RGB(p[2], p[1], p[0]);
            } else if (format == kFormatRgb555) {
                WORD packed = *(WORD*)p;
                pixel = RGB((packed >> 10) & 0x1f, (packed >> 5) & 0x1f, packed & 0x1f);
            } else if (format == kFormatRgb565) {
                WORD packed = *(WORD*)p;
                pixel = RGB((packed >> 11) & 0x1f, (packed >> 5) & 0x3f, packed & 0x1f);
            }

            int red = TintChannel(GetRValue(pixel), GetRValue(colour));
            int green = TintChannel(GetGValue(pixel), GetGValue(colour));
            int blue = TintChannel(GetBValue(pixel), GetBValue(colour));

            if (format == kFormatRgb24) {
                p[0] = (BYTE)blue;
                p[2] = (BYTE)red;
                p[1] = (BYTE)green;
            } else if (format == kFormatRgb565) {
                stale565 = PackStale565(stale565);
                *(WORD*)p = stale565;
            } else {
                stale555 = PackStale555(stale555);
                *(WORD*)p = stale555;
            }
        }
    }
}
