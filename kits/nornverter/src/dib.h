// NornVerter.exe DIB-section surface (the same library as Hatchery.exe / ChroniclesKit.exe's src/dib.h): a
// CreateDIBSection bitmap loaded from a bitmap resource (NornVerter.exe; a .bmp file in Creatures2.exe), with
// precomputed row addressing, used for dialog backgrounds. Members are in src/dib.cpp. Owned by CBitmapDialog (+0x64)
// and, in Creatures2.exe, others (Creatures2.exe 0x00444a00, Creatures2.exe 0x00457c30, Creatures2.exe 0x0045c3f0).
#pragma once
#include <windows.h>
#include "layout_check.h"

struct Dib {
    int bytesPerPixel;   // +0x00 3 for 24-bit, 2 for 16-bit
    int pitch;           // +0x04 bytes per row; negative for bottom-up DIBs
    BYTE* origin;        // +0x08 address of the top row
    int format;          // +0x0c 1 mono, 2 4-bit, 3 8-bit, 4 = RGB555, 5 = RGB565, 6 = 24-bit BGR, 7 = 32-bit, 0 other
    HBITMAP hBitmap;     // +0x10
    void* bits;          // +0x14 CreateDIBSection bits
    BITMAPINFO* info;    // +0x18 GlobalAlloc'ed header (+ colour masks)
    int infoSize;        // +0x1c bytes in *info

    Dib();                                                   // 0x00401130
    ~Dib();                                                  // 0x00401150 (jmp to Destroy)
    void Destroy();                                          // 0x00401510
    // 0x00401160 from a bitmap resource (NornVerter.exe; Creatures2.exe 0x00401680 loads a .bmp file); throws CKitException (by value)
    void LoadBmp(UINT resourceId);
    void UpdateLayout();                                     // 0x004013b0
    void Tint(int x, int y, int w, int h, COLORREF colour);  // 0x00401560 shifts each pixel by colour - 0x80 per channel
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
