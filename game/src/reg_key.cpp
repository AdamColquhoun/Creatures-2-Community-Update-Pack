// Creatures2.exe registry key helper: opens, queries and closes one registry key. Class declaration: src/reg_key.h.
#include <windows.h>
#include "reg_key.h"

// RE_CLASS(RegKey)
// RE_HOOK(Exists, 0x0041fbc0)
// RE_HOOK(QueryValue, 0x0041fc10)
// RE_HOOK(Create, 0x0041fc60)

static char s_emptyClass[] = "";  // 0x004799f4 the (unused) class string RegCreateKeyEx is given

// Reports whether the key `path` exists under `root`.
// Uses KEY_READ so non-admin users on Windows 2000 can query keys without KEY_ALL_ACCESS,
// and reads `(LPCSTR)path` directly instead of leaving a GetBuffer() lock unreleased on failure.
// 0x0041fbc0
bool RegKey::Exists(CString& path, HKEY root)
{
    HKEY key;
    LONG status = RegOpenKeyExA(root, (LPCSTR)path, 0, KEY_READ, &key);
    if (status == ERROR_SUCCESS) {
        RegCloseKey(key);
        return true;
    }
    return false;
}

// Reads value `name` of key `path` under `root` into data / size / type; true when the read succeeded.
// LOGIC NOTE: the key is opened with Create, so asking for a missing key creates it, empty, as a side effect.
// FIXED (was ORIGINAL QUIRK): clear m_hKey on Create failure and bail out in QueryValue instead of querying/closing a stale handle.
// 0x0041fc10
bool RegKey::QueryValue(BYTE* data, DWORD* size, LPCSTR name, LPCSTR path, DWORD* type, HKEY root)
{
    m_hKey = Create(path, root);
    if (m_hKey == NULL) {
        return false;
    }
    LONG status = RegQueryValueExA(m_hKey, name, NULL, type, data, size);
    RegCloseKey(m_hKey);
    m_hKey = NULL;
    return status == ERROR_SUCCESS;
}

// Opens the key `path` under `root`, creating it if missing, with full access; stores and returns the handle (or NULL on failure).
// The REG_OPTION_NON_VOLATILE key survives a restart.
// 0x0041fc60
HKEY RegKey::Create(LPCSTR path, HKEY root)
{
    DWORD disposition;
    m_hKey = NULL;
    if (RegCreateKeyExA(root, path, 0, s_emptyClass, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &m_hKey, &disposition) != ERROR_SUCCESS) {
        m_hKey = NULL;
    }
    return m_hKey;
}
