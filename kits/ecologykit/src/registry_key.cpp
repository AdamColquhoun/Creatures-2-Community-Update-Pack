// EcologyKit.exe: thin wrapper round a Windows registry key, used to register the kit with the game (shared library
// code, byte-identical to Hatchery.exe's and the same as OwnerKit.exe's). Every failure throws CKitException with a
// message from the string table (0x18ce open/create, 0x18cf read, 0x18d0 write). This file keeps its own copies of
// the declarations it needs; unresolved names keep address placeholders.
#include <windows.h>
#include <stddef.h>

// Layout checks (as in src/layout_check.h).
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")

// RE_CLASS(RegistryKey)
// RE_HOOK(RegistryKey, 0x00409a40)
// RE_HOOK(~RegistryKey, 0x00409a50)
// RE_HOOK(Create, 0x00409a60)
// (not paired in OwnerKit.exe: CreateUnder, ObservationKit.exe 0x004087f0)
// (not paired in OwnerKit.exe: DeleteSubKey, ObservationKit.exe 0x00408bf0)
// RE_HOOK(Open, 0x00409af0)
// RE_HOOK(Close, 0x00409b60)
// RE_HOOK(QueryString, 0x00409b80)
// RE_HOOK(QueryBinary8, 0x00409c30)
// RE_HOOK(SetString, 0x00409d70)
// RE_HOOK(SetBinary8, 0x00409df0)
// RE_HOOK(QueryDword, 0x00409cd0)
// RE_HOOK(SetDword, 0x00409e60)

// Formats a string-table message (declared here because this file does not include kit.h).
// 0x00408540 (src/format_string.cpp): loads string resource `id` and formats it into `buffer`.
extern char* __cdecl FormatResourceString(char* buffer, UINT id, ...);

// Exception type from RTTI at 0x00411108 (".?AVCKitException@@").
// ThrowInfo 0x0040ee00: no destructor, no copy constructor, size 512 -> bitwise-copied.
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
    BOOL QueryDword(LPCSTR lpValueName, DWORD* lpData);  // 0x00409cd0 (ChroniclesKit only): REG_DWORD; FALSE if absent
    void SetDword(LPCSTR lpValueName, DWORD dwValue);    // 0x00409e60 (ChroniclesKit only): REG_DWORD
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);

// Starts with no key open.
// 0x00409a40
RegistryKey::RegistryKey()
{
    hKey = 0;
}

// Closes the key if it is still open.
// 0x00409a50
RegistryKey::~RegistryKey()
{
    if (hKey != 0) {
        Close();
        return;
    }
    return;
}

// Creates (or opens) a subkey with full access; optionally reports whether it was new or existing.
// 0x00409a60
void RegistryKey::Create(HKEY hParent, LPCSTR lpSubKey, DWORD* lpdwDisposition)
{
    char buffer[512];
    char emptyClass[] = "";
    DWORD disposition;

    if (hKey != 0) {
        Close();
    }
    if (RegCreateKeyExA(hParent, lpSubKey, 0, emptyClass, 0, KEY_ALL_ACCESS, NULL, &hKey, &disposition) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18ce, lpSubKey));
    }
    if (lpdwDisposition != NULL) {
        *lpdwDisposition = disposition;
    }
    return;
}

// Opens an existing subkey with full access.
// 0x00409af0: opens lpSubKey under hParent with KEY_ALL_ACCESS into hKey; throws CKitException
// (string 0x18ce, formatted with lpSubKey) on failure.
void RegistryKey::Open(HKEY hParent, LPCSTR lpSubKey)
{
    char buffer[512];

    if (hKey != 0) {
        Close();
    }
    if (RegOpenKeyExA(hParent, lpSubKey, 0, KEY_ALL_ACCESS, &hKey) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18ce, lpSubKey));
    }
    return;
}

// Closes the key.
// 0x00409b60
void RegistryKey::Close()
{
    if (hKey != 0) {
        RegCloseKey(hKey);
        hKey = 0;
    }
}

