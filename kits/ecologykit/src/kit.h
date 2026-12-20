// EcologyKit.exe: shared "Kit" declarations (the same library as in the other kit programs): the error
// exception thrown when talking to the game fails, and the resource-string formatters.
#pragma once
#include <windows.h>
#include "layout_check.h"

// Carries a 512-byte error message; caught by the UI code and shown with Show().
// Exception type from RTTI at 0x00411108 (".?AVCKitException@@").
// ThrowInfo 0x0040ee00: no destructor, no copy constructor, size 512 -> bitwise-copied.
// `throw CKitException` by value emits that ThrowInfo.
class CKitException {
public:
    char message[512];
    void Show();  // 0x00408580: AfxMessageBox(message) (src/kit.cpp)
};
VALIDATE_SIZE(CKitException, 0x200);

// src/format_string.cpp
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x00408520
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x00408540
