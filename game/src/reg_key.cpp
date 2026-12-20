// Creatures2.exe registry key helper: opens, queries and closes one registry key. Class declaration: src/reg_key.h.
#include <windows.h>
#include "reg_key.h"

// RE_CLASS(RegKey)
// RE_HOOK(Exists, 0x0041fbc0)
// RE_HOOK(QueryValue, 0x0041fc10)
// RE_HOOK(Create, 0x0041fc60)

static char s_emptyClass[] = "";  // 0x004799f4 the (unused) class string RegCreateKeyEx is given

// Reports whether the key `path` exists under `root` (it must also be openable with full access).
// LOGIC NOTE: the CString buffer taken with GetBuffer is released here only on success; on failure the caller is
// left to release it (LoadWorldName does so at its end).
// 0x0041fbc0
bool RegKey::Exists(CString& path, HKEY root)
{
    HKEY key;
    LONG status = RegOpenKeyExA(root, path.GetBuffer(0x14), 0, KEY_ALL_ACCESS, &key);
    if (status == ERROR_SUCCESS) {
        path.ReleaseBuffer(-1);
        RegCloseKey(key);
        return true;
    }
    return false;
}

// Reads value `name` of key `path` under `root` into data / size / type; true when the read succeeded.
// LOGIC NOTE: the key is opened with Create, so asking for a missing key creates it, empty, as a side effect.
// ORIGINAL QUIRK: if Create fails, m_hKey keeps whatever it held before, and that handle is queried and closed.
// 0x0041fc10
bool RegKey::QueryValue(BYTE* data, DWORD* size, LPCSTR name, LPCSTR path, DWORD* type, HKEY root)
{
    m_hKey = Create(path, root);
    LONG status = RegQueryValueExA(m_hKey, name, NULL, type, data, size);
    RegCloseKey(m_hKey);
    return status == ERROR_SUCCESS;
}

// Opens the key `path` under `root`, creating it if missing, with full access; stores and returns the handle.
// The REG_OPTION_NON_VOLATILE key survives a restart. The creation / opening result is not checked.
// 0x0041fc60
HKEY RegKey::Create(LPCSTR path, HKEY root)
{
    DWORD disposition;
    RegCreateKeyExA(root, path, 0, s_emptyClass, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &m_hKey, &disposition);
    return m_hKey;
}
