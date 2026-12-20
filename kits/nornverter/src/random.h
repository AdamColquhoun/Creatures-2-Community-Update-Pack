// Creatures 2 pseudo random numbers (Creatures2.exe declaration): a linear congruential generator over one global
// seed that the original compiler inlined at every use. NornVerter's ported files include it, but none of the code
// NornVerter.exe links calls it; the seed's address is Creatures2.exe's.
#pragma once
#include <windows.h>

extern DWORD g_randomSeed;  // Creatures2.exe 0x0047f0a0

// Returns a random number in [0, range).
// LOGIC NOTE: the product is unsigned and only then cast to int, so it stays correct for ranges up to 0x10000.
// seed = seed * 0x19660d + 0x3c6ef35f; the result is (seed >> 17) * range >> 15, a number in [0, range)
inline int RandomRange(int range)
{
    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
    return (int)((g_randomSeed >> 17) * range) >> 15;
}
