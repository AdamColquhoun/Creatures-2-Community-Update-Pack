// Launcher.exe Dib implementation (declaration: src/dib.h): loads a 16, 24 or 32-bit .bmp file into a DIB section,
// works out its pixel layout, and tints it. Shared library code: the bodies are byte-identical to NeuroscienceKit.exe's;
// addresses are noted per member.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

enum { DIB_FORMAT_UNKNOWN=0, DIB_FORMAT_1BIT=1, DIB_FORMAT_4BIT=2, DIB_FORMAT_8BIT=3,
       DIB_FORMAT_RGB555=4, DIB_FORMAT_RGB565=5, DIB_FORMAT_RGB24=6, DIB_FORMAT_RGB32=7 };
static const UINT IDS_ERROR_READING_FILE = 6344;
static const UINT IDS_ERROR_ALLOCATING_MEMORY = 6346;
static const WORD BITMAP_FILE_TYPE = 0x4d42;
static const DWORD RGB555_RED_MASK=0x7c00, RGB555_GREEN_MASK=0x03e0;
static const DWORD RGB565_RED_MASK=0xf800, RGB565_GREEN_MASK=0x07e0, RGB16_BLUE_MASK=0x001f;
static const int TINT_NEUTRAL = 0x80;   // a tint channel of 0x80 leaves the pixel channel unchanged
static const int CHANNEL_MAX = 0xff;

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00401000)
// RE_HOOK(~Dib, 0x00401020)
// RE_HOOK(LoadBmp, 0x00401030)
// RE_HOOK(UpdateLayout, 0x00401360)
// RE_HOOK(Destroy, 0x004014c0)
// RE_HOOK(Tint, 0x00401530)

// An empty Dib: nothing loaded.
// 0x00401000
Dib::Dib()
{
    hBitmap = NULL;
    bits = NULL;
    origin = NULL;
    info = NULL;
    infoSize = 0;
    format = DIB_FORMAT_UNKNOWN;
    pitch = 0;
    bytesPerPixel = 0;
}

// Frees the bitmap and its header.
// 0x00401020
Dib::~Dib()
{
    Destroy();
}

// Loads a 16, 24 or 32-bit .bmp file. On any error the Dib is left empty and a CKitException is thrown.
// 0x00401030
void Dib::LoadBmp(LPCSTR path)
{
    char buffer[512] = "";
    BITMAPFILEHEADER header;

    Destroy();
    if (path == NULL)
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, ""));

    try {
        CFile file(path, CFile::modeRead);
        DWORD length = file.GetLength();

        if (file.Read(&header, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER))
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        if (header.bfType != BITMAP_FILE_TYPE)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        // Everything between the file header and the pixel data: BITMAPINFOHEADER + masks / palette.
        if (header.bfOffBits < sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) || header.bfOffBits > length)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        infoSize = header.bfOffBits - sizeof(BITMAPFILEHEADER);
        info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, infoSize);
        if (info == NULL)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));

        if (file.Read(info, infoSize) != (UINT)infoSize)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        // Palettized bitmaps are not supported.
        if (info->bmiHeader.biBitCount <= 8)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != BI_RGB && compression != BI_BITFIELDS)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        if (compression == BI_BITFIELDS && (size_t)infoSize < sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD))
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        if (info->bmiHeader.biWidth <= 0 || info->bmiHeader.biHeight == 0 ||
            info->bmiHeader.biHeight == (LONG)0x80000000L)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        DWORD absHeight = (DWORD)(info->bmiHeader.biHeight > 0 ? info->bmiHeader.biHeight : -info->bmiHeader.biHeight);
        DWORD width = (DWORD)info->bmiHeader.biWidth;
        DWORD bpp = (DWORD)info->bmiHeader.biBitCount;
        if (bpp == 0 || width > (0xffffffffUL - 31UL) / bpp)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        DWORD stride = ((width * bpp + 31UL) / 32UL) * 4UL;
        DWORD fileRemaining = length - header.bfOffBits;
        if (stride == 0 || absHeight > fileRemaining / stride)
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));

        hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
        if (hBitmap == NULL || bits == NULL)
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed"));

        // FIXED (was ORIGINAL BUG): read the exact DIB section pixel byte count instead of the rest of the file
        UINT dataSize = stride * absHeight;
        if (file.Read(bits, dataSize) != dataSize) {
            DeleteObject(hBitmap);
            hBitmap = NULL;
            bits = NULL;
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
        }

        UpdateLayout();
    }
    catch (const CKitException&) {
        Destroy();
        throw;
    }
    catch (CFileException* e) {
        e->Delete();
        Destroy();
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path));
    }
}

