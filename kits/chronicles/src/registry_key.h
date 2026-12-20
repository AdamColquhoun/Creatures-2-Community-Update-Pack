// Declaration of RegistryKey, a thin wrapper round one open Windows registry key, used to read the
// game's install paths and save the kit's settings. Shared library code (QueryDword/SetDword are
// ChroniclesKit's own). Members are in src/registry_key.cpp, which keeps its own copy of
// this declaration together with the one CString member it needs.
#pragma once
#include <windows.h>
#include "layout_check.h"

class CString;

struct RegistryKey {
    HKEY hKey; // +0x00

    RegistryKey();
    ~RegistryKey();
    void Create(HKEY hParent, LPCSTR lpSubKey, DWORD* lpdwDisposition);
    void CreateUnder(const RegistryKey& parent, LPCSTR lpSubKey, DWORD* lpdwDisposition);
    void Open(HKEY hParent, LPCSTR lpSubKey);
    void Close();
    BOOL QueryString(LPCSTR lpValueName, CString& value);
    BOOL QueryBinary8(LPCSTR lpValueName, BYTE* lpData);
    void SetString(LPCSTR lpValueName, LPCSTR lpValue);
    void SetBinary8(LPCSTR lpValueName, BYTE* lpData);
    BOOL QueryDword(LPCSTR lpValueName, DWORD* lpData);  // 0x00406db0 (ChroniclesKit only): REG_DWORD; FALSE if absent
    void SetDword(LPCSTR lpValueName, DWORD dwValue);    // 0x00406f40 (ChroniclesKit only): REG_DWORD
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);
