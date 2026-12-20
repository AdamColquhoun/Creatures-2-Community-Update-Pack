// Creatures2.exe half-life helpers.
//
// Chemicals in a creature decay over time, and each chemical (and each organ reaction) has a "half-life" byte saying
// how fast. Rather than doing exact exponential decay every tick, the game splits the 0..255 half-life into 32 steps.
// Each step has a scale factor (16.16 fixed point) and a tick mask: the factor is applied only on ticks whose low bits
// are all set in the mask, so long half-lives are applied rarely, short ones every tick. Shared by the chemical decay
// (CBiochemistry::Update), the organ reactions (COrgan::React) and the brain. Declarations: src/biochemistry.h.
#include <windows.h>
#include <stdlib.h>
#include "biochemistry.h"

// RE_HOOK(ApplyHalfLife, 0x004307e0)
// RE_HOOK(RelaxTowards, 0x00430830)

// 0x00472090: the factor (16.16 fixed point) of each half-life step, by halfLife >> 3
// Step 0 (half-life 0..7) wipes the value at once; step 31 (248..255) leaves it all but unchanged (0xffff).
static const DWORD g_halfLifeFactors[32] = {
    0x0000, 0x32a5, 0x71dd, 0xaabb, 0xd110, 0xe758, 0xf35c, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999,
    0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xffff};
// 0x00472110: the ticks a step applies on (tick & mask == mask), by halfLife >> 3
// Steps 0..7 apply every tick; from step 8 on each step halves how often the factor is applied.
static const DWORD g_halfLifeMasks[32] = {
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff, 0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff};

// Decays *value by one half-life step if this tick is one the step applies on, and returns the (possibly new) value.
// LOGIC NOTE: the tick test uses the caller's tick as given. COrgan::React passes only a byte tick, so for half-lives
// of 128 and above (masks 0x1ff and up) the test can never pass there; see COrgan::React.
// 0x004307e0
BYTE __cdecl ApplyHalfLife(BYTE* value, BYTE halfLife, UINT tick)
{
    BYTE step = halfLife >> 3;
    if ((g_halfLifeMasks[step] & tick) == g_halfLifeMasks[step]) {
        *value = (BYTE)((g_halfLifeFactors[step] * *value) >> 16);
        return *value;
    }
    return *value;
}

// Returns *value moved part of the way back towards a resting value `rest`, at the speed `rate` (same step tables as
// above). Unlike ApplyHalfLife it does not write *value; the caller stores the result.
// 0x00430830
BYTE __cdecl RelaxTowards(BYTE* value, BYTE rate, BYTE rest, UINT tick)
{
    BYTE step = rate >> 3;
    if ((g_halfLifeMasks[step] & tick) != g_halfLifeMasks[step]) {
        return *value;
    }
    int distance = *value - rest;
    UINT scaled = (UINT)abs(distance) * g_halfLifeFactors[step];  // the remaining distance, 16.16
    if (rest < *value) {
        return (BYTE)((scaled >> 16) + rest);
    }
    return (BYTE)(rest - (scaled >> 16));
}
