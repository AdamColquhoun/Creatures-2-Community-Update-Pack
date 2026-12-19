// NeuroscienceKit.exe brain layout window (name ours): the scrolling, zoomable picture of the creature's
// brain on the Layout page (CBrainLayoutPage +0xf18, its only user: the page's constructor 0x00405800 / destructor
// 0x00405970). It draws each lobe of the page's lobe table (src/brain_lobes.h) as a rectangle on the 64 x 64 neuron grid
// (m_zoom pixels per neuron, a dark green grid inside the lobe from 4 pixels on, the selected lobe outlined in white),
// the clicked neuron as a white square and the dendrites the page adds (AddDendrite) as lines from each neuron to its
// source neuron. A click selects the lobe under the mouse and tells the page (WM_NEURON_SELECTED / WM_LOBE_SELECTED).
// Name ours: the class has no CRuntimeClass record (GetRuntimeClass is CWnd's) and no string names it.
// Layout from the constructor 0x004066b0 and the page (the member spans 0x1860 bytes: CBrainLayoutPage +0xf18..+0x2778,
// CTipWnd follows; the page writes m_lobes / m_dendriteCount and reads m_selectedLobe / m_zoom / m_cellX / m_cellY
// directly). Members are in src/brain_layout_wnd.cpp; the DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "layout_check.h"
#include "brain_lobes.h"

// Posted to the parent by OnLButtonDown (CBrainLayoutPage's message map 0x0040ccc8: 0x004061d0 / 0x00406230)
static const UINT WM_NEURON_SELECTED = WM_USER + 1;  // after every click: m_cellX / m_cellY hold the neuron's cell or -1
static const UINT WM_LOBE_SELECTED = WM_USER + 2;    // a click on a lobe: m_selectedLobe is that lobe

static const int kBrainSize = 64;         // the brain grid is 64 x 64 neurons
static const int kMaxDendrites = 1024;    // AddDendrite's capacity

// One dendrite line (AddDendrite): from the neuron at grid cell (m_x, m_y) to its source neuron's cell.
struct BrainDendrite {  // 6 bytes
    BYTE m_type;      // +0 0: class 0 (drawn red), else class 1 (drawn blue)
    BYTE m_strength;  // +1 the line's brightness: 128 + strength / 2
    BYTE m_x;         // +2 the dendrite's neuron
    BYTE m_y;         // +3
    BYTE m_sourceX;   // +4 the source neuron
    BYTE m_sourceY;   // +5
};
VALIDATE_SIZE(BrainDendrite, 6);
VALIDATE_OFFSET(BrainDendrite, m_strength, 1);
VALIDATE_OFFSET(BrainDendrite, m_x, 2);
VALIDATE_OFFSET(BrainDendrite, m_y, 3);
VALIDATE_OFFSET(BrainDendrite, m_sourceX, 4);
VALIDATE_OFFSET(BrainDendrite, m_sourceY, 5);

class CBrainLayoutWnd : public CWnd {  // vtable 0x0040d090 (GetRuntimeClass is CWnd's); 0x1860 bytes
public:
    BrainLobes* m_lobes;                        // +0x40 the page's lobe table (set by the page), NULL: nothing drawn
    int m_scrollX;                              // +0x44 pixel of the brain at the client's left edge
    int m_scrollY;                              // +0x48 pixel of the brain at the client's top edge
    int m_selectedLobe;                         // +0x4c outlined in white, -1: none
    int m_zoom;                                 // +0x50 pixels per neuron, 1..64 (4)
    int m_cellX;                                // +0x54 the clicked neuron's grid cell, -1: none
    int m_cellY;                                // +0x58
    BrainDendrite m_dendrites[kMaxDendrites];   // +0x5c
    int m_dendriteCount;                        // +0x185c (the page clears it before adding a neuron's dendrites)

    CBrainLayoutWnd();
    virtual ~CBrainLayoutWnd();
    // vtable +0xc0 (new): a visible child window with both scroll bars
    virtual BOOL Create(const RECT& rect, CWnd* pParentWnd, UINT nID);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x64
    void ScrollTo(int x, int y);                     // scroll position (clamped to the brain), scroll bars, redraw
    void SetZoom(int zoom);                          // 1..64 pixels per neuron, keeping the client's centre in place
    void UpdateScrollBars();                         // both bars: the brain's size, the client's size, the position
    void DrawGrid(int lobe, CDC* pDC);               // a lobe's inner grid lines (from 4 pixels per neuron)
    void DrawOutline(int lobe, CDC* pDC);            // a lobe's rectangle with the selected pen
    void DrawCell(CDC* pDC, int x, int y);           // one neuron as a white square
    void DrawDendrite(CDC* pDC, const BrainDendrite* dendrite);
    void Draw(CDC* pDC);                             // the whole client area
    void SelectLobe(int lobe, BOOL centre);          // outline a lobe (out of range: none), optionally scrolled into the centre
    CPoint CellToClient(int x, int y) const;         // a grid cell's top-left corner in client coordinates
    void AddDendrite(int type, int strength, int x, int y, int sourceX, int sourceY);  // ignored once 1024 are held

    void OnPaint();                                                    // WM_PAINT
    void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);   // WM_HSCROLL
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);   // WM_VSCROLL
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                       // WM_CREATE
    void OnLButtonDown(UINT nFlags, CPoint point);                     // WM_LBUTTONDOWN
    void OnLButtonUp(UINT nFlags, CPoint point);                       // WM_LBUTTONUP
    void OnMouseMove(UINT nFlags, CPoint point);                       // WM_MOUSEMOVE (folded into OnLButtonUp)
    void OnKillFocus(CWnd* pNewWnd);                                   // WM_KILLFOCUS
    void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);    // WM_ACTIVATE (folded into OnLButtonUp)

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040cfa0
    static const AFX_MSGMAP messageMap;               // 0x0040cf98
    // folded into the &CWnd::messageMap getter 0x00408940 (CTipWnd's row): returns &CWnd::messageMap
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
};
VALIDATE_SIZE(CBrainLayoutWnd, 0x1860);
VALIDATE_OFFSET(CBrainLayoutWnd, m_lobes, 0x40);
VALIDATE_OFFSET(CBrainLayoutWnd, m_scrollX, 0x44);
VALIDATE_OFFSET(CBrainLayoutWnd, m_scrollY, 0x48);
VALIDATE_OFFSET(CBrainLayoutWnd, m_selectedLobe, 0x4c);
VALIDATE_OFFSET(CBrainLayoutWnd, m_zoom, 0x50);
VALIDATE_OFFSET(CBrainLayoutWnd, m_cellX, 0x54);
VALIDATE_OFFSET(CBrainLayoutWnd, m_cellY, 0x58);
VALIDATE_OFFSET(CBrainLayoutWnd, m_dendrites, 0x5c);
VALIDATE_OFFSET(CBrainLayoutWnd, m_dendriteCount, 0x185c);
