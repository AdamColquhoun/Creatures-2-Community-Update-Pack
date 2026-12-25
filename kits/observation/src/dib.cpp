// ObservationKit.exe DIB-section surface (shared kit code, byte-identical to Hatchery.exe's core): loads and draws the
// 16- and 24-bit bitmaps behind the kit (wallpaper, cover picture) and tints the wallpaper. Class declaration: src/dib.h.
// Create, FillRect, BlitTo and CopyFrom are kept as source for the other kits but are not linked into this program.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00405220)
// RE_HOOK(~Dib, 0x00405240)
// RE_HOOK(LoadBmp, 0x00405250)
// (not linked into ObservationKit.exe: Create, ChroniclesKit.exe 0x00403210)
// RE_HOOK(UpdateLayout, 0x00405580)
// RE_HOOK(Destroy, 0x00405700)
// RE_HOOK(Paint, 0x00405740)
// (not linked into ObservationKit.exe: FillRect, ChroniclesKit.exe 0x004037b0)
// (not linked into ObservationKit.exe: BlitTo, ChroniclesKit.exe 0x00403950)
// (not linked into ObservationKit.exe: CopyFrom, ChroniclesKit.exe 0x00403440)
// RE_HOOK(IsValid, 0x004056e0)
// RE_HOOK(Tint, 0x004058a0)

// An empty surface.
// 0x00405220
Dib::Dib()
{
    hBitmap = NULL;
    bits = NULL;
    info = NULL;
    origin = NULL;
    infoSize = 0;
    format = 0;
    pitch = 0;
    bytesPerPixel = 0;
}

// Frees the bitmap (the same body as Destroy).
// 0x00405240 (jmp to Destroy, as in Hatchery.exe)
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
    origin = NULL;
    format = 0;
    pitch = 0;
    bytesPerPixel = 0;
}

namespace {
const WORD kBitmapFileMagic = 0x4d42;                // "BM"
const UINT IDS_ERROR_READING_FILE = 0x18c8;          // "Error reading from file \"%s\""
const UINT IDS_ERROR_ALLOCATING_MEMORY = 0x18ca;     // "Error allocating memory"
const UINT kGlobalAllocFixed = 0;                    // GMEM_FIXED

// Throws a CKitException holding the whole 512-byte formatted message (the original copies it with rep movsd).
[[noreturn]] void ThrowKitMessage(const char* message)
{
    CKitException exception;
    memcpy(exception.message, message, sizeof(exception.message));
    throw exception;
}
}  // namespace

// Loads a 16-, 24- or 32-bit .bmp file; throws CKitException on any error (the surface is left empty).
// 0x00405250
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512];
    BITMAPFILEHEADER header;

    Destroy();
    if (path == NULL) {
        ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, ""));
    }
    try {
        CFile file(path, CFile::modeRead);
        DWORD length = file.GetLength();

        if (file.Read(&header, sizeof(header)) != sizeof(header)) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }
        if (header.bfType != kBitmapFileMagic) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }
        if (header.bfOffBits < sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) || header.bfOffBits > length) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }

        // Everything between the file header and the pixel data: BITMAPINFOHEADER + masks / palette.
        infoSize = header.bfOffBits - sizeof(header);
        info = (BITMAPINFO*)GlobalAlloc(kGlobalAllocFixed, infoSize);
        if (info == NULL) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
        }
        if (file.Read(info, infoSize) != (UINT)infoSize) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }

        // Only true-colour bitmaps (16/24/32 bits per pixel), uncompressed or with bit-field masks, are accepted.
        if (info->bmiHeader.biBitCount <= 8) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }
        DWORD compression = info->bmiHeader.biCompression;
        if (compression != BI_RGB && compression != BI_BITFIELDS) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }
        if (compression == BI_BITFIELDS && infoSize < (int)(sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD))) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }

        int bmpWidth = info->bmiHeader.biWidth;
        int rawHeight = info->bmiHeader.biHeight;
        int bpp = info->bmiHeader.biBitCount;
        if (bmpWidth <= 0 || rawHeight == 0 || rawHeight == (-2147483647 - 1) || (bpp != 16 && bpp != 24 && bpp != 32)) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }
        int bmpHeight = abs(rawHeight);
        DWORD stride = ((DWORD)bmpWidth * (DWORD)(bpp / 8) + 3U) & ~3U;
        if (stride == 0 || (DWORD)bmpHeight > 0x7fffffffU / stride) {
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }
        DWORD dibSize = stride * (DWORD)bmpHeight;

        hBitmap = CreateDIBSection(NULL, info, 0 /* DIB_RGB_COLORS */, &bits, NULL, 0);
        if (hBitmap == NULL || bits == NULL) {
            ThrowKitMessage(FormatString(buffer, "Internal error: CreateDibSection() failed"));
        }

        UINT dataSize = length - header.bfOffBits;
        if (dataSize > dibSize) {
            dataSize = dibSize;
        }
        if (file.Read(bits, dataSize) != dataSize) {
            DeleteObject(hBitmap);
            hBitmap = NULL;
            ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }

        UpdateLayout();
    }
    catch (CKitException& e) {
        Destroy();
        throw e;
    }
    catch (CFileException* e) {  // file errors only: any other CException* propagates unhandled
        e->Delete();
        Destroy();
        ThrowKitMessage(FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
    }
}

