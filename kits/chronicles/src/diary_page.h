// ChroniclesKit.exe diary page: a CBasePage (dialog 0x84) with a rich-edit diary text and a paragraph-style
// combo box ("Normal", "Heading 1" .. "Heading 3"). The style combo and the two buttons next to it have
// empty handlers in this version, and no sheet adds the page: it appears to be an unfinished feature.
// Members are in src/diary_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"

class CDiaryPage : public CBasePage {  // vtable 0x0040bf38, CRuntimeClass 0x0040bea0
public:
    CComboBox m_styleCombo;    // +0x9c control 0x406 (m_hWnd at +0xbc)
    CRichEditCtrl m_diary;     // +0xdc control 0x3fc
    int m_value11c;            // +0x11c 0 when constructed, not used by the page itself

    CDiaryPage();
    virtual ~CDiaryPage();
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4
    int OnCreate(LPCREATESTRUCT lpCreateStruct);      // WM_CREATE
    void OnButton3fe();                               // BN_CLICKED 0x3fe (empty)
    void OnButton3ff();                               // BN_CLICKED 0x3ff (empty, folded into OnButton3fe)
    void OnStyleSelChange();                          // CBN_SELCHANGE 0x406 (empty, folded into OnButton3fe)

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCDiaryPage;       // 0x0040bea0 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040bec0
    static const AFX_MSGMAP messageMap;               // 0x0040beb8 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CDiaryPage, 0x120);
VALIDATE_OFFSET(CDiaryPage, m_styleCombo, 0x9c);
VALIDATE_OFFSET(CDiaryPage, m_diary, 0xdc);
VALIDATE_OFFSET(CDiaryPage, m_value11c, 0x11c);
