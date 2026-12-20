// EcologyKit.exe: parsing of the game's replies to CAOS macros (shared library code): the game answers a macro with its "putv"
// values joined by '|' (GameLink::SendMacro, src/game_link.h). Definitions are in src/macro_reply.cpp.
#pragma once
#include <windows.h>

int __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);   // 0x00409840 returns the length copied
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // 0x00409890
float __cdecl ReadReplyFloat(LPCSTR* cursor);                         // HealthKit.exe 0x0040a750
BOOL __cdecl IsReplyValid(LPCSTR reply);                             // OwnerKit.exe 0x00407d60 FALSE for the game's "0000" error reply
