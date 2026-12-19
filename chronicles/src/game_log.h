// ChroniclesKit.exe game log: the folder of creature register files that the game writes for the
// Chronicles kit, one per creature ("cr_" followed by the creature's four-character moniker). Scan lists
// the monikers of the files present, Load reads one file into a CObject (a CCreatureRegister) through a
// CArchive. Members are in src/game_log.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CGameLog : public CObject {  // vtable 0x0040ba90, CRuntimeClass 0x0040f2d0
public:
    CString m_directory;               // +0x04 always ends in '\\' or '/' after SetDirectory
    CArray<DWORD, DWORD> m_monikers;   // +0x08 vtable 0x0040baa4, m_pData +0x0c, m_nSize +0x10,
                                       //       m_nMaxSize +0x14, m_nGrowBy +0x18
    BOOL m_scanned;                    // +0x1c Scan has filled m_monikers

    CGameLog();
    virtual ~CGameLog();
    void SetDirectory(LPCSTR directory);
    static CString __cdecl MonikerString(DWORD moniker);
    void Load(DWORD moniker, CObject* object);
    void Scan();
    void Clear();
    int GetCount();
    DWORD GetMoniker(int index);

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    static const CRuntimeClass classCGameLog;          // 0x0040f2d0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00
};
VALIDATE_SIZE(CGameLog, 0x20);
VALIDATE_OFFSET(CGameLog, m_directory, 0x04);
VALIDATE_OFFSET(CGameLog, m_monikers, 0x08);
VALIDATE_OFFSET(CGameLog, m_scanned, 0x1c);
