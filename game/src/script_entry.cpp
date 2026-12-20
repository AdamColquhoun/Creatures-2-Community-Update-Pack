// Script table entry for Creatures2.exe. Every object kind has scripts (CAOS macros) for its events: one entry pairs
// a classifier (family, genus, species, event) with the script text. The table g_scripts holds up to 1000 entries.
// Declaration: src/macro.h; the table functions are in src/macro_scripts.cpp.
// Compiler-generated, not reconstructed as source: the dynamic initializer of g_scripts 0x00421f30 (`eh vector
// constructor iterator` with ScriptEntry() and the implicit destructor 0x00421fb0) and its atexit pair 0x00421f70 /
// 0x00421f80 (`eh vector destructor iterator`).
#include <windows.h>
#include "macro.h"

// RE_CLASS(ScriptEntry)
// RE_HOOK(ScriptEntry, 0x00421f50)
// RE_HOOK(Clear, 0x00422680)

// An empty entry: no text (the classifier's own constructor zeroes it).
// 0x00421f50
ScriptEntry::ScriptEntry()
{
    m_text = NULL;
}

// Frees the script text and resets the classifier to all zero, so the entry matches nothing.
// 0x00422680
void ScriptEntry::Clear()
{
    operator delete(m_text);
    m_text = NULL;
    m_classifier.Assign(CClassifier());
}
