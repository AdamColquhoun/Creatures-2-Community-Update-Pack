// HealthKit.exe drives page (code range 0x004080f0..0x004088e0): the "Drives" tab. Five CLevelBars show the creature's
// pain, hunger, exhaustion, sleepiness and boredom (0..255), read from the game every half second (timer 0x3f) while
// the page is shown and the creature is alive ("inst,dde: putv dead,endm" answers 0); a dead creature, or no creature,
// gets empty bars. The bars' pictures are the bitmap resources 0x8a (full) / 0x89 (empty).
// Dialog template 0x82 ("Drives"): the labels 0x3fb..0x3ff (Pain .. Boredom), the bars 0x3ec..0x3f0 (Pain .. Boredom).
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00411240, CreateObject 0x004080f0, vtable 0x00411290
// (CBasePage's 62 slots; overrides GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30, DoDataExchange +0x8c,
// OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message map 0x00411258 (WM_TIMER). 0x430 bytes.
// Layout from the constructor 0x00408160, the destructor 0x004082b0 and the member accesses of every member function (the
// ten controls are separate members, not arrays: the constructor builds them one by one, one unwind state each); members
// are in src/drives_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "icon_label.h"
#include "level_bar.h"
#include "layout_check.h"

class CHealthSheet;

class CDrivesPage : public CBasePage {
public:
    CIconLabel m_boredomLabel;        // +0x9c  IDC 0x3ff
    CIconLabel m_sleepinessLabel;     // +0xec  IDC 0x3fe
    CIconLabel m_exhaustionLabel;     // +0x13c IDC 0x3fd
    CIconLabel m_hungerLabel;         // +0x18c IDC 0x3fc
    CIconLabel m_painLabel;           // +0x1dc IDC 0x3fb
    CLevelBar m_boredomBar;           // +0x22c IDC 0x3f0
    CLevelBar m_sleepinessBar;        // +0x284 IDC 0x3ef
    CLevelBar m_exhaustionBar;        // +0x2dc IDC 0x3ee
    CLevelBar m_hungerBar;            // +0x334 IDC 0x3ed
    CLevelBar m_painBar;              // +0x38c IDC 0x3ec
    CHealthSheet* m_sheet;            // +0x3e4 the owning sheet (SetSheet)
    UINT m_timerId;                   // +0x3e8 the update timer, 0 = stopped (EnableTimer)
    Dib m_fullPicture;                // +0x3ec bitmap resource 0x8a: every bar's filled part
    Dib m_emptyPicture;               // +0x40c bitmap resource 0x89: every bar's empty part
    CString m_macro;                  // +0x42c the drive-level macro (OnInitDialog formats it, Update sends it)

    CDrivesPage();                                         // 0x00408160
    virtual ~CDrivesPage();                                // 0x004082b0 (scalar deleting destructor 0x00408290)
    void SetSheet(CHealthSheet* sheet);                    // 0x004083d0
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x004083e0
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x004084c0
    virtual BOOL OnSetActive();                            // vtable +0xe0 0x004087a0
    virtual BOOL OnKillActive();                           // vtable +0xe4 0x004087c0
    void Update();                                         // 0x00408630 reads the five drive levels into the bars
    void EnableTimer(BOOL enable);                         // 0x00408750
    void OnCreatureChanged();                              // 0x004087e0 (also CHealthSheet's game messages 6 / 8)

    void OnTimer(UINT nIDEvent);                           // WM_TIMER 0x00408600

    static CObject* __stdcall CreateObject();              // 0x004080f0
    static const CRuntimeClass classCDrivesPage;           // 0x00411240 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00408150

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x004084b0
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x00411260
    static const AFX_MSGMAP messageMap;                    // 0x00411258 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CDrivesPage, 0x430);
VALIDATE_OFFSET(CDrivesPage, m_boredomLabel, 0x9c);
VALIDATE_OFFSET(CDrivesPage, m_sleepinessLabel, 0xec);
VALIDATE_OFFSET(CDrivesPage, m_exhaustionLabel, 0x13c);
VALIDATE_OFFSET(CDrivesPage, m_hungerLabel, 0x18c);
VALIDATE_OFFSET(CDrivesPage, m_painLabel, 0x1dc);
VALIDATE_OFFSET(CDrivesPage, m_boredomBar, 0x22c);
VALIDATE_OFFSET(CDrivesPage, m_sleepinessBar, 0x284);
VALIDATE_OFFSET(CDrivesPage, m_exhaustionBar, 0x2dc);
VALIDATE_OFFSET(CDrivesPage, m_hungerBar, 0x334);
VALIDATE_OFFSET(CDrivesPage, m_painBar, 0x38c);
VALIDATE_OFFSET(CDrivesPage, m_sheet, 0x3e4);
VALIDATE_OFFSET(CDrivesPage, m_timerId, 0x3e8);
VALIDATE_OFFSET(CDrivesPage, m_fullPicture, 0x3ec);
VALIDATE_OFFSET(CDrivesPage, m_emptyPicture, 0x40c);
VALIDATE_OFFSET(CDrivesPage, m_macro, 0x42c);
