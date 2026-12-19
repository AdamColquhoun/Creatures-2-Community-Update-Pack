// Emergency.exe's device-independent bitmap: the state of one DIB section loaded from a .bmp file (dib.cpp). Same
// library as in Launcher.exe and the other kits. The layout is the one the byte-identical ctor / dtor / UpdateLayout /
// Destroy bodies prove (every field at the same offset as in Launcher.exe and the kits). LoadBmp 0x00401030 and Tint
// 0x00401540 read / write the same offsets (+0x00..+0x1c), no new fields.
#pragma once
#include <windows.h>
#include "layout_check.h"

#ifdef KIT_FAKE_WIN
// Native behaviour tests only: the original's unwind maps can cover a throwing Dib::~Dib; C++11 would
// make it noexcept. Empty base: no layout change.
struct KitDibDestructorMayThrow {
    ~KitDibDestructorMayThrow() noexcept(false) {}
};
// Native behaviour tests only (as in Launcher.exe): Dib::Tint reads two short locals it never
// sets, which in the original hold whatever its caller left on the stack. The dibtint suite seeds them with the
// emulator's stack fill (low 16 bits of g_kitStaleStack); without KIT_FAKE_WIN they stay uninitialised, as in the original.
extern DWORD g_kitStaleStack;
#define KIT_STALE_LOCAL(var) ((var) = (short)g_kitStaleStack)
#else
#define KIT_STALE_LOCAL(var) ((void)0)
#endif

// A loaded bitmap: the GDI handle, its pixels and the layout needed to address a pixel directly.
struct Dib
#ifdef KIT_FAKE_WIN
    : private KitDibDestructorMayThrow
#endif
{
    int bytesPerPixel;   // +0x00
    int pitch;           // +0x04, negative for bottom-up DIBs
    BYTE* origin;        // +0x08, address of the top row
    int format;          // +0x0c: 0 unknown, 4 RGB555, 5 RGB565, 6 RGB24, 7 RGB32
    HBITMAP hBitmap;     // +0x10
    void* bits;          // +0x14
    BITMAPINFO* info;    // +0x18
    int infoSize;        // +0x1c

    Dib();                        // 0x00401000
    ~Dib();                       // 0x00401020
    void LoadBmp(LPCSTR path);    // 0x00401030
    void UpdateLayout();          // 0x004013a0
    void Destroy();               // 0x00401500
    void Tint(int x, int y, int w, int h, COLORREF colour);   // 0x00401540
};
VALIDATE_SIZE(Dib, 0x20);
VALIDATE_OFFSET(Dib, bytesPerPixel, 0x00);
VALIDATE_OFFSET(Dib, pitch, 0x04);
VALIDATE_OFFSET(Dib, origin, 0x08);
VALIDATE_OFFSET(Dib, format, 0x0c);
VALIDATE_OFFSET(Dib, hBitmap, 0x10);
VALIDATE_OFFSET(Dib, bits, 0x14);
VALIDATE_OFFSET(Dib, info, 0x18);
VALIDATE_OFFSET(Dib, infoSize, 0x1c);
