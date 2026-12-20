// Creatures2.exe game log: the record the game keeps of every creature that has lived in the world, so that
// family trees and life histories survive the creatures themselves (the creature code looks up a creature's
// parents' names here, for example). It is owned by the document (SFCDoc::m_log).
// It is the directory of creature register files ("cr_" followed by the
// creature's four-character moniker). The game writes a creature's register with Save, reads one with Load
// and keeps a text log of the creature events. The layout is the one of the kits' CGameLog. Members are in
// src/game_log.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"
#include "creature_register.h"

// One world's creature records and history log.
class CGameLog : public PersistentObject {  // vtable 0x0046387c, CRuntimeClass 0x004709d8
public:
    CString m_directory;               // +0x04 always ends in '\\' or '/' after SetDirectory
    // m_monikers and m_scanned are not used by the members in game_log.cpp; they appear to belong to a list of the
    // recorded creatures that other code fills
    CArray<DWORD, DWORD> m_monikers;   // +0x08 vtable 0x00463894, m_pData +0x0c, m_nSize +0x10,
                                       //       m_nMaxSize +0x14, m_nGrowBy +0x18
    BOOL m_scanned;                    // +0x1c

    CGameLog();
    virtual ~CGameLog();
    void SetDirectory(LPCSTR directory);                 // 0x0040d8f0
    static CString __cdecl MonikerString(DWORD moniker); // 0x0040d9b0
    void Load(DWORD moniker, CObject* object);           // 0x0040da50
    void Save(CCreatureRegister* creature);              // 0x0040db70: file of creature->m_value04 (the moniker)
    BOOL Exists(DWORD moniker);                          // 0x0040dcb0: the creature's file can be opened
    // 0x0040e0d0: appends the line "<moniker>|<time>|<text>|\n" to the file "GameLog" in m_directory
    void AppendLine(DWORD moniker, LPCSTR text);
    void SaveBorn(CCreatureRegister* creature);          // 0x0040dee0: Save(creature) and the "B" line
    void SaveImported(CCreatureRegister* creature);      // 0x0040df10: Save(creature) and the "I" line
    // 0x0040df40: reads the stored record of the creature, saves the new one and logs what changed: "N<name>", "E" (exported),
    // "D" (died), "A<life stage>"
    void Update(CCreatureRegister* creature);

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCGameLog;          // 0x004709d8 (its _GetBaseClass is 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00
};
VALIDATE_SIZE(CGameLog, 0x20);
VALIDATE_OFFSET(CGameLog, m_directory, 0x04);
VALIDATE_OFFSET(CGameLog, m_monikers, 0x08);
VALIDATE_OFFSET(CGameLog, m_scanned, 0x1c);
