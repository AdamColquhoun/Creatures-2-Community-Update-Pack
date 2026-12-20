// GraveyardKit.exe: the game log (same code as OwnerKit.exe), i.e. the folder of creature register files
// ("cr_" followed by the creature's four-character moniker). Scan lists the monikers of the files
// present, Load reads one file into a CObject (a CCreatureRegister) through a CArchive. Members are
// in src/game_log.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CCreatureRegister;

// The game's archive of creature records: lists, loads and saves the per-creature files.
class CGameLog : public CObject {  // vtable 0x0040c9b8, CRuntimeClass 0x00410288
public:
    CString m_directory;               // +0x04 always ends in '\\' or '/' after SetDirectory
    CArray<DWORD, DWORD> m_monikers;   // +0x08 vtable 0x0040c9cc, m_pData +0x0c, m_nSize +0x10,
                                       //       m_nMaxSize +0x14, m_nGrowBy +0x18
    BOOL m_scanned;                    // +0x1c Scan has filled m_monikers

    CGameLog();
    virtual ~CGameLog();
    void SetDirectory(LPCSTR directory);
    static CString __cdecl MonikerString(DWORD moniker);
    void Load(DWORD moniker, CObject* object);
    void Save(CCreatureRegister* creature);  // 0x00404740 writes the creature's register file (Creatures2.exe's member, ported
                                             // from Creatures2.exe 0x0040db70; OwnerKit.exe does not link it)
    BOOL Exists(DWORD moniker);  // 0x00404880 the creature's file can be opened (Creatures2.exe's member)
    void Scan();
    void Clear();
    int GetCount();
    DWORD GetMoniker(int index);

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    static const CRuntimeClass classCGameLog;          // 0x00410288
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00
};
VALIDATE_SIZE(CGameLog, 0x20);
VALIDATE_OFFSET(CGameLog, m_directory, 0x04);
VALIDATE_OFFSET(CGameLog, m_monikers, 0x08);
VALIDATE_OFFSET(CGameLog, m_scanned, 0x1c);
