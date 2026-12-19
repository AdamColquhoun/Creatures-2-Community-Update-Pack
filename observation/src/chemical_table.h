// ObservationKit.exe chemical table: the 256 chemical names, read from the game's localised
// allchemicals*.str file, and 32 named chemical groups. The Alarms page holds one (+0x268). Its construction and
// destruction are compiler-generated (the page's constructor builds the two arrays in place; 0x00401520 is the
// out-of-line destructor). Definitions are in src/chemical_table.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

// A named group of chemicals (name plus member list).
struct CChemicalGroup {             // 0x18 bytes (ctor 0x00401460 / dtor 0x00401490, compiler-generated)
    CString m_name;                 // +0x00
    CArray<DWORD, DWORD> m_members; // +0x04 (vtable 0x0040bab4)
};

// The chemical names and groups.
class CChemicalTable {              // 0x700 bytes, no vtable
public:
    CString m_names[256];           // +0x000
    CChemicalGroup m_groups[32];    // +0x400

    CString GetName(BYTE chemical) const;  // 0x00401a40
    void Load(LPCSTR directory);           // 0x00405c50 (throws CKitException "Error loading chemical list")
};
VALIDATE_OFFSET(CChemicalTable, m_groups, 0x400);
