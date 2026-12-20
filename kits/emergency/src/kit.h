// Emergency.exe: the kit exception type, a 512-byte error message thrown by value. Same library as in Launcher.exe and
// the other kits. RTTI: TypeDescriptor 0x00405040 (".?AVCKitException@@"); ThrowInfo 0x004045f0 (no destructor, no
// copy constructor, one CatchableType of size 0x200, so it is thrown and caught by bitwise copy). Dib::LoadBmp
// (0x00401030) throws it.
#pragma once
#include <windows.h>
#include "layout_check.h"

// An error message; thrown by casting a formatted char buffer to this type.
class CKitException {
public:
    char message[512];
};
VALIDATE_SIZE(CKitException, 0x200);

char* __cdecl FormatString(char* buffer, const char* format, ...);         // 0x00402bb0
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);            // 0x00402bd0
