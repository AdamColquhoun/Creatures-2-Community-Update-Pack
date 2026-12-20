// Music wave: the name of one wave (sound sample) used by the music scripts. The program keeps one per distinct
// name in the global array g_waves, so scripts refer to waves by index. The constructor is inline (expanded in
// FindOrAddWave). Members are in src/music_wave.cpp.
#pragma once
#include "music_named_item.h"
#include "layout_check.h"

class MusicWave : public MusicNamedItem {  // vtable 0x00464800
public:
    explicit MusicWave(const unsigned char* name) : MusicNamedItem((const char*)name) {}  // inline

    virtual ~MusicWave();  // vtable +0x04 (scalar deleting 0x00434060), body 0x00434080
};
VALIDATE_SIZE(MusicWave, 0x08);

extern CPtrArray g_waves;  // 0x0047fe08 the MusicWave objects (m_pData 0x0047fe0c, m_nSize 0x0047fe10)

int __cdecl FindOrAddWave(const unsigned char* name);  // 0x00433f90
