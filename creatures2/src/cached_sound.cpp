// Cached sound: one entry of the sound manager's cache of loaded sound effects. Class declaration:
// src/cached_sound.h. Compiler-generated, not written as source: 0x00458380 scalar deleting destructor (calls the
// destructor, then operator delete when bit 0 of its flag is set).
#include <windows.h>
#include "cached_sound.h"

// RE_CLASS(CachedSound)
// RE_HOOK(CachedSound, 0x00458360)
// RE_HOOK(~CachedSound, 0x004583a0)

// Creates an empty entry with no sample data.
// 0x00458360
CachedSound::CachedSound()
{
    m_value04 = 0;
    m_value0c = 0;
    m_value08 = 0;
    m_value10 = 0;
    m_data = NULL;
}

// Frees m_data if still set.
// LOGIC NOTE: m_data really holds a DirectSound buffer, which operator delete must not free; this is safe only
// because SoundManager::ReleaseCached releases the buffer and clears m_data before deleting the entry.
// 0x004583a0
CachedSound::~CachedSound()
{
    if (m_data != NULL) {
        operator delete(m_data);
    }
}
