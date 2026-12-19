// NornVerter.exe's copy of the Creatures2.exe half-life helper. Chemicals and organ reactions decay by a "half-life"
// byte; rather than exact exponential decay the game splits 0..255 into 32 steps, each with a 16.16 scale factor and a
// tick mask (the factor applies only on ticks whose low bits are all set), so long half-lives apply rarely. In
// NornVerter.exe only COrgan::React calls it. Declaration: src/biochemistry.h.
#include <windows.h>
#include <stdlib.h>
#include "biochemistry.h"

// RE_HOOK(ApplyHalfLife, 0x00408b60)
// (not linked into NornVerter.exe: RelaxTowards, Creatures2.exe 0x00430830)

// Step 0 (half-life 0..7) wipes the value at once; step 31 (248..255) leaves it all but unchanged (0xffff).
// 0x0041a818: the factor (16.16 fixed point) of each half-life step, by halfLife >> 3
static const DWORD g_halfLifeFactors[32] = {
    0x0000, 0x32a5, 0x71dd, 0xaabb, 0xd110, 0xe758, 0xf35c, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999,
    0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xffff};
// Steps 0..7 apply every tick; from step 8 on each step halves how often the factor is applied.
// 0x0041a898: the ticks a step applies on (tick & mask == mask), by halfLife >> 3
static const DWORD g_halfLifeMasks[32] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff, 0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff};

// Decays *value by one half-life step if this tick is one the step applies on, and returns the (possibly new) value.
// 0x00408b60
BYTE __cdecl ApplyHalfLife(BYTE* value, BYTE halfLife, UINT tick)
{
    BYTE step = halfLife >> 3;
    if ((g_halfLifeMasks[step] & tick) == g_halfLifeMasks[step]) {
        *value = (BYTE)((g_halfLifeFactors[step] * *value) >> 16);
        return *value;
    }
    return *value;
}