// Reads a string value (REG_SZ or REG_EXPAND_SZ, up to 2048 bytes). FALSE if absent; throws on any other error or type.
// The hand-written DWORD copy loop is how the original copied the exception text (RECONSTRUCTION NOTE: kept for the
// same code shape; the same in QueryBinary8 and QueryDword).
// 0x00409b80
BOOL RegistryKey::QueryString(LPCSTR lpValueName, CString& value)
{
    LONG status;
    char* src;
    int count;
    char* dst;
    DWORD size;
    DWORD type;
    CKitException exception;
    char buffer[512];
    BYTE data[2048];
    BOOL result;

    result = 0;
    size = sizeof(data) - 1;
    status = RegQueryValueExA(hKey, lpValueName, NULL, &type, data, &size);
    if (status == 0) {
        if (type != 1 && type != 2) {  // REG_SZ, REG_EXPAND_SZ
            goto throw_error;
        }
        // FIXED (was ORIGINAL BUG): explicitly NUL-terminate using the returned byte count
        data[size < sizeof(data) ? size : sizeof(data) - 1] = '\0';
        value = (char*)data;
        result = 1;
    } else if (status != 2) {  // ERROR_FILE_NOT_FOUND: value absent, not an error
        goto throw_error;
    }
    return result;

throw_error:
    src = FormatResourceString(buffer, 0x18cf);
    count = 0x80;
    dst = exception.message;
    for (; count != 0; count = count - 1) {
        *(DWORD*)dst = *(DWORD*)src;
        src = src + 4;
        dst = dst + 4;
    }
    throw exception;
}

// Reads an 8-byte REG_BINARY value. FALSE if absent; throws on any other error or type.
// 0x00409c30
BOOL RegistryKey::QueryBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];
    CKitException exception;
    DWORD type;
    DWORD cbData;
    DWORD data[2] = {0, 0};
    BOOL result;
    LONG status;
    char* src;
    char* dst;
    int count;

    if (lpData == NULL) {
        return 0;
    }
    result = 0;
    cbData = 8;
    status = RegQueryValueExA(hKey, lpValueName, NULL, &type, (LPBYTE)data, &cbData);
    if (status == 0) {
        if (type != 3 || cbData != 8) {
LAB_004052c7:
            src = FormatResourceString(buffer, 0x18cf);
            count = 0x80;
            dst = exception.message;
            for (; count != 0; count = count - 1) {
                *(DWORD*)dst = *(DWORD*)src;
                src = src + 4;
                dst = dst + 4;
            }
            throw exception;
        }
        result = 1;
        ((DWORD*)lpData)[0] = data[0];
        ((DWORD*)lpData)[1] = data[1];
    } else if (status != 2) {
        goto LAB_004052c7;
    }
    return result;
}

// Reads a REG_DWORD value. FALSE if absent; throws on any other error or type.
// 0x00409cd0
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

// Writes a REG_SZ string value; throws on failure.
// 0x00409d70
void RegistryKey::SetString(LPCSTR lpValueName, LPCSTR lpValue)
{
    char buffer[512];
    CKitException exception;

    if (lpValue == NULL) {
        lpValue = "";
    }
    // FIXED (was ORIGINAL BUG): include the terminating NUL byte when writing REG_SZ
    if (RegSetValueExA(hKey, lpValueName, 0, REG_SZ, (const BYTE*)lpValue, strlen(lpValue) + 1) != 0) {
        exception = *(CKitException*)FormatResourceString(buffer, 0x18d0);
        throw exception;
    }
    return;
}

// Writes an 8-byte binary value.
// 0x00409df0: writes an 8-byte REG_BINARY value; throws CKitException (string 0x18d0) on failure.
void RegistryKey::SetBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];

    if (lpData == NULL || RegSetValueExA(hKey, lpValueName, 0, REG_BINARY, lpData, 8) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}

// ---- also in ChroniclesKit.exe -------------------------------------------------------------------

// Writes a REG_DWORD value; throws on failure.
// 0x00409e60
void RegistryKey::SetDword(LPCSTR lpValueName, DWORD dwValue)
{
    char buffer[512];

    if (RegSetValueExA(hKey, lpValueName, 0, REG_DWORD, (BYTE*)&dwValue, 4) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}

