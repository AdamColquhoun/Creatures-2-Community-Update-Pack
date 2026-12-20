// ScienceKit.exe organ list: the "Organ overview" control of the physical page (the CWnd-derived control at
// 0x0040ba10..0x0040c7c0). One 20 pixel row per organ of an OrganTable, in four columns whose widths the page takes
// from its column headers: the organ's name, its energy cost, a flashing LED with the clock rate in percent, and a
// life-force bar (bright green up to the short-term life force, darker green up to the long-term one, grey for the
// rest of the initial life force). An animation timer flashes each LED at a pace set by the organ's clock rate and
// tells the page each time the heart organ's LED flashes (WM_HEARTBEAT); an injured organ's row pulses red, a dead
// one's is grey. A click selects a row (WM_ORGAN_SELECTED to the page); the list scrolls vertically (scroll bar,
// up / down keys). It paints double-buffered into a bitmap the size of the client area.
// No DECLARE_DYNAMIC (vtable slot 0 is CWnd::GetRuntimeClass); DECLARE_MESSAGE_MAP written out: vtable 0x00416a84 (CWnd's
// 48 slots, PreCreateWindow +0x64 and the new Create at +0xc0), message map 0x00416950 (base CWnd's through 0x0040bb60).
// Layout from the constructor 0x0040ba10, Create 0x0040bb80 and the member accesses of every member function; members
// are in src/organ_list.cpp.
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "organ.h"
#include "layout_check.h"

// Messages to the parent (CPhysicalPage)
enum {
    WM_ORGAN_SELECTED = WM_USER + 1,  // a click selected a row (or none)
    WM_HEARTBEAT = WM_USER + 2,       // the heart organ's LED flashed
};

class COrganList : public CWnd {  // 0x90 bytes
public:
    enum Column { COLUMN_NAME, COLUMN_COST, COLUMN_CLOCK, COLUMN_LIFE_FORCE, kColumns };

    int m_unused40;                 // +0x40 never read or written
    CImageList m_images;            // +0x44 the LED images (bitmap 0x8a, 16 x 16, mask white)
    BOOL m_paused;                  // +0x4c the game is paused: no animation (CPhysicalPage::OnTimer keeps it)
    CBitmap m_bitmap;               // +0x50 paint buffer the size of the client area (OnCreate)
    UINT m_timerId;                 // +0x58 animation timer (OnCreate)
    BYTE m_tick;                    // +0x5c animation steps (wraps around); picks an injured row's colour
    int m_rowHeight;                // +0x60 20 pixels
    int m_scrollPos;                // +0x64 pixels scrolled; the constructor leaves it unset
    int m_selected;                 // +0x68 selected row, -1 = none
    OrganTable* m_organs;           // +0x6c the rows, NULL = an empty list
    int m_columnWidth[kColumns];    // +0x70 pixels
    int m_columnX[kColumns];        // +0x80 left edges

    COrganList();                                                  // 0x0040ba10
    virtual ~COrganList();                                         // 0x0040bae0 (scalar deleting destructor 0x0040bac0)
    // vtable +0xc0 (0x0040bb80): a visible child with a vertical scroll bar, the columns side by side from x 0
    virtual BOOL Create(const RECT& rect, CWnd* pParentWnd, int nameWidth, int costWidth, int clockWidth,
                        int lifeForceWidth);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                // vtable +0x64 0x0040be10

    void SetOrgans(OrganTable* organs);       // 0x0040c110 NULL empties the list
    void UpdateScrollBar();                   // 0x0040c160
    void ScrollTo(int position);              // 0x0040c1d0 clamped to the rows
    void SetSelection(int row);               // 0x0040c250
    void DrawRow(CDC* pDC, int row);          // 0x0040c270
    void Animate();                           // 0x0040c610 one step of the LED animation

    void OnPaint();                                                  // WM_PAINT 0x0040bbf0
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // WM_VSCROLL 0x0040be30
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                     // WM_CREATE 0x0040bf20
    void OnTimer(UINT nIDEvent);                                     // WM_TIMER 0x0040c0e0
    void OnLButtonDown(UINT nFlags, CPoint point);                   // WM_LBUTTONDOWN 0x0040c5a0
    void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);           // WM_KEYDOWN, folded into 0x0040a940
    void OnKillFocus(CWnd* pNewWnd);                                 // WM_KILLFOCUS, folded into 0x0040ee80
    void OnSetFocus(CWnd* pOldWnd);                                  // WM_SETFOCUS, folded into 0x0040ee80
    void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);             // WM_KEYUP 0x0040c7c0
    void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);              // WM_CHAR, folded into 0x0040a940

    // 0x0040bb60, also CGrapher's and CIconLabel's (identical-code folding)
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x0040bb70
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00416958
    static const AFX_MSGMAP messageMap;               // 0x00416950
};
VALIDATE_SIZE(COrganList, 0x90);
VALIDATE_OFFSET(COrganList, m_unused40, 0x40);
VALIDATE_OFFSET(COrganList, m_images, 0x44);
VALIDATE_OFFSET(COrganList, m_paused, 0x4c);
VALIDATE_OFFSET(COrganList, m_bitmap, 0x50);
VALIDATE_OFFSET(COrganList, m_timerId, 0x58);
VALIDATE_OFFSET(COrganList, m_tick, 0x5c);
VALIDATE_OFFSET(COrganList, m_rowHeight, 0x60);
VALIDATE_OFFSET(COrganList, m_scrollPos, 0x64);
VALIDATE_OFFSET(COrganList, m_selected, 0x68);
VALIDATE_OFFSET(COrganList, m_organs, 0x6c);
VALIDATE_OFFSET(COrganList, m_columnWidth, 0x70);
VALIDATE_OFFSET(COrganList, m_columnX, 0x80);
