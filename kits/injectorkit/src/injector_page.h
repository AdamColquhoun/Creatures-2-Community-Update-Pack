// InjectorKit.exe "Agents" property page (code range 0x00407a10..0x00408760): the kit's main page, where the player picks
// an agent and injects it into the running game or removes it.
// The page lists the agents of the sheet's medicine cabinet (every "agnt" block of the COB files in the game's Objects
// directory). For the selected one it shows the description, the doses left ("Infinite" for an unlimited agent), its
// picture (the agent's thumbnail, faded while it cannot be injected, with the time until it can be injected again), and
// it injects the agent into the game (Inject: its files are installed first, then its scripts are sent) or sends its
// removal script (Remove).
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040d020 (0x2a4 bytes, CreateObject 0x00407a10,
// base getter 0x00401060), vtable 0x0040d0e8 (CBasePage's 62 slots, overriding GetRuntimeClass +0x00, the destructor
// +0x04, GetMessageMap +0x30, DoDataExchange +0x8c, OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message
// map 0x0040d038 (base getter 0x004013b0; LBN_SELCHANGE of 0x3e8, WM_TIMER, BN_CLICKED of 0x3eb, WM_KEYDOWN,
// WM_LBUTTONDOWN, BN_CLICKED of 0x3ec). Dialog 0x82 "Agents": list box 0x3e8 (LBS_NOTIFY | LBS_SORT |
// LBS_NOINTEGRALHEIGHT | WS_VSCROLL | WS_BORDER), buttons 0x3eb "Inject" / 0x3ec "Remove", statics 0x3e9 (description)
// / 0x3ee (doses left) / 0x3f7 "Quantity remaining:", and 0x3f0, a hidden bordered frame that only gives the picture's
// place and size.
// Layout from the constructor 0x00407a80 (member construction order and offsets: CBasePage(0x82, 0), a CIconLabel
// (0x0040a250), two CButtons and two CStatics built inline as CWnd() + their vtable copies (0x0040cb98: GetRuntimeClass slot
// CButton::GetRuntimeClass, destroyed by ~CButton #609; 0x0040d1e0: CStatic::GetRuntimeClass, ~CStatic #795), a CListBox
// (0x0040c668, ~CListBox #692), a Dib (0x00403fa0) and a third CStatic; then the six scalar fields), the destructor
// 0x00407bc0 (the reverse order), DoDataExchange 0x00407ca0 (control ids), SetSheet 0x00407c90 and the member accesses of
// every member function; members are in src/injector_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "icon_label.h"
#include "layout_check.h"

class CInjectorSheet;

class CInjectorPage : public CBasePage {  // vtable 0x0040d0e8 (62 slots), CRuntimeClass 0x0040d020; 0x2a4 bytes
public:
    enum { kNoAgent = -1 };          // m_selected without a selection

    CIconLabel m_quantityLabel;      // +0x9c  IDC 0x3f7 "Quantity remaining:" (no icon is ever set)
    CButton m_removeButton;          // +0xec  IDC 0x3ec "Remove" (enabled when the agent has a removal script)
    CButton m_injectButton;          // +0x12c IDC 0x3eb "Inject" (enabled when the agent is available)
    CStatic m_quantity;              // +0x16c IDC 0x3ee the doses left
    CStatic m_description;           // +0x1ac IDC 0x3e9 the agent's description
    CListBox m_agents;               // +0x1ec IDC 0x3e8 the cabinet's agents (item data = index in m_medicines)
    CInjectorSheet* m_sheet;         // +0x22c the owning sheet (SetSheet; NULL from the constructor)
    UINT m_timer;                    // +0x230 SetTimer's id while the page is active, else 0
    int m_ticks;                     // +0x234 timer messages since the last picture update (one per 10)
    int m_selected;                  // +0x238 the selected agent's index in the cabinet, kNoAgent
    Dib m_canvas;                    // +0x23c the picture's pixels (24-bit, the size of m_picture's client area)
    CStatic m_picture;               // +0x25c SS_BITMAP control created over the frame 0x3f0, showing m_canvas
    int m_spriteX;                   // +0x29c where the agent's thumbnail was drawn (centred in m_canvas)
    int m_spriteY;                   // +0x2a0

    CInjectorPage();                                       // 0x00407a80
    virtual ~CInjectorPage();                              // 0x00407bc0 (scalar deleting destructor 0x00407ba0)
    void SetSheet(CInjectorSheet* sheet);                  // 0x00407c90
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x00407ca0
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x00407d30
    virtual BOOL OnSetActive();                            // vtable +0xe0 0x004083b0
    virtual BOOL OnKillActive();                           // vtable +0xe4 0x004083d0

    void EnableTimer(BOOL enable);                         // 0x00407e40 starts / stops the 100 ms picture timer
    void RefreshAgentList();                               // 0x00407e90 refills the list and selects its first entry
    void FillAgentList();                                  // 0x00407f00 the cabinet's agent names into m_agents
    void OnSelchangeAgentList();                           // LBN_SELCHANGE 0x3e8 0x00407f70
    void SelectAgent(int index);                           // 0x00407fc0 index into the cabinet, kNoAgent
    void UpdatePicture();                                  // 0x00408020 redraws m_canvas (thumbnail, time remaining)
    void OnTimer(UINT nIDEvent);                           // WM_TIMER 0x004083f0
    void UpdateControls();                                 // 0x00408430 doses left, Inject / Remove enabled
    void OnInject();                                       // BN_CLICKED 0x3eb 0x004085a0
    void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);  // WM_KEYDOWN 0x00408690
    void OnLButtonDown(UINT nFlags, CPoint point);         // WM_LBUTTONDOWN: folded into OnKeyDown's body 0x00408690
    void OnRemove();                                       // BN_CLICKED 0x3ec 0x004086a0

    static CObject* __stdcall CreateObject();              // 0x00407a10
    static const CRuntimeClass classCInjectorPage;         // 0x0040d020 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00407a70

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x00407d20
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x0040d040
    static const AFX_MSGMAP messageMap;                    // 0x0040d038 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CInjectorPage, 0x2a4);
VALIDATE_OFFSET(CInjectorPage, m_quantityLabel, 0x9c);
VALIDATE_OFFSET(CInjectorPage, m_removeButton, 0xec);
VALIDATE_OFFSET(CInjectorPage, m_injectButton, 0x12c);
VALIDATE_OFFSET(CInjectorPage, m_quantity, 0x16c);
VALIDATE_OFFSET(CInjectorPage, m_description, 0x1ac);
VALIDATE_OFFSET(CInjectorPage, m_agents, 0x1ec);
VALIDATE_OFFSET(CInjectorPage, m_sheet, 0x22c);
VALIDATE_OFFSET(CInjectorPage, m_timer, 0x230);
VALIDATE_OFFSET(CInjectorPage, m_ticks, 0x234);
VALIDATE_OFFSET(CInjectorPage, m_selected, 0x238);
VALIDATE_OFFSET(CInjectorPage, m_canvas, 0x23c);
VALIDATE_OFFSET(CInjectorPage, m_picture, 0x25c);
VALIDATE_OFFSET(CInjectorPage, m_spriteX, 0x29c);
VALIDATE_OFFSET(CInjectorPage, m_spriteY, 0x2a0);
