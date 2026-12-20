// ChroniclesKit.exe macro reply parsing: helpers that split the game's answer to a CAOS macro into fields.
// The game joins the macro's "putv" values with '|' (GameLink::SendMacro, src/game_link.h).
// Definitions are in src/macro_reply.cpp.
#pragma once
#include <windows.h>

void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);  // 0x004068d0
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // 0x00406920
BOOL __cdecl IsReplyValid(LPCSTR reply);                              // 0x00406ad0
