// Launcher.exe CRegistry: the game's settings key, under both HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER. Class
// declaration: src/registry.h. Shared code: the eight bodies are byte-identical to Creatures2.exe's CRegistry members
// 0x00445480..0x004458a0, and are verified against Launcher.exe by the behavior-test/creg suite (a Launcher copy of the
// suite with its own scenarios and mutants).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "registry.h"

// RE_CLASS(CRegistry)
// RE_HOOK(CRegistry, 0x00402050)
// RE_HOOK(~CRegistry, 0x004021d0)
// RE_HOOK(Query, 0x004021f0)
// RE_HOOK(QueryDword, 0x00402230)
// RE_HOOK(GetString, 0x00402250)
// RE_HOOK(GetDword, 0x004022b0)
// RE_HOOK(SetString, 0x004022f0)
// RE_HOOK(SetDword, 0x00402330)

// Opens the settings key for this company, product and version.
// 0x00402050: opens (creating it when missing) SOFTWARE\<company>\<product>\<version> under HKCU, then under HKLM
CRegistry::CRegistry(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char path[200];
    DWORD disposition;

    m_hMachine = NULL;
    m_hUser = NULL;

    // FIXED (was ORIGINAL BUG): build path with bounded _snprintf instead of unbounded strcat
    _snprintf(path, sizeof(path), "SOFTWARE\\%s\\%s\\%s",
              company ? company : "", product ? product : "", version ? version : "");
    path[sizeof(path) - 1] = '\0';

    // FIXED (was ORIGINAL BUG): check RegCreateKeyExA results and leave failed handles as NULL (fall back to
    // read-only open on HKLM for non-admin users)
    if (RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &m_hUser,
                        &disposition) != ERROR_SUCCESS) {
        m_hUser = NULL;
    }
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &m_hMachine,
                        &disposition) != ERROR_SUCCESS) {
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &m_hMachine) != ERROR_SUCCESS)
            m_hMachine = NULL;
    }
}

// Closes both keys.
// 0x004021d0
CRegistry::~CRegistry()
{
    if (m_hMachine != NULL)
        RegCloseKey(m_hMachine);
    if (m_hUser != NULL)
        RegCloseKey(m_hUser);
}

// Reads a raw value from the machine (HKLM) or user (HKCU) key.
// 0x004021f0: TRUE when the value exists and fits in size bytes
BOOL CRegistry::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    DWORD type;
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL)
        return FALSE;
    return RegQueryValueExA(key, name, NULL, &type, data, &size) == ERROR_SUCCESS;
}

// Reads a DWORD value; TRUE when it exists.
// 0x00402230
BOOL CRegistry::QueryDword(BOOL machine, LPCSTR name, DWORD* value)
{
    return Query(machine, name, (BYTE*)value, sizeof(DWORD));
}

// Reads a string value, falling back on def.
// 0x00402250: a missing value is written back with the default, which is also copied to buffer
void CRegistry::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (!Query(machine, name, (BYTE*)buffer, size)) {
        SetString(machine, name, def);
        // FIXED (was ORIGINAL BUG): copy def with bounds check and guaranteed NUL termination
        if (buffer != NULL && size > 0)
            lstrcpynA(buffer, def != NULL ? def : "", (int)size);
    } else if (buffer != NULL && size > 0) {
        buffer[size - 1] = '\0';
    }
}

// Reads a DWORD value, falling back on def (which is then written back).
// 0x004022b0
void CRegistry::GetDword(BOOL machine, LPCSTR name, DWORD* value, DWORD def)
{
    if (value == NULL)
        return;
    if (!QueryDword(machine, name, value)) {
        SetDword(machine, name, def);
        *value = def;
    }
}

// Writes a string value; TRUE on success.
// 0x004022f0: stored as REG_SZ with its terminator
BOOL CRegistry::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL || value == NULL)
        return FALSE;
    return RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, strlen(value) + 1) == ERROR_SUCCESS;
}

// Writes a DWORD value; TRUE on success.
// 0x00402330
BOOL CRegistry::SetDword(BOOL machine, LPCSTR name, DWORD value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL)
        return FALSE;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, sizeof(DWORD)) == ERROR_SUCCESS;
}
