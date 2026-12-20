// ScienceKit.exe macro reply parsing (shared kit code, as in ObservationKit.exe / ChroniclesKit.exe; ReadReplyFloat is
// ScienceKit's own): reads the '|'-separated values of the game's answer to a CAOS macro. Declarations: src/macro_reply.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "macro_reply.h"

// Copies the next '|'-separated field of a reply into buffer (truncated to size - 1) and moves past it.
// RE_HOOK(ReadReplyField, 0x0040af60)
// RE_HOOK(ReadReplyInt, 0x0040afb0)
// RE_HOOK(ReadReplyFloat, 0x0040afe0)
// RE_HOOK(IsReplyValid, 0x0040b190)  // from ChroniclesKit.exe

// Copies the next '|'-separated field of a reply into `buffer` (truncated to `size`) and moves past the '|'.
// 0x0040af60
void __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size)
{
    int count = 0;
    LPCSTR p = *cursor;
    char c = *p;
    while (c != '\0' && c != '|') {
        if (count < size - 1) {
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
    buffer[count] = '\0';
}

// Reads the next reply field as an integer.
// 0x0040afb0
int __cdecl ReadReplyInt(LPCSTR* cursor)
{
    char buffer[16];
    ReadReplyField(cursor, buffer, 16);
    return atoi(buffer);
}

// Reads the next reply field as a number with a fraction.
// 0x0040afe0: the next field as a number (ScienceKit only; its callers store the result as a float)
float __cdecl ReadReplyFloat(LPCSTR* cursor)
{
    char buffer[32];
    ReadReplyField(cursor, buffer, sizeof(buffer));
    return (float)atof(buffer);
}

// Tells a real reply from the game's "0000" error reply.
// 0x0040b190
BOOL __cdecl IsReplyValid(LPCSTR reply)
{
    const BYTE* pReply = (const BYTE*)reply;
    const BYTE* pZeros = (const BYTE*)"0000"; // the game's reply when a macro failed
    BYTE bVar1;
    bool bLess;

    for (;;) {
        bVar1 = *pReply;
        bLess = bVar1 < *pZeros;
        if (bVar1 != *pZeros) {
            break;
        }
        if (bVar1 == 0) {
            return 0;
        }
        bVar1 = pReply[1];
        bLess = bVar1 < pZeros[1];
        if (bVar1 != pZeros[1]) {
            break;
        }
        pReply += 2;
        pZeros += 2;
        if (bVar1 == 0) {
            return 0;
        }
    }
    // RECONSTRUCTION NOTE: this is the compiler's inlined strcmp(reply, "0000") != 0, written out to match its code:
    // the expression is 1 for any difference (whichever way it compares) and is reached only when the strings differ.
    return (UINT)(1 - bLess != (UINT)(bLess != 0));
}

