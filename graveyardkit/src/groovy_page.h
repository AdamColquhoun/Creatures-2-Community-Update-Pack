// GraveyardKit.exe: the easter-egg page, the "Groovy" tab (dialog 0x87, English UK only, no
// controls), added to the sheet only when a death is registered with the epitaph "wow man look at the colours on the
// wall" (CSnuffedItPage::OnRegisterDeath -> CGraveyardSheet::AddGroovyPage). While the page is active a timer tints ten
// random 64 x 64 squares of a page-sized DIB per tick (green for 50 ticks, then red, then blue) and paints it.
// A CPropertyPage, not a CBasePage (its constructor calls CPropertyPage::CPropertyPage(0x87, 0) and its record's base
// getter 0x00401060 is CBasePage::_GetBaseClass: the folded "return RUNTIME_CLASS(CPropertyPage)").
// Layout from the constructor 0x004078b0 / destructor 0x00407930 (Dib 0x00402c80 / 0x00402ca0 at +0x90, the timer id
// cleared at +0xb0), the class record's size (0xb4, = CreateObject's `new`) and the member accesses of every member function.
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040d280 ("CGroovyPage", 0xb4, 0xffff,
// CreateObject 0x00407840), vtable 0x0040d2e8 (62 slots; overrides +0x00 GetRuntimeClass, +0x04 the deleting destructor
// 0x00407910, +0x30 GetMessageMap, +0x8c DoDataExchange (folded into CBasePage::DoDataExchange 0x00401120), +0xc4
// OnInitDialog, +0xe0 OnSetActive, +0xe4 OnKillActive), message map 0x0040d298 (base getter 0x00401130 =
// CBasePage::_GetBaseMessageMap folded: &CPropertyPage::messageMap; WM_TIMER, WM_PAINT). Members are in src/groovy_page.cpp.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

// A hidden psychedelic tab: random squares of the page slowly shift through green, red and blue.
class CGroovyPage : public CPropertyPage {  // vtable 0x0040d2e8, CRuntimeClass 0x0040d280; 0xb4 bytes
public:
    Dib m_canvas;    // +0x90 the page-sized 24-bit picture the timer tints (created by OnInitDialog)
    UINT m_timer;    // +0xb0 the running timer's id (SetTimer's result), 0 = none

    // 0x00410698: the tick counter of every Groovy page (0..149: 0..49 green, 50..99 red, 100..149 blue)
    static int s_tick;

    CGroovyPage();             // 0x004078b0
    virtual ~CGroovyPage();    // 0x00407930 (scalar deleting destructor 0x00407910)
    void Animate();            // 0x00407a70 one timer tick: ten tinted squares, then the canvas painted
    void OnTimer(UINT nIDEvent);                      // WM_TIMER 0x00407a40
    void OnPaint();                                   // WM_PAINT 0x00407c00
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c (folded into CBasePage::DoDataExchange 0x00401120)
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x004079a0
    virtual BOOL OnSetActive();                       // vtable +0xe0 0x00407ba0
    virtual BOOL OnKillActive();                      // vtable +0xe4 0x00407bd0

    static CObject* __stdcall CreateObject();         // 0x00407840
    static const CRuntimeClass classCGroovyPage;      // 0x0040d280 (its _GetBaseClass is CBasePage::_GetBaseClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x004078a0

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00407990
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040d2a0
    static const AFX_MSGMAP messageMap;               // 0x0040d298 (its _GetBaseMessageMap is CBasePage::_GetBaseMessageMap, folded)
};
VALIDATE_SIZE(CGroovyPage, 0xb4);
VALIDATE_OFFSET(CGroovyPage, m_canvas, 0x90);
VALIDATE_OFFSET(CGroovyPage, m_timer, 0xb0);
