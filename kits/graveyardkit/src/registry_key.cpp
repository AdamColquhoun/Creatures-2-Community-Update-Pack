// GraveyardKit.exe: thin wrapper over a Windows registry key, used to load and save the kit's
// settings. Same library code as Hatchery.exe and InjectorKit.exe. Every failure throws CKitException.
#include <windows.h>
#include <stddef.h>
#include <string.h>

// Layout checks; ghidra-bridge `export source-types` also reads these as type evidence.
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")

// RE_CLASS(RegistryKey)
// RE_HOOK(RegistryKey, 0x004082c0)
// RE_HOOK(~RegistryKey, 0x004082d0)
// RE_HOOK(Create, 0x004082e0)
// (not paired in GraveyardKit.exe: CreateUnder, ObservationKit.exe 0x004087f0)
// (not paired in GraveyardKit.exe: DeleteSubKey, ObservationKit.exe 0x00408bf0)
// RE_HOOK(Open, 0x00408370)
// RE_HOOK(Close, 0x004083e0)
// RE_HOOK(QueryString, 0x00408400)
// RE_HOOK(QueryBinary8, 0x004084b0)
// RE_HOOK(SetString, 0x004085f0)
// RE_HOOK(SetBinary8, 0x00408670)
// RE_HOOK(QueryDword, 0x00408550)
// RE_HOOK(SetDword, 0x004086e0)

// Message formatter used for the error texts (declared here rather than via kit.h).
// 0x00407eb0 (src/format_string.cpp): loads string resource `id` and formats it into `buffer`.
extern char* __cdecl FormatResourceString(char* buffer, UINT id, ...);

// Exception type from RTTI at 0x00410048 (".?AVCKitException@@").
// ThrowInfo 0x0040dc48: no destructor, no copy constructor, size 512 -> bitwise-copied.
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

// One open registry key; closed automatically when the object goes out of scope.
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
    BOOL QueryDword(LPCSTR lpValueName, DWORD* lpData);  // 0x00408550: REG_DWORD; FALSE if absent
    void SetDword(LPCSTR lpValueName, DWORD dwValue);    // 0x004086e0: REG_DWORD
};
VALIDATE_SIZE(RegistryKey, 0x4);
VALIDATE_OFFSET(RegistryKey, hKey, 0x0);

// Starts with no key open.
// 0x004082c0
RegistryKey::RegistryKey()
{
    hKey = 0;
}

// Closes the key if one is open.
// 0x004082d0
RegistryKey::~RegistryKey()
{
    if (hKey != 0) {
        Close();
        return;
    }
    return;
}

// Creates (or opens) a subkey with full access; optionally reports whether it was new.
// 0x004082e0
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
// 0x00408370: opens lpSubKey under hParent with KEY_ALL_ACCESS into hKey; throws CKitException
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
// 0x004083e0
void RegistryKey::Close()
{
    if (hKey != 0) {
        RegCloseKey(hKey);
        hKey = 0;
    }
}

// Reads a text value (REG_SZ or REG_EXPAND_SZ, up to 2 KB). FALSE if the value is absent.
// 0x00408400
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
        if (type != 1 && type != 2) {
            goto throw_error;
        }
        data[size < sizeof(data) ? size : sizeof(data) - 1] = '\0';
        value = (char*)data;
        result = 1;
    } else if (status != 2) {
        goto throw_error;
    }
    return result;

    // Any other error, or a value of the wrong type, throws string 0x18cf.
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

// Reads an 8-byte binary value (REG_BINARY). FALSE if the value is absent.
// 0x004084b0
BOOL RegistryKey::QueryBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];
    CKitException exception;
    DWORD type;
    DWORD cbData;
    DWORD data[2] = { 0, 0 };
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
LAB_004052c7:  // RECONSTRUCTION NOTE: label keeps Ghidra's name; the shared error path sits inside the type check.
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

// Reads a DWORD value. FALSE if the value is absent.
// 0x00408550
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

// Writes a text value.
// 0x004085f0
void RegistryKey::SetString(LPCSTR lpValueName, LPCSTR lpValue)
{
    char buffer[512];
    CKitException exception;

    if (lpValue == NULL) {
        lpValue = "";
    }
    // FIXED (was ORIGINAL QUIRK): include the terminating NUL byte in the size passed to RegSetValueExA for REG_SZ.
    if (RegSetValueExA(hKey, lpValueName, 0, REG_SZ, (const BYTE*)lpValue, strlen(lpValue) + 1) != 0) {
        exception = *(CKitException*)FormatResourceString(buffer, 0x18d0);
        throw exception;
    }
    return;
}

// Writes an 8-byte binary value.
// 0x00408670: writes an 8-byte REG_BINARY value; throws CKitException (string 0x18d0) on failure.
void RegistryKey::SetBinary8(LPCSTR lpValueName, BYTE* lpData)
{
    char buffer[512];

    if (lpData == NULL || RegSetValueExA(hKey, lpValueName, 0, REG_BINARY, lpData, 8) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}

// ---- DWORD helpers (first identified in ChroniclesKit.exe) ----------------------------------

// Writes a DWORD value.
// 0x004086e0
void RegistryKey::SetDword(LPCSTR lpValueName, DWORD dwValue)
{
    char buffer[512];

    if (RegSetValueExA(hKey, lpValueName, 0, REG_DWORD, (BYTE*)&dwValue, 4) != 0) {
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d0));
    }
    return;
}
