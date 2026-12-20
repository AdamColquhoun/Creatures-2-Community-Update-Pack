// Creatures 2 DIB-section bitmap.
//
// A Windows "device-independent bitmap" loaded from a .bmp file into memory the program can write to directly
// (CreateDIBSection). It remembers where the top row is and how far apart rows are, so that pixels can be reached
// with simple arithmetic whether the file was stored top-down or bottom-up. It also offers a colour tint.
//
// This is shared library code: the same class appears in Hatchery.exe and ChroniclesKit.exe (their src/dib.h).
// In the game it is owned by CBitmapDialog (+0x64) and others (0x00444a00, 0x00457c30, 0x0045c3f0).
// Members are in src/dib.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"

// A bitmap loaded from a .bmp file, with direct pixel access.
struct Dib {
    int bytesPerPixel;   // +0x00 3 for 24-bit, 2 for 16-bit
    int pitch;           // +0x04 bytes per row; negative for bottom-up DIBs
    BYTE* origin;        // +0x08 address of the top row
    int format;          // +0x0c 1 mono, 2 4-bit, 3 8-bit, 4 = RGB555, 5 = RGB565, 6 = 24-bit BGR, 7 = 32-bit, 0 other
    HBITMAP hBitmap;     // +0x10
    void* bits;          // +0x14 CreateDIBSection bits
    BITMAPINFO* info;    // +0x18 GlobalAlloc'ed header (+ colour masks)
    int infoSize;        // +0x1c bytes in *info

    Dib();                                                   // 0x00401650
    ~Dib();                                                  // 0x00401670 (jmp to Destroy)
    void Destroy();                                          // 0x00401b10
    void LoadBmp(LPCSTR path);                               // 0x00401680 throws CKitException (by value)
    void UpdateLayout();                                     // 0x004019b0
    void Tint(int x, int y, int w, int h, COLORREF colour);  // 0x00401b50 shifts each pixel by colour - 0x80 per channel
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
