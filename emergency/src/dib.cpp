// Emergency.exe's device-independent bitmap (DIB) loader: reads a .bmp file into a DIB section and can tint it. Used
// by the bitmap-background dialog for the wallpaper. Same library as in Launcher.exe and the other kits.
// The constructor, destructor, UpdateLayout and Destroy are byte-identical to Launcher.exe's Dib members 0x00401000 /
// 0x00401020 / 0x00401360 / 0x004014c0 (and to every kit's copy); only the addresses differ.
// LoadBmp 0x00401030 behaves like Launcher.exe's 0x00401030 but is compiled differently (722 bytes against 700): its
// format buffer lives inside the try block, the CFileException handler formats into a buffer of its own, and all throws
// share one temporary (0x62c bytes of locals against Launcher.exe's 0x1828). Tint 0x00401540 is Launcher.exe's
// Dib::Tint 0x00401530 with a different register allocation (same reads, writes and stale locals). All are proven
// against Emergency.exe by behaviour tests.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "dib.h"
#include "kit.h"
#include "mfc_min.h"

enum { DIB_FORMAT_UNKNOWN=0, DIB_FORMAT_1BIT=1, DIB_FORMAT_4BIT=2, DIB_FORMAT_8BIT=3,
       DIB_FORMAT_RGB555=4, DIB_FORMAT_RGB565=5, DIB_FORMAT_RGB24=6, DIB_FORMAT_RGB32=7 };
static const UINT IDS_ERROR_READING_FILE = 6344;        // 'Error reading from file "%s"'
static const UINT IDS_ERROR_ALLOCATING_MEMORY = 6346;   // "Error allocating memory"
static const WORD BITMAP_FILE_TYPE = 0x4d42;            // "BM"
static const DWORD RGB555_RED_MASK=0x7c00, RGB555_GREEN_MASK=0x03e0;
static const DWORD RGB565_RED_MASK=0xf800, RGB565_GREEN_MASK=0x07e0, RGB16_BLUE_MASK=0x001f;
static const int TINT_NEUTRAL = 0x80;   // a tint channel of 0x80 leaves the pixel channel unchanged
static const int CHANNEL_MAX = 0xff;

// RE_CLASS(Dib)
// RE_HOOK(Dib, 0x00401000)
// RE_HOOK(~Dib, 0x00401020)
// RE_HOOK(LoadBmp, 0x00401030)
// RE_HOOK(UpdateLayout, 0x004013a0)
// RE_HOOK(Destroy, 0x00401500)
// RE_HOOK(Tint, 0x00401540)

// Creates an empty DIB (no bitmap loaded).
// 0x00401000
Dib::Dib()
{
    hBitmap = NULL;
    bits = NULL;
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

// Loads a 16/24/32-bit BI_RGB or BI_BITFIELDS .bmp file into a new DIB section. Every failure throws a CKitException
// (a CFileException from CFile is turned into one) after releasing whatever was loaded.
// 0x00401030
void Dib::LoadBmp(LPCSTR path)
{
    BITMAPFILEHEADER header;

    try {
        char buffer[512];
        CFile file(path, CFile::modeRead);
        DWORD length = file.GetLength();

        if (file.Read(&header, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER))
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);
        if (header.bfType != BITMAP_FILE_TYPE)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        // Everything between the file header and the pixel data: BITMAPINFOHEADER + masks / palette.
        infoSize = header.bfOffBits - sizeof(BITMAPFILEHEADER);
        info = (BITMAPINFO*)GlobalAlloc(GMEM_FIXED, infoSize);
        if (info == NULL)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY);

        if (file.Read(info, infoSize) != (UINT)infoSize)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        // Palettized bitmaps are not supported.
        // ORIGINAL BUG: infoSize is never checked against sizeof(BITMAPINFOHEADER); a malformed file with a small
        // bfOffBits makes this and the following reads run past the end of the info block.
        if (info->bmiHeader.biBitCount <= 8)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        DWORD compression = info->bmiHeader.biCompression;
        if (compression != BI_RGB && compression != BI_BITFIELDS)
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);

        hBitmap = CreateDIBSection(NULL, info, DIB_RGB_COLORS, &bits, NULL, 0);
        if (hBitmap == NULL)
            throw *(CKitException*)FormatString(buffer, "Internal error: CreateDibSection() failed");

        // ORIGINAL BUG: the pixel read size is the rest of the file, not the DIB section's size; a .bmp with trailing
        // bytes after the pixels writes past the end of the section's memory.
        UINT dataSize = length - header.bfOffBits;
        if (file.Read(bits, dataSize) != dataSize) {
            DeleteObject(hBitmap);
            hBitmap = NULL;
            throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);
        }

        UpdateLayout();
    }
    catch (CKitException error) {
        Destroy();
        throw error;
    }
    catch (CFileException* e) {
        e->Delete();
        Destroy();
        char buffer[512];
        throw *(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_FILE, path);
    }
}

