// Music wave (Creatures2.exe declaration): the name of one wave used by the music scripts (a CString at +4); the
// program keeps one per wave name in the global array g_waves. The constructor is inline (expanded in FindOrAddWave).
// Members are in src/music_wave.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "music_named_item.h"
#include "layout_check.h"

class MusicWave : public MusicNamedItem {  // vtable Creatures2.exe 0x00464800
public:
    explicit MusicWave(const unsigned char* name) : MusicNamedItem((const char*)name) {}  // inline

    virtual ~MusicWave();  // vtable +0x04 (scalar deleting Creatures2.exe 0x00434060), body Creatures2.exe 0x00434080
};
VALIDATE_SIZE(MusicWave, 0x08);

extern CPtrArray g_waves;  // Creatures2.exe 0x0047fe08 the MusicWave objects (m_pData Creatures2.exe 0x0047fe0c, m_nSize Creatures2.exe 0x0047fe10)

int __cdecl FindOrAddWave(const unsigned char* name);  // Creatures2.exe 0x00433f90
