// Shared "Kit" declarations for Creatures2.exe: the exception type thrown by the kit and file code, and the two
// printf-style helpers that fill a caller's buffer from a format string or a string resource. The same small library is
// also in ChroniclesKit.exe (its src/kit.h). Related: src/kits.h (the kit applets on the toolbar), src/format_string.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"

// Exception type from RTTI ".?AVCKitException@@", ThrowInfo 0x004699a0: no destructor, no copy constructor,
// 512 bytes -> bitwise-copied. `throw CKitException` by value emits that ThrowInfo.
// An error with a ready-made message, thrown by value. The game catches it and shows the text to the player.
class CKitException {
public:
    char message[512];  // the text shown to the player (NUL ended)
};
VALIDATE_SIZE(CKitException, 0x200);

// src/format_string.cpp (class 157)
// Formats into buffer (no size limit is checked) and returns buffer.
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x00421a30
// Same, with the format loaded from string resource id.
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x00421a50
