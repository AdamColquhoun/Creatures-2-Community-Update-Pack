// BreedersKit.exe registry-key wrapper (shared kit code, ported from ChroniclesKit.exe, byte-identical to Hatchery.exe's).
// Used for the kit's own settings and to find the game's directories. The declarations below are local copies (from
// Ghidra evidence) so this file needs no MFC header.
#include <windows.h>
#include <stddef.h>
#include <string.h>

// Layout checks; ghidra-bridge `export source-types` also reads these as type evidence.
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")

// RE_CLASS(RegistryKey)
// RE_HOOK(RegistryKey, 0x00409af0)
// RE_HOOK(~RegistryKey, 0x00409b00)
// RE_HOOK(Create, 0x00409b10)
// (not paired in HealthKit.exe: CreateUnder, ObservationKit.exe 0x004087f0)
// (not paired in HealthKit.exe: DeleteSubKey, ObservationKit.exe 0x00408bf0)
// RE_HOOK(Open, 0x00409ba0)
// RE_HOOK(Close, 0x00409c10)
// RE_HOOK(QueryString, 0x00409c30)
// RE_HOOK(QueryBinary8, 0x00409ce0)
// RE_HOOK(SetString, 0x00409e20)
// RE_HOOK(SetBinary8, 0x00409ea0)
// RE_HOOK(QueryDword, 0x00409d80)
// RE_HOOK(SetDword, 0x00409f10)

// Local declaration of the shared message formatter (this file includes no kit header).
// 0x00409610 (src/format_string.cpp): loads string resource `id` and formats it into `buffer`.
extern char* __cdecl FormatResourceString(char* buffer, UINT id, ...);

// Exception type from RTTI at 0x00414038 (".?AVCKitException@@").
// ThrowInfo 0x00410d78: no destructor, no copy constructor, size 512 -> bitwise-copied.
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
    BOOL QueryDword(LPCSTR lpValueName, DWORD* lpData);  // 0x00409d80 (not in every kit): REG_DWORD; FALSE if absent
    void SetDword(LPCSTR lpValueName, DWORD dwValue);    // 0x00409f10 (not in every kit): REG_DWORD
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);

// Starts with no key open.
// 0x00409af0
RegistryKey::RegistryKey()
{
    hKey = 0;
}

// Closes the key if one is open.
// 0x00409b00
RegistryKey::~RegistryKey()
{
    if (hKey != 0) {
        Close();
        return;
    }
    return;
}

// Creates (or opens) a subkey with full access; throws CKitException (string 0x18ce) on failure.
// 0x00409b10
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

// Opens an existing key (the game's own settings key, for instance).
// 0x00409ba0: opens lpSubKey under hParent with KEY_ALL_ACCESS into hKey; throws CKitException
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
// 0x00409c10
void RegistryKey::Close()
{
    if (hKey != 0) {
        RegCloseKey(hKey);
        hKey = 0;
    }
}

// Reads a REG_SZ / REG_EXPAND_SZ value; FALSE if absent, CKitException (string 0x18cf) on any other error.
// 0x00409c30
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
        if (type != 1 && type != 2) {  // REG_SZ or REG_EXPAND_SZ
            goto throw_error;
        }
        data[size <= 0x800 ? size : 0x800] = '\0';
        value = (char*)data;
        result = 1;
    } else if (status != 2) {  // ERROR_FILE_NOT_FOUND: the value is absent, not an error
        goto throw_error;
    }
    return result;

throw_error:
    // RECONSTRUCTION NOTE: the 512-byte message is copied into the exception by hand, 4 bytes at a time, as the
    // original compiler emitted it for this function (the others copy it through a cast)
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

// Reads an 8-byte REG_BINARY value (e.g. the window position); FALSE if absent.
// 0x00409ce0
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

// Reads a REG_DWORD value; FALSE if absent.
// 0x00409d80
BOOL RegistryKey::QueryDword(LPCSTR lpValueName, DWORD* lpData)
{
    char buffer[512];
    DWORD exceptionCopy[128];
    DWORD value;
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

// Writes a REG_SZ value; throws CKitException (string 0x18d0) on failure.
// 0x00409e20
void RegistryKey::SetString(LPCSTR lpValueName, LPCSTR lpValue)
{
    char buffer[512];
    CKitException exception;

    if (lpValue == NULL) {
        lpValue = "";
    }
    // FIXED (was ORIGINAL QUIRK): include the terminating NUL byte required by RegSetValueEx for REG_SZ
    if (RegSetValueExA(hKey, lpValueName, 0, REG_SZ, (const BYTE*)lpValue, strlen(lpValue) + 1) != 0) {
        exception = *(CKitException*)FormatResourceString(buffer, 0x18d0);
        throw exception;
    }
    return;
}

// Used to save the window position.
// 0x00409ea0: writes an 8-byte REG_BINARY value; throws CKitException (string 0x18d0) on failure.
void RegistryKey::SetBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];

    if (lpData == NULL || RegSetValueExA(hKey, lpValueName, 0, REG_BINARY, lpData, 8) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}

// ---- not in every kit (first found in ChroniclesKit.exe) -------------------------------------------------------------------

// Writes a REG_DWORD value; throws CKitException (string 0x18d0) on failure.
// 0x00409f10
void RegistryKey::SetDword(LPCSTR lpValueName, DWORD dwValue)
{
    char buffer[512];

    if (RegSetValueExA(hKey, lpValueName, 0, REG_DWORD, (BYTE*)&dwValue, 4) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}

