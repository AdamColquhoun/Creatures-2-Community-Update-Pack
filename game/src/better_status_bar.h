// Creatures2.exe status bar base class (CBetterStatusBar).
//
// The strip along the bottom of the main window. Each of its panes can be "owner drawn" by a CPane (src/status_pane.h):
// a coloured block holding a row of small items, each an (optionally animated) bitmap and/or a text. The game uses it
// for the date, weather and health panes and, through the derived CEventStatusBar (src/event_status_bar.h), for the
// birth / death / egg event panes. Part of the UI library at the bottom of the image. Members are in
// src/better_status_bar.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPane;

// An MFC status bar whose panes are drawn by CPane objects, keyed by status bar pane index.
class CBetterStatusBar : public CStatusBar {  // vtable 0x004630f4, CRuntimeClass 0x004703e0 (schema 1, base CStatusBar), 0xac bytes
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // (class 151) 0x00402510 new CBetterStatusBar
    static const CRuntimeClass classCBetterStatusBar; // 0x004703e0 (its _GetBaseClass 0x00402570 returns RUNTIME_CLASS(CStatusBar))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, (class 151) 0x00402580

    BYTE m_statusBarData[0x80 - 0x40];  // CControlBar / CStatusBar members (not modelled)
    CTypedPtrMap<CMapWordToPtr, WORD, CPane*> m_panes;  // +0x80 status bar index -> owned CPane* (RTTI; vtable 0x004631e4)
    CFont m_font;                       // +0x9c 8 pt MS Sans Serif: the panes' text
    CFont m_bigFont;                    // +0xa4 10 pt MS Sans Serif: the bar's own font
    static UINT s_tick;                 // 0x00470428 the panes' animation tick (Update): one per call, shared by all bars

    CBetterStatusBar();                               // (class 151) 0x00402360 the members only
    // (class 151) vtable +0x04 (scalar deleting 0x004023e0), body 0x00402400: the panes deleted, then the members
    virtual ~CBetterStatusBar();
    virtual void Serialize(CArchive& ar);             // (class 151) vtable +0x08 0x004026f0 the count and every pane
    // (class 151) 0x00402800 pane `index` becomes a copy of `pane` (owner drawn; width 0: the pane's items' widths)
    void SetPane(int index, UINT id, UINT style, int width, const CPane& pane);
    CPane* GetPane(int index);                        // (class 151) 0x00402920 (uninitialised when missing, sic)
    void Update();                                    // (class 151) 0x00402950 every pane's Update(s_tick), then the tick
    void StartPane(int index);                        // (class 151) 0x004029d0 the pane's colours animate; redrawn
    void StopPane(int index);                         // (class 151) 0x00402a30
    void SetPaneColour(int index, int colour);        // (class 151) 0x00402a90
    // (class 151) vtable +0xe8 0x00402af0 through a memory DC: the CPane draws itself, else the pane's text on COLOR_BTNFACE
    virtual void DrawItem(LPDRAWITEMSTRUCT item);

    // DECLARE_MESSAGE_MAP (0x00463088: WM_CREATE, WM_ERASEBKGND, WM_PAINT)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, (class 151) 0x004026e0
    // (class 151) 0x00402f40 SB_SETMINHEIGHT 16, the two fonts, the bar's font set, g_statusBar = this
    int OnCreate(LPCREATESTRUCT cs);
    BOOL OnEraseBkgnd(CDC* dc);                       // (class 151) 0x00404770 Default()
    void OnPaint();                                   // (class 152) 0x00404780 the parts drawn and framed, then the size grip
};
VALIDATE_SIZE(CBetterStatusBar, 0xac);
VALIDATE_OFFSET(CBetterStatusBar, m_panes, 0x80);
VALIDATE_OFFSET(CBetterStatusBar, m_font, 0x9c);
VALIDATE_OFFSET(CBetterStatusBar, m_bigFont, 0xa4);

// the status bar the panes draw into (0x00475288, set by OnCreate)
// LOGIC NOTE: CPane and CPaneItem draw, measure and invalidate through this global rather than through their own bar,
// so they only work on the bar OnCreate registered last. In Creatures 2 that is the main frame's CEventStatusBar,
// the only status bar the program creates.
extern CBetterStatusBar* g_statusBar;
