// ObservationKit.exe shared "Kit" declarations (the same library as in the other kits, byte-identical to Hatchery.exe's):
// the CKitException error type and the string-formatting helpers used throughout the program.
#pragma once
#include <windows.h>
#include "layout_check.h"

// Exception type from RTTI at 0x0040f148 (".?AVCKitException@@").
// ThrowInfo 0x0040cea0: no destructor, no copy constructor, size 512 -> bitwise-copied.
// `throw CKitException` by value emits that ThrowInfo.
// The error every kit function throws: a ready-formatted message for the player.
class CKitException {
public:
    char message[512];
    void Show();  // 0x004073c0: AfxMessageBox(message) (src/kit.cpp)
};
VALIDATE_SIZE(CKitException, 0x200);

// src/format_string.cpp
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x00407360
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x00407380
