// ObservationKit.exe alarm: one entry of the Alarms page, "warn when chemical C of creature X (or of any
// creature) is greater / less than T". It builds the CAOS test the page sends to the game and the registry value it is
// saved as. Definitions are in src/alarm.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

// One chemical alarm rule.
class CAlarm {  // 0x1c bytes, no vtable
public:
    BOOL m_enabled;      // +0x00 checked in the alarm list
    BOOL m_textValid;    // +0x04 m_text matches the fields below
    CString m_text;      // +0x08 the CAOS test (BuildText)
    long m_creature;     // +0x0c moniker of the creature watched, 0 = any creature
    CString m_operator;  // +0x10 "gt" or "lt"
    int m_chemical;      // +0x14 chemical number (0 .. 255)
    int m_threshold;     // +0x18

    CAlarm();                                      // 0x00401000
    ~CAlarm();                                     // 0x00402860
    void GetRegistryValue(CString& value) const;   // 0x00401070
    void Parse(LPCSTR value);                      // 0x004010a0 (the registry value written by GetRegistryValue)
    LPCSTR GetText();                              // 0x00401120
    void SetCreature(long creature);               // 0x00401140
    void SetOperator(LPCSTR op);                   // 0x00401160
    void SetChemical(int chemical);                // 0x00401180
    void SetThreshold(int threshold);              // 0x004011a0
    void BuildText();                              // 0x004011c0
};
VALIDATE_SIZE(CAlarm, 0x1c);
VALIDATE_OFFSET(CAlarm, m_creature, 0x0c);
VALIDATE_OFFSET(CAlarm, m_threshold, 0x18);
