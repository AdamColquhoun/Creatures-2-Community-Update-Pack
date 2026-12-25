// EcologyKit.exe: parsing of the game's replies to CAOS macros (shared library code, the same as in
// OwnerKit.exe, ScienceKit.exe, ObservationKit.exe and ChroniclesKit.exe; ReadReplyFloat is HealthKit's).
// The game answers with its "putv" values joined by '|'. Declarations: src/macro_reply.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "macro_reply.h"

// RE_HOOK(ReadReplyField, 0x00409840)
// RE_HOOK(ReadReplyInt, 0x00409890)
// (not paired in OwnerKit.exe: ReadReplyFloat, HealthKit.exe 0x0040a750)
// (not paired in EcologyKit.exe: IsReplyValid, OwnerKit.exe 0x00407d60)

// Copies the next '|'-separated field of a reply into buffer (truncated to size-1) and moves the cursor past it.
// 0x00409840
// Returns the number of characters stored (CEcologySheet::ReadRooms 0x004061a0 tests the result, which
// the other kits' callers ignore; the body leaves the count in eax after the terminator store, as every relative's copy).
int __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size)
{
    if (cursor == NULL || *cursor == NULL) {
        if (buffer != NULL && size > 0) {
            buffer[0] = '\0';
        }
        return 0;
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
    return count;
}

// Reads the next reply field as an integer (at most 15 digits).
// 0x00409890
int __cdecl ReadReplyInt(LPCSTR* cursor)
{
    char buffer[16];
    ReadReplyField(cursor, buffer, 16);
    return atoi(buffer);
}

