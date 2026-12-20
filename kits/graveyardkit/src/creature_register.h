// GraveyardKit.exe: the creature register, one creature's record in the game log (same code as
// OwnerKit.exe), kept in a "cr_<moniker>" file (see src/game_log.h) and read and written by Serialize.
// The Graveyard kit reads it to show dead creatures and their gravestones. Fields shown by OwnerKit's
// history page are named after its columns; the others are not identified yet and
// keep their offsets as names. Members are in src/creature_register.cpp; the DECLARE_SERIAL members are
// written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Base class without DECLARE_DYNAMIC (vtable 0x0040c9a4: CObject's GetRuntimeClass and Serialize; its
// implicit destructor is CObject's). Only CCreatureRegister derives from it.
class CCreatureRegisterBase : public CObject {};

// One creature's life record: names, parents, owner details, dates and the gravestone settings.
class CCreatureRegister : public CCreatureRegisterBase {  // vtable 0x0040c990, CRuntimeClass 0x00410270
public:
    DWORD m_value04;      // +0x04 the moniker: four characters, the first in the low byte (CGraveWnd::LoadPhotos)
    CString m_name;       // +0x08 "Name" column of the history page
    DWORD m_motherMoniker; // +0x0c the mother's moniker, 0 = none (OwnerKit: CCertificatePage::Update loads her register)
    CString m_mother;     // +0x10 "Mother" column ("-" when empty)
    DWORD m_fatherMoniker; // +0x14 the father's moniker, 0 = none (OwnerKit: CCertificatePage::Update)
    CString m_father;     // +0x18 "Father" column ("-" when empty)
    CString m_birthText;  // +0x1c m_birthTime formatted "%H:%M %b %d %Y" by the constructor
    CString m_text20;     // +0x20
    CString m_ownerName;  // +0x24 the owner's name (OwnerKit: COwnerPage's owner name box 0x41f)
    CString m_ownerHomepage;  // +0x28 (COwnerPage's homepage box 0x420)
    CString m_ownerNotes; // +0x2c (COwnerPage's notes box 0x41e)
    CString m_ownerEmail; // +0x30 (COwnerPage's e-mail box 0x423)
    int m_state;          // +0x34 0 Alive, 1 Dead, 2 Exported (0 when constructed)
    int m_sex;            // +0x38 1 M, 2 F
    int m_value3c;        // +0x3c 0 when constructed
    CString m_text40;     // +0x40 the epitaph (CGraveWnd's edit box / engraving)
    int m_value44;        // +0x44 -1 when constructed; the photo shown on the gravestone (album index, -1 = none: CGraveWnd)
    CTime m_time48;       // +0x48 the time of death (CGraveWnd's "Died" line)
    CTime m_birthTime;    // +0x4c "Born" column; CTime::GetCurrentTime() when constructed
    CTime m_time50;       // +0x50
    int m_value54;        // +0x54 0 when constructed; nonzero: the Graveyard page lists the dead creature (CGraveyardPage::FillList, with m_state 1)
    int m_genus;          // +0x58 1 Norn, 2 Grendel, 3 Ettin
    int m_lifeStage;      // +0x5c 0 Baby .. 6 Senile (string resources 0x1901 + stage)
    BYTE m_bytes[256];    // +0x60

    CCreatureRegister();
    virtual ~CCreatureRegister();
    virtual void Serialize(CArchive& ar);  // vtable +0x08
    // OwnerKit.exe 0x004045a0: text "n|name|n|mother|n|father|text1c|text20|text24|text28|text2c|text30|state|sex|n3c" (fields at
    // +0x04 .. +0x3c in that order, numbers by strtoul / atoi)
    void ParseRecord(LPCSTR text);
    // OwnerKit.exe 0x00404540 the record ParseRecord reads, written into text (CString::Format, every field followed by '|'); its length
    int FormatRecord(CString& text);

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCCreatureRegister;  // 0x00410270 (its _GetBaseClass is CGameLog::_GetBaseClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00
};
VALIDATE_SIZE(CCreatureRegister, 0x160);
VALIDATE_OFFSET(CCreatureRegister, m_value04, 0x04);
VALIDATE_OFFSET(CCreatureRegister, m_name, 0x08);
VALIDATE_OFFSET(CCreatureRegister, m_motherMoniker, 0x0c);
VALIDATE_OFFSET(CCreatureRegister, m_mother, 0x10);
VALIDATE_OFFSET(CCreatureRegister, m_fatherMoniker, 0x14);
VALIDATE_OFFSET(CCreatureRegister, m_father, 0x18);
VALIDATE_OFFSET(CCreatureRegister, m_birthText, 0x1c);
VALIDATE_OFFSET(CCreatureRegister, m_ownerName, 0x24);
VALIDATE_OFFSET(CCreatureRegister, m_ownerHomepage, 0x28);
VALIDATE_OFFSET(CCreatureRegister, m_ownerNotes, 0x2c);
VALIDATE_OFFSET(CCreatureRegister, m_ownerEmail, 0x30);
VALIDATE_OFFSET(CCreatureRegister, m_state, 0x34);
VALIDATE_OFFSET(CCreatureRegister, m_text40, 0x40);
VALIDATE_OFFSET(CCreatureRegister, m_birthTime, 0x4c);
VALIDATE_OFFSET(CCreatureRegister, m_lifeStage, 0x5c);
VALIDATE_OFFSET(CCreatureRegister, m_bytes, 0x60);

// OwnerKit.exe 0x00404880: copies the next field of a "|" separated record (at most 1022 characters) and advances *cursor past the
// separator
CString __stdcall ReadRecordField(LPCSTR* cursor);
