// BreedersKit.exe parsing of the game's replies to CAOS macros (the same library as in the other kits): a reply is the
// "putv" values joined by '|'. Ported from HealthKit.exe (via ScienceKit.exe from ObservationKit.exe / ChroniclesKit.exe;
// ReadReplyFloat is ScienceKit's own and is not linked here). Declarations: src/macro_reply.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "macro_reply.h"

// RE_HOOK(ReadReplyField, 0x00409660)
// RE_HOOK(ReadReplyInt, 0x004096b0)
// (not paired in BreedersKit.exe: ReadReplyFloat, HealthKit.exe 0x0040a750)
// RE_HOOK(IsReplyValid, 0x00409860)  // from ChroniclesKit.exe

// Copies the next '|'-separated field of a reply into buffer (truncated to size - 1) and moves past it.
// 0x00409660
void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size)
{
    if (cursor == NULL || *cursor == NULL) {
        if (buffer != NULL && size > 0) {
            buffer[0] = '\0';
        }
        return;
    }
    int count = 0;
    LPCSTR p = *cursor;
    char c = *p;
    while (c != '\0' && c != '|') {
        if (buffer != NULL && count < size - 1) {
            buffer[count] = c;
            count++;
        }
        p++;
        c = *p;
    }
    if (*p == '|') {
        p++;
    }
    *cursor = p;
    if (buffer != NULL && size > 0) {
        buffer[count] = '\0';
    }
}

// Reads the next reply field as an integer.
// 0x004096b0
int __cdecl ReadReplyInt(LPCSTR* cursor)
{
    char buffer[16];
    ReadReplyField(cursor, buffer, 16);
    return atoi(buffer);
}

// Tells a real reply from the game's "0000" error reply.
// 0x00409860
BOOL __cdecl IsReplyValid(LPCSTR reply)
{
    return reply != NULL && strcmp(reply, "0000") != 0;
}

