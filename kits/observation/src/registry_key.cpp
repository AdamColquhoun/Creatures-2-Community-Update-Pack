// ObservationKit.exe registry-key wrapper (shared kit code, byte-identical to Hatchery.exe's): a small class around an
// HKEY that turns failures into CKitException. Used for the kit's own settings and for the game's paths and tool list.
// This file is self-contained: it declares the few kit and MFC types it needs itself.
#include <windows.h>
#include <stddef.h>
#include <string.h>

// Layout checks; ghidra-bridge `export source-types` also reads these as type evidence.
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")

// RE_CLASS(RegistryKey)
// RE_HOOK(RegistryKey, 0x00408740)
// RE_HOOK(~RegistryKey, 0x00408750)
// RE_HOOK(Create, 0x00408760)
// RE_HOOK(CreateUnder, 0x004087f0)
// RE_HOOK(DeleteSubKey, 0x00408bf0)
// RE_HOOK(Open, 0x00408810)
// RE_HOOK(Close, 0x00408880)
// RE_HOOK(QueryString, 0x004088a0)
// RE_HOOK(QueryBinary8, 0x00408950)
// RE_HOOK(SetString, 0x00408a90)
// RE_HOOK(SetBinary8, 0x00408b10)
// RE_HOOK(QueryDword, 0x004089f0)
// RE_HOOK(SetDword, 0x00408b80)

// Local declaration of the shared message formatter (this file includes no kit header).
// 0x00407380 (src/format_string.cpp): loads string resource `id` and formats it into `buffer`.
extern char* __cdecl FormatResourceString(char* buffer, UINT id, ...);

// Exception type from RTTI at 0x0040f148 (".?AVCKitException@@").
// ThrowInfo 0x0040cea0: no destructor, no copy constructor, size 512 -> bitwise-copied.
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
    const CString& operator=(LPCSTR lpsz); // MFC42 ordinal 860, import thunk
};

// An open registry key (0 = none).
struct RegistryKey {
    HKEY hKey; // +0x00

    RegistryKey();
    ~RegistryKey();
    void Create(HKEY hParent, LPCSTR lpSubKey, DWORD* lpdwDisposition);
    void CreateUnder(const RegistryKey& parent, LPCSTR lpSubKey, DWORD* lpdwDisposition);
    void DeleteSubKey(LPCSTR lpSubKey);
    void Open(HKEY hParent, LPCSTR lpSubKey);
    void Close();
    BOOL QueryString(LPCSTR lpValueName, CString& value);
    BOOL QueryBinary8(LPCSTR lpValueName, BYTE* lpData);
    void SetString(LPCSTR lpValueName, LPCSTR lpValue);
    void SetBinary8(LPCSTR lpValueName, BYTE* lpData);
    BOOL QueryDword(LPCSTR lpValueName, DWORD* lpData);  // 0x004089f0 (not in every kit): REG_DWORD; FALSE if absent
    void SetDword(LPCSTR lpValueName, DWORD dwValue);    // 0x00408b80 (not in every kit): REG_DWORD
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);

// String table ids of the thrown messages (ObservationKit.exe, English (US)).
static const UINT IDS_ERROR_OPENING_KEY = 0x18ce;       // "Error opening registry key (\"%s\")"
static const UINT IDS_ERROR_READING_REGISTRY = 0x18cf;  // "Error reading registry"
static const UINT IDS_ERROR_WRITING_REGISTRY = 0x18d0;  // "Error while writing to registry"

// Starts with no key open.
// 0x00408740
RegistryKey::RegistryKey()
{
    hKey = 0;
}

// Closes the key if one is open.
// 0x00408750
RegistryKey::~RegistryKey()
{
    if (hKey != 0) {
        Close();
        return;
    }
    return;
}

// Creates (or opens) a subkey with full access; throws CKitException (string 0x18ce) on failure.
// 0x00408760
void RegistryKey::Create(HKEY hParent, LPCSTR lpSubKey, DWORD* lpdwDisposition)
{
    char buffer[512];
    char emptyClass[] = "";
    DWORD disposition;

    if (hKey != 0) {
        Close();
    }
    if (RegCreateKeyExA(hParent, lpSubKey, 0, emptyClass, 0, KEY_ALL_ACCESS, NULL, &hKey, &disposition) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_OPENING_KEY, lpSubKey));
    }
    if (lpdwDisposition != NULL) {
        *lpdwDisposition = disposition;
    }
    return;
}

// Creates (or opens) a subkey of another open key.
// 0x004087f0
void RegistryKey::CreateUnder(const RegistryKey& parent, LPCSTR lpSubKey, DWORD* lpdwDisposition)
{
    Create(parent.hKey, lpSubKey, lpdwDisposition);
}

// Opens an existing key (the game's own settings key, for instance).
// 0x00408810: opens lpSubKey under hParent with KEY_ALL_ACCESS into hKey; throws CKitException
// (string 0x18ce, formatted with lpSubKey) on failure.
void RegistryKey::Open(HKEY hParent, LPCSTR lpSubKey)
{
    char buffer[512];

    if (hKey != 0) {
        Close();
    }
    if (RegOpenKeyExA(hParent, lpSubKey, 0, KEY_ALL_ACCESS, &hKey) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_OPENING_KEY, lpSubKey));
    }
    return;
}

