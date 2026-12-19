// Hatchery.exe kit declarations: the exception type thrown on errors and the string-format helpers. Same library
// as in the other kits.
#pragma once
#include <windows.h>
#include "layout_check.h"

// Exception type from RTTI at 0x0040a080 (".?AVCKitException@@").
// ThrowInfo 0x00408980: no destructor, no copy constructor, size 512 -> bitwise-copied.
// `throw CKitException` by value emits that ThrowInfo.
// An error message (512 bytes) thrown by value and shown with Show.
class CKitException {
public:
    char message[512];
    void Show();  // 0x00404ec0: AfxMessageBox(message) (src/kit.cpp)
};
VALIDATE_SIZE(CKitException, 0x200);

// src/format_string.cpp
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x00404e60
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x00404e80
