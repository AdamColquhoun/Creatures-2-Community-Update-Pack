// OwnerKit.exe birth certificate page: the "Birth" tab (dialog 0x85, no controls), a CBasePage
// (tiled sheet wallpaper) that paints Certificate.bmp (the localised copy, src/locale_file.cpp) centred in the page and
// writes the selected creature's name, its mother's and father's names and its birth date and time on it in an italic
// Roman font. The parents' names come from their own register files when the game log has them, else from the names the
// creature's register holds, else "<Unregistered>". Members are in src/certificate_page.cpp; the DECLARE_DYNCREATE and
// DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "creature_register.h"
#include "game_log.h"
#include "dib.h"

class COwnerSheet;

// The "Birth" tab: the selected creature's birth certificate.
class CCertificatePage : public CBasePage {  // vtable 0x0040fa68, CRuntimeClass 0x0040fa18
public:
    COwnerSheet* m_sheet;             // +0x9c the owning sheet (set by SetSheet; not initialised by the constructor)
    DWORD m_moniker;                  // +0xa0 the creature shown, 0 = none
    CCreatureRegister m_creature;     // +0xa4 its register (read from m_log by Update)
    CGameLog m_log;                   // +0x204 the game's History directory
    Dib m_picture;                    // +0x224 Certificate.bmp
    CFont m_font;                     // +0x244 (vtable 0x0040fb60) the text font, created by OnInitDialog
    CString m_motherName;             // +0x24c
    CString m_fatherName;             // +0x250

    CCertificatePage();
    virtual ~CCertificatePage();
    void SetSheet(COwnerSheet* sheet);
    void Update();                    // reloads the selected creature's names and repaints
    void OnPaint();                   // WM_PAINT
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c (shared with CCoverPage by identical-code folding)
    virtual BOOL OnInitDialog();      // vtable +0xc4
    virtual BOOL OnSetActive();       // vtable +0xe0
    virtual BOOL OnKillActive();      // vtable +0xe4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCCertificatePage;  // 0x0040fa18 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040fa38
    static const AFX_MSGMAP messageMap;               // 0x0040fa30 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CCertificatePage, 0x254);
VALIDATE_OFFSET(CCertificatePage, m_sheet, 0x9c);
VALIDATE_OFFSET(CCertificatePage, m_moniker, 0xa0);
VALIDATE_OFFSET(CCertificatePage, m_creature, 0xa4);
VALIDATE_OFFSET(CCertificatePage, m_log, 0x204);
VALIDATE_OFFSET(CCertificatePage, m_picture, 0x224);
VALIDATE_OFFSET(CCertificatePage, m_font, 0x244);
VALIDATE_OFFSET(CCertificatePage, m_motherName, 0x24c);
VALIDATE_OFFSET(CCertificatePage, m_fatherName, 0x250);
