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
    origin = NULL;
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
    Destroy();
}

// Loads a 16-, 24- or 32-bit .bmp file into a new DIB section; throws CKitException with a readable message on any error.
// FIXED (was ORIGINAL BUG): validate header offsets/dimensions and clamp pixel read to the DIB section size so extra trailing bytes cannot overrun bits
// 0x00402ee0
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512];
    BITMAPFILEHEADER header;

    Destroy();
    if (path == NULL) {
        CKitException exception;
        const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, "");
        DWORD* dst = (DWORD*)&exception;
        for (int n = 0x80; n != 0; n--) {
            *dst++ = *src++;
        }
        throw exception;
    }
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

        if (header.bfOffBits < sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) || header.bfOffBits > length) {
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
        if (compression == 3 && infoSize < (int)(sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD))) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        int bmpWidth = info->bmiHeader.biWidth;
        int rawHeight = info->bmiHeader.biHeight;
        int bpp = info->bmiHeader.biBitCount;
        if (bmpWidth <= 0 || rawHeight == 0 || rawHeight == (-2147483647 - 1) || (bpp != 16 && bpp != 24 && bpp != 32)) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }
        int bmpHeight = abs(rawHeight);
        DWORD stride = ((DWORD)bmpWidth * (DWORD)(bpp / 8) + 3U) & ~3U;
        if (stride == 0 || (DWORD)bmpHeight > 0x7fffffffU / stride) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatResourceString(buffer, 0x18c8, path);
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }
        DWORD dibSize = stride * (DWORD)bmpHeight;

        hBitmap = CreateDIBSection(NULL, info, 0, &bits, NULL, 0);
        if (hBitmap == NULL || bits == NULL) {
            CKitException exception;
            const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error: CreateDibSection() failed");
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }

        UINT dataSize = length - header.bfOffBits;
        if (dataSize > dibSize) {
            dataSize = dibSize;
        }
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

    Destroy();
    if (width <= 0 || height == 0 || height == (-2147483647 - 1)) {
        const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error - CreateDIBSection() failed");
        DWORD* dst = (DWORD*)&exception;
        for (int n = 0x80; n != 0; n--) {
            *dst++ = *src++;
        }
        throw exception;
    }
    DWORD absHeight = (DWORD)abs(height);
    if (format == 5 || format == 4) {
        DWORD stride = ((DWORD)width * 2U + 3U) & ~3U;
        if (absHeight > 0x7fffffffU / stride) {
            const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error - CreateDIBSection() failed");
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }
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
        info->bmiHeader.biSizeImage = stride * absHeight;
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
        DWORD stride = ((DWORD)width * 3U + 3U) & ~3U;
        if (absHeight > 0x7fffffffU / stride) {
            const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error - CreateDIBSection() failed");
            DWORD* dst = (DWORD*)&exception;
            for (int n = 0x80; n != 0; n--) {
                *dst++ = *src++;
            }
            throw exception;
        }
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
        info->bmiHeader.biSizeImage = stride * absHeight;
        info->bmiHeader.biXPelsPerMeter = 0;
        info->bmiHeader.biYPelsPerMeter = 0;
        info->bmiHeader.biClrUsed = 0;
        info->bmiHeader.biClrImportant = 0;
    } else {
        const DWORD* src = (const DWORD*)FormatString(buffer, "Internal error - CreateDIBSection() failed");
        DWORD* dst = (DWORD*)&exception;
        for (int n = 0x80; n != 0; n--) {
            *dst++ = *src++;
        }
        throw exception;
    }

    hBitmap = CreateDIBSection(NULL, info, 0, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL) {
        Destroy();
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
        if (bmi->bmiHeader.biCompression == BI_RGB) {
            format = 4;
            bytesPerPixel = 2;
        } else if (infoSize >= (int)(sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD))) {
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
    origin = NULL;
    format = 0;
    pitch = 0;
    bytesPerPixel = 0;
}

