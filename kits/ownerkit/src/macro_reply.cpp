// OwnerKit.exe parsing of the game's replies to CAOS macros (the same library as in the other kits): a reply is the
// "putv" values joined by '|'. ReadReplyFloat (ScienceKit's own) is not linked here. Declarations: src/macro_reply.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "macro_reply.h"

// RE_HOOK(ReadReplyField, 0x00407b60)
// RE_HOOK(ReadReplyInt, 0x00407bb0)

// (not paired in OwnerKit.exe: ReadReplyFloat, HealthKit.exe 0x0040a750)
// RE_HOOK(IsReplyValid, 0x00407d60)  // from ChroniclesKit.exe

// Copies the next '|'-separated field of a reply into buffer (truncated to size - 1) and moves past it.
// 0x00407b60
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
// 0x00407bb0
int __cdecl ReadReplyInt(LPCSTR* cursor)
{
    char buffer[16];
    ReadReplyField(cursor, buffer, 16);
    return atoi(buffer);
}

// Tells a real reply from the game's "0000" error reply.
// 0x00407d60
BOOL __cdecl IsReplyValid(LPCSTR reply)
{
    const BYTE* pReply = (const BYTE*)reply;
    const BYTE* pZeros = (const BYTE*)"0000";  // the game's reply when a macro failed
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

