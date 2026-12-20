// Creatures2.exe creature register: one creature's entry in the game log, the family history the player can browse.
//
// Every creature carries one of these (Creature::m_register). It records who the creature is, who its parents are,
// when it was born, whether it is alive, dead or exported, and (at death) its chemical levels. The game log
// (src/game_log.h) keeps each one in a "cr_<moniker>" file, read and written by Serialize. The layout is the same as
// the kits' CCreatureRegister. The kits can also ask for a short text form ("data" in src/macro.cpp: WriteRecord);
// ParseRecord reads that form back into the first fields.
//
// Members are in src/creature_register.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "persistent_object.h"
#include "layout_check.h"

// One creature's family-history record.
class CCreatureRegister : public PersistentObject {  // vtable 0x00463864, CRuntimeClass 0x004709c0
public:
    DWORD m_value04;      // +0x04 the creature's moniker (its genome file id; Creature::InitRegister)
    CString m_name;       // +0x08 "Name" column of the history page
    DWORD m_value0c;      // +0x0c the mother's moniker
    CString m_mother;     // +0x10 "Mother" column ("-" when empty)
    DWORD m_value14;      // +0x14 the father's moniker
    CString m_father;     // +0x18 "Father" column ("-" when empty)
    CString m_birthText;  // +0x1c m_birthTime formatted "%H:%M %b %d %Y" by the constructor
    CString m_text20;     // +0x20 the birthplace ("The birthplace" from Creature::InitRegister)
    CString m_text24;     // +0x24
    CString m_text28;     // +0x28
    CString m_text2c;     // +0x2c
    CString m_text30;     // +0x30
    int m_state;          // +0x34 0 Alive, 1 Dead, 2 Exported (0 when constructed)
    int m_sex;            // +0x38 1 M, 2 F
    int m_value3c;        // +0x3c 0 when constructed
    CString m_text40;     // +0x40
    int m_value44;        // +0x44 -1 when constructed
    CTime m_time48;       // +0x48 the time of death (set when m_state becomes 1)
    CTime m_birthTime;    // +0x4c "Born" column; CTime::GetCurrentTime() when constructed
    CTime m_time50;       // +0x50
    int m_value54;        // +0x54 0 when constructed
    int m_genus;          // +0x58 1 Norn, 2 Grendel, 3 Ettin
    int m_lifeStage;      // +0x5c 0 Baby .. 6 Senile (string resources 0x1901 + stage)
    BYTE m_bytes[256];    // +0x60 the 256 chemical concentrations at death

    CCreatureRegister();
    virtual ~CCreatureRegister();
    virtual void Serialize(CArchive& ar);  // vtable +0x08 (0x0040ce70)
    // 0x0040d510: text "n|name|n|mother|n|father|text1c|text20|text24|text28|text2c|text30|state|sex|n3c" (fields at
    // +0x04 .. +0x3c in that order, numbers by strtoul / atoi)
    void ParseRecord(LPCSTR text);
    // 0x0040d420 the record ParseRecord reads, written into text (CString::Format, every field followed by '|'); its length
    int FormatRecord(CString& text);
    // 0x0040d480 FormatRecord into a temporary, copied to out; the length
    int WriteRecord(char* out);

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCCreatureRegister;  // 0x004709c0 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject); shared by many classes)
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

// 0x0040d7f0: copies the next field of a "|" separated record (at most 1022 characters) and advances *cursor past the
// separator
CString __stdcall ReadRecordField(LPCSTR* cursor);
