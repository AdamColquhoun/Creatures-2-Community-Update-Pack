// Creatures2.exe pseudo random numbers: a linear congruential generator over one global seed. The game uses it for
// its random choices; the original compiler inlined it at every use, so it is an inline function here.
#pragma once
#include <windows.h>

extern DWORD g_randomSeed;  // 0x0047f0a0

// Returns a random number in [0, range).
// seed = seed * 0x19660d + 0x3c6ef35f (the well-known "Numerical Recipes" constants); the result is
// (seed >> 17) * range >> 15, i.e. the top 15 bits of the seed scaled to the range.
// LOGIC NOTE: the product is unsigned and only then cast to int, so it stays correct for ranges up to 0x10000.
inline int RandomRange(int range)
{
    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
    return (int)((g_randomSeed >> 17) * range) >> 15;
}
