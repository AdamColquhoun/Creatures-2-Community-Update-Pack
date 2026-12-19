// OwnerKit.exe macro reply parsing (shared kit code, as in the other kits): the game answers a CAOS macro with its
// "putv" values joined by '|' (GameLink::SendMacro, src/game_link.h). Definitions are in src/macro_reply.cpp.

#pragma once
#include <windows.h>

void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);  // 0x00407b60
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // 0x00407bb0
float __cdecl ReadReplyFloat(LPCSTR* cursor);                         // HealthKit.exe 0x0040a750
BOOL __cdecl IsReplyValid(LPCSTR reply);                             // 0x00407d60 FALSE for the game's "0000" error reply
