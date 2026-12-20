// ScienceKit.exe macro reply parsing (shared kit code, as in ChroniclesKit.exe): the game answers a CAOS macro with its
// "putv" values joined by '|' (GameLink::SendMacro, src/game_link.h). Definitions are in src/macro_reply.cpp.
#pragma once
#include <windows.h>

void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);  // 0x0040af60
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // 0x0040afb0
float __cdecl ReadReplyFloat(LPCSTR* cursor);                         // 0x0040afe0
BOOL __cdecl IsReplyValid(LPCSTR reply);                             // 0x0040b190 FALSE for the game's "0000" error reply
