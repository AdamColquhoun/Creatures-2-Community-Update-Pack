// ChroniclesKit.exe .s16 sprite file: loads all the images of one Creatures sprite file (used for the
// kit's pictures and creature portraits). Byte-identical to Hatchery.exe. Members are in src/sprite_file.cpp.
#pragma once
#include "mfc_min.h"
#include "layout_check.h"
#include "sprite.h"

// No vtable of its own: the owner constructs it inline by constructing the CArray member
// (vtable 0x0040c3b4, data/size/max/grow zeroed), i.e. the implicit constructor.
struct SpriteFile {  // no vtable (the store at +0x00 is the CArray member's)
    CArray<Sprite*, Sprite*> images;  // +0x00 vtable 0x0040c3b4

    ~SpriteFile();
    void Clear();
    void Load(LPCSTR path);
};
VALIDATE_SIZE(SpriteFile, 0x14);
VALIDATE_OFFSET(SpriteFile, images, 0x0);
