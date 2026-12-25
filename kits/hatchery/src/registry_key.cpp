// Hatchery.exe registry-key wrapper: one open HKEY with typed get / set helpers that throw a CKitException on
// failure. Used for the Hatchery's settings, its Eggstra list and the game's directories. Declaration: registry_key.h.
// RECONSTRUCTION NOTE: this unit carries its own minimal copies of CKitException, CString and the layout macros
// instead of including the shared headers.
#include <windows.h>
#include <stddef.h>
#include <string.h>

// Layout checks (see layout_check.h).
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")

// RE_CLASS(RegistryKey)
// RE_HOOK(RegistryKey, 0x00405050)
// RE_HOOK(~RegistryKey, 0x00405060)
// RE_HOOK(Create, 0x00405070)
// RE_HOOK(CreateUnder, 0x00405100)
// RE_HOOK(Open, 0x00405120)
// RE_HOOK(Close, 0x00405190)
// RE_HOOK(QueryString, 0x004051b0)
// RE_HOOK(QueryBinary8, 0x00405260)
// RE_HOOK(SetString, 0x00405300)
// RE_HOOK(SetBinary8, 0x00405380)

// Error-message formatter, defined in format_string.cpp.
// 0x00404e80 (src/format_string.cpp): loads string resource `id` and formats it into `buffer`.
extern char* __cdecl FormatResourceString(char* buffer, UINT id, ...);

// Exception type from RTTI at 0x0040a080 (".?AVCKitException@@").
// ThrowInfo 0x00408980: no destructor, no copy constructor, size 512 -> bitwise-copied.
// `throw CKitException` by value emits that ThrowInfo.
class CKitException {
public:
    char message[512];
};
VALIDATE_SIZE(CKitException, 0x200);
VALIDATE_OFFSET(CKitException, message, 0x0);

// MFC CString (MFC42.DLL); only the member used here is declared.
class CString {
public:
    const CString& operator=(LPCSTR lpsz); // MFC42 ordinal 860, import thunk 0x00406752
};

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

// Starts with no key open.
// 0x00405050
RegistryKey::RegistryKey()
{
    hKey = 0;
}

// Closes the key if open.
// 0x00405060
RegistryKey::~RegistryKey()
{
    if (hKey != 0)
        Close();
}

// Opens or creates lpSubKey under hParent with full access; throws (string 0x18ce) on failure.
// 0x00405070
void RegistryKey::Create(HKEY hParent, LPCSTR lpSubKey, DWORD* lpdwDisposition)
{
    char buffer[512];
    DWORD disposition = 0;
    char emptyClass[] = "";

    if (hKey != 0)
        Close();
    LONG status = RegCreateKeyExA(hParent, lpSubKey, 0, emptyClass, 0, KEY_ALL_ACCESS, NULL, &hKey, &disposition);
    if (status == ERROR_ACCESS_DENIED) {
        status = RegOpenKeyExA(hParent, lpSubKey, 0, KEY_READ, &hKey);
        disposition = REG_OPENED_EXISTING_KEY;
    }
    if (status != ERROR_SUCCESS) {
        hKey = 0;
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18ce, lpSubKey));
    }
    if (lpdwDisposition != NULL)
        *lpdwDisposition = disposition;
}

// Opens or creates a subkey of an already open key.
// 0x00405100
void RegistryKey::CreateUnder(const RegistryKey& parent, LPCSTR lpSubKey, DWORD* lpdwDisposition)
{
    Create(parent.hKey, lpSubKey, lpdwDisposition);
}

// Opens lpSubKey under hParent with KEY_ALL_ACCESS into hKey; throws CKitException
// (string 0x18ce, formatted with lpSubKey) on failure.
// LOGIC NOTE: full access to an HKLM key needs administrator rights on NT-based Windows, so this fails for a
// limited user even when only reading.
// 0x00405120
void RegistryKey::Open(HKEY hParent, LPCSTR lpSubKey)
{
    char buffer[512];

    if (hKey != 0)
        Close();
    LONG status = RegOpenKeyExA(hParent, lpSubKey, 0, KEY_ALL_ACCESS, &hKey);
    if (status == ERROR_ACCESS_DENIED)
        status = RegOpenKeyExA(hParent, lpSubKey, 0, KEY_READ, &hKey);
    if (status != ERROR_SUCCESS) {
        hKey = 0;
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18ce, lpSubKey));
    }
}

// Closes the key.
// 0x00405190
void RegistryKey::Close()
{
    if (hKey != 0) {
        RegCloseKey(hKey);
        hKey = 0;
    }
}

// Reads a string value; FALSE when missing, throws (string 0x18cf) on a wrong type or other error.
// 0x004051b0
BOOL RegistryKey::QueryString(LPCSTR lpValueName, CString& value)
{
    BYTE data[2048];
    DWORD type;
    DWORD size = sizeof data;
    char buffer[512];

    LONG status = RegQueryValueExA(hKey, lpValueName, NULL, &type, data, &size);
    if (status == ERROR_SUCCESS) {
        if (type == REG_SZ || type == REG_EXPAND_SZ) {
            data[size < sizeof(data) ? size : sizeof(data) - 1] = '\0';
            value = (LPCSTR)data;
            return TRUE;
        }
    } else if (status == ERROR_FILE_NOT_FOUND) {
        return FALSE;   // a missing value is not an error
    }
    // wrong value type or any other failure
    throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18cf));
}

// Reads an 8-byte binary value (the saved window position); FALSE when missing, throws on other errors.
// 0x00405260
BOOL RegistryKey::QueryBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    BYTE data[8];
    DWORD type;
    DWORD size = sizeof data;
    char buffer[512];

    if (lpData == NULL)
        return FALSE;

    LONG status = RegQueryValueExA(hKey, lpValueName, NULL, &type, data, &size);
    if (status == ERROR_SUCCESS) {
        if (type == REG_BINARY && size == sizeof data) {
            memcpy(lpData, data, sizeof data);
            return TRUE;
        }
    } else if (status == ERROR_FILE_NOT_FOUND) {
        return FALSE;   // a missing value is not an error
    }
    // wrong value type or any other failure
    throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18cf));
}

// Writes a string value; throws (string 0x18d0) on failure.
// FIXED (was ORIGINAL BUG): include the NUL terminator (+ 1) in the byte count passed to RegSetValueExA.
// 0x00405300
void RegistryKey::SetString(LPCSTR lpValueName, LPCSTR lpValue)
{
    char buffer[512];

    if (lpValue == NULL)
        lpValue = "";
    if (RegSetValueExA(hKey, lpValueName, 0, REG_SZ, (const BYTE*)lpValue, strlen(lpValue) + 1) != ERROR_SUCCESS)
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
}

// Writes an 8-byte REG_BINARY value; throws CKitException (string 0x18d0) on failure.
// 0x00405380
void RegistryKey::SetBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];

    if (lpData == NULL || RegSetValueExA(hKey, lpValueName, 0, REG_BINARY, lpData, 8) != ERROR_SUCCESS)
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
}