// Creates a blank (black) surface of the given size and format (RGB555, RGB565 or 24-bit only).
// ChroniclesKit.exe 0x00403210
void Dib::Create(int width, int height, int format)
{
    char buffer[512];

    Destroy();
    if (width <= 0 || height == 0 || height == (-2147483647 - 1)) {
        ThrowKitMessage(FormatString(buffer, "Internal error - CreateDIBSection() failed"));
    }
    DWORD absHeight = (DWORD)abs(height);
    if (format == 5 || format == 4) {
        DWORD stride = ((DWORD)width * 2U + 3U) & ~3U;
        if (absHeight > 0x7fffffffU / stride) {
            ThrowKitMessage(FormatString(buffer, "Internal error - CreateDIBSection() failed"));
        }
        infoSize = 0x34;
        info = (BITMAPINFO*)GlobalAlloc(0, 0x34);
        if (info == NULL) {
            ThrowKitMessage(FormatResourceString(buffer, 0x18ca));
        }
        info->bmiHeader.biWidth = width;
        info->bmiHeader.biSize = 0x28;
        info->bmiHeader.biHeight = height;
        info->bmiHeader.biPlanes = 1;
        info->bmiHeader.biBitCount = 0x10;
        info->bmiHeader.biCompression = 3;  // BI_BITFIELDS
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
            ThrowKitMessage(FormatString(buffer, "Internal error - CreateDIBSection() failed"));
        }
        infoSize = 0x28;
        info = (BITMAPINFO*)GlobalAlloc(0, 0x28);
        if (info == NULL) {
            ThrowKitMessage(FormatResourceString(buffer, 0x18ca));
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
        ThrowKitMessage(FormatString(buffer, "Internal error - CreateDIBSection() failed"));
    }

    hBitmap = CreateDIBSection(NULL, info, 0, &bits, NULL, 0);
    if (hBitmap == NULL || bits == NULL) {
        Destroy();
        ThrowKitMessage(FormatString(buffer, "Internal error - CreateDIBSection() failed"));
    }

    UpdateLayout();

    // clear the new surface to black (|height|, written branch-free)
    int h = info->bmiHeader.biHeight;
    int sign = h >> 31;
    FillRect(0, 0, info->bmiHeader.biWidth, (h ^ sign) - sign, 0);
    return;
}

// Works out the pixel format, bytes per pixel, row pitch and top-row address from the header.
// 0x00405580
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

    unsigned int stride = (rowBytes + 3U) & 0xfffffffc;  // DIB rows are padded to a DWORD boundary
    pitch = stride;

    int height = bmi->bmiHeader.biHeight;
    if (height > 0) {  // bottom-up DIB: the top row is stored last
        origin = (BYTE*)bits + (height - 1) * stride;
        pitch = -(int)stride;
        return;
    }
    origin = (BYTE*)bits;
}

// Frees the bitmap and its header.
// 0x00405700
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

// Copies part of the surface to a window's DC; w / h of -1 mean the whole bitmap.
// 0x00405740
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

            // A top-down bitmap has a negative height; the blit always uses its magnitude.
            ::BitBlt(pDC->m_hDC, x, y, w, abs(h), dc.m_hDC, srcX, srcY, SRCCOPY);

            HGDIOBJ oldHandle = NULL;
            if (oldObject != NULL) {
                oldHandle = oldObject->m_hObject;
            }
            CDC::SelectGdiObject(dc.m_hDC, oldHandle);

            bitmap.Detach();
        }
    }
}

