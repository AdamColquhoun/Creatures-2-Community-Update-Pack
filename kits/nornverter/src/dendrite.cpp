// NornVerter.exe's copy of the Creatures2.exe dendrite: one connection between two neurons of a creature's brain.
// Declaration: src/brain.h. NornVerter.exe links only its constructor (CBrain::Serialize's vector new of a lobe's
// dendrites calls it); Init / Set of Creatures2.exe are not in it.
#include <windows.h>
#include "brain.h"

// RE_CLASS(Dendrite)
// RE_HOOK(Dendrite, 0x00402840)

// Empty constructor: a loaded dendrite gets all its fields from the file (CBrain::Serialize).
// 0x00402840
Dendrite::Dendrite()
{
}
