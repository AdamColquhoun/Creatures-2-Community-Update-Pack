// NornVerter.exe's copy of the Creatures2.exe emitter: an organ gene that releases a chemical when a locus (a body
// value such as a drive) passes a threshold. Struct declaration: src/organ.h.
#include <windows.h>
#include "organ.h"

// RE_CLASS(Emitter)
// RE_HOOK(Emitter, 0x004071b0)

// Clears every field; the genome or a loaded file fills them in later.
// 0x004071b0
Emitter::Emitter()
{
    flags = 0;
    rate = 0;
    threshold = 0;
    chemical = 0;
    gain = 0;
    locusAddress = NULL;
}
