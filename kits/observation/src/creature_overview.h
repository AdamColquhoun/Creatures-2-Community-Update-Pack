// ObservationKit.exe creature overview record: one creature of the game's "dde: getb ovvd" reply, shown
// as a row of the Details page. Fields are '|'-separated, records '&'-separated. Definitions: src/creature_overview.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

// One creature's row of the Details page, as the game reports it.
class CCreatureOverview {   // 0x28 bytes, no vtable (ctor 0x00406530 / dtor 0x004065b0 compiler-generated)
public:
    CString m_name;         // +0x00 column 0
    CString m_moniker;      // +0x04 moniker as decimal text (item data)
    char m_sex;             // +0x08 'M' (1), 'F' (2) or '?'
    CString m_text0c;       // +0x0c column 1
    CString m_text10;       // +0x10 column 2
    CString m_text14;       // +0x14
    CString m_text18;       // +0x18 column 3
    int m_value1c;          // +0x1c
    int m_value20;          // +0x20
    int m_value24;          // +0x24

    LPCSTR Parse(LPCSTR reply);  // 0x004075d0: the cursor after this record, NULL when a field is too long
};
VALIDATE_SIZE(CCreatureOverview, 0x28);
VALIDATE_OFFSET(CCreatureOverview, m_sex, 0x08);
VALIDATE_OFFSET(CCreatureOverview, m_value1c, 0x1c);

// 0x00407800: copies the field at *cursor (up to '|', '&' or the end) into buffer and skips a '|'; FALSE (cursor
// unchanged) when the field does not fit in size - 1 characters
BOOL __stdcall ReadOverviewField(LPCSTR* cursor, char* buffer, int size);
