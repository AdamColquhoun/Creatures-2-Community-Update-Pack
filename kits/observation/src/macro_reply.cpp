// ObservationKit.exe macro reply parsing (the same code as ChroniclesKit.exe's; its IsReplyValid is not linked here):
// splits the game's '|'-separated reply to a CAOS macro into fields. Used by the alarms (src/alarm.cpp).
// Declarations: src/macro_reply.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "macro_reply.h"

// RE_HOOK(ReadReplyField, 0x004073d0)
// RE_HOOK(ReadReplyInt, 0x00407420)

// Copies the next '|'-separated field into buffer (truncated to size - 1 characters) and moves past the '|'.
// 0x004073d0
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

// Reads the next reply field as an integer (at most 15 digits).
// 0x00407420
int __cdecl ReadReplyInt(LPCSTR* cursor)
{
    char buffer[16];
    ReadReplyField(cursor, buffer, 16);
    return atoi(buffer);
}

