// Definitions of the global variables NornVerter.exe's code shares between source files.
//
// ADDED FOR LINKING (not reconstructed code): each is declared, with its meaning, in the header named beside it;
// the original addresses are in the comments, and the starting values are the original's. See docs/BUILDING.md.
#include <windows.h>
#include "creature.h"
#include "macro.h"
#include "object.h"
#include "weather_effect.h"

const BYTE g_roomTypeSenses[4] = {0xbe, 0xe0, 0x00, 0xff};  // 0x00416c90 creature.h
DWORD g_nextHandle = 1;                                      // 0x0041aa50 object.h
ScriptEntry g_scripts[600];                                  // 0x0041b5b0 macro.h
int g_scriptCount;                                           // 0x0041e9a4 macro.h
Object* g_macroInitial204;                                   // 0x0041e9a8 macro.h
CObjectMap g_objects;                                        // 0x0041f568 object.h
UINT g_killCount;                                            // 0x0041f590 object.h
BYTE g_handlesDirty;                                         // 0x0041f594 object.h
int g_value482ce4;                                           // 0x0042080c weather_effect.h
