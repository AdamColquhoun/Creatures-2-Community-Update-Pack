// NeuroscienceKit.exe brain layout window (name ours): the black, scrolling, zoomable picture on the Layout page that
// shows the creature's lobes as green rectangles on the 64 x 64 neuron grid, the clicked neuron and its dendrites.
// Class declaration: src/brain_layout_wnd.h; its owner is src/brain_layout_page.h.
// Expanded from BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class has no IMPLEMENT_DYNAMIC. vtable 0x0040d090 (49 slots),
// map 0x0040cf98.
// Compiler-generated, not reconstructed as source: 0x004066f0 the scalar deleting destructor.
// Identical-code folding: OnLButtonUp 0x00407340 is also this class's OnMouseMove / OnActivate (ClassWizard handlers that
// only call the base: CWnd::Default, ret 0xc) and CLevelBar's OnSize; OnKillFocus 0x004073b0 is also CLevelBar's OnTimer
// (both bodies lie in this object: its rows; CLevelBar keeps copies without rows). OnPaint 0x00406f80 has the bytes of
// EcologyKit's CGrapher::OnPaint, PreCreateWindow 0x00406fe0 GraveyardKit's CGraveWnd::PreCreateWindow (rows here by the
// folded-body rule). _GetBaseMessageMap is the &CWnd::messageMap getter 0x00408940 (CTipWnd's row; a copy without a row below).
#include <windows.h>
#include "brain_layout_wnd.h"

// RE_CLASS(CBrainLayoutWnd)
// RE_HOOK(CBrainLayoutWnd, 0x004066b0)
// RE_HOOK(~CBrainLayoutWnd, 0x00406710)
// RE_HOOK(GetMessageMap, 0x00406720)
// RE_HOOK(ScrollTo, 0x00406730)
// RE_HOOK(SetZoom, 0x004067c0)
// RE_HOOK(UpdateScrollBars, 0x00406890)
// RE_HOOK(DrawGrid, 0x00406940)
// RE_HOOK(DrawOutline, 0x00406a40)
// RE_HOOK(DrawCell, 0x00406af0)
// RE_HOOK(DrawDendrite, 0x00406b20)
// RE_HOOK(Draw, 0x00406c30)
// RE_HOOK(SelectLobe, 0x00406e70)
// RE_HOOK(CellToClient, 0x00406f50)
// RE_HOOK(OnPaint, 0x00406f80)
// RE_HOOK(PreCreateWindow, 0x00406fe0)
// RE_HOOK(OnHScroll, 0x00407000)
// RE_HOOK(OnVScroll, 0x004070e0)
// RE_HOOK(OnCreate, 0x004071c0)
// RE_HOOK(Create, 0x004071f0)
// RE_HOOK(OnLButtonDown, 0x00407220)
// RE_HOOK(OnLButtonUp, 0x00407340)
// (folded: OnMouseMove, OnActivate, body 0x00407340; copies without rows below)
// RE_HOOK(AddDendrite, 0x00407350)
// RE_HOOK(OnKillFocus, 0x004073b0)

static const int kDefaultZoom = 4;
static const int kMaxZoom = 64;
static const int kMinGridZoom = 4;  // DrawGrid draws nothing below 4 pixels per neuron
static const DWORD kStyle = WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL;
static const UINT kRedraw = RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW;
static const COLORREF kBackground = RGB(0, 0, 0);
static const COLORREF kOutlineColour = RGB(0, 255, 0);
static const COLORREF kGridColour = RGB(0, 64, 0);
static const COLORREF kSelectedColour = RGB(255, 255, 255);
static const COLORREF kCellColour = RGB(255, 255, 255);

// ---- message map ------------------------------------------------------------------------------------------------
const AFX_MSGMAP_ENTRY CBrainLayoutWnd::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CBrainLayoutWnd::OnPaint},
    {WM_HSCROLL, 0, 0, 0, 29 /* AfxSig_vwwW */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&CBrainLayoutWnd::OnHScroll},
    {WM_VSCROLL, 0, 0, 0, 29 /* AfxSig_vwwW */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&CBrainLayoutWnd::OnVScroll},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CBrainLayoutWnd::OnCreate},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CBrainLayoutWnd::OnLButtonDown},
    {WM_LBUTTONUP, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CBrainLayoutWnd::OnLButtonUp},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CBrainLayoutWnd::OnMouseMove},
    {WM_KILLFOCUS, 0, 0, 0, 23 /* AfxSig_vW */, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CBrainLayoutWnd::OnKillFocus},
    {WM_ACTIVATE, 0, 0, 0, 28 /* AfxSig_vwWb */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CWnd*, BOOL))&CBrainLayoutWnd::OnActivate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBrainLayoutWnd::messageMap = {&CBrainLayoutWnd::_GetBaseMessageMap, &CBrainLayoutWnd::_messageEntries[0]};

