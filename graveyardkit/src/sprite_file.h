// GraveyardKit.exe: a Creatures .s16 sprite file, i.e. a list of images (shared kit code, same as Hatchery.exe;
// this copy came from OwnerKit.exe). Here it holds a creature's photo album.
// Members are in src/sprite_file.cpp.
#pragma once
#include "mfc_min.h"
#include "layout_check.h"
#include "sprite.h"

// No vtable of its own: the owner constructs it inline by constructing the CArray member
// (vtable 0x0040ccb4, data/size/max/grow zeroed), i.e. the implicit constructor.
// All the images of one .s16 file.
struct SpriteFile {  // no vtable (the store at +0x00 is the CArray member's)
    CArray<Sprite*, Sprite*> images;  // +0x00 vtable 0x0040ccb4

    ~SpriteFile();
    void Clear();
    void RemoveAt(int index);   // OwnerKit.exe 0x0040b8b0: deletes one image
    void Load(LPCSTR path);
    void Save(LPCSTR path);     // OwnerKit.exe 0x0040bd00: writes the images as a .s16 file
};
VALIDATE_SIZE(SpriteFile, 0x14);
VALIDATE_OFFSET(SpriteFile, images, 0x0);
