// OwnerKit.exe owner page: the "Owner" tab (dialog 0x88), a CBasePage (tiled sheet wallpaper)
// that shows the selected creature's name, sex and age and its owner's name, e-mail address, homepage and notes, read
// from the game ("dde: getb data": the creature's register record, src/creature_register.h) and written back by the
// "Register Birth" button. The page is usable only while the game reports an owner (CBaseSheet::m_hasOwner).
// Layout from the constructor 0x004082a0 / destructor 0x00408450 (member order and offsets), the class record's size
// (0x634, = CreateObject's `new`), DoDataExchange 0x004085b0 (control ids) and SetSheet 0x004085a0.
// Members are in src/owner_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "creature_register.h"
#include "icon_label.h"
#include "name_edit.h"

class COwnerSheet;

// The "Owner" tab: the creature's name and its owner's details, editable and saved back into the game.
class COwnerPage : public CBasePage {  // vtable 0x00410418, CRuntimeClass 0x004103b0; 0x634 bytes
public:
    CIconLabel m_ageLabel;             // +0x9c  id 0x45d "Age (hh:mm)"
    CIconLabel m_sexLabel;             // +0xec  id 0x463 "Sex"
    CIconLabel m_homepageLabel;        // +0x13c id 0x3f6 "Homepage" (icon 0xa2)
    CIconLabel m_ownerNameLabel;       // +0x18c id 0x3f4 "Name" (icon 0xa6)
    CIconLabel m_emailLabel;           // +0x1dc id 0x3f7 "Email" (icon 0xa4)
    CIconLabel m_notesLabel;           // +0x22c id 0x3f5 "Notes" (icon 0xa4)
    CIconLabel m_nameLabel;            // +0x27c id 0x3f3 "Name" (icon 0xa1)
    CButton m_registerButton;          // +0x2cc id 0x41b "Register Birth"
    CStatic m_age;                     // +0x30c id 0x45c the creature's age ("dde: getb ctim")
    CStatic m_sex;                     // +0x34c id 0x45b "Male" / "Female" ("dde: putv gend")
    CNameEdit m_name;                  // +0x38c id 0x419 the creature's name
    CEdit m_homepage;                  // +0x3d0 id 0x420
    CEdit m_ownerName;                 // +0x410 id 0x41f
    CEdit m_email;                     // +0x450 id 0x423
    CEdit m_notes;                     // +0x490 id 0x41e (multi-line)
    CCreatureRegister m_creature;      // +0x4d0 the selected creature's record (ParseRecord / FormatRecord)
    COwnerSheet* m_sheet;              // +0x630 the owning sheet (set by SetSheet; NULL when constructed)

    COwnerPage();
    virtual ~COwnerPage();
    void SetSheet(COwnerSheet* sheet);
    void Update();                     // reads the selected creature's record into the controls
    void ShowSexAndAge();              // "dde: putv gend,dde: getb ctim" into m_sex / m_age
    void CleanField(CString& text);    // at most 500 characters, '[', ']' and '|' replaced by spaces
    void OnRegisterBirth();            // command 0x41b
    void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);  // WM_KEYDOWN
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();       // vtable +0xc4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCOwnerPage;       // 0x004103b0 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x004103d0
    static const AFX_MSGMAP messageMap;               // 0x004103c8 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(COwnerPage, 0x634);
VALIDATE_OFFSET(COwnerPage, m_ageLabel, 0x9c);
VALIDATE_OFFSET(COwnerPage, m_sexLabel, 0xec);
VALIDATE_OFFSET(COwnerPage, m_homepageLabel, 0x13c);
VALIDATE_OFFSET(COwnerPage, m_ownerNameLabel, 0x18c);
VALIDATE_OFFSET(COwnerPage, m_emailLabel, 0x1dc);
VALIDATE_OFFSET(COwnerPage, m_notesLabel, 0x22c);
VALIDATE_OFFSET(COwnerPage, m_nameLabel, 0x27c);
VALIDATE_OFFSET(COwnerPage, m_registerButton, 0x2cc);
VALIDATE_OFFSET(COwnerPage, m_age, 0x30c);
VALIDATE_OFFSET(COwnerPage, m_sex, 0x34c);
VALIDATE_OFFSET(COwnerPage, m_name, 0x38c);
VALIDATE_OFFSET(COwnerPage, m_homepage, 0x3d0);
VALIDATE_OFFSET(COwnerPage, m_ownerName, 0x410);
VALIDATE_OFFSET(COwnerPage, m_email, 0x450);
VALIDATE_OFFSET(COwnerPage, m_notes, 0x490);
VALIDATE_OFFSET(COwnerPage, m_creature, 0x4d0);
VALIDATE_OFFSET(COwnerPage, m_sheet, 0x630);