// MFC message-map plumbing: the base map is CWnd's.
// folded into the &CWnd::messageMap getter 0x00408940 (CTipWnd's row)
const AFX_MSGMAP* __stdcall CBrainLayoutWnd::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// Nothing to draw yet: no lobe table, no selection, 4 pixels per neuron.
// 0x004066b0
CBrainLayoutWnd::CBrainLayoutWnd()
{
    m_lobes = NULL;
    m_scrollX = 0;
    m_scrollY = 0;
    m_selectedLobe = -1;
    m_zoom = kDefaultZoom;
    m_cellX = -1;
    m_cellY = -1;
    m_dendriteCount = 0;  // the dendrite records themselves are not cleared
}

// Nothing to do.
// 0x00406710
CBrainLayoutWnd::~CBrainLayoutWnd()
{
    // Intentionally empty: the compiler destroys the CWnd base.
}

// MFC message-map plumbing.
// 0x00406720
const AFX_MSGMAP* CBrainLayoutWnd::GetMessageMap() const
{
    return &CBrainLayoutWnd::messageMap;
}

// Scrolls the picture to pixel (x, y), kept inside the brain, then updates the bars and redraws.
// 0x00406730
// The maximum position is the brain's pixel size less the client's; it is applied first, so a client larger than the
// brain ends at 0.
void CBrainLayoutWnd::ScrollTo(int x, int y)
{
    CRect client;
    GetClientRect(&client);
    int maxX = m_zoom * kBrainSize - client.Width();
    m_scrollX = x;
    m_scrollY = y;
    if (x > maxX)
        m_scrollX = maxX;
    int maxY = m_zoom * kBrainSize - client.Height();
    if (y > maxY)
        m_scrollY = maxY;
    if (m_scrollX < 0)
        m_scrollX = 0;
    if (m_scrollY < 0)
        m_scrollY = 0;
    UpdateScrollBars();
    RedrawWindow(NULL, NULL, kRedraw);
}

// Changes the zoom (1..64 pixels per neuron).
// 0x004067c0
// The neuron at the client's centre stays there (both computed with the old zoom).
void CBrainLayoutWnd::SetZoom(int zoom)
{
    CRect client;
    GetClientRect(&client);
    int centreX = (client.Width() / 2 + m_scrollX) / m_zoom;
    int centreY = (client.Height() / 2 + m_scrollY) / m_zoom;
    m_zoom = zoom;
    if (zoom < 1)
        m_zoom = 1;
    if (m_zoom >= kMaxZoom)
        m_zoom = kMaxZoom;
    ScrollTo(centreX * m_zoom - client.Width() / 2, centreY * m_zoom - client.Height() / 2);
    // FIXED (was ORIGINAL QUIRK): removed redundant RedrawWindow() already called by ScrollTo()
}

// Sets both scroll bars to the brain's pixel size, the visible part and the scroll position.
// 0x00406890
void CBrainLayoutWnd::UpdateScrollBars()
{
    CRect client;
    GetClientRect(&client);
    SCROLLINFO info;
    info.cbSize = sizeof(SCROLLINFO);
    // FIXED (was ORIGINAL QUIRK): use SIF_RANGE | SIF_PAGE | SIF_POS (avoiding unset nTrackPos) and inclusive nMax = size - 1
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    info.nMin = 0;
    info.nMax = m_zoom * kBrainSize - 1;
    info.nPage = client.Width();
    info.nPos = m_scrollX;
    SetScrollInfo(SB_HORZ, &info, TRUE);
    info.cbSize = sizeof(SCROLLINFO);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    info.nMin = 0;
    info.nMax = m_zoom * kBrainSize - 1;
    info.nPage = client.Height();
    info.nPos = m_scrollY;
    SetScrollInfo(SB_VERT, &info, TRUE);
}

