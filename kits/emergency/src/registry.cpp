// Emergency.exe CRegistry: reads and writes the game's settings key in the Windows registry. Declaration: registry.h.
// Same library as in Launcher.exe and Creatures2.exe: five bodies are byte-identical to their CRegistry members;
// SetString (0x00402e50) differs from Launcher.exe's 0x004022f0 only in instruction scheduling (the `push esi` /
// `push edi` saves come before the hive selection here, after it there), with the same operations, constants and
// import call. All six are proven against Emergency.exe by behaviour tests.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "registry.h"

// RE_CLASS(CRegistry)
// RE_HOOK(CRegistry, 0x00402c10)
// RE_HOOK(~CRegistry, 0x00402d90)
// RE_HOOK(Query, 0x00402db0)
// RE_HOOK(GetString, 0x00402df0)
// RE_HOOK(SetString, 0x00402e50)
// RE_HOOK(SetDword, 0x00402e90)

// Opens (creating it when missing) SOFTWARE\<company>\<product>\<version> under HKCU, then under HKLM.
// 0x00402c10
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
// 0x00402d90
CRegistry::~CRegistry()
{
    if (m_hMachine != NULL)
        RegCloseKey(m_hMachine);
    if (m_hUser != NULL)
        RegCloseKey(m_hUser);
}

// Reads a raw value from the HKLM or HKCU key; TRUE when the value exists and fits in size bytes.
// 0x00402db0
BOOL CRegistry::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    DWORD type;
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL)
        return FALSE;
    return RegQueryValueExA(key, name, NULL, &type, data, &size) == ERROR_SUCCESS;
}

// Reads a string value; a missing value is written back with the default, which is also copied to buffer.
// 0x00402df0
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

// Writes a string value (REG_SZ, with its terminator).
// 0x00402e50
BOOL CRegistry::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL || value == NULL)
        return FALSE;
    return RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, strlen(value) + 1) == ERROR_SUCCESS;
}

// Writes a DWORD value.
// 0x00402e90
BOOL CRegistry::SetDword(BOOL machine, LPCSTR name, DWORD value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL)
        return FALSE;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, sizeof(DWORD)) == ERROR_SUCCESS;
}