// Closes the key.
// 0x00408880
void RegistryKey::Close()
{
    if (hKey != 0) {
        RegCloseKey(hKey);
        hKey = 0;
    }
}

// Reads a text value.
// 0x004088a0: reads a REG_SZ / REG_EXPAND_SZ value of at most 2048 bytes into `value`. Returns FALSE when the value
// does not exist; any other failure, or a value of another type, throws CKitException (string 0x18cf).
BOOL RegistryKey::QueryString(LPCSTR lpValueName, CString& value)
{
    char buffer[512];
    BYTE data[2048];
    DWORD type;
    DWORD size = sizeof(data) - 1;

    LONG status = RegQueryValueExA(hKey, lpValueName, NULL, &type, data, &size);
    if (status == ERROR_FILE_NOT_FOUND) {
        return FALSE;
    }
    if (status != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ)) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_REGISTRY));
    }
    data[size < sizeof(data) ? size : sizeof(data) - 1] = '\0';
    value = (char*)data;
    return TRUE;
}

// Reads the 8-byte window position.
// 0x00408950: reads an 8-byte REG_BINARY value into lpData. Returns FALSE when the value does not exist; any other
// failure, or a value of another type, throws CKitException (string 0x18cf). lpData is only written on success.
BOOL RegistryKey::QueryBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];
    BYTE data[8] = {};
    DWORD type;
    DWORD size = sizeof(data);

    if (lpData == NULL) {
        return FALSE;
    }
    LONG status = RegQueryValueExA(hKey, lpValueName, NULL, &type, data, &size);
    if (status == ERROR_FILE_NOT_FOUND) {
        return FALSE;
    }
    if (status != ERROR_SUCCESS || type != REG_BINARY || size != sizeof(data)) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_READING_REGISTRY));
    }
    memcpy(lpData, data, sizeof(data));
    return TRUE;
}

// Writes a REG_SZ value; throws CKitException (string 0x18d0) on failure.
// 0x00408a90
void RegistryKey::SetString(LPCSTR lpValueName, LPCSTR lpValue)
{
    char buffer[512];
    if (lpValue == NULL) {
        lpValue = "";
    }

    if (RegSetValueExA(hKey, lpValueName, 0, REG_SZ, (const BYTE*)lpValue, strlen(lpValue) + 1) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_WRITING_REGISTRY));
    }
    return;
}

// Writes the 8-byte window position.
// 0x00408b10: writes an 8-byte REG_BINARY value; throws CKitException (string 0x18d0) on failure.
void RegistryKey::SetBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];

    if (lpData == NULL || RegSetValueExA(hKey, lpValueName, 0, REG_BINARY, lpData, 8) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_WRITING_REGISTRY));
    }
    return;
}

// ---- not in every kit (first found in ChroniclesKit.exe) ---------------------------------------

// Reads a REG_DWORD value; FALSE if absent.
// 0x004089f0
BOOL RegistryKey::QueryDword(LPCSTR lpValueName, DWORD* lpData)
{
    char buffer[512];
    DWORD exceptionCopy[128];
    DWORD value = 0;
    DWORD size;
    DWORD type;
    BOOL found;
    LONG status;
    const DWORD* src;
    DWORD* dst;
    int count;

    if (lpData == NULL) {
        return FALSE;
    }
    found = FALSE;
    size = 4;
    status = RegQueryValueExA(hKey, lpValueName, NULL, &type, (LPBYTE)&value, &size);
    if (status == 0) {
        if (type != REG_DWORD || size != 4) {
fail:
            // RECONSTRUCTION NOTE: the 512-byte message is copied by hand, the shape the original by-value throw compiled to
            src = (const DWORD*)FormatResourceString(buffer, 0x18cf);
            dst = exceptionCopy;
            for (count = 0x80; count != 0; count--) {
                *dst = *src;
                src++;
                dst++;
            }
            throw *(CKitException*)exceptionCopy;
        }
        found = TRUE;
        *lpData = value;
    } else if (status != ERROR_FILE_NOT_FOUND) {
        goto fail;
    }
    return found;
}

// Writes a REG_DWORD value; throws CKitException (string 0x18d0) on failure.
// 0x00408b80
void RegistryKey::SetDword(LPCSTR lpValueName, DWORD dwValue)
{
    char buffer[512];

    if (RegSetValueExA(hKey, lpValueName, 0, REG_DWORD, (BYTE*)&dwValue, 4) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}

// Deletes a subkey.
// 0x00408bf0
// Deletes lpSubKey under this key; a missing key is not an error, other failures throw CKitException.
void RegistryKey::DeleteSubKey(LPCSTR lpSubKey)
{
    LONG result = RegDeleteKey(hKey, lpSubKey);
    if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND)
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d1));
    }
}
