// GraveyardKit.exe: shared "Kit" declarations used by several units: the error exception and the
// message formatters. Same library code as in the other kit programs.
#pragma once
#include <windows.h>
#include "layout_check.h"

// Thrown by registry, game-link and file code; carries a ready-formatted 512-byte message.
// Exception type from RTTI at 0x00410048 (".?AVCKitException@@").
// ThrowInfo 0x0040dc48: no destructor, no copy constructor, size 512 -> bitwise-copied.
// `throw CKitException` by value emits that ThrowInfo.
class CKitException {
public:
    char message[512];
    void Show();  // 0x00407ef0: AfxMessageBox(message) (src/kit.cpp)
};
VALIDATE_SIZE(CKitException, 0x200);

// Message formatters (src/format_string.cpp).
char* __cdecl FormatString(char* buffer, const char* format, ...);  // 0x00407e90
char* __cdecl FormatResourceString(char* buffer, UINT id, ...);     // 0x00407eb0
