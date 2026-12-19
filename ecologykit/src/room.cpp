// EcologyKit.exe: one room of the game world, as read from the game for the weather map. Class declaration: src/room.h.
// Its code (0x00409ed0..0x00409f06) lies between RegistryKey's and CWeatherPage's, its vtable 0x0040ea04 directly before
// CWeatherPage's class record. Compiler-generated, not reconstructed as source: 0x00409ed0 (the implicit constructor:
// stores the vtable; referenced only by CEcologySheet's eh vector constructor iterator call), 0x00409ee0 (the scalar
// deleting destructor).
#include <windows.h>
#include "room.h"

// RE_CLASS(Room)
// RE_HOOK(~Room, 0x00409f00)

// Destructor.
// 0x00409f00
// Explicit and empty: it only stores the vtable.
Room::~Room()
{
}
