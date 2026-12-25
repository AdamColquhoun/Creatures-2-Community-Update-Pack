// Macro module of Creatures2.exe, part 2: the list of running macros (g_macros) and the script table (g_scripts).
// Every object kind has CAOS scripts for its events; a script is keyed by a classifier (family, genus, species, event).
// When an event fires (src/macro.cpp FireScript) the matching script is run by a Macro. This file holds the free
// functions that install, find, remove, save and load scripts, and that run or release the live macros each tick.
// Declarations: src/macro.h. Macro's members are in src/macro.cpp.
// Compiler-generated, not reconstructed as source: 0x00421e50, the dynamic initializer of a pair of -1 globals
// (0x0047f068 / 0x0047f06c).
#include <windows.h>
#include <string.h>
#include "macro.h"
#include "object.h"

// RE_HOOK(operator>>, 0x00421f00)
// RE_HOOK(RunMacros, 0x004225a0)
// RE_HOOK(ReleaseMacrosAndScripts, 0x00422620)
// RE_HOOK(ReleaseMacrosOf, 0x004226e0)
// RE_HOOK(FindScript, 0x00422e30)
// RE_HOOK(InstallScript, 0x00422ed0)
// RE_HOOK(RemoveScript, 0x00423010)
// RE_HOOK(SaveScripts, 0x004230e0)
// RE_HOOK(SaveScripts, 0x00423200)
// RE_HOOK(LoadScripts, 0x004232b0)
// RE_HOOK(ForgetInMacros, 0x0042d6d0)

static const int kMaxMacros = (int)(sizeof(g_macros) / sizeof(g_macros[0]));     // 320
static const int kMaxScripts = (int)(sizeof(g_scripts) / sizeof(g_scripts[0]));  // 1000
static const UINT kScriptTableFullMessage = 0xef34;  // string resource: the script table is full

// Loads a Macro pointer from an archive (MFC's extraction operator for a serial class).
// 0x00421f00
CArchive& __stdcall operator>>(CArchive& ar, Macro*& pOb)
{
    pOb = (Macro*)ar.ReadObject(RUNTIME_CLASS(Macro));
    return ar;
}

// Called once per game tick: runs every live macro for one time slice, then packs the list so the live entries
// come first.
// LOGIC NOTE: a macro that finishes unlinks itself during Execute and leaves a NULL hole; the second loop moves
// later macros down into such holes, keeping their order.
// 0x004225a0
void __cdecl RunMacros()
{
    for (Macro** p = g_macros; p < g_macros + kMaxMacros; p++) {
        if (*p != NULL) {
            (*p)->Execute();
        }
    }
    // close up the list: a free entry takes the next live macro after it
    int from = 0;
    for (Macro** to = g_macros; to < g_macros + kMaxMacros; to++, from++) {
        if (*to == NULL) {
            while (from < kMaxMacros && g_macros[from] == NULL) {
                from++;
            }
            if (from < kMaxMacros) {
                *to = g_macros[from];
                g_macros[from] = NULL;
            }
        }
    }
}

// Used when a world is closed: releases (deletes) every live macro and empties the script table.
// 0x00422620
void __cdecl ReleaseMacrosAndScripts()
{
    for (Macro** p = g_macros; p < g_macros + 320; p++) {
        if (*p != NULL) {
            (*p)->Release();
        }
    }
    for (int i = 0; i < g_scriptCount; i++) {
        g_scripts[i].Clear();
    }
    g_scriptCount = 0;
}

// Releases the deletable macros whose owner is `object` (used when an object is removed).
// LOGIC NOTE: Release clears the list entry; i-- looks at the same index again, which is now NULL, so nothing is
// skipped.
// 0x004226e0
void __cdecl ReleaseMacrosOf(Object* object)
{
    for (int i = 0; i < 320; i++) {
        Macro* macro = g_macros[i];
        if (macro != NULL && (Object*)macro->m_target == object && macro->m_deleteFlag != 0) {
            macro->Release();
            i--;
        }
    }
}

