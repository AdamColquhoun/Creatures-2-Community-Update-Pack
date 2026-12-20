// NornVerter.exe's version of the Creatures2.exe macro: one running CAOS script and its interpreter state, a 0x23c
// byte saved object
// (Creatures2.exe's is 0x240: NornVerter.exe's has no m_field23c). NornVerter.exe only builds, saves, loads and frees
// macros (no macro list, no interpreter); the script table is read past when loading. Members are in src/macro.cpp,
// the script functions in src/macro_scripts.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "classifier.h"

class Object;

struct ScriptEntry {             // 0x14 bytes, members in src/script_entry.cpp
    char* m_text;                // +0x00 the macro source (operator new)
    CClassifier m_classifier;    // +0x04 the object kind and event it runs for
    DWORD m_field10;             // +0x10

    ScriptEntry();               // 0x00408110 no text, an all zero classifier
};
extern ScriptEntry g_scripts[600];   // 0x0041b5b0 the loaded scripts (600 here, 1000 in Creatures2.exe)
extern int g_scriptCount;            // 0x0041e9a4 number of entries in use
// Writes the scripts of one object kind.
// 0x00408780 the count and entries of the scripts whose family, genus and species are those of classifier (any event)
void __cdecl SaveScripts(CArchive& ar, CClassifier classifier);
// Skips a saved script list.
// 0x004088a0 the saved scripts read past (NornVerter.exe installs none; Creatures2.exe 0x004232b0 InstallScript's them); the old
// format has a packed DWORD classifier
void __cdecl LoadScripts(CArchive& ar, BOOL oldFormat);

extern Object* g_macroInitial204;  // 0x0041e9a8 initial value of m_field204 (Creatures2.exe 0x0047f078)

class Macro : public CObject {  // vtable 0x00416648 (GetRuntimeClass, destructor, Serialize, AssertValid, Dump), CRuntimeClass 0x0041a7d8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00408050
    static const CRuntimeClass classMacro;            // 0x0041a7d8 (schema 0x80000002; its _GetBaseClass returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004080b0

    enum { NUM_WORDS = 20, NUM_SLOTS = 100, BUFFER_SLACK = 4 };  // the saved words of m_words, the slots, the bytes past m_field14

    DWORD m_deleteFlag;     // +0x04
    DWORD m_field08;        // +0x08
    char* m_buffer;         // +0x0c  the script (freed by the destructor); m_field14 + 4 bytes when loaded
    char* m_field10;        // +0x10  the read position in m_buffer
    DWORD m_field14;        // +0x14  capacity of m_buffer
    DWORD m_words[NUM_WORDS];  // +0x18 (Creatures2.exe's m_gap18: 0x50 bytes)
    DWORD* m_cursor;        // +0x68  points into m_words
    DWORD m_slots[NUM_SLOTS];  // +0x6c
    Object* m_target;       // +0x1fc saved as an object
    Object* m_field200;     // +0x200 the object that sent the event; saved as an object
    Object* m_field204;     // +0x204 g_macroInitial204 when constructed; saved as an object
    Object* m_field208;     // +0x208 saved as an object
    Object* m_field20c;     // +0x20c saved as an object
    DWORD m_field210;       // +0x210
    DWORD m_field214;       // +0x214
    char* m_field218;       // +0x218 a position in m_buffer (saved as its offset)
    DWORD m_field21c;       // +0x21c
    char* m_field220;       // +0x220 (untouched by NornVerter.exe)
    DWORD m_field224;       // +0x224 (untouched)
    DWORD m_field228;       // +0x228 (untouched; Creatures2.exe saves it)
    DWORD m_field22c;       // +0x22c
    DWORD m_field230;       // +0x230
    DWORD m_field234;       // +0x234 (untouched)
    BYTE m_field238;        // +0x238

    Macro();                                          // 0x004086d0
    virtual ~Macro();                                 // vtable +0x04 (scalar deleting 0x00408710), body 0x00408730
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x00408180
};
VALIDATE_SIZE(Macro, 0x23c);
VALIDATE_OFFSET(Macro, m_deleteFlag, 0x04);
VALIDATE_OFFSET(Macro, m_buffer, 0x0c);
VALIDATE_OFFSET(Macro, m_field14, 0x14);
VALIDATE_OFFSET(Macro, m_words, 0x18);
VALIDATE_OFFSET(Macro, m_cursor, 0x68);
VALIDATE_OFFSET(Macro, m_slots, 0x6c);
VALIDATE_OFFSET(Macro, m_target, 0x1fc);
VALIDATE_OFFSET(Macro, m_field204, 0x204);
VALIDATE_OFFSET(Macro, m_field208, 0x208);
VALIDATE_OFFSET(Macro, m_field20c, 0x20c);
VALIDATE_OFFSET(Macro, m_field218, 0x218);
VALIDATE_OFFSET(Macro, m_field22c, 0x22c);
VALIDATE_OFFSET(Macro, m_field230, 0x230);
VALIDATE_OFFSET(Macro, m_field238, 0x238);
