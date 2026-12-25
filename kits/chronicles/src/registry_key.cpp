// ChroniclesKit.exe registry-key wrapper: opens, reads and writes keys under the game's registry
// settings, throwing CKitException on failure. Shared library code, byte-identical to Hatchery.exe
// apart from QueryDword/SetDword, which only ChroniclesKit has.
// Declarations are taken from Ghidra evidence; unresolved names keep address placeholders.
#include <windows.h>
#include <stddef.h>
#include <string.h>

// Layout checks; ghidra-bridge `export source-types` also reads these as type evidence.
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")

// RE_CLASS(RegistryKey)
// RE_HOOK(RegistryKey, 0x00406b20)
// RE_HOOK(~RegistryKey, 0x00406b30)
// RE_HOOK(Create, 0x00406b40)
// (not linked into ChroniclesKit.exe: CreateUnder, Hatchery.exe 0x00405100)
// RE_HOOK(Open, 0x00406bd0)
// RE_HOOK(Close, 0x00406c40)
// RE_HOOK(QueryString, 0x00406c60)
// RE_HOOK(QueryBinary8, 0x00406d10)
// RE_HOOK(SetString, 0x00406e50)
// RE_HOOK(SetBinary8, 0x00406ed0)
// RE_HOOK(QueryDword, 0x00406db0)
// RE_HOOK(SetDword, 0x00406f40)

// This file declares what it needs itself instead of including kit.h and mfc_app.h.
// 0x00406880 (src/format_string.cpp): loads string resource `id` and formats it into `buffer`.
extern char* __cdecl FormatResourceString(char* buffer, UINT id, ...);

// Exception type from RTTI at 0x0040f090 (".?AVCKitException@@").
// ThrowInfo 0x0040cb70: no destructor, no copy constructor, size 512 -> bitwise-copied.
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
    void Open(HKEY hParent, LPCSTR lpSubKey);
    void Close();
    BOOL QueryString(LPCSTR lpValueName, CString& value);
    BOOL QueryBinary8(LPCSTR lpValueName, BYTE* lpData);
    void SetString(LPCSTR lpValueName, LPCSTR lpValue);
    void SetBinary8(LPCSTR lpValueName, BYTE* lpData);
    BOOL QueryDword(LPCSTR lpValueName, DWORD* lpData);  // 0x00406db0 (ChroniclesKit only): REG_DWORD; FALSE if absent
    void SetDword(LPCSTR lpValueName, DWORD dwValue);    // 0x00406f40 (ChroniclesKit only): REG_DWORD
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);

// A wrapper with no key open.
// 0x00406b20
RegistryKey::RegistryKey()
{
    hKey = 0;
}

// Closes the key if one is open.
// 0x00406b30
RegistryKey::~RegistryKey()
{
    if (hKey != 0) {
        Close();
        return;
    }
    return;
}

