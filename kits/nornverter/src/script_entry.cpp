// NornVerter.exe's copy of ScriptEntry from Creatures 2: one slot of the script table (a script's classifier and text).
// Declaration: src/macro.h (g_scripts is an array of 600: its initializer constructs 600 entries).
// Compiler-generated, not reconstructed as source: the dynamic initializer of g_scripts 0x004080f0 (`eh vector
// constructor iterator` with ScriptEntry() and the implicit destructor 0x00408170) and its atexit pair Creatures2.exe 0x00421f70 /
// Creatures2.exe 0x00421f80 (`eh vector destructor iterator`).
#include <windows.h>
#include "macro.h"

// RE_CLASS(ScriptEntry)
// RE_HOOK(ScriptEntry, 0x00408110)
// (not linked into NornVerter.exe: Clear, Creatures2.exe 0x00422680)

// An empty entry: no text (the classifier's own constructor zeroes it).
// 0x00408110
ScriptEntry::ScriptEntry()
{
    m_text = NULL;
}

