// ChroniclesKit.exe macro reply parsing: reads '|'-separated text and number fields from the game's
// reply to a CAOS macro. Declarations: src/macro_reply.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "macro_reply.h"

// RE_HOOK(ReadReplyField, 0x004068d0)
// RE_HOOK(ReadReplyInt, 0x00406920)
// RE_HOOK(IsReplyValid, 0x00406ad0)

static const char kFieldSeparator = '|';
static const int kIntFieldSize = 16;           // ReadReplyInt's field buffer (15 characters and the NUL)
static const char kInvalidReply[] = "0000";    // the one reply IsReplyValid rejects

// Reads the next text field of a macro reply.
// 0x004068d0: copies the field at *cursor (up to the next '|' or the end of the reply) into buffer, truncated to
// size - 1 characters and NUL-terminated, and moves *cursor past the field and its separator.
void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size)
{
    if (cursor == NULL || *cursor == NULL) {
        if (buffer != NULL && size > 0)
            buffer[0] = '\0';
        return;
    }
    int count = 0;
    LPCSTR p = *cursor;
    for (; *p != '\0' && *p != kFieldSeparator; p++) {
        if (buffer != NULL && count < size - 1)
            buffer[count++] = *p;
    }
    if (*p == kFieldSeparator)
        p++;
    *cursor = p;
    if (buffer != NULL && size > 0)
        buffer[count] = '\0';
}

// Reads the next field of a macro reply as a number.
// 0x00406920: the next field as a decimal number (atoi: 0 when it does not start with one)
int __cdecl ReadReplyInt(LPCSTR* cursor)
{
    char buffer[kIntFieldSize];
    ReadReplyField(cursor, buffer, sizeof(buffer));
    return atoi(buffer);
}

// FALSE if the reply is exactly "0000", which appears to be the game's "nothing found" answer.
// 0x00406ad0: (inlined strcmp)
BOOL __cdecl IsReplyValid(LPCSTR reply)
{
    return reply != NULL && strcmp(reply, kInvalidReply) != 0;
}
