// Music wave: the global table of wave names used by the music scripts. Class declaration: src/music_wave.h.
// Compiler-generated, not written as source: 0x00434060 scalar deleting destructor, the inline constructor.
#include <windows.h>
#include "music_wave.h"

// RE_CLASS(MusicWave)
// RE_HOOK(FindOrAddWave, 0x00433f90)
// RE_HOOK(~MusicWave, 0x00434080)

// Returns the index of the wave called `name` in g_waves, adding a new entry at the end if there is none.
// 0x00433f90
int __cdecl FindOrAddWave(const unsigned char* name)
{
    int count = g_waves.m_nSize;
    for (int i = 0; i < count; i++) {
        MusicWave* wave = (MusicWave*)g_waves.m_pData[i];
        if (_mbscmp((const unsigned char*)(LPCSTR)wave->m_name, name) == 0) {
            return i;
        }
    }
    MusicWave* added = new MusicWave(name);
    g_waves.SetAtGrow(g_waves.m_nSize, added);
    return count;  // the new wave's index
}

// Empty body; the base class frees the name.
// 0x00434080
MusicWave::~MusicWave()
{
}
