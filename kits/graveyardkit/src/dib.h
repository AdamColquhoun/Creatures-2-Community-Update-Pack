// GraveyardKit.exe: off-screen bitmap surface (shared with the other kits): a 16- or 24-bit
// CreateDIBSection bitmap with precomputed row addressing. Members are in src/dib.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"

class CDC;

// An off-screen picture the kit draws into, then paints to a window.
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
    void LoadBmp(UINT resourceId);  // HealthKit.exe 0x00402ff0 from a bitmap resource (ported from NornVerter.exe; not in the other kits)
    BOOL SaveBmp(LPCSTR path);      // OwnerKit.exe 0x00403140: 24-bit .bmp file, FALSE on a CFileException
    void Create(int width, int height, int format);
    void UpdateLayout();
    void Paint(CDC* pDC, int x, int y, int srcX, int srcY, int w, int h);
    void FillRect(int x, int y, int w, int h, COLORREF colour);
    void BlitTo(Dib* dest, int destX, int destY, int srcX, int srcY, int w, int h);
    // First identified in ChroniclesKit.exe (src/dib.cpp, after the members shared with Hatchery.exe):
    void CopyFrom(const Dib* source, BOOL copyPixels);       // ChroniclesKit.exe 0x00403440: Create() with the source's size and format
    BOOL IsValid() const;                                    // 0x00403370: info and hBitmap set
    void Tint(int x, int y, int w, int h, COLORREF colour);  // 0x004037b0: shifts each pixel by colour - 0x80 per channel
    // EcologyKit.exe only (not linked into GraveyardKit.exe, declared because the header is shared):
    void Blend(int x, int y, int w, int h, COLORREF colour);       // EcologyKit.exe 0x00404760: (3 * pixel + colour) / 4, 24-bit only
    void Darken(int x, int y, int w, int h, int shift);            // EcologyKit.exe 0x00404c90: clips, then DarkenClipped
    void DarkenClipped(int x, int y, int w, int h, int shift);     // EcologyKit.exe 0x00404d00: every byte >> shift
    // ScienceKit / BreedersKit only (not linked into GraveyardKit.exe):
    void DrawLine(int x1, int y1, int x2, int y2, COLORREF colour);                       // BreedersKit.exe 0x00403e80
    void DrawLine16(int x1, int y1, int x2, int y2, WORD pixel);                          // BreedersKit.exe 0x00404010
    void DrawLine24(int x1, int y1, int x2, int y2, BYTE red, BYTE green, BYTE blue);     // BreedersKit.exe 0x00404110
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
