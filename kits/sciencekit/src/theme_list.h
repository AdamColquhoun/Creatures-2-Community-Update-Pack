// ScienceKit.exe biochemistry "themes": named sets of the chemicals plotted on the biochemistry graph, so the player
// can switch between favourite sets. Kept in two parallel string arrays and saved as REG_SZ values of the "Themes"
// subkey of the kit's settings key (value name = theme name, value data = the chemical numbers, each followed by '|',
// -1 = empty slot). CBiochemPage holds one (+0x11aa8). No vtable; the constructor is inline (two CStringArray
// constructors in CBiochemPage's constructor) and the destructor implicit (out-of-line copy 0x00404130 for the unwind
// funclets). Definitions are in src/theme_list.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

class CThemeList {
public:
    CStringArray m_names;   // +0x00 theme names; theme 0 is the page's scratch theme ("current")
    CStringArray m_values;  // +0x14 "c0|c1|...|" chemical numbers of each theme

    BOOL Load(HKEY settings);                                // 0x00405680
    BOOL Save(HKEY settings);                                // 0x00405840
    CString GetName(int index) const;                        // 0x00405940
    void GetValues(int index, int* values, int count) const; // 0x00405960
    int Add(CString name, const int* values, int count);     // 0x00405ac0
    void SetValues(int index, const int* values, int count); // 0x00405b90
    void Remove(int index);                                  // 0x00405c30
};
VALIDATE_SIZE(CThemeList, 0x28);
VALIDATE_OFFSET(CThemeList, m_values, 0x14);