// Creates (or opens, if it exists) a subkey with full access; throws string 0x18ce on failure.
// 0x00406b40
void RegistryKey::Create(HKEY hParent, LPCSTR lpSubKey, DWORD* lpdwDisposition)
{
    char buffer[512];
    DWORD disposition;
    char emptyClass[] = "";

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

// Creates a subkey under another open RegistryKey.
// Hatchery.exe 0x00405100
void RegistryKey::CreateUnder(const RegistryKey& parent, LPCSTR lpSubKey, DWORD* lpdwDisposition)
{
    Create(parent.hKey, lpSubKey, lpdwDisposition);
}

// Opens an existing subkey.
// 0x00406bd0: opens lpSubKey under hParent with KEY_ALL_ACCESS into hKey; throws CKitException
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
// 0x00406c40
void RegistryKey::Close()
{
    if (hKey != 0) {
        RegCloseKey(hKey);
        hKey = 0;
    }
}

// Reads a string value (REG_SZ or REG_EXPAND_SZ). FALSE if it does not exist; throws on other errors.
// FIXED (was ORIGINAL BUG): reserve an extra byte and explicitly NUL-terminate data at size so unterminated/2048-byte strings cannot read past data
// 0x00406c60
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
    BYTE data[2049];
    BOOL result;

    result = 0;
    size = 0x800;
    status = RegQueryValueExA(hKey, lpValueName, NULL, &type, data, &size);
    if (status == 0) {
        if (type != 1 && type != 2) {
            goto throw_error;
        }
        data[size <= 0x800 ? size : 0x800] = '\0';
        value = (char*)data;
        result = 1;
    } else if (status != 2) {
        goto throw_error;
    }
    return result;

// RECONSTRUCTION NOTE: an inlined 512-byte copy of the message into the exception, as the compiler emitted it.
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

// Reads an 8-byte binary value. FALSE if it does not exist; throws on other errors or the wrong type.
// 0x00406d10
BOOL RegistryKey::QueryBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];
    CKitException exception;
    DWORD type;
    DWORD cbData;
    DWORD data[2];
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
// RECONSTRUCTION NOTE: the label keeps the Hatchery.exe address it was decompiled from.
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

// Writes a string value; throws string 0x18d0 on failure.
// FIXED (was ORIGINAL QUIRK): include the terminating NUL byte expected by RegSetValueEx for REG_SZ
// 0x00406e50
void RegistryKey::SetString(LPCSTR lpValueName, LPCSTR lpValue)
{
    char buffer[512];
    CKitException exception;

    if (lpValue == NULL) {
        lpValue = "";
    }
    if (RegSetValueExA(hKey, lpValueName, 0, REG_SZ, (const BYTE*)lpValue, strlen(lpValue) + 1) != 0) {
        exception = *(CKitException*)FormatResourceString(buffer, 0x18d0);
        throw exception;
    }
    return;
}

// Writes an 8-byte binary value.
// 0x00406ed0: writes an 8-byte REG_BINARY value; throws CKitException (string 0x18d0) on failure.
void RegistryKey::SetBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];

    if (lpData == NULL || RegSetValueExA(hKey, lpValueName, 0, REG_BINARY, lpData, 8) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}

// ---- ChroniclesKit.exe only -------------------------------------------------------------------

static const UINT IDS_ERROR_READING_REGISTRY = 0x18cf;  // "Error reading registry"
static const UINT IDS_ERROR_WRITING_REGISTRY = 0x18d0;  // "Error while writing to registry"

// Reads a number setting.
// 0x00406db0: reads a REG_DWORD value into *lpData. FALSE (and *lpData untouched) when the value does not exist;
// throws CKitException (string 0x18cf) for any other failure or a value of another type.
BOOL RegistryKey::QueryDword(LPCSTR lpValueName, DWORD* lpData)
{
    if (lpData == NULL)
        return FALSE;
    DWORD value;
    DWORD type;
    DWORD size = sizeof(value);
    LONG status = RegQueryValueExA(hKey, lpValueName, NULL, &type, (LPBYTE)&value, &size);
    if (status == ERROR_FILE_NOT_FOUND)
        return FALSE;
    if (status != ERROR_SUCCESS || type != REG_DWORD || size != sizeof(value)) {
        char message[sizeof(CKitException)];
        throw *(CKitException*)FormatResourceString(message, IDS_ERROR_READING_REGISTRY);
    }
    *lpData = value;
    return TRUE;
}

// Writes a number setting.
// 0x00406f40: writes a REG_DWORD value; throws CKitException (string 0x18d0) on failure.
void RegistryKey::SetDword(LPCSTR lpValueName, DWORD dwValue)
{
    if (RegSetValueExA(hKey, lpValueName, 0, REG_DWORD, (BYTE*)&dwValue, sizeof(dwValue)) != ERROR_SUCCESS) {
        char message[sizeof(CKitException)];
        throw *(CKitException*)FormatResourceString(message, IDS_ERROR_WRITING_REGISTRY);
    }
}