// Draws a lobe's inner grid lines (only when zoomed in to 4 pixels per neuron or more).
// 0x00406940
// One horizontal line per neuron row (at its top edge) and one vertical line per column (at its left edge).
void CBrainLayoutWnd::DrawGrid(int lobe, CDC* pDC)
{
    const Lobe& l = m_lobes->m_lobes[lobe];
    int x = l.m_x;
    int y = l.m_y;
    int width = l.m_width;
    int height = l.m_height;
    if (m_zoom >= kMinGridZoom) {
        int left = m_zoom * x - m_scrollX;
        for (int row = 0; row < height; row++) {
            int lineY = (y + row) * m_zoom - m_scrollY;
            pDC->MoveTo(left, lineY);
            pDC->LineTo(width * m_zoom + left, lineY);
        }
        int top = y * m_zoom - m_scrollY;
        for (int column = 0; column < width; column++) {
            int lineX = (x + column) * m_zoom - m_scrollX;
            pDC->MoveTo(lineX, top);
            pDC->LineTo(lineX, height * m_zoom + top);
        }
    }
}

// Draws a lobe's rectangle with the pen already selected.
// 0x00406a40
void CBrainLayoutWnd::DrawOutline(int lobe, CDC* pDC)
{
    int left = m_zoom * m_lobes->m_lobes[lobe].m_x - m_scrollX;
    int top = m_lobes->m_lobes[lobe].m_y * m_zoom - m_scrollY;
    pDC->MoveTo(left, top);
    pDC->LineTo(m_lobes->m_lobes[lobe].m_width * m_zoom + left, top);
    pDC->LineTo(m_lobes->m_lobes[lobe].m_width * m_zoom + left, m_lobes->m_lobes[lobe].m_height * m_zoom + top);
    pDC->LineTo(left, m_lobes->m_lobes[lobe].m_height * m_zoom + top);
    pDC->LineTo(left, top);
}

// Draws one neuron as a filled white square.
// 0x00406af0
void CBrainLayoutWnd::DrawCell(CDC* pDC, int x, int y)
{
    pDC->FillSolidRect(x * m_zoom - m_scrollX, y * m_zoom - m_scrollY, m_zoom, m_zoom, kCellColour);
}

// Draws one dendrite.
// 0x00406b20
// A one-pixel line between the two neurons' centres, red (class 0) or blue (class 1), brighter for stronger dendrites.
void CBrainLayoutWnd::DrawDendrite(CDC* pDC, const BrainDendrite* dendrite)
{
    int intensity = dendrite->m_strength / 2 + 128;
    if (intensity > 255)
        intensity = 255;
    COLORREF colour;
    if (dendrite->m_type == 0)
        colour = RGB(intensity, 0, 0);
    else
        colour = RGB(0, 0, intensity);
    CPen pen(PS_SOLID, 1, colour);
    CPen* oldPen = pDC->SelectObject(&pen);
    pDC->MoveTo(dendrite->m_x * m_zoom - m_scrollX + m_zoom / 2, dendrite->m_y * m_zoom - m_scrollY + m_zoom / 2);
    pDC->LineTo(dendrite->m_sourceX * m_zoom - m_scrollX + m_zoom / 2, dendrite->m_sourceY * m_zoom - m_scrollY + m_zoom / 2);
    if (oldPen != NULL)
        pDC->SelectObject(oldPen);
}

// Paints the whole picture.
// 0x00406c30
// Black background; with a lobe table: the grids, the clicked neuron, the outlines (the selected lobe last, in white),
// then the dendrites.
void CBrainLayoutWnd::Draw(CDC* pDC)
{
    CPen outlinePen(PS_SOLID, 2, kOutlineColour);
    CPen gridPen(PS_SOLID, 1, kGridColour);
    CPen selectedPen(PS_SOLID, 2, kSelectedColour);
    CRect client;
    GetClientRect(&client);
    pDC->FillSolidRect(&client, kBackground);
    if (m_lobes == NULL)
        return;
    int lobeCount = m_lobes->m_count;
    if (lobeCount < 0)
        lobeCount = 0;
    else if (lobeCount > kMaxLobes)
        lobeCount = kMaxLobes;
    int dendriteCount = m_dendriteCount;
    if (dendriteCount < 0)
        dendriteCount = 0;
    else if (dendriteCount > kMaxDendrites)
        dendriteCount = kMaxDendrites;
    CPen* oldPen = pDC->SelectObject(&gridPen);
    for (int i = 0; i < lobeCount; i++)
        DrawGrid(i, pDC);
    if (m_cellX != -1 && m_cellY != -1)
        DrawCell(pDC, m_cellX, m_cellY);
    pDC->SelectObject(&outlinePen);
    for (int i = 0; i < lobeCount; i++) {
        if (i != m_selectedLobe)
            DrawOutline(i, pDC);
    }
    if (m_selectedLobe >= 0 && m_selectedLobe < lobeCount) {
        pDC->SelectObject(&selectedPen);
        DrawOutline(m_selectedLobe, pDC);
    }
    // ORIGINAL QUIRK: the even-numbered dendrites are drawn first, then the odd-numbered ones
    for (int i = 0; i < dendriteCount; i += 2)
        DrawDendrite(pDC, &m_dendrites[i]);
    for (int i = 1; i < dendriteCount; i += 2)
        DrawDendrite(pDC, &m_dendrites[i]);
    if (oldPen != NULL)
        pDC->SelectObject(oldPen);
}

