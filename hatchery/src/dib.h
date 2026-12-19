// Hatchery.exe DIB-section surface: a 16- or 24-bit CreateDIBSection bitmap with precomputed row addressing, used
// for the window's background and the egg-area backdrop. Members are in dib.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"

class CDC;

// A bitmap surface the program can address pixel by pixel and paint to the screen.
struct Dib {
    int bytesPerPixel;   // +0x00 3 for 24-bit, 2 for 16-bit
    int pitch;           // +0x04 bytes per row; negative for bottom-up DIBs
    BYTE* origin;        // +0x08 address of the top row
    int format;          // +0x0c 4 = RGB555, 5 = RGB565, 6 = 24-bit BGR, 7 = 32-bit
    HBITMAP hBitmap;     // +0x10
    void* bits;          // +0x14 CreateDIBSection bits
    BITMAPINFO* info;    // +0x18 GlobalAlloc'ed header (+ colour masks)
    int infoSize;        // +0x1c bytes in *info

    Dib();
    ~Dib();
    void Destroy();
    void LoadBmp(LPCSTR path);
    void Create(int width, int height, int format);
    void UpdateLayout();
    void Paint(CDC* pDC, int x, int y, int srcX, int srcY, int w, int h);
    void FillRect(int x, int y, int w, int h, COLORREF colour);
    void BlitTo(Dib* dest, int destX, int destY, int srcX, int srcY, int w, int h);
};
VALIDATE_SIZE(Dib, 0x20);
VALIDATE_OFFSET(Dib, bytesPerPixel, 0x0);
VALIDATE_OFFSET(Dib, pitch, 0x4);
VALIDATE_OFFSET(Dib, origin, 0x8);
VALIDATE_OFFSET(Dib, format, 0xc);
VALIDATE_OFFSET(Dib, hBitmap, 0x10);
VALIDATE_OFFSET(Dib, bits, 0x14);
VALIDATE_OFFSET(Dib, info, 0x18);
VALIDATE_OFFSET(Dib, infoSize, 0x1c);