// Copies part of the surface (w/h of -1 mean the full size) to a device context.
// 0x00403650
void Dib::Paint(CDC* pDC, int x, int y, int srcX, int srcY, int w, int h)
{
    if (!IsValid() || pDC == NULL) {
        return;
    }
    CBitmap bitmap;

    {
        CDC dc;

        HDC hdc = ::CreateCompatibleDC(pDC->m_hDC);
        if (hdc == NULL) {
            return;
        }
        if (!dc.Attach(hdc)) {
            ::DeleteDC(hdc);
            return;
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
    if (!IsValid() || (format != 4 && format != 5 && format != 6)) {
        return;
    }
    if (x < 0) {
        w = w + x;
        x = 0;
    }
    int width = info->bmiHeader.biWidth;
    if (x >= width) {
        return;
    }
    if (w > width - x) {
        w = width - x;
    }
    if (0 < w) {
        if (y < 0) {
            h = h + y;
            y = 0;
        }
        int height = abs(info->bmiHeader.biHeight);
        if (y >= height) {
            return;
        }
        if (h > height - y) {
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
                    pixel = (WORD)(((green & 0xfffffffc) | ((colour & 0xf8) << 5)) << 3);
                } else {
                    pixel = (WORD)(((green & 0xfffffff8) | ((colour & 0xf8) << 5)) << 2);
                }
                pixel = pixel | ((BYTE)(colour >> 0x13) & 0x1f);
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
    if (!IsValid() || dest == NULL || !dest->IsValid() || bytesPerPixel <= 0 || bytesPerPixel != dest->bytesPerPixel) {
        return;
    }
    int srcWidth = info->bmiHeader.biWidth;
    int srcHeight = abs(info->bmiHeader.biHeight);
    int dstWidth = dest->info->bmiHeader.biWidth;
    int dstHeight = abs(dest->info->bmiHeader.biHeight);

    if (w == -1) {
        int destAvail = dstWidth - destX;
        w = srcWidth - srcX;
        if (destAvail < w) {
            w = destAvail;
        }
    }
    if (h == -1) {
        int destAvail = dstHeight - destY;
        h = srcHeight - srcY;
        if (destAvail < h) {
            h = destAvail;
        }
    }
    if (srcX < 0) {
        w += srcX;
        destX -= srcX;
        srcX = 0;
    }
    if (destX < 0) {
        w += destX;
        srcX -= destX;
        destX = 0;
    }
    if (srcY < 0) {
        h += srcY;
        destY -= srcY;
        srcY = 0;
    }
    if (destY < 0) {
        h += destY;
        srcY -= destY;
        destY = 0;
    }
    if (srcX >= srcWidth || destX >= dstWidth || srcY >= srcHeight || destY >= dstHeight) {
        return;
    }
    if (w > srcWidth - srcX) {
        w = srcWidth - srcX;
    }
    if (w > dstWidth - destX) {
        w = dstWidth - destX;
    }
    if (h > srcHeight - srcY) {
        h = srcHeight - srcY;
    }
    if (h > dstHeight - destY) {
        h = dstHeight - destY;
    }
    if (w <= 0 || h <= 0) {
        return;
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
    if (source == NULL || !source->IsValid())
        return;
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

// Tints a rectangle of the picture towards a colour (used for highlighting).
// 0x00403a40: shifts each channel of the pixels in the rectangle (clipped to the image) by colour - 0x80, clamped to
// 0..255.
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    // FIXED (was ORIGINAL QUIRK): return early on unsupported formats instead of tinting left edge x and writing WORDs
    if (!IsValid() || (format != kFormatRgb24 && format != kFormatRgb555 && format != kFormatRgb565))
        return;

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

    // FIXED (was ORIGINAL BUG / ORIGINAL QUIRK): removed uninitialised stale565/stale555 locals, scaled 16-bit
    // channels to 8-bit before tinting, and packed the tinted RGB values back into 16-bit pixels
    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            BYTE* p = origin + pitch * row + bytesPerPixel * col;
            COLORREF pixel = 0;
            if (format == kFormatRgb24) {
                pixel = RGB(p[2], p[1], p[0]);
            } else if (format == kFormatRgb555) {
                WORD packed = *(WORD*)p;
                BYTE r5 = (BYTE)((packed >> 10) & 0x1f);
                BYTE g5 = (BYTE)((packed >> 5) & 0x1f);
                BYTE b5 = (BYTE)(packed & 0x1f);
                pixel = RGB((r5 << 3) | (r5 >> 2), (g5 << 3) | (g5 >> 2), (b5 << 3) | (b5 >> 2));
            } else if (format == kFormatRgb565) {
                WORD packed = *(WORD*)p;
                BYTE r5 = (BYTE)((packed >> 11) & 0x1f);
                BYTE g6 = (BYTE)((packed >> 5) & 0x3f);
                BYTE b5 = (BYTE)(packed & 0x1f);
                pixel = RGB((r5 << 3) | (r5 >> 2), (g6 << 2) | (g6 >> 4), (b5 << 3) | (b5 >> 2));
            }

            int red = TintChannel(GetRValue(pixel), GetRValue(colour));
            int green = TintChannel(GetGValue(pixel), GetGValue(colour));
            int blue = TintChannel(GetBValue(pixel), GetBValue(colour));

            if (format == kFormatRgb24) {
                p[0] = (BYTE)blue;
                p[2] = (BYTE)red;
                p[1] = (BYTE)green;
            } else if (format == kFormatRgb565) {
                *(WORD*)p = (WORD)(((red & 0xf8) << 8) | ((green & 0xfc) << 3) | (blue >> 3));
            } else {
                *(WORD*)p = (WORD)(((red & 0xf8) << 7) | ((green & 0xf8) << 2) | (blue >> 3));
            }
        }
    }
}
