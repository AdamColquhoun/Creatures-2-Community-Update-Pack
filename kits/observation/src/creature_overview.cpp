// ObservationKit.exe creature overview record: parses one creature's entry in the game's overview reply (name,
// moniker, sex, text columns and three numbers) for the Details page (src/details_page.cpp).
// Declarations: src/creature_overview.h.
#include <windows.h>
#include <stdlib.h>
#include "creature_overview.h"

// RE_CLASS(CCreatureOverview)
// RE_HOOK(Parse, 0x004075d0)
// ReadOverviewField 0x00407800 is a free function (address map name)

// Reads the ten fields of one record; returns the cursor after it (at the '&' or the end), or NULL if a field is too long.
// 0x004075d0
LPCSTR CCreatureOverview::Parse(LPCSTR reply)
{
    if (reply == NULL)
        return NULL;
    char field[256];
    LPCSTR cursor = reply;
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_name = field;
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_moniker = field;
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    if (field[0] == '1')
        m_sex = 'M';
    else if (field[0] == '2')
        m_sex = 'F';
    else
        m_sex = '?';
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_text0c = field;
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_text10 = field;
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_text14 = field;
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_text18 = field;
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_value1c = atoi(field);
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_value20 = atoi(field);
    if (!ReadOverviewField(&cursor, field, sizeof field))
        return NULL;
    m_value24 = atoi(field);
    return cursor;
}

// Copies one field and skips the '|' after it; a '&' (end of record) is left for the caller.
// 0x00407800
BOOL __stdcall ReadOverviewField(LPCSTR* cursor, char* buffer, int size)
{
    if (cursor == NULL || *cursor == NULL || buffer == NULL || size < 1) {
        if (buffer != NULL && size >= 1) {
            *buffer = '\0';
        }
        return FALSE;
    }
    const char* p = *cursor;
    char c = *p;
    if (c != '\0') {
        do {
            if (c == '|' || c == '&') {
                break;
            }
            if (size < 2) {  // too long: NUL-terminate buffer before failing
                *buffer = '\0';
                return FALSE;
            }
            *buffer = c;
            c = p[1];
            buffer++;
            p++;
            size--;
        } while (c != '\0');
    }
    if (*p == '|') {
        p++;
    }
    *buffer = '\0';
    *cursor = p;
    return TRUE;
}
