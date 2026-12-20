// NornVerter.exe's copy of the Creatures2.exe status bar declaration (addresses are Creatures2.exe's; NornVerter.exe
// has no status bar): the game's status bar, whose owner-drawn panes are CPanes (src/status_pane.h)
// kept by status bar index. Part of the game's UI library. Members are in Creatures2.exe's src/better_status_bar.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPane;

class CBetterStatusBar : public CStatusBar {  // vtable Creatures2.exe 0x004630f4, CRuntimeClass Creatures2.exe 0x004703e0 (schema 1, base CStatusBar), 0xac bytes
public:
    // DECLARE_SERIAL members first
    static CObject* __stdcall CreateObject();         // (class 151) Creatures2.exe 0x00402510 new CBetterStatusBar
    static const CRuntimeClass classCBetterStatusBar; // Creatures2.exe 0x004703e0 (its _GetBaseClass Creatures2.exe 0x00402570 returns RUNTIME_CLASS(CStatusBar))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, (class 151) Creatures2.exe 0x00402580

    BYTE m_statusBarData[0x80 - 0x40];  // CControlBar / CStatusBar members (not modelled)
    CMapWordToPtr m_panes;              // +0x80 status bar index -> owned CPane*
    CFont m_font;                       // +0x9c 8 pt MS Sans Serif: the panes' text
    CFont m_bigFont;                    // +0xa4 10 pt MS Sans Serif: the bar's own font
    static UINT s_tick;                 // Creatures2.exe 0x00470428 the panes' animation tick (Update)

    CBetterStatusBar();                               // (class 151) Creatures2.exe 0x00402360 the members only
    // (class 151) vtable +0x04 (scalar deleting Creatures2.exe 0x004023e0), body Creatures2.exe 0x00402400: the panes deleted, then the members
    virtual ~CBetterStatusBar();
    virtual void Serialize(CArchive& ar);             // (class 151) vtable +0x08 Creatures2.exe 0x004026f0 the count and every pane
    // (class 151) Creatures2.exe 0x00402800 pane `index` becomes a copy of `pane` (owner drawn; width 0: the pane's items' widths)
    void SetPane(int index, UINT id, UINT style, int width, const CPane& pane);
    CPane* GetPane(int index);                        // (class 151) Creatures2.exe 0x00402920 (uninitialised when missing, sic)
    void Update();                                    // (class 151) Creatures2.exe 0x00402950 every pane's Update(s_tick), then the tick
    void StartPane(int index);                        // (class 151) Creatures2.exe 0x004029d0 the pane's colours animate; redrawn
    void StopPane(int index);                         // (class 151) Creatures2.exe 0x00402a30
    void SetPaneColour(int index, int colour);        // (class 151) Creatures2.exe 0x00402a90
    // (class 151) vtable +0xe8 Creatures2.exe 0x00402af0 through a memory DC: the CPane draws itself, else the pane's text on COLOR_BTNFACE
    virtual void DrawItem(LPDRAWITEMSTRUCT item);

    // DECLARE_MESSAGE_MAP (Creatures2.exe 0x00463088: WM_CREATE, WM_ERASEBKGND, WM_PAINT)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, (class 151) Creatures2.exe 0x004026e0
    // (class 151) Creatures2.exe 0x00402f40 SB_SETMINHEIGHT 16, the two fonts, the bar's font set, g_statusBar = this
    int OnCreate(LPCREATESTRUCT cs);
    BOOL OnEraseBkgnd(CDC* dc);                       // (class 151) Creatures2.exe 0x00404770 Default()
    void OnPaint();                                   // (class 152) Creatures2.exe 0x00404780 the parts drawn and framed, then the size grip
};
VALIDATE_SIZE(CBetterStatusBar, 0xac);
VALIDATE_OFFSET(CBetterStatusBar, m_panes, 0x80);
VALIDATE_OFFSET(CBetterStatusBar, m_font, 0x9c);
VALIDATE_OFFSET(CBetterStatusBar, m_bigFont, 0xa4);

// the status bar the panes draw into (Creatures2.exe 0x00475288, set by OnCreate)
extern CBetterStatusBar* g_statusBar;
