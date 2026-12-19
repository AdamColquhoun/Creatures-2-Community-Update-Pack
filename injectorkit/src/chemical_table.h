// InjectorKit.exe chemical table (shared kit code; Load / GetName as ObservationKit.exe's): the 256 chemical names, read from the
// game's localised allchemicals*.str file, and up to 32 named chemical groups (ScienceKit: read from the localised
// "ChemGroups" file by LoadGroups, counted in m_groupCount). In ScienceKit.exe CScienceSheet holds one (+0x12bfc) and
// passes it to its pages; in InjectorKit.exe CAnalysisPage holds one (+0x120; only Load and GetName are used).
// Its constructor is inline (the owner's constructor builds the two arrays in place and clears m_groupCount); the
// destructor is compiler-generated (ScienceKit.exe 0x0040e860 / InjectorKit.exe 0x00401230 are its out-of-line copies). Definitions are in src/chemical_table.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

struct CChemicalGroup {             // 0x18 bytes (ctor 0x00401170 / dtor 0x004011a0, compiler-generated)
    CString m_name;                 // +0x00
    CArray<DWORD, DWORD> m_members; // +0x04 (vtable 0x0040c800)
};

class CChemicalTable {              // 0x704 bytes, no vtable
public:
    CString m_names[256];           // +0x000
    CChemicalGroup m_groups[32];    // +0x400
    int m_groupCount;               // +0x700 groups read by LoadGroups

    CChemicalTable() : m_groupCount(0) {}
    CString GetName(BYTE chemical) const;  // 0x00401cd0
    void Load(LPCSTR directory);           // 0x00404c90 (throws CKitException "Error loading chemical list")
    BOOL LoadGroups(LPCSTR path);          // ScienceKit.exe 0x004052b0 reads the "ChemGroups" file (group 0: all chemicals)
};
VALIDATE_SIZE(CChemicalTable, 0x704);
VALIDATE_OFFSET(CChemicalTable, m_groups, 0x400);
VALIDATE_OFFSET(CChemicalTable, m_groupCount, 0x700);
