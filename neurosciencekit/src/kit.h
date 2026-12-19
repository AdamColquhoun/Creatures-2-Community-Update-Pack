// NeuroscienceKit.exe shared "Kit" declarations (the same library as in the other kits, byte-identical to Hatchery.exe's):
// the CKitException error type and the string-formatting helpers used throughout the program.
#pragma once
#include <windows.h>
#include "layout_check.h"

// The error type every kit throws: a 512-byte message, shown with Show. RTTI at 0x00410038 (".?AVCKitException@@").
// ThrowInfo 0x0040df00: no destructor, no copy constructor, size 512 -> bitwise-copied.
// `throw CKitException` by value emits that ThrowInfo.
class CKitException {
public:
    char message[512];
    void Show();  // 0x00408530: AfxMessageBox(message) (src/kit.cpp)
};
VALIDATE_SIZE(CKitException, 0x200);

// src/format_string.cpp
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x004084d0
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x004084f0