// Outlines a lobe in white, optionally scrolling it to the centre.
// 0x00406e70
// A lobe out of range clears the selection. Centring scrolls the lobe's rectangle into the middle of the client area.
void CBrainLayoutWnd::SelectLobe(int lobe, BOOL centre)
{
    if (m_lobes == NULL || lobe < 0 || lobe >= m_lobes->m_count) {
        m_selectedLobe = -1;
        RedrawWindow(NULL, NULL, kRedraw);
        return;
    }
    m_selectedLobe = lobe;
    if (!centre) {
        RedrawWindow(NULL, NULL, kRedraw);
        return;
    }
    const Lobe& l = m_lobes->m_lobes[lobe];
    int left = m_zoom * l.m_x;
    int top = l.m_y * m_zoom;
    int width = l.m_width * m_zoom;
    int height = l.m_height * m_zoom;
    CRect client;
    GetClientRect(&client);
    ScrollTo(left - (client.Width() - width) / 2, top - (client.Height() - height) / 2);
}

// A grid cell's top-left corner in client coordinates (used to place the tooltip).
// 0x00406f50
CPoint CBrainLayoutWnd::CellToClient(int x, int y) const
{
    return CPoint(x * m_zoom - m_scrollX, y * m_zoom - m_scrollY);
}

// WM_PAINT: draws the picture.
// 0x00406f80
void CBrainLayoutWnd::OnPaint()
{
    CPaintDC dc(this);
    Draw(&dc);
}

// Gives the window a sunken static edge.
// 0x00406fe0
BOOL CBrainLayoutWnd::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.dwExStyle |= WS_EX_STATICEDGE;
    return CWnd::PreCreateWindow(cs);
}

// WM_HSCROLL: scrolls by a neuron, half a window or to the thumb, then redraws.
// 0x00407000
void CBrainLayoutWnd::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    CRect client;
    GetClientRect(&client);
    int maxX = m_zoom * kBrainSize - client.Width();
    switch (nSBCode) {
    case SB_LINEUP:
        m_scrollX -= m_zoom;
        break;
    case SB_LINEDOWN:
        m_scrollX += m_zoom;
        break;
    case SB_PAGEUP:
        m_scrollX -= client.Width() / 2;
        break;
    case SB_PAGEDOWN:
        m_scrollX += client.Width() / 2;
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        m_scrollX = nPos;
        break;
    case SB_TOP:
        m_scrollX = 0;
        break;
    case SB_BOTTOM:
        m_scrollX = maxX;
        break;
    }
    // FIXED (was ORIGINAL BUG): clamp maximum before minimum so a client wider than the brain clamps to 0 instead of negative
    if (m_scrollX > maxX)
        m_scrollX = maxX;
    if (m_scrollX < 0)
        m_scrollX = 0;
    RedrawWindow(NULL, NULL, kRedraw);
    UpdateScrollBars();
    CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}

