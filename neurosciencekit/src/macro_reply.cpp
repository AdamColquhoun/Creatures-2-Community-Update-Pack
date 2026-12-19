// NeuroscienceKit.exe macro reply parsing (shared kit code; this copy follows EcologyKit.exe's, which came via
// ScienceKit.exe from ObservationKit.exe / ChroniclesKit.exe): reads the '|'-separated values of a CAOS macro reply,
// such as the brain pages' lobe and neuron lists. Declarations: src/macro_reply.h.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "macro_reply.h"

// RE_HOOK(ReadReplyField, 0x00408a30)
// RE_HOOK(ReadReplyInt, 0x00408a80)
// RE_HOOK(IsReplyValid, 0x00408c30)  // from OwnerKit.exe
// (not paired in NeuroscienceKit.exe: ReadReplyFloat, HealthKit.exe 0x0040a750)

// Copies the next '|'-separated reply field into buffer (truncated to fit) and moves the cursor past it.
// 0x00408a30
// Returns the number of characters stored (EcologyKit's CEcologySheet::ReadRooms EcologyKit.exe 0x004061a0 tests the result, which
// the relatives' callers ignore; the body leaves the count in eax after the terminator store, as every relative's copy).
int __cdecl ReadReplyField(LPCSTR* cursor, char* buffer, int size)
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
    return count;
}

// Reads the next reply field as an integer.
// 0x00408a80
int __cdecl ReadReplyInt(LPCSTR* cursor)
{
    char buffer[16];
    ReadReplyField(cursor, buffer, 16);
    return atoi(buffer);
}

// Tells a real reply from the game's "0000" error reply.
// 0x00408c30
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