// Works out the pixel format, bytes per pixel, row pitch and top-row address from the loaded header.
// 0x004013a0
void Dib::UpdateLayout()
{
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
        const DWORD* masks = (const DWORD*)info->bmiColors;
        if (masks[0] == RGB555_RED_MASK && masks[1] == RGB555_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
            format = DIB_FORMAT_RGB555;
        else if (masks[0] == RGB565_RED_MASK && masks[1] == RGB565_GREEN_MASK && masks[2] == RGB16_BLUE_MASK)
            format = DIB_FORMAT_RGB565;
        else
            format = DIB_FORMAT_UNKNOWN;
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

    int rowBytes;
    if (format == DIB_FORMAT_1BIT)
        rowBytes = header.biWidth / 8;
    else if (format == DIB_FORMAT_4BIT)
        rowBytes = header.biWidth / 2;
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

// Releases the header block and the DIB section and resets the layout fields.
// 0x00401500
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

// COLORREF-style packing of a short into RGB565 / RGB555 (red from the low byte, blue from bits 16..23, i.e. the sign).
static inline short PackRgb565(short colour)
{
    return (short)(((GetRValue(colour) & 0xf8) << 8) | ((GetGValue(colour) & 0xfc) << 3) | (GetBValue(colour) >> 3));
}

static inline short PackRgb555(short colour)
{
    return (short)(((GetRValue(colour) & 0xf8) << 7) | ((GetGValue(colour) & 0xf8) << 2) | (GetBValue(colour) >> 3));
}

// Shifts each channel of the pixels in (x, y, w, h), clipped to the bitmap, by its channel of colour minus
// TINT_NEUTRAL. Its only caller is the bitmap dialog's OnInitDialog (0x00401960).
// 0x00401540
void Dib::Tint(int x, int y, int w, int h, COLORREF colour)
{
    // ORIGINAL BUG: the 16-bit formats store packed565 / packed555, never the tinted pixel; both start as stack garbage,
    // so a 16-bit wallpaper is filled with a stale colour instead of being tinted (the compiler's uninitialised-use
    // warnings on PackRgb565 / PackRgb555 point here).
    short packed565;
    short packed555;
    KIT_STALE_LOCAL(packed565);
    KIT_STALE_LOCAL(packed555);
    COLORREF pixel;

    if (x < 0) {
        w += x;
        x = 0;
    }
    if (x + w > info->bmiHeader.biWidth)
        w = info->bmiHeader.biWidth - x;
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

    for (int row = y; row < y + h; row++) {
        for (int col = x; col < x + w; col++) {
            BYTE* p = origin + row * pitch + col * bytesPerPixel;

            // The 16-bit channels are tinted unscaled (5 / 6 bits) and other formats tint the previous pixel; neither
            // result is ever stored (see packed565)
            if (format == DIB_FORMAT_RGB24) {
                pixel = RGB(p[2], p[1], p[0]);
            } else if (format == DIB_FORMAT_RGB555) {
                WORD value = *(WORD*)p;
                pixel = RGB((value >> 10) & 0x1f, (value >> 5) & 0x1f, value & 0x1f);
            } else if (format == DIB_FORMAT_RGB565) {
                WORD value = *(WORD*)p;
                pixel = RGB((value >> 11) & 0x1f, (value >> 5) & 0x3f, value & 0x1f);
            }

            int red = ClampChannel(GetRValue(pixel) + GetRValue(colour) - TINT_NEUTRAL);
            int green = ClampChannel(GetGValue(pixel) + GetGValue(colour) - TINT_NEUTRAL);
            int blue = ClampChannel(GetBValue(pixel) + GetBValue(colour) - TINT_NEUTRAL);

            if (format == DIB_FORMAT_RGB24) {
                p[0] = (BYTE)blue;
                p[1] = (BYTE)green;
                p[2] = (BYTE)red;
            } else if (format == DIB_FORMAT_RGB565) {
                packed565 = PackRgb565(packed565);
                *(short*)p = packed565;
            } else {
                // ORIGINAL QUIRK: every format but RGB24 / RGB565 is written as RGB555 words (for a 32-bit bitmap this
                // overwrites the low two bytes of each pixel with the stale value of the bug above)
                packed555 = PackRgb555(packed555);
                *(short*)p = packed555;
            }
        }
    }
}