// WM_VSCROLL: the same vertically.
// 0x004070e0
void CBrainLayoutWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    CRect client;
    GetClientRect(&client);
    int maxY = m_zoom * kBrainSize - client.Height();
    switch (nSBCode) {
    case SB_LINEUP:
        m_scrollY -= m_zoom;
        break;
    case SB_LINEDOWN:
        m_scrollY += m_zoom;
        break;
    case SB_PAGEUP:
        m_scrollY -= client.Height() / 2;
        break;
    case SB_PAGEDOWN:
        m_scrollY += client.Height() / 2;
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        m_scrollY = nPos;
        break;
    case SB_TOP:
        m_scrollY = 0;
        break;
    case SB_BOTTOM:
        m_scrollY = maxY;
        break;
    }
    // FIXED (was ORIGINAL BUG): clamp maximum before minimum so a client taller than the brain clamps to 0 instead of negative
    if (m_scrollY > maxY)
        m_scrollY = maxY;
    if (m_scrollY < 0)
        m_scrollY = 0;
    RedrawWindow(NULL, NULL, kRedraw);
    UpdateScrollBars();
    CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

// WM_CREATE: starts at the top-left corner.
// 0x004071c0
int CBrainLayoutWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    ScrollTo(0, 0);
    return 0;
}

// Creates the picture as a visible child window with both scroll bars.
// 0x004071f0
BOOL CBrainLayoutWnd::Create(const RECT& rect, CWnd* pParentWnd, UINT nID)
{
    return CWnd::Create(NULL, "", kStyle, rect, pParentWnd, nID);
}

// Click: selects the neuron and lobe under the mouse and tells the page.
// 0x00407220
// The neuron under the mouse: on a lobe it becomes the clicked cell and its lobe is selected (WM_LOBE_SELECTED), off
// every lobe the clicked cell is cleared; outside the grid nothing changes. WM_NEURON_SELECTED follows every click.
void CBrainLayoutWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
    // FIXED (was ORIGINAL QUIRK): removed unused CString and unused client rectangle query
    int x = (m_scrollX + point.x) / m_zoom;
    int y = (m_scrollY + point.y) / m_zoom;
    // FIXED (was ORIGINAL BUG): check m_lobes != NULL before calling HitTest
    if (m_lobes != NULL && x >= 0 && x < kBrainSize && y >= 0 && y < kBrainSize) {
        // FIXED (was ORIGINAL QUIRK): pass NULL for unused neuron output parameter
        int lobe = m_lobes->HitTest(x, y, NULL);
        if (lobe != -1) {
            m_cellX = x;
            m_cellY = y;
            SelectLobe(lobe, FALSE);
            CWnd* parent = GetParent();
            if (parent != NULL)
                parent->PostMessage(WM_LOBE_SELECTED);
        } else {
            m_cellX = -1;
            m_cellY = -1;
        }
    }
    CWnd* parent = GetParent();
    if (parent != NULL)
        parent->PostMessage(WM_NEURON_SELECTED);
    CWnd::OnLButtonDown(nFlags, point);
}

// WM_LBUTTONUP: default handling (the same body also serves WM_MOUSEMOVE / WM_ACTIVATE and CLevelBar's WM_SIZE).
// 0x00407340
void CBrainLayoutWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
    CWnd::OnLButtonUp(nFlags, point);
}

// WM_MOUSEMOVE: default handling.
// folded copy (no row here): the body is OnLButtonUp's 0x00407340
void CBrainLayoutWnd::OnMouseMove(UINT nFlags, CPoint point)
{
    CWnd::OnMouseMove(nFlags, point);
}

// WM_ACTIVATE: default handling.
// folded copy (no row here): the body is OnLButtonUp's 0x00407340
void CBrainLayoutWnd::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
    CWnd::OnActivate(nState, pWndOther, bMinimized);
}

// Stores one dendrite line to draw; ignored once 1024 are held.
// 0x00407350
void CBrainLayoutWnd::AddDendrite(int type, int strength, int x, int y, int sourceX, int sourceY)
{
    if (m_dendriteCount < kMaxDendrites) {
        BrainDendrite& dendrite = m_dendrites[m_dendriteCount++];
        dendrite.m_type = (BYTE)type;
        dendrite.m_strength = (BYTE)strength;
        dendrite.m_x = (BYTE)x;
        dendrite.m_y = (BYTE)y;
        dendrite.m_sourceX = (BYTE)sourceX;
        dendrite.m_sourceY = (BYTE)sourceY;
    }
}

// WM_KILLFOCUS: default handling (the same body serves CLevelBar's WM_TIMER).
// 0x004073b0
void CBrainLayoutWnd::OnKillFocus(CWnd* pNewWnd)
{
    CWnd::OnKillFocus(pNewWnd);
}
