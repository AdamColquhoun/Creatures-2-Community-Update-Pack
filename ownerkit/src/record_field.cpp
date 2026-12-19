// OwnerKit.exe: reading a "|" separated creature record field by field (the same code as Creatures2.exe's).
// Declaration: src/creature_register.h.
#include <windows.h>
#include "creature_register.h"

// RE_HOOK(ReadRecordField, 0x00404880)

// Copies the next field of a record and moves the cursor past its '|'.
// 0x00404880
CString __stdcall ReadRecordField(LPCSTR* cursor)
{
    char buffer[1024];
    UINT length = 0;
    LPCSTR p = *cursor;
    char c = *p;
    while (c != '\0' && c != '|') {
        if (length < 0x3fe) {  // ORIGINAL QUIRK: at most 1022 characters, one less than the 1024-byte buffer allows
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

