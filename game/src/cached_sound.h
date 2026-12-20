// Cached sound: one entry of the sound manager's cache of loaded sounds (24 bytes). It holds a DirectSound buffer
// already filled with the sound's samples, so the sound need not be reloaded from disk each time it plays. Plain
// CObject-derived, with no runtime class and no serialization. Used by src/sound_manager.cpp; members are in
// src/cached_sound.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CachedSound : public CObject {  // vtable 0x00466c1c (slot 0 is CObject's GetRuntimeClass)
public:
    int m_value04;      // +0x04  0 when constructed; the sound id
    int m_value08;      // +0x08  0 when constructed; last-use stamp (least recently used entries are evicted first)
    int m_value0c;      // +0x0c  0 when constructed; size of the sample data in bytes
    int m_value10;      // +0x10  0 when constructed; number of duplicate buffers of it now playing
    BYTE* m_data;       // +0x14  the entry's DirectSound buffer (a DsBuffer*); SoundManager::ReleaseCached releases and clears it

    CachedSound();                                    // 0x00458360
    virtual ~CachedSound();                           // 0x004583a0 (scalar deleting destructor 0x00458380), owns the vtable
};
VALIDATE_SIZE(CachedSound, 0x18);
VALIDATE_OFFSET(CachedSound, m_value04, 0x04);
VALIDATE_OFFSET(CachedSound, m_data, 0x14);
