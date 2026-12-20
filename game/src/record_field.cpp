// '|' separated record parsing for Creatures2.exe. Creature records (name, parents, birth date, ...) are stored as
// one text with fields separated by '|'; this reads them one at a time. Declaration: src/creature_register.h.
// Caller: the creature register (src/creature_register.cpp).
#include <windows.h>
#include "creature_register.h"

// RE_HOOK(ReadRecordField, 0x0040d7f0)

// Reads the next field from *cursor up to a '|' or the end of the text, and moves *cursor past the '|'.
// Fields longer than 1022 characters are cut short silently.
// 0x0040d7f0
CString __stdcall ReadRecordField(LPCSTR* cursor)
{
    char buffer[1024];
    UINT length = 0;
    LPCSTR p = *cursor;
    char c = *p;
    while (c != '\0' && c != '|') {
        if (length < 0x3fe) {  // keeps room for the NUL; byte 0x3ff of buffer is never used
            buffer[length] = c;
            length++;
        }
        p++;
        c = *p;
    }
    if (*p == '|') {
        p++;
    }
    *cursor = p;
    buffer[length] = '\0';
    return CString(buffer);
}
