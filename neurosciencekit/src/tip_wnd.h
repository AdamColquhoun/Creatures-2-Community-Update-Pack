// NeuroscienceKit.exe tooltip window (the same code as HealthKit.exe 0x0040a1f0..0x0040a5f0; class name ours): a
// popup that shows one line of text in the system's tooltip colours (COLOR_INFOBK / COLOR_INFOTEXT, the parent's font,
// centred, one pixel in from a WS_BORDER frame). Show(text, x, y, sticky) arms a one-shot timer (0x356, m_delay = 100 ms);
// when it fires the window is sized to the text (DT_CALCRECT, two pixels of margin, AdjustWindowRect) and shown at the
// screen position (x, y) without taking the focus. Hide() stops the timer and hides it; moving the mouse over the tip hides
// it too unless it was shown sticky. Here the two brain pages own one each (CBrainActivityPage +0x37c, CBrainLayoutPage
// +0x2778: the name of the neuron under the mouse); in HealthKit.exe it was CNewFitnessPage's (+0x144).
// No DECLARE_DYNAMIC (vtable slot 0 is CWnd::GetRuntimeClass); DECLARE_MESSAGE_MAP written out: vtable 0x0040d5d8 (CWnd's
// 48 slots: the destructor +0x04, GetMessageMap +0x30, and the new Create at +0xc0; PreCreateWindow +0x64 is CWnd's),
// message map 0x0040d570 (WM_PAINT, WM_TIMER, WM_MOUSEMOVE; base CWnd's through the folded 0x00408940). 0x58 bytes.
// Layout from the constructor 0x00408540 and the member accesses of every member function; members are in src/tip_wnd.cpp.
// The same object file holds the dead CMeterWnd (src/meter_wnd.h: its message map 0x0040d6a0 follows this class's data, as
// HealthKit.exe 0x00411a78 followed this vtable there).
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "layout_check.h"

class CTipWnd : public CWnd {  // 0x58 bytes
public:
    CString m_text;       // +0x40 the line shown
    int m_x;              // +0x44 screen position of the window's top-left corner (Show)
    int m_y;              // +0x48
    BOOL m_sticky;        // +0x4c TRUE: stays up when the mouse moves over it
    UINT m_timerId;       // +0x50 the show-delay timer, 0 = none (OnTimer clears it, Hide does not)
    UINT m_delay;         // +0x54 ms from Show to the window appearing (100; nothing changes it)

    CTipWnd();                                                    // 0x00408540
    virtual ~CTipWnd();                                           // 0x004085c0 (scalar deleting destructor 0x004085a0)
    virtual BOOL Create(CWnd* pParentWnd);                        // vtable +0xc0 0x00408630 the hidden popup
    void Show(LPCSTR text, int x, int y, BOOL sticky);            // 0x00408670 after m_delay ms, at screen (x, y)
    void Hide();                                                  // 0x004086c0

    void OnPaint();                                               // WM_PAINT 0x004086e0
    void OnTimer(UINT nIDEvent);                                  // WM_TIMER 0x004087f0
    void OnMouseMove(UINT nFlags, CPoint point);                  // WM_MOUSEMOVE 0x00408920

    virtual const AFX_MSGMAP* GetMessageMap() const;              // vtable +0x30 0x00408620
    static const AFX_MSGMAP_ENTRY _messageEntries[];              // 0x0040d578
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();     // 0x00408940 (the &CWnd::messageMap getter)
    static const AFX_MSGMAP messageMap;                           // 0x0040d570
};
VALIDATE_SIZE(CTipWnd, 0x58);
VALIDATE_OFFSET(CTipWnd, m_text, 0x40);
VALIDATE_OFFSET(CTipWnd, m_x, 0x44);
VALIDATE_OFFSET(CTipWnd, m_y, 0x48);
VALIDATE_OFFSET(CTipWnd, m_sticky, 0x4c);
VALIDATE_OFFSET(CTipWnd, m_timerId, 0x50);
VALIDATE_OFFSET(CTipWnd, m_delay, 0x54);
