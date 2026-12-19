// Creatures2.exe registry settings: how the game stores its options and window positions between runs (for example
// "MaxNorns", "MaxKits", "CD Drive" and the main window's "Wnd: ..." values, see src/main_frame.cpp).
// One key "SOFTWARE\<company>\<product>\<version>" opened under
// both HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU
// key). The Get* accessors write the default back when the value is missing. No RTTI, no vtable; one global instance
// g_registry ("CyberLife Technology", "Creatures 2", "1.0"). Members are in src/registry.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"

// The game's settings key, open under both HKEY_LOCAL_MACHINE (per machine) and HKEY_CURRENT_USER (per user).
// Query* only read; Get* read and, when the value is missing, store and return the default; Set* write.
// Rectangles and points are stored as raw binary data.
class CRegistry {  // 0x8 bytes
public:
    HKEY m_hMachine;  // +0x0 under HKEY_LOCAL_MACHINE
    HKEY m_hUser;     // +0x4 under HKEY_CURRENT_USER

    CRegistry(LPCSTR company, LPCSTR product, LPCSTR version);                 // 0x00445480
    ~CRegistry();                                                              // 0x00445600
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);             // 0x00445620
    BOOL QueryDword(BOOL machine, LPCSTR name, DWORD* value);                  // 0x00445660
    BOOL QueryRect(BOOL machine, LPCSTR name, RECT* value);                    // 0x00445680
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                  // 0x004456a0
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x004456c0
    void GetDword(BOOL machine, LPCSTR name, DWORD* value, DWORD def);         // 0x00445720
    void GetRect(BOOL machine, LPCSTR name, RECT* value, RECT def);            // 0x00445760
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, POINT def);         // 0x004457d0
    BOOL SetBinary(BOOL machine, LPCSTR name, const BYTE* data, DWORD size);   // 0x00445820
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                   // 0x00445860
    BOOL SetDword(BOOL machine, LPCSTR name, DWORD value);                     // 0x004458a0
    BOOL SetRect(BOOL machine, LPCSTR name, RECT value);                       // 0x004458d0
    BOOL SetPoint(BOOL machine, LPCSTR name, POINT value);                     // 0x00445900
};
VALIDATE_SIZE(CRegistry, 0x8);
VALIDATE_OFFSET(CRegistry, m_hMachine, 0x0);
VALIDATE_OFFSET(CRegistry, m_hUser, 0x4);

extern CRegistry g_registry;  // 0x00481df0
