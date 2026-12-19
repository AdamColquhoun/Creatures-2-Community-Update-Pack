// ChroniclesKit.exe creature register: one creature's life record in the Chronicles game log (name, parents,
// birth time, state, sex, species, life stage), kept in a "cr_<moniker>" file (see src/game_log.h) and read
// and written by Serialize. The fields the history page (src/historical_page.cpp) shows are named after its
// columns; the others are not identified yet and keep their offsets as names. Members are in
// src/creature_register.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Base class without DECLARE_DYNAMIC (vtable 0x0040ba7c: CObject's GetRuntimeClass and Serialize; its
// implicit destructor is CObject's). Only CCreatureRegister derives from it.
class CCreatureRegisterBase : public CObject {};

// One creature's record. Field order matches the file format written by Serialize.
class CCreatureRegister : public CCreatureRegisterBase {  // vtable 0x0040ba68, CRuntimeClass 0x0040f2b8
public:
    DWORD m_value04;      // +0x04
    CString m_name;       // +0x08 "Name" column of the history page
    DWORD m_value0c;      // +0x0c
    CString m_mother;     // +0x10 "Mother" column ("-" when empty)
    DWORD m_value14;      // +0x14
    CString m_father;     // +0x18 "Father" column ("-" when empty)
    CString m_birthText;  // +0x1c m_birthTime formatted "%H:%M %b %d %Y" by the constructor
    CString m_text20;     // +0x20
    CString m_text24;     // +0x24
    CString m_text28;     // +0x28
    CString m_text2c;     // +0x2c
    CString m_text30;     // +0x30
    int m_state;          // +0x34 0 Alive, 1 Dead, 2 Exported (0 when constructed)
    int m_sex;            // +0x38 1 M, 2 F
    int m_value3c;        // +0x3c 0 when constructed
    CString m_text40;     // +0x40
    int m_value44;        // +0x44 -1 when constructed
    CTime m_time48;       // +0x48
    CTime m_birthTime;    // +0x4c "Born" column; CTime::GetCurrentTime() when constructed
    CTime m_time50;       // +0x50
    int m_value54;        // +0x54 0 when constructed
    int m_genus;          // +0x58 1 Norn, 2 Grendel, 3 Ettin
    int m_lifeStage;      // +0x5c 0 Baby .. 6 Senile (string resources 0x1901 + stage)
    BYTE m_bytes[256];    // +0x60

    CCreatureRegister();
    virtual ~CCreatureRegister();
    virtual void Serialize(CArchive& ar);  // vtable +0x08

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCCreatureRegister;  // 0x0040f2b8 (its _GetBaseClass is CGameLog::_GetBaseClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00
};
VALIDATE_SIZE(CCreatureRegister, 0x160);
VALIDATE_OFFSET(CCreatureRegister, m_value04, 0x04);
VALIDATE_OFFSET(CCreatureRegister, m_birthText, 0x1c);
VALIDATE_OFFSET(CCreatureRegister, m_state, 0x34);
VALIDATE_OFFSET(CCreatureRegister, m_text40, 0x40);
VALIDATE_OFFSET(CCreatureRegister, m_birthTime, 0x4c);
VALIDATE_OFFSET(CCreatureRegister, m_lifeStage, 0x5c);
VALIDATE_OFFSET(CCreatureRegister, m_bytes, 0x60);
