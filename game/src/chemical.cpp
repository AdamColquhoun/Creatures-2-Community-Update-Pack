// Creatures2.exe chemical: one of the 256 chemical slots of a creature's biochemistry (its concentration and its
// half-life). Struct declaration: src/biochemistry.h. The decay itself is in src/half_life.cpp.
#include <windows.h>
#include "biochemistry.h"

// RE_CLASS(Chemical)
// RE_HOOK(Chemical, 0x00444910)

// Starts a chemical empty and with no half-life. Called 256 times by CBiochemistry's vector constructor; the genome
// fills in the real half-lives later (CBiochemistry::ExpressGenes).
// 0x00444910
Chemical::Chemical()
{
    concentration = 0;
    halfLife = 0;
}
