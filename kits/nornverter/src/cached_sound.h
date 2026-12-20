// NornVerter.exe's copy of the Creatures2.exe cached sound declaration: a 24 byte entry of the game's sound cache,
// plain CObject-derived (no runtime class, no serialization). Addresses are Creatures2.exe's; the members are in its
// src/cached_sound.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CachedSound : public CObject {  // vtable Creatures2.exe 0x00466c1c (slot 0 is CObject's GetRuntimeClass)
public:
    int m_value04;      // +0x04  0 when constructed
    int m_value08;      // +0x08  0 when constructed
    int m_value0c;      // +0x0c  0 when constructed
    int m_value10;      // +0x10  0 when constructed
    BYTE* m_data;       // +0x14  buffer owned by the entry, freed by the destructor

    CachedSound();                                    // Creatures2.exe 0x00458360
    virtual ~CachedSound();                           // Creatures2.exe 0x004583a0 (scalar deleting destructor Creatures2.exe 0x00458380), owns the vtable
};
VALIDATE_SIZE(CachedSound, 0x18);
VALIDATE_OFFSET(CachedSound, m_value04, 0x04);
VALIDATE_OFFSET(CachedSound, m_data, 0x14);
