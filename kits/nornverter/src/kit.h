// NornVerter.exe shared "Kit" declarations: the error exception and the string formatting helpers (the same library as
// in the kit programs' src/kit.h).
#pragma once
#include <windows.h>
#include "layout_check.h"

// Exception type from RTTI ".?AVCKitException@@", ThrowInfo 0x004171c8: no destructor, no copy constructor,
// 512 bytes -> bitwise-copied. `throw CKitException` by value emits that ThrowInfo.
class CKitException {
public:
    char message[512];
};
VALIDATE_SIZE(CKitException, 0x200);

// src/format_string.cpp (class 157)
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x00407fc0
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x00407fe0
