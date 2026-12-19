// NornVerter.exe's copy of the Creatures2.exe macro module: the script table (g_scripts) of CAOS scripts attached to
// object classes. NornVerter.exe links only the two functions that write and skip a saved script list. Declarations:
// src/macro.h; Macro's members are in src/macro.cpp.
// Compiler-generated, not reconstructed as source: Creatures2.exe 0x00421e50, the dynamic initializer of a pair of -1 globals
// (Creatures2.exe 0x0047f068 / Creatures2.exe 0x0047f06c).
#include <windows.h>
#include <string.h>
#include "macro.h"
#include "object.h"

// (not linked into NornVerter.exe: operator>>, Creatures2.exe 0x00421f00)
// (not linked into NornVerter.exe: RunMacros, Creatures2.exe 0x004225a0)
// (not linked into NornVerter.exe: ReleaseMacrosAndScripts, Creatures2.exe 0x00422620)
// (not linked into NornVerter.exe: ReleaseMacrosOf, Creatures2.exe 0x004226e0)
// (not linked into NornVerter.exe: FindScript, Creatures2.exe 0x00422e30)
// (not linked into NornVerter.exe: InstallScript, Creatures2.exe 0x00422ed0)
// (not linked into NornVerter.exe: RemoveScript, Creatures2.exe 0x00423010)
// RE_HOOK(SaveScripts, 0x00408780)
// (not linked into NornVerter.exe: SaveScripts, Creatures2.exe 0x00423200)
// RE_HOOK(LoadScripts, 0x004088a0)
// (not linked into NornVerter.exe: ForgetInMacros, Creatures2.exe 0x0042d6d0)


// family, genus and species of a classifier (the event left out)
static inline DWORD ScriptKind(const CClassifier& classifier)
{
    return ((DWORD)classifier.m_ids << 16) | (classifier.m_codes >> 16);
}

// Writes every installed script whose family, genus and species match `classifier` (count first, then each
// classifier and text).
// 0x00408780
void __cdecl SaveScripts(CArchive& ar, CClassifier classifier)
{
    int count = 0;
    for (int i = 0; i < g_scriptCount; i++) {
        if (ScriptKind(g_scripts[i].m_classifier) == ScriptKind(classifier)) {
            count++;
        }
    }
    ar << count;
    for (int i = 0; i < g_scriptCount; i++) {
        if (ScriptKind(g_scripts[i].m_classifier) == ScriptKind(classifier)) {
            g_scripts[i].m_classifier.Serialize(ar);
            ar << CString(g_scripts[i].m_text);
        }
    }
}

// Reads a saved script list and discards it. oldFormat files store each classifier as one packed DWORD.
// 0x004088a0
// NornVerter.exe reads past the saved scripts (each classifier and text) without installing them (Creatures2.exe
// InstallScript's each one)
void __cdecl LoadScripts(CArchive& ar, BOOL oldFormat)
{
    CClassifier classifier;
    CString text;
    int count;
    ar >> count;
    for (int i = 0; i < count; i++) {
        if (!oldFormat) {
            classifier.Serialize(ar);
        } else {
            DWORD packed;
            ar >> packed;
            classifier.Assign(CClassifier(packed));
        }
        ar >> text;
    }
}