// Works out the pixel format, bytes per pixel and row pitch from the loaded header.
// 0x00401360
void Dib::UpdateLayout()
{
    if (info == NULL || bits == NULL)
        return;
    BITMAPINFOHEADER& header = info->bmiHeader;

    switch (header.biBitCount) {
    case 1:
        format = DIB_FORMAT_1BIT;
        bytesPerPixel = 0;
        break;
    case 4:
        format = DIB_FORMAT_4BIT;
        bytesPerPixel = 0;
        break;
    case 8:
        format = DIB_FORMAT_8BIT;
        bytesPerPixel = 1;
        break;
    case 16: {
        // FIXED (was ORIGINAL BUG): 16-bit BI_RGB bitmaps have no colour masks (always RGB555); only read masks for
        // BI_BITFIELDS when infoSize includes the three DWORD masks
        if (header.biCompression == BI_RGB) {
            format = DIB_FORMAT_RGB555;
        } else if (header.biCompression == BI_BITFIELDS &&
                   (size_t)infoSize >= sizeof(BITMAPINFOHEADER) + 3 * sizeof(DWORD)) {
            const DWORD* masks = (const DWORD*)info->bmiColors;
            if (masks[0] == RGB555_RED_MASK && masks[1] == RGB555_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
                format = DIB_FORMAT_RGB555;
            else if (masks[0] == RGB565_RED_MASK && masks[1] == RGB565_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
                format = DIB_FORMAT_RGB565;
            else
                format = DIB_FORMAT_UNKNOWN;
        } else {
            format = DIB_FORMAT_UNKNOWN;
        }
        bytesPerPixel = 2;
        break;
    }
    case 24:
        format = DIB_FORMAT_RGB24;
        bytesPerPixel = 3;
        break;
    case 32:
        format = DIB_FORMAT_RGB32;
        bytesPerPixel = 4;
        break;
    default:
        format = DIB_FORMAT_UNKNOWN;
        bytesPerPixel = 0;
        break;
    }

    // FIXED (was ORIGINAL QUIRK): round 1 and 4-bit row widths up to whole bytes
    int rowBytes;
    if (format == DIB_FORMAT_1BIT)
        rowBytes = (header.biWidth + 7) / 8;
    else if (format == DIB_FORMAT_4BIT)
        rowBytes = (header.biWidth + 1) / 2;
    else
        rowBytes = header.biWidth * bytesPerPixel;

    // DIB rows are padded to a DWORD boundary.
    unsigned int stride = (rowBytes + 3) & ~3;

    if (header.biHeight > 0) {
        // Bottom-up DIB: the top row is stored last.
        origin = (BYTE*)bits + (header.biHeight - 1) * stride;
        pitch = -(int)stride;
    } else {
        origin = (BYTE*)bits;
        pitch = stride;
    }
}

// Frees the bitmap and header and resets the Dib to empty; safe to call twice.
// 0x004014c0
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
    format = DIB_FORMAT_UNKNOWN;
    pitch = 0;
    bytesPerPixel = 0;
}

// A tinted channel, clamped to 0..CHANNEL_MAX.
static inline int ClampChannel(int value)
{
    if (value < 0)
        return 0;
    if (value > CHANNEL_MAX)
        return CHANNEL_MAX;
    return value;
}

// Packs a COLORREF into RGB565 / RGB555.
static inline WORD PackRgb565(COLORREF colour)
{
    return (WORD)(((GetRValue(colour) & 0xf8) << 8) | ((GetGValue(colour) & 0xfc) << 3) | (GetBValue(colour) >> 3));
}

static inline WORD PackRgb555(COLORREF colour)
{
    return (WORD)(((GetRValue(colour) & 0xf8) << 7) | ((GetGValue(colour) & 0xf8) << 2) | (GetBValue(colour) >> 3));
}

// Shifts each channel of the pixels in (x, y, w, h), clipped to the bitmap, by its channel of colour minus
// TINT_NEUTRAL. Its only caller tints the whole world-switcher background with GetSysColor(COLOR_BTNFACE).
// 0x00401530
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    if (info == NULL || origin == NULL)
        return;
    if (format != DIB_FORMAT_RGB24 && format != DIB_FORMAT_RGB32 &&
        format != DIB_FORMAT_RGB555 && format != DIB_FORMAT_RGB565)
        return;

    if (w <= 0 || h <= 0)
        return;

    int width = info->bmiHeader.biWidth;
    if (x < 0) {
        if (w <= -x)
            return;
        w += x;
        x = 0;
    }
    if (x >= width)
        return;
    if (w > width - x)
        w = width - x;

    int height = abs(info->bmiHeader.biHeight);
    if (y < 0) {
        if (h <= -y)
            return;
        h += y;
        y = 0;
    }
    if (y >= height)
        return;
    if (h > height - y)
        h = height - y;

    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            BYTE* p = origin + row * pitch + col * bytesPerPixel;
            COLORREF pixel = 0;

            if (format == DIB_FORMAT_RGB24 || format == DIB_FORMAT_RGB32) {
                pixel = RGB(p[2], p[1], p[0]);
            } else if (format == DIB_FORMAT_RGB555) {
                WORD value = *(WORD*)p;
                int r5 = (value >> 10) & 0x1f;
                int g5 = (value >> 5) & 0x1f;
                int b5 = value & 0x1f;
                pixel = RGB((r5 << 3) | (r5 >> 2), (g5 << 3) | (g5 >> 2), (b5 << 3) | (b5 >> 2));
            } else if (format == DIB_FORMAT_RGB565) {
                WORD value = *(WORD*)p;
                int r5 = (value >> 11) & 0x1f;
                int g6 = (value >> 5) & 0x3f;
                int b5 = value & 0x1f;
                pixel = RGB((r5 << 3) | (r5 >> 2), (g6 << 2) | (g6 >> 4), (b5 << 3) | (b5 >> 2));
            }

            int red = ClampChannel(GetRValue(pixel) + GetRValue(colour) - TINT_NEUTRAL);
            int green = ClampChannel(GetGValue(pixel) + GetGValue(colour) - TINT_NEUTRAL);
            int blue = ClampChannel(GetBValue(pixel) + GetBValue(colour) - TINT_NEUTRAL);
            COLORREF tinted = RGB(red, green, blue);

            // FIXED (was ORIGINAL BUG): pack and store the tinted COLORREF for 16-bit formats instead of uninitialised locals
            // FIXED (was ORIGINAL QUIRK): handle RGB32 properly and skip unsupported formats instead of writing RGB555 words
            if (format == DIB_FORMAT_RGB24 || format == DIB_FORMAT_RGB32) {
                p[0] = (BYTE)blue;
                p[1] = (BYTE)green;
                p[2] = (BYTE)red;
            } else if (format == DIB_FORMAT_RGB565) {
                *(WORD*)p = PackRgb565(tinted);
            } else if (format == DIB_FORMAT_RGB555) {
                *(WORD*)p = PackRgb555(tinted);
            }
        }
    }
}
