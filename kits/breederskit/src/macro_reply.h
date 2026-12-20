// BreedersKit.exe macro reply parsing (shared library, ported from ObservationKit.exe / ChroniclesKit.exe): the game
// answers a CAOS macro with its "putv" values joined by '|' (GameLink::SendMacro, src/game_link.h). Definitions are in
// src/macro_reply.cpp.
#pragma once
#include <windows.h>

void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);  // 0x00409660
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // 0x004096b0
float __cdecl ReadReplyFloat(LPCSTR* cursor);                         // HealthKit.exe 0x0040a750
BOOL __cdecl IsReplyValid(LPCSTR reply);                             // 0x00409860 FALSE for the game's "0000" error reply