// Returns the script text for an exact classifier match, else NULL (no wildcard matching here).
// 0x00422e30
char* __cdecl FindScript(CClassifier classifier)
{
    for (int i = 0; i < g_scriptCount; i++) {
        if (g_scripts[i].m_classifier.IsEqual(classifier)) {
            return g_scripts[i].m_text;
        }
    }
    return NULL;
}

// Installs a copy of a script: replaces the text of an existing entry for the same classifier, or appends a new
// entry. When all 1000 entries are taken a "script table full" box is shown and the script is dropped.
// 0x00422ed0
void __cdecl InstallScript(CClassifier classifier, const char* text)
{
    if (text == NULL) {
        text = "";
    }
    int i;
    for (i = 0; i < g_scriptCount; i++) {
        if (g_scripts[i].m_classifier.IsEqual(classifier)) {
            break;
        }
    }
    if (i < g_scriptCount) {
        operator delete(g_scripts[i].m_text);
        g_scripts[i].m_text = NULL;
    } else {
        if (g_scriptCount >= kMaxScripts) {
            CString message;
            message.LoadString(kScriptTableFullMessage);
            AfxMessageBox(message, 0, 0);
            return;
        }
        g_scriptCount++;
    }
    g_scripts[i].m_classifier.Assign(classifier);
    size_t len = strlen(text);
    g_scripts[i].m_text = (char*)operator new(len + 1);
    memcpy(g_scripts[i].m_text, text, len + 1);
}

// Removes the script for a classifier and moves the later entries down one place.
// 0x00423010
void __cdecl RemoveScript(CClassifier classifier)
{
    for (int i = 0; i < g_scriptCount; i++) {
        if (g_scripts[i].m_classifier.IsEqual(classifier)) {
            operator delete(g_scripts[i].m_text);
            for (int k = i + 1; k < g_scriptCount; k++) {
                g_scripts[k - 1].m_classifier.Assign(g_scripts[k].m_classifier);
                g_scripts[k - 1].m_text = g_scripts[k].m_text;
            }
            g_scriptCount--;
            g_scripts[g_scriptCount].m_text = NULL;
            g_scripts[g_scriptCount].m_classifier.Assign(CClassifier(0, 0, 0, 0));
            return;
        }
    }
}

// family, genus and species of a classifier (the event left out)
// RECONSTRUCTION NOTE: a helper of the reconstruction; the original repeats this expression inline.
static inline DWORD ScriptKind(const CClassifier& classifier)
{
    return ((DWORD)classifier.m_ids << 16) | (classifier.m_codes >> 16);
}

// Saves the scripts of one object kind (all events of a family / genus / species), e.g. when exporting an object.
// 0x004230e0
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

// Saves the whole script table into a world file.
// 0x00423200
void __cdecl SaveScripts(CArchive& ar)
{
    ar << g_scriptCount;
    for (int i = 0; i < g_scriptCount; i++) {
        g_scripts[i].m_classifier.Serialize(ar);
        ar << CString(g_scripts[i].m_text);
    }
}

// Loads scripts from an archive and installs each one. Old files store the classifier as one packed DWORD instead
// of a serialised CClassifier.
// 0x004232b0
void __cdecl LoadScripts(CArchive& ar, BOOL oldFormat)
{
    CClassifier classifier;
    CString text;
    int count;
    ar >> count;
    for (; count > 0; count--) {
        if (!oldFormat) {
            classifier.Serialize(ar);
        } else {
            DWORD packed;
            ar >> packed;
            classifier.Assign(CClassifier(packed));
        }
        ar >> text;
        InstallScript(classifier, text);
    }
}

// Clears every reference to `object` held by any live macro (the object is about to be deleted).
// 0x0042d6d0
void __cdecl ForgetInMacros(Object* object)
{
    for (Macro** p = g_macros; p < g_macros + 320; p++) {
        if (*p != NULL) {
            (*p)->Forget(object);
        }
    }
}
