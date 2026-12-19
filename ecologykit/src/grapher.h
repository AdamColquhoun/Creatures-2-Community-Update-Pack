// EcologyKit.exe line-graph control and its data (the same code as BreedersKit.exe's and ScienceKit.exe's). Used only
// by the unfinished Growth page.
// CGrapher: a child window that plots up to six GraphTraces as coloured lines over a dark green grid, with a
// legend of the trace names, "100% " / "0% " level labels and the time of the oldest and newest sample shown (WM_LBUTTONDOWN
// toggles all labels). Moving the mouse over the plot marks the nearest trace sample with a cross and its name. It
// paints double-buffered (a memory DC and bitmap the size of the client area).
// DECLARE_DYNAMIC / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040e230 (0x8a8 bytes, no CreateObject, base CWnd
// through 0x00406480), vtable 0x0040e328 (49 slots: CWnd's 48 + Create at +0xc0), message map 0x0040e248 (base CWnd's
// through the folded 0x004065d0). Layout from the constructor 0x004064a0 and the member accesses of every member
// function; members are in src/grapher.cpp (GraphTrace's in src/graph_trace.cpp).
// GraphTrace: the sample ring buffer of one plotted value (0x110 bytes, no vtable; members ScienceKit.exe 0x00409940..0x00409a30).
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "layout_check.h"

// One plotted value's history (a chemical in the other kits, a plant population here): the last 256 samples (one byte each) in a ring buffer.
class GraphTrace {
public:
    BYTE m_samples[256];  // +0x000 ring buffer
    int m_start;          // +0x100 index of the oldest sample
    int m_count;          // +0x104 samples held (at most 256)
    int m_dropped;        // +0x108 samples pushed out of the ring so far
    CString m_name;       // +0x10c chemical name (graph legend)

    GraphTrace();                    // 0x00406340: empty name, Reset
    void Reset();                    // 0x004063a0
    void Add(BYTE sample);           // 0x004063c0
    int Get(int index) const;        // 0x00406430: -1 outside the held samples
    // The page assigns the name through operator=(LPCSTR) from a temporary CString (CBiochemPage::OnInitDialog
    // ScienceKit.exe 0x00404425), the shape of a small inline setter taking LPCSTR.
    void SetName(LPCSTR name) { m_name = name; }
};
VALIDATE_SIZE(GraphTrace, 0x110);
VALIDATE_OFFSET(GraphTrace, m_start, 0x100);
VALIDATE_OFFSET(GraphTrace, m_dropped, 0x108);
VALIDATE_OFFSET(GraphTrace, m_name, 0x10c);

class CGrapher : public CWnd {
public:
    enum { kTraceSlots = 6, kMaxPoints = 256 };

    COLORREF m_background;             // +0x040 plot background (black)
    COLORREF m_foreground;             // +0x044 axes and label text (white)
    COLORREF m_colours[kTraceSlots];   // +0x048 line colour of each trace slot
    BOOL m_showLabels;                 // +0x060 legend, level / time labels and axes (WM_LBUTTONDOWN toggles)
    int m_position;                    // +0x064 newest sample shown at the right edge (CBiochemPage::OnTimer)
    int m_range;                       // +0x068 samples across the plot (CBiochemPage: 50 or 256); never initialised here
    int m_samplePeriod;                // +0x06c milliseconds per sample (time labels), -1 until set
    GraphTrace* m_traces[kTraceSlots]; // +0x070 the plotted traces (SetTrace), NULL = none
    CFont m_font;                      // +0x088 9 point MS Sans Serif (OnCreate)
    CPoint m_cursor;                   // +0x090 last mouse position, (-1, -1) = none yet
    CRect m_plotRect;                  // +0x098 the plotting area of the last paint (empty before the first)
    POINT m_points[kMaxPoints];        // +0x0a8 Polyline buffer of DrawTrace

    CGrapher();                                  // 0x004064a0
    virtual ~CGrapher();                         // 0x00406560 (scalar deleting destructor 0x00406540)
    void SetTrace(int slot, GraphTrace* trace);  // 0x004065f0
    // vtable +0xc0 (0x004073a0): CWnd::Create with a window class of its own (AfxRegisterWndClass(0))
    virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
    virtual BOOL PreTranslateMessage(MSG* pMsg);   // vtable +0x98 0x00407450
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // vtable +0xb0 0x00407330
    virtual void PreSubclassWindow();              // vtable +0x58 0x00407350 (jmp CWnd::PreSubclassWindow)

    void Paint(CDC* pDC);                                      // 0x00406660
    void DrawCursorLabel(CDC* pDC);                            // 0x00406a00
    void DrawAxes(CDC* pDC, CRect* rect);                      // 0x00406be0
    void DrawTrace(CDC* pDC, GraphTrace* trace, CRect* rect);  // 0x004070f0
    void DrawGrid(CDC* pDC, CRect* rect);                      // 0x00407200 (does not use this)
    int HitTest(int x, int y, CPoint* pPoint, int tolerance);  // 0x00407470

    void OnPaint();                                       // WM_PAINT 0x00406600
    void OnLButtonDown(UINT nFlags, CPoint point);        // WM_LBUTTONDOWN 0x00407300
    void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);  // WM_KEYDOWN 0x00405420
    void OnMouseMove(UINT nFlags, CPoint point);          // WM_MOUSEMOVE 0x00407360
    int OnCreate(LPCREATESTRUCT lpCreateStruct);          // WM_CREATE 0x004073e0
    void OnDestroy();                                     // WM_DESTROY 0x00407440 (jmp CWnd::OnDestroy)
    void OnCaptureChanged(CWnd* pWnd);                    // WM_CAPTURECHANGED, folded into 0x00407460
    void OnLButtonDblClk(UINT nFlags, CPoint point);      // WM_LBUTTONDBLCLK 0x004075f0

    static CRuntimeClass* __stdcall _GetBaseClass();  // 0x00406480
    static const CRuntimeClass classCGrapher;         // 0x0040e230
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x00406490
    // folded with the base-map getter 0x004065d0 of COrganList (ScienceKit.exe 0x0040ba10; and CIconLabel's)
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x004065e0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // ScienceKit.exe 0x00416598
    static const AFX_MSGMAP messageMap;               // 0x0040e248
};
VALIDATE_SIZE(CGrapher, 0x8a8);
VALIDATE_OFFSET(CGrapher, m_background, 0x40);
VALIDATE_OFFSET(CGrapher, m_foreground, 0x44);
VALIDATE_OFFSET(CGrapher, m_colours, 0x48);
VALIDATE_OFFSET(CGrapher, m_showLabels, 0x60);
VALIDATE_OFFSET(CGrapher, m_position, 0x64);
VALIDATE_OFFSET(CGrapher, m_range, 0x68);
VALIDATE_OFFSET(CGrapher, m_samplePeriod, 0x6c);
VALIDATE_OFFSET(CGrapher, m_traces, 0x70);
VALIDATE_OFFSET(CGrapher, m_font, 0x88);
VALIDATE_OFFSET(CGrapher, m_cursor, 0x90);
VALIDATE_OFFSET(CGrapher, m_plotRect, 0x98);
VALIDATE_OFFSET(CGrapher, m_points, 0xa8);
