// Creatures2.exe registry settings: reading and writing the game's values under
// SOFTWARE\CyberLife Technology\Creatures 2\1.0. Class declaration: src/registry.h.
// Compiler-generated, not reconstructed as source: 0x00456f90 / 0x00456fa0 / 0x00456fc0 / 0x00456fd0 the g_registry
// constructor call and atexit registration.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "registry.h"

// RE_CLASS(CRegistry)
// RE_HOOK(CRegistry, 0x00445480)
// RE_HOOK(~CRegistry, 0x00445600)
// RE_HOOK(Query, 0x00445620)
// RE_HOOK(QueryDword, 0x00445660)
// RE_HOOK(QueryRect, 0x00445680)
// RE_HOOK(QueryPoint, 0x004456a0)
// RE_HOOK(GetString, 0x004456c0)
// RE_HOOK(GetDword, 0x00445720)
// RE_HOOK(GetRect, 0x00445760)
// RE_HOOK(GetPoint, 0x004457d0)
// RE_HOOK(SetBinary, 0x00445820)
// RE_HOOK(SetString, 0x00445860)
// RE_HOOK(SetDword, 0x004458a0)
// RE_HOOK(SetRect, 0x004458d0)
// RE_HOOK(SetPoint, 0x00445900)

CRegistry g_registry("CyberLife Technology", "Creatures 2", "1.0");  // opened before WinMain, closed at exit

// Builds "SOFTWARE\<company>\<product>\<version>" and opens (creating if needed) that key under both roots.
// FIXED (was ORIGINAL QUIRK): initialise handles to NULL, check RegCreateKeyExA results, and fall back to KEY_READ
// on HKEY_LOCAL_MACHINE so non-administrator users can still read machine settings.
// 0x00445480
CRegistry::CRegistry(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char path[200];
    char emptyClass[] = "";
    DWORD disposition;

    m_hUser = NULL;
    m_hMachine = NULL;

    _snprintf(path, sizeof(path), "SOFTWARE\\%s\\%s\\%s", company, product, version);
    path[sizeof(path) - 1] = '\0';

    if (RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, emptyClass, REG_OPTION_NON_VOLATILE,
                        KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) != ERROR_SUCCESS) {
        m_hUser = NULL;
        if (RegOpenKeyExA(HKEY_CURRENT_USER, path, 0, KEY_READ, &m_hUser) != ERROR_SUCCESS) {
            m_hUser = NULL;
        }
    }
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, emptyClass, REG_OPTION_NON_VOLATILE,
                        KEY_ALL_ACCESS, NULL, &m_hMachine, &disposition) != ERROR_SUCCESS) {
        m_hMachine = NULL;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &m_hMachine) != ERROR_SUCCESS) {
            m_hMachine = NULL;
        }
    }
}

// Closes both keys.
// 0x00445600
CRegistry::~CRegistry()
{
    if (m_hMachine != NULL) {
        RegCloseKey(m_hMachine);
        m_hMachine = NULL;
    }
    if (m_hUser != NULL) {
        RegCloseKey(m_hUser);
        m_hUser = NULL;
    }
}

// Reads value `name` into `data` (at most `size` bytes) from the machine or the user key; TRUE on success.
// LOGIC NOTE: a value larger than `size` fails (ERROR_MORE_DATA) just like a missing one.
// 0x00445620
BOOL CRegistry::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    DWORD type;
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL) {
        return FALSE;
    }
    return RegQueryValueExA(key, name, NULL, &type, data, &size) == ERROR_SUCCESS;
}

// Reads a 4-byte value.
// 0x00445660
BOOL CRegistry::QueryDword(BOOL machine, LPCSTR name, DWORD* value)
{
    return Query(machine, name, (BYTE*)value, sizeof(DWORD));
}

// Reads a RECT stored as 16 bytes of binary data.
// 0x00445680
BOOL CRegistry::QueryRect(BOOL machine, LPCSTR name, RECT* value)
{
    return Query(machine, name, (BYTE*)value, sizeof(RECT));
}

