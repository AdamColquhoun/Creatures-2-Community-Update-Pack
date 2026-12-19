// Creatures2.exe registry settings: reading and writing the game's values under
// SOFTWARE\CyberLife Technology\Creatures 2\1.0. Class declaration: src/registry.h.
// Compiler-generated, not reconstructed as source: 0x00456f90 / 0x00456fa0 / 0x00456fc0 / 0x00456fd0 the g_registry
// constructor call and atexit registration.
#include <windows.h>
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
// ORIGINAL QUIRK: neither result is checked. On Windows NT a user without administrator rights cannot open the
// HKEY_LOCAL_MACHINE key with KEY_ALL_ACCESS; every "machine" read then fails (so the defaults are used) and every
// "machine" write is lost.
// 0x00445480
CRegistry::CRegistry(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char path[200];
    DWORD disposition;

    strcpy(path, "SOFTWARE\\");
    strcat(path, company);
    strcat(path, "\\");
    strcat(path, product);
    strcat(path, "\\");
    strcat(path, version);

    RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, "", REG_OPTION_NON_VOLATILE,
                    KEY_ALL_ACCESS, NULL, &m_hUser, &disposition);
    RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, "", REG_OPTION_NON_VOLATILE,
                    KEY_ALL_ACCESS, NULL, &m_hMachine, &disposition);
}

// Closes both keys.
// 0x00445600
CRegistry::~CRegistry()
{
    RegCloseKey(m_hMachine);
    RegCloseKey(m_hUser);
}

// Reads value `name` into `data` (at most `size` bytes) from the machine or the user key; TRUE on success.
// LOGIC NOTE: a value larger than `size` fails (ERROR_MORE_DATA) just like a missing one.
// 0x00445620
BOOL CRegistry::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    DWORD type;
    HKEY key;
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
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

// Reads a string into `buffer`; when that fails, stores `def` as the value and copies it into `buffer`.
// ORIGINAL BUG: a stored string too long for `buffer` also fails the read, so it is silently overwritten in the
// registry by the default. The copy of `def` is not limited to `size` either (the defaults used are short).
// 0x004456c0
void CRegistry::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (!Query(machine, name, (BYTE*)buffer, size)) {
        SetString(machine, name, def);

        // RECONSTRUCTION NOTE: what follows is strcpy(buffer, def) as the original compiler inlined it: a
        // byte-by-byte length count (repne scasb), then a copy of four bytes at a time and the 0-3 bytes left over.
        const BYTE* src = (const BYTE*)def;
        const BYTE* end;
        BYTE c;
        UINT count = 0xffffffff;
        do {
            end = src;
            if (count == 0) {
                break;
            }
            count = count - 1;
            end = src + 1;
            c = *src;
            src = end;
        } while (c != '\0');
        count = ~count;  // the string's length including its terminator

        const BYTE* from = end - count;
        BYTE* to = (BYTE*)buffer;
        for (UINT words = count >> 2; words != 0; words = words - 1) {
            *(DWORD*)to = *(const DWORD*)from;
            from = from + 4;
            to = to + 4;
        }
        for (UINT rest = count & 3; rest != 0; rest = rest - 1) {
            *to = *from;
            from = from + 1;
            to = to + 1;
        }
    }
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
    return RegSetValueExA(key, name, 0, REG_BINARY, data, size) == ERROR_SUCCESS;
}

// Stores a string (REG_SZ, terminator included); TRUE on success.
// 0x00445860
BOOL CRegistry::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    HKEY key;
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }

    // inlined strlen: afterwards ~count is the length including the terminator
    UINT count = 0xffffffff;
    const BYTE* p = (const BYTE*)value;
    BYTE c;
    do {
        if (count == 0) {
            break;
        }
        count = count - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');

    LONG status = RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, ~count);
    return status == ERROR_SUCCESS;
}

// Stores a 4-byte REG_DWORD value; TRUE on success.
// 0x004458a0
BOOL CRegistry::SetDword(BOOL machine, LPCSTR name, DWORD value)
{
    // RECONSTRUCTION NOTE: the data pointer passed to RegSetValueExA is the address of the `value` argument's own
    // stack slot (ESP+0xc at entry); the decompiler had left that argument out of the signature.
    HKEY key;
    if (machine == 0) {
        key = m_hUser;      // this+4
    } else {
        key = m_hMachine;   // this+0
    }
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Stores a rectangle as 16 bytes of REG_BINARY data; TRUE on success.
// 0x004458d0
BOOL CRegistry::SetRect(BOOL machine, LPCSTR name, RECT value)
{
    HKEY key;
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)&value, sizeof(RECT)) == ERROR_SUCCESS;
}

// Stores a point as 8 bytes of REG_BINARY data; TRUE on success.
// 0x00445900
BOOL CRegistry::SetPoint(BOOL machine, LPCSTR name, POINT value)
{
    HKEY key;

    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)&value, sizeof(POINT)) == ERROR_SUCCESS;
}
