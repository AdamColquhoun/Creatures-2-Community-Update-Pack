// NornVerter.exe's copy of the Creatures2.exe chemical: one of the 256 chemical slots of a creature's biochemistry (its
// concentration and its half-life). Struct declaration: src/biochemistry.h.
#include <windows.h>
#include "biochemistry.h"

// RE_CLASS(Chemical)
// RE_HOOK(Chemical, 0x0040d8f0)

// Starts a chemical empty and with no half-life (called 256 times by CBiochemistry's vector constructor).
// 0x0040d8f0
Chemical::Chemical()
{
    concentration = 0;
    halfLife = 0;
}
