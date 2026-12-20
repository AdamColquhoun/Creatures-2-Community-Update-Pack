// ObservationKit.exe macro reply parsing (the same code as ChroniclesKit.exe's): the game answers a CAOS macro with its "putv"
// values joined by '|' (GameLink::SendMacro, src/game_link.h). Definitions are in src/macro_reply.cpp.
#pragma once
#include <windows.h>

void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);  // 0x004073d0
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // 0x00407420
