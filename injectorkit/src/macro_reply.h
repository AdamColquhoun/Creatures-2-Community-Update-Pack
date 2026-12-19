// InjectorKit.exe macro reply parsing (the same library as in the other kits): the game answers a CAOS macro with its
// "putv" values joined by '|' (GameLink::SendMacro, src/game_link.h). Definitions are in src/macro_reply.cpp, which
// InjectorKit.exe does not link; the declarations are kept because the header is shared.
#pragma once
#include <windows.h>

int __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size);   // EcologyKit.exe 0x00409840 returns the length copied (not linked into InjectorKit.exe)
int __cdecl ReadReplyInt(LPCSTR* cursor);                             // EcologyKit.exe 0x00409890 (not linked into InjectorKit.exe)
float __cdecl ReadReplyFloat(LPCSTR* cursor);                         // HealthKit.exe 0x0040a750
BOOL __cdecl IsReplyValid(LPCSTR reply);                             // OwnerKit.exe 0x00407d60 FALSE for the game's "0000" error reply
