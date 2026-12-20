// Launcher.exe: the exception thrown by the shared kit code (Dib, the World Switcher), a 512-byte message recovered
// from its use and copy size, and the message helpers of src/format_string.cpp. Shared with the other executables.
#pragma once
#include <windows.h>
#include "layout_check.h"

class CKitException {
public:
    char message[512];
};
VALIDATE_SIZE(CKitException, 0x200);

char* __cdecl FormatString(char* buffer, const char* format, ...);
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);
