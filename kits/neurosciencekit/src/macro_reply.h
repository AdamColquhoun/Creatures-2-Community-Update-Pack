// NeuroscienceKit.exe macro reply parsing (shared kit code, first seen in ChroniclesKit.exe): the game answers a CAOS macro with its "putv"
// values joined by '|' (GameLink::SendMacro, src/game_link.h). Definitions are in src/macro_reply.cpp.
#pragma once
#include <windows.h>

int __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);   // here at 0x00408a30 (EcologyKit.exe 0x00409840); returns the length copied
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // here at 0x00408a80 (EcologyKit.exe 0x00409890)
float __cdecl ReadReplyFloat(LPCSTR* cursor);                         // HealthKit.exe 0x0040a750 (not linked here)
BOOL __cdecl IsReplyValid(LPCSTR reply);                             // here at 0x00408c30 (OwnerKit.exe 0x00407d60); FALSE for the game's "0000" error reply
