// Hatchery.exe registry-key wrapper: declaration of RegistryKey (members in registry_key.cpp, which keeps its own
// copy of this declaration together with the one CString member it needs).
#pragma once
#include <windows.h>
#include "layout_check.h"

class CString;

// One open registry key.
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
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);
