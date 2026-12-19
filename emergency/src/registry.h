// Emergency.exe registry settings: one key "SOFTWARE\<company>\<product>\<version>" opened under both
// HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key).
// GetString writes the default back when the value is missing. Same library as in Launcher.exe. No RTTI, no vtable.
// Emergency.exe links six members (0x00402c10..0x00402ebf): it has no QueryDword / GetDword (Launcher.exe's
// 0x00402230 / 0x004022b0 have no partner here). The 8-byte layout is the one Launcher.exe's byte-identical bodies
// prove (both members are read / written at the same offsets).
#pragma once
#include <windows.h>
#include "layout_check.h"

#ifdef KIT_FAKE_WIN
// Native behaviour tests only: the original's unwind maps can let a stack CRegistry's destructor
// throw; C++11 would make it noexcept. Empty base: no layout change.
struct KitRegistryDestructorMayThrow {
    ~KitRegistryDestructorMayThrow() noexcept(false) {}
};
#endif

// Handles to the game's settings key in both hives.
class CRegistry  // 0x8 bytes
#ifdef KIT_FAKE_WIN
    : private KitRegistryDestructorMayThrow
#endif
{
public:
    HKEY m_hMachine;  // +0x0 under HKEY_LOCAL_MACHINE
    HKEY m_hUser;     // +0x4 under HKEY_CURRENT_USER

    CRegistry(LPCSTR company, LPCSTR product, LPCSTR version);                 // 0x00402c10
    ~CRegistry();                                                              // 0x00402d90
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);             // 0x00402db0
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x00402df0
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                   // 0x00402e50
    BOOL SetDword(BOOL machine, LPCSTR name, DWORD value);                     // 0x00402e90
};
VALIDATE_SIZE(CRegistry, 0x8);
VALIDATE_OFFSET(CRegistry, m_hMachine, 0x0);
VALIDATE_OFFSET(CRegistry, m_hUser, 0x4);