// Reads a POINT stored as 8 bytes of binary data.
// 0x004456a0
BOOL CRegistry::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    return Query(machine, name, (BYTE*)value, sizeof(POINT));
}

// Reads a string into `buffer`; when missing, stores `def` as the value and copies it into `buffer`.
// FIXED (was ORIGINAL BUG): on ERROR_MORE_DATA do not overwrite the existing registry value with `def` (read and
// truncate safely into `buffer` instead), and always bound copies to `size` with lstrcpynA.
// 0x004456c0
void CRegistry::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (buffer == NULL || size == 0) {
        return;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    DWORD type = 0;
    DWORD cbData = size;
    LONG status = (key != NULL) ? RegQueryValueExA(key, name, NULL, &type, (BYTE*)buffer, &cbData)
                                : ERROR_INVALID_HANDLE;
    if (status == ERROR_SUCCESS) {
        buffer[size - 1] = '\0';
        return;
    }
    if (status == ERROR_MORE_DATA && cbData > 0) {
        BYTE* tmp = new BYTE[cbData];
        DWORD tmpSize = cbData;
        if (RegQueryValueExA(key, name, NULL, &type, tmp, &tmpSize) == ERROR_SUCCESS) {
            tmp[cbData - 1] = '\0';
            lstrcpynA(buffer, (LPCSTR)tmp, (int)size);
        } else {
            lstrcpynA(buffer, def, (int)size);
        }
        delete[] tmp;
        return;
    }
    SetString(machine, name, def);
    lstrcpynA(buffer, def, (int)size);
}

// Reads a 4-byte value, or stores and returns `def` when it is missing or larger than 4 bytes.
// 0x00445720
void CRegistry::GetDword(BOOL machine, LPCSTR name, DWORD* value, DWORD def)
{
    if (!QueryDword(machine, name, value)) {
        SetDword(machine, name, def);
        *value = def;
    }
}

// Reads a rectangle, or stores and returns `def` when it is missing.
// 0x00445760
void CRegistry::GetRect(BOOL machine, LPCSTR name, RECT* value, RECT def)
{
    if (!QueryRect(machine, name, value)) {
        SetRect(machine, name, def);
        value->left = def.left;
        value->top = def.top;
        value->right = def.right;
        value->bottom = def.bottom;
    }
}

// Reads a point, or stores and returns `def` when it is missing.
// 0x004457d0
void CRegistry::GetPoint(BOOL machine, LPCSTR name, POINT* value, POINT def)
{
    if (!QueryPoint(machine, name, value)) {
        SetPoint(machine, name, def);
        value->x = def.x;
        value->y = def.y;
    }
}

// Stores `size` bytes of raw data as a REG_BINARY value; TRUE on success.
// 0x00445820
BOOL CRegistry::SetBinary(BOOL machine, LPCSTR name, const BYTE* data, DWORD size)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL) {
        return FALSE;
    }
    return RegSetValueExA(key, name, 0, REG_BINARY, data, size) == ERROR_SUCCESS;
}

// Stores a string (REG_SZ, terminator included); TRUE on success.
// 0x00445860
BOOL CRegistry::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL) {
        return FALSE;
    }
    DWORD len = (DWORD)strlen(value) + 1;
    LONG status = RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, len);
    return status == ERROR_SUCCESS;
}

// Stores a 4-byte REG_DWORD value; TRUE on success.
// 0x004458a0
BOOL CRegistry::SetDword(BOOL machine, LPCSTR name, DWORD value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL) {
        return FALSE;
    }
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Stores a rectangle as 16 bytes of REG_BINARY data; TRUE on success.
// 0x004458d0
BOOL CRegistry::SetRect(BOOL machine, LPCSTR name, RECT value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL) {
        return FALSE;
    }
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)&value, sizeof(RECT)) == ERROR_SUCCESS;
}

// Stores a point as 8 bytes of REG_BINARY data; TRUE on success.
// 0x00445900
BOOL CRegistry::SetPoint(BOOL machine, LPCSTR name, POINT value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    if (key == NULL) {
        return FALSE;
    }
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)&value, sizeof(POINT)) == ERROR_SUCCESS;
}
