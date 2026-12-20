// Launcher.exe CRegistry: reads and writes the game's settings in the Windows registry. One key "SOFTWARE\<company>\<product>\<version>" opened under
// both HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU
// key). The Get* accessors write the default back when the value is missing. No RTTI, no vtable; IsDiscPresent and
// CLauncherApp::OnIdle construct it on the stack ("CyberLife Technology", "Creatures 2", "1.0"). Members are in
// src/registry.cpp. Launcher.exe has only these eight members (0x00402050..0x00402350; Creatures2.exe's CRegistry
// also has the Rect / Point / Binary accessors, which this module does not link).
#pragma once
#include <windows.h>
#include "layout_check.h"

#ifdef KIT_FAKE_WIN
// Native behaviour tests only: the original's unwind maps let a stack CRegistry's
// destructor throw (FillWorldList, OnCreate, InitRegistryKeys); C++11 would make it noexcept. Empty base: no layout
// change.
struct KitRegistryDestructorMayThrow {
    ~KitRegistryDestructorMayThrow() noexcept(false) {}
};
#endif

class CRegistry  // 0x8 bytes
#ifdef KIT_FAKE_WIN
    : private KitRegistryDestructorMayThrow
#endif
{
public:
    HKEY m_hMachine;  // +0x0 under HKEY_LOCAL_MACHINE
    HKEY m_hUser;     // +0x4 under HKEY_CURRENT_USER

    CRegistry(LPCSTR company, LPCSTR product, LPCSTR version);                 // 0x00402050
    ~CRegistry();                                                              // 0x004021d0
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);             // 0x004021f0
    BOOL QueryDword(BOOL machine, LPCSTR name, DWORD* value);                  // 0x00402230
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x00402250
    void GetDword(BOOL machine, LPCSTR name, DWORD* value, DWORD def);         // 0x004022b0
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                   // 0x004022f0
    BOOL SetDword(BOOL machine, LPCSTR name, DWORD value);                     // 0x00402330
};
VALIDATE_SIZE(CRegistry, 0x8);
VALIDATE_OFFSET(CRegistry, m_hMachine, 0x0);
VALIDATE_OFFSET(CRegistry, m_hUser, 0x4);