// Fills a rectangle (clipped to the surface) with an RGB colour, packed to RGB565 / RGB555 on 16-bit surfaces.
// ChroniclesKit.exe 0x004037b0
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
                pixel = (WORD)(pixel | ((BYTE)(colour >> 0x13) & 0x1f));
                WORD* row = (WORD*)(origin + bytesPerPixel * x + y * pitch);
                colour = h;  // RECONSTRUCTION NOTE: the original reuses the colour argument as the row counter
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

// Copies a block into `dest` (same pixel format, no clipping); w / h of -1 mean as much as fits in both surfaces.
// ChroniclesKit.exe 0x00403950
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

// ---- not in every kit (first found in ChroniclesKit.exe) ---------------------------------------

// Creates a surface of the same size and format as another, optionally copying its pixels.
// ChroniclesKit.exe 0x00403440
void Dib::CopyFrom(const Dib* source, BOOL copyPixels)
{
    if (source == NULL || !source->IsValid()) {
        return;
    }
    int height = source->info->bmiHeader.biHeight;
    int sign = height >> 31;
    Create(source->info->bmiHeader.biWidth, (height ^ sign) - sign, source->format);
    if (copyPixels != 0) {
        ((Dib*)source)->BlitTo(this, 0, 0, 0, 0, -1, -1);
    }
}

// TRUE when the surface holds a bitmap.
// 0x004056e0
BOOL Dib::IsValid() const
{
    if (info != NULL && hBitmap != NULL) {
        return 1;
    }
    return 0;
}

// Tints a rectangle: each channel moves by (colour - 128), clamped; used to tint the wallpaper to the dialog colour.
// 0x004058a0
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    if (!IsValid() || (format != 4 && format != 5 && format != 6)) {
        return;
    }
    DWORD v = 0;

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
        int height = info->bmiHeader.biHeight;
        int sign = height >> 31;
        int absHeight = (height ^ sign) - sign;
        if (absHeight < y + h) {
            h = absHeight - y;
        }
        if (0 < h) {
            int endY = y + h;
            if (y < endY) {
                v = x;
                do {
                    if (x < w + x) {
                        int col = x;
                        do {
                            if (format == 6) {
                                BYTE* p = origin + pitch * y + bytesPerPixel * col;
                                v = RGB(p[2], p[1], p[0]);
                            } else if (format == 4) {
                                WORD px = *(WORD*)(origin + pitch * y + bytesPerPixel * col);
                                v = RGB(((px >> 10) & 0x1f) << 3, ((px >> 5) & 0x1f) << 3, (px & 0x1f) << 3);
                            } else if (format == 5) {
                                WORD px = *(WORD*)(origin + pitch * y + bytesPerPixel * col);
                                v = RGB(((px >> 11) & 0x1f) << 3, ((px >> 5) & 0x3f) << 2, (px & 0x1f) << 3);
                            }

                            int r = (GetRValue(v) - 0x80) + GetRValue(colour);
                            if (r < 0) {
                                r = 0;
                            } else if (r > 0xff) {
                                r = 0xff;
                            }
                            int g = (GetGValue(v) - 0x80) + GetGValue(colour);
                            if (g < 0) {
                                g = 0;
                            } else if (g > 0xff) {
                                g = 0xff;
                            }
                            int b = (GetBValue(v) - 0x80) + GetBValue(colour);
                            if (b < 0) {
                                b = 0;
                            } else if (b > 0xff) {
                                b = 0xff;
                            }

                            if (format == 6) {
                                BYTE* p = origin + pitch * y + bytesPerPixel * col;
                                p[0] = (BYTE)b;
                                p[2] = (BYTE)r;
                                p[1] = (BYTE)g;
                            } else {
                                // FIXED (was ORIGINAL BUG): scale 16-bit channels to 8-bit on read above and pack the clamped r, g, b values instead of uninitialised local565 / local555
                                WORD out;
                                if (format == 5) {
                                    out = (WORD)(((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3));
                                } else {
                                    out = (WORD)(((r & 0xf8) << 7) | ((g & 0xf8) << 2) | (b >> 3));
                                }
                                *(WORD*)(origin + pitch * y + bytesPerPixel * col) = out;
                            }
                            col++;
                        } while (col < w + x);
                    }
                    y++;
                } while (y < endY);
            }
        }
    }
}
