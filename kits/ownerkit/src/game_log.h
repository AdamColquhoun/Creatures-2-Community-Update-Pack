// OwnerKit.exe game log (shared with ChroniclesKit.exe and the game): the directory of creature register files
// ("cr_" followed by the creature's four-character moniker). Scan lists the monikers of the files
// present, Load reads one file into a CObject (a CCreatureRegister) through a CArchive. Members are
// in src/game_log.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The game's archive of creature records: lists, loads and saves the per-creature files.
class CGameLog : public CObject {  // vtable 0x0040f9f0, CRuntimeClass 0x00414298
public:
    CString m_directory;               // +0x04 always ends in '\\' or '/' after SetDirectory
    CArray<DWORD, DWORD> m_monikers;   // +0x08 vtable 0x0040fa04, m_pData +0x0c, m_nSize +0x10,
                                       //       m_nMaxSize +0x14, m_nGrowBy +0x18
    BOOL m_scanned;                    // +0x1c Scan has filled m_monikers

    CGameLog();
    virtual ~CGameLog();
    void SetDirectory(LPCSTR directory);
    static CString __cdecl MonikerString(DWORD moniker);
    void Load(DWORD moniker, CObject* object);
    BOOL Exists(DWORD moniker);  // 0x00404c60 the creature's file can be opened (Creatures2.exe's member)
    void Scan();
    void Clear();
    int GetCount();
    DWORD GetMoniker(int index);

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    static const CRuntimeClass classCGameLog;          // 0x00414298
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00
};
VALIDATE_SIZE(CGameLog, 0x20);
VALIDATE_OFFSET(CGameLog, m_directory, 0x04);
VALIDATE_OFFSET(CGameLog, m_monikers, 0x08);
VALIDATE_OFFSET(CGameLog, m_scanned, 0x1c);
