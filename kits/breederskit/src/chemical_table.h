// BreedersKit.exe chemical table (shared kit code; Load / GetName ported from ObservationKit.exe): the 256 chemical
// names, read from the game's localised allchemicals*.str file, and up to 32 named chemical groups (ScienceKit only: read
// from the localised "ChemGroups" file by LoadGroups, counted in m_groupCount). Here the reproductive page holds one
// (CReproductivePage +0x13c8) to name its graph traces; in ScienceKit.exe CScienceSheet holds one (+0x12bfc). Its
// constructor is inline (the owner's constructor builds the two arrays in place and clears m_groupCount); the destructor
// is compiler-generated (ScienceKit.exe 0x0040e860 is its out-of-line copy). Definitions are in src/chemical_table.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

struct CChemicalGroup {             // 0x18 bytes (ctor 0x0040a290 / dtor 0x0040a2c0, compiler-generated)
    CString m_name;                 // +0x00
    CArray<DWORD, DWORD> m_members; // +0x04 (vtable 0x004106fc)
};

class CChemicalTable {              // 0x704 bytes, no vtable
public:
    CString m_names[256];           // +0x000
    CChemicalGroup m_groups[32];    // +0x400
    int m_groupCount;               // +0x700 groups read by LoadGroups

    CChemicalTable() : m_groupCount(0) {}
    CString GetName(BYTE chemical) const;  // 0x0040ab40
    void Load(LPCSTR directory);           // 0x00405e00 (throws CKitException "Error loading chemical list")
    BOOL LoadGroups(LPCSTR path);          // ScienceKit.exe 0x004052b0 reads the "ChemGroups" file (group 0: all chemicals)
};
VALIDATE_SIZE(CChemicalTable, 0x704);
VALIDATE_OFFSET(CChemicalTable, m_groups, 0x400);
VALIDATE_OFFSET(CChemicalTable, m_groupCount, 0x700);
