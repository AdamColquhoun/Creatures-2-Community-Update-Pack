// GraveyardKit.exe: one image of a Creatures .s16 sprite file (shared kit code, same as Hatchery.exe; this copy came
// from InjectorKit.exe). Here it holds the gravestone photos. Members are in src/sprite.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"
#include "dib.h"

// One 16-bit picture with an optional transparency mask, drawable into a Dib.
class Sprite {
public:
    WORD* pixels;  // +0x00 width * height 16-bit pixels
    BYTE* mask;    // +0x04 width * height bytes: 0 = transparent, 0xff = opaque
    int width;     // +0x08
    int height;    // +0x0c
    BOOL rgb565;   // +0x10 S16 header flag bit 0: TRUE = RGB565, FALSE = RGB555

    // No out-of-line constructor exists; OwnerKit.exe 0x0040b910 zeroes pixels/mask right after
    // operator new(0x14), i.e. this inline constructor.
    Sprite() : pixels(NULL), mask(NULL), width(0), height(0), rgb565(FALSE) {}
    ~Sprite();
    void Create(const WORD* srcPixels, int srcWidth, int srcHeight, BOOL srcRgb565, BOOL buildMask);
    void Load(LPCSTR path, int index, BOOL buildMask);  // OwnerKit.exe 0x0040b240: one image of a .s16 file
    bool IsOpaque(int x, int y);
    void BuildMask(WORD transparent);
    static void InitColourTables();
    static void __stdcall ClipToDib(const Dib* dib, int* x, int* y, int* srcX, int* srcY, int* w, int* h);
    void DrawBlended(const Dib* dib, int x, int y, BYTE alpha);
    void DrawOpaque(const Dib* dib, int x, int y);
    void Draw(const Dib* dib, int x, int y);
};
VALIDATE_SIZE(Sprite, 0x14);
VALIDATE_OFFSET(Sprite, pixels, 0x0);
VALIDATE_OFFSET(Sprite, mask, 0x4);
VALIDATE_OFFSET(Sprite, width, 0x8);
VALIDATE_OFFSET(Sprite, height, 0xc);
VALIDATE_OFFSET(Sprite, rgb565, 0x10);
