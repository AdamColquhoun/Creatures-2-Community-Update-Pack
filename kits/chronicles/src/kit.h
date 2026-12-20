// Shared ChroniclesKit.exe "Kit" declarations used by several units: the error exception thrown when
// talking to the game or reading files fails, and the string formatters. Byte-identical to Hatchery.exe.
#pragma once
#include <windows.h>
#include "layout_check.h"

// Error carrying a ready-formatted message; thrown by value and shown with Show().
// Exception type from RTTI at 0x0040f090 (".?AVCKitException@@").
// ThrowInfo 0x0040cb70: no destructor, no copy constructor, size 512 -> bitwise-copied.
// `throw CKitException` by value emits that ThrowInfo.
class CKitException {
public:
    char message[512];
    void Show();  // 0x004068c0: AfxMessageBox(message) (src/kit.cpp)
};
VALIDATE_SIZE(CKitException, 0x200);

// sprintf-style helpers that format into a caller's buffer and return it.
// src/format_string.cpp
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x00406860
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x00406880
