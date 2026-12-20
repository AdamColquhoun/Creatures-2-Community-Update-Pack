// InjectorKit.exe registry-key wrapper (the same library as in the other kits): opens HKCU / HKLM keys and reads or
// writes string, DWORD and 8-byte binary values, throwing CKitException on failure. Members in src/registry_key.cpp,
// which keeps its own copy of this declaration together with the one CString member it needs.
// Members marked with another executable's name are not linked into InjectorKit.exe.
#pragma once
#include <windows.h>
#include "layout_check.h"

class CString;

struct RegistryKey {
    HKEY hKey; // +0x00

    RegistryKey();
    ~RegistryKey();
    void Create(HKEY hParent, LPCSTR lpSubKey, DWORD* lpdwDisposition);
    void CreateUnder(const RegistryKey& parent, LPCSTR lpSubKey, DWORD* lpdwDisposition);  // ObservationKit.exe 0x004087f0
    void DeleteSubKey(LPCSTR lpSubKey);  // ObservationKit.exe 0x00408bf0 (resource 0x18d1 on failure other than ERROR_FILE_NOT_FOUND)
    void Open(HKEY hParent, LPCSTR lpSubKey);
    void Close();
    BOOL QueryString(LPCSTR lpValueName, CString& value);
    BOOL QueryBinary8(LPCSTR lpValueName, BYTE* lpData);
    void SetString(LPCSTR lpValueName, LPCSTR lpValue);
    void SetBinary8(LPCSTR lpValueName, BYTE* lpData);
    BOOL QueryDword(LPCSTR lpValueName, DWORD* lpData);  // 0x004097b0 (ChroniclesKit only): REG_DWORD; FALSE if absent
    void SetDword(LPCSTR lpValueName, DWORD dwValue);    // 0x00409940 (ChroniclesKit only): REG_DWORD
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);
