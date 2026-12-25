// OwnerKit.exe photo film strip: the scrolling strip of film on the "Photo" tab that shows the creature's photos and lets
// the player drag it and pick one. Class declaration: src/photo_wnd.h.
// Message map from BEGIN_MESSAGE_MAP(CPhotoWnd, CWnd) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040a210 scalar deleting destructor.
// Identical-code folding: CPhotoWnd::_GetBaseMessageMap is folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (the kept
// copy sits in score_bar.obj); this is the class's own copy, without a row.
#include <windows.h>
#include <stdlib.h>
#include "photo_wnd.h"
#include "kit.h"

// RE_CLASS(CPhotoWnd)
// RE_HOOK(CPhotoWnd, 0x0040a180)
// RE_HOOK(~CPhotoWnd, 0x0040a230)
// RE_HOOK(GetMessageMap, 0x0040a2b0)
// RE_HOOK(OnPaint, 0x0040a2c0)
// RE_HOOK(Render, 0x0040a330)
// RE_HOOK(Create, 0x0040a4f0)
// RE_HOOK(PreCreateWindow, 0x0040a530)
// RE_HOOK(OnCreate, 0x0040a550)
// RE_HOOK(OnDestroy, 0x0040a640)
// RE_HOOK(OnTimer, 0x0040a660)
// RE_HOOK(SetPhotos, 0x0040a710)
// RE_HOOK(Select, 0x0040a730)
// RE_HOOK(HitTest, 0x0040a7b0)
// RE_HOOK(SelectNext, 0x0040a7f0)
// RE_HOOK(SelectPrevious, 0x0040a810)
// RE_HOOK(OnLButtonDown, 0x0040a830)
// RE_HOOK(OnLButtonUp, 0x0040a8e0)
// RE_HOOK(OnMouseMove, 0x0040a910)
// RE_HOOK(OnSetCursor, 0x0040a9e0)
// RE_HOOK(OnLButtonDblClk, 0x0040aa20)

// The strip's geometry: a photo with an 8-pixel black bar on each side.
static const int kPhotoWidth = 120;
static const int kPhotoHeight = 140;
static const int kBarWidth = 8;
static const int kFrameWidth = kBarWidth + kPhotoWidth + kBarWidth;  // 136
static const COLORREF kBlack = RGB(0, 0, 0);

// film.s16's images
enum { kBottomEdge = 0, kTopEdge = 1, kSelectedBottomEdge = 2, kSelectedTopEdge = 3 };
static const char kFrameFileName[] = "film.s16";  // in the Applet Data directory

static const int kCanvasFormat = 6;       // Dib::Create: 24-bit
static const UINT kTimerId = 0x38;
static const UINT kTimerInterval = 10;    // ms
static const UINT kRedraw = RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW;
static const UINT IDC_DRAG_CURSOR = 0x8d; // cursor resources
static const UINT IDC_HAND_CURSOR = 0x8e;

const AFX_MSGMAP_ENTRY CPhotoWnd::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoWnd::OnPaint},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPhotoWnd::OnCreate},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPhotoWnd::OnTimer},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoWnd::OnDestroy},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CPhotoWnd::OnLButtonDown},
    {WM_LBUTTONUP, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CPhotoWnd::OnLButtonUp},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CPhotoWnd::OnMouseMove},
    {WM_SETCURSOR, 0, 0, 0, 3 /* AfxSig_bWww */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CWnd*, UINT, UINT))&CPhotoWnd::OnSetCursor},
    {WM_LBUTTONDBLCLK, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CPhotoWnd::OnLButtonDblClk},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CPhotoWnd::messageMap = {&CPhotoWnd::_GetBaseMessageMap, &CPhotoWnd::_messageEntries[0]};

// folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (that row's)
const AFX_MSGMAP* __stdcall CPhotoWnd::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// An empty strip: no album, nothing selected.
// 0x0040a180
CPhotoWnd::CPhotoWnd()
{
    // FIXED (was ORIGINAL QUIRK): initialise m_dragPoint, m_scrollTarget and m_scrollSpeed.
    m_photos = NULL;
    m_scroll = 0;
    m_timer = 0;
    m_dragging = FALSE;
    m_dragPoint.x = 0;
    m_dragPoint.y = 0;
    m_scrollTarget = 0;
    m_scrollSpeed = 0;
    m_selection = kNoSelection;
}

// Nothing to do: the members clean themselves up.
// 0x0040a230
CPhotoWnd::~CPhotoWnd()
{
    // Body is empty: the vtable store (0x00410a18), the members' destructors and CWnd::~CWnd are compiler-generated.
}

// MFC message-map plumbing.
// 0x0040a2b0
const AFX_MSGMAP* CPhotoWnd::GetMessageMap() const
{
    return &CPhotoWnd::messageMap;
}

// WM_PAINT: renders the strip into the canvas and copies it to the window.
// 0x0040a2c0
void CPhotoWnd::OnPaint()
{
    CPaintDC dc(this);
    Render();
    m_canvas.Paint(&dc, 0, 0, 0, 0, -1, -1);
}

// Draws the strip as it currently stands into the off-screen canvas.
// 0x0040a330: the photos from m_scroll on, each in its film frame, the rest of the strip's band black; without an album
// the whole canvas is black.
void CPhotoWnd::Render()
{
    if (!m_canvas.IsValid())
        return;

    CRect client;
    GetClientRect(&client);
    if (m_photos == NULL || m_frame.images.GetSize() < 4) {
        m_canvas.FillRect(0, 0, m_canvas.info->bmiHeader.biWidth, abs(m_canvas.info->bmiHeader.biHeight), kBlack);
        return;
    }

    Sprite* const* edges = m_frame.images.m_pData;
    Sprite* bottom = edges[kBottomEdge];
    Sprite* top = edges[kTopEdge];
    Sprite* selectedBottom = edges[kSelectedBottomEdge];
    Sprite* selectedTop = edges[kSelectedTopEdge];
    const int topHeight = top->height;
    const int stripHeight = bottom->height + topHeight + kPhotoHeight;
    const int y = (client.Height() - bottom->height - topHeight - kPhotoHeight) / 2;

    int x = -m_scroll;
    if (x > 0)
        m_canvas.FillRect(0, y, x, stripHeight, kBlack);
    for (int i = 0; i < m_photos->images.GetSize(); ++i) {
        const int photoY = y + topHeight;
        if (i == m_selection) {
            selectedTop->DrawOpaque(&m_canvas, x, y);
            selectedBottom->DrawOpaque(&m_canvas, x, photoY + kPhotoHeight);
        } else {
            top->DrawOpaque(&m_canvas, x, y);
            bottom->DrawOpaque(&m_canvas, x, photoY + kPhotoHeight);
        }
        Sprite* photo = m_photos->images[i];
        m_canvas.FillRect(x, photoY, kBarWidth, kPhotoHeight, kBlack);
        x += kBarWidth;
        photo->DrawOpaque(&m_canvas, x, photoY);
        x += kPhotoWidth;
        m_canvas.FillRect(x, photoY, kBarWidth, kPhotoHeight, kBlack);
        x += kBarWidth;
    }
    if (x < client.Width())
        m_canvas.FillRect(x, y, client.Width() - x, stripHeight, kBlack);
}

// Creates the strip window and remembers where film.s16 lives.
// 0x0040a4f0: a visible child window with a static edge (PreCreateWindow); film.s16 is read from the directory by OnCreate
BOOL CPhotoWnd::Create(const RECT& rect, CWnd* pParentWnd, UINT nID, LPCSTR directory)
{
    m_directory = directory;
    return CWnd::Create(NULL, "", WS_CHILD | WS_VISIBLE, rect, pParentWnd, nID, NULL);
}

// Gives the window a sunken static edge.
// 0x0040a530
BOOL CPhotoWnd::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.dwExStyle |= WS_EX_STATICEDGE;
    return CWnd::PreCreateWindow(cs);
}

// WM_CREATE: makes the canvas, starts the scroll timer and loads the film edges.
// 0x0040a550: the canvas (the client area's size), the scroll timer and film.s16; a CKitException is shown and fails the
// creation
int CPhotoWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    try {
        CRect client;
        GetClientRect(&client);
        m_canvas.Create(client.Width(), client.Height(), kCanvasFormat);
        m_timer = SetTimer(kTimerId, kTimerInterval, NULL);
        m_frame.Load(m_directory + kFrameFileName);
    }
    catch (CKitException e) {
        if (m_timer != 0) {
            KillTimer(m_timer);
            m_timer = 0;
        }
        e.Show();
        return -1;
    }
    return 0;
}

// WM_DESTROY: stops the scroll timer.
// 0x0040a640
void CPhotoWnd::OnDestroy()
{
    CWnd::OnDestroy();
    if (m_timer != 0)
        KillTimer(m_timer);
}

// WM_TIMER: animates the strip towards its target position.
// 0x0040a660: eases m_scroll towards m_scrollTarget (one pixel faster each tick) while the strip is not dragged
void CPhotoWnd::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timer && !m_dragging) {
        if (m_scroll > m_scrollTarget) {
            m_scroll += m_scrollSpeed;
            m_scrollSpeed--;
            if (m_scroll < m_scrollTarget) {
                m_scroll = m_scrollTarget;
                m_scrollSpeed = 0;
            }
            RedrawWindow(NULL, NULL, kRedraw);
        }
        if (m_scroll < m_scrollTarget) {
            m_scroll += m_scrollSpeed;
            m_scrollSpeed++;
            if (m_scroll > m_scrollTarget) {
                m_scroll = m_scrollTarget;
                m_scrollSpeed = 0;
            }
            RedrawWindow(NULL, NULL, kRedraw);
        }
    }
    CWnd::OnTimer(nIDEvent);
}

// Shows an album (NULL: none), with nothing selected and the strip back at the start.
// 0x0040a710
void CPhotoWnd::SetPhotos(SpriteFile* photos)
{
    m_selection = kNoSelection;
    m_photos = photos;
    m_scroll = 0;
    m_scrollTarget = 0;
}

// Selects a photo (kNoSelection: none), optionally centring it, and redraws.
// 0x0040a730
void CPhotoWnd::Select(int index, BOOL scroll)
{
    CRect client;
    GetClientRect(&client);
    m_selection = index;
    if (index != kNoSelection && scroll) {
        if (m_scroll == m_scrollTarget)
            m_scrollSpeed = 0;
        // the photo centred in the window
        m_scrollTarget = index * kFrameWidth - (client.Width() - kPhotoWidth) / 2;
        m_scroll = m_scrollTarget;  // ORIGINAL QUIRK: jumps straight there, so OnTimer's easing never has anything to do
    }
    RedrawWindow(NULL, NULL, kRedraw);
}

// Finds which photo is under a point.
// 0x0040a7b0: only the x counts (the strip fills the window's height)
int CPhotoWnd::HitTest(const CPoint& point)
{
    if (m_photos != NULL) {
        int x = m_scroll + point.x;
        if (x >= 0) {
            int index = x / kFrameWidth;
            if (index >= 0 && index < m_photos->images.GetSize())
                return index;
        }
    }
    return kNoSelection;
}

// Selects and centres the next photo, if any.
// 0x0040a7f0
void CPhotoWnd::SelectNext()
{
    if (m_photos != NULL && m_selection != kNoSelection && m_selection + 1 < m_photos->images.GetSize())
        Select(m_selection + 1, TRUE);
}

// Selects and centres the previous photo, if any.
// 0x0040a810
void CPhotoWnd::SelectPrevious()
{
    if (m_photos != NULL && m_selection != kNoSelection && m_selection - 1 >= 0)
        Select(m_selection - 1, TRUE);
}

// WM_LBUTTONDOWN: picks the photo under the mouse and starts dragging the strip.
// 0x0040a830: starts a drag (capture, the drag cursor) and selects the photo under the mouse, telling the parent
void CPhotoWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (m_photos == NULL || m_photos->images.GetSize() == 0)
        return;

    if (!m_dragging) {
        m_dragging = TRUE;
        SetCapture();
        m_dragPoint = point;
        HCURSOR cursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_DRAG_CURSOR));
        if (cursor != NULL)
            ::SetCursor(cursor);
        int index = HitTest(point);
        if (index != kNoSelection) {
            Select(index, FALSE);
            CWnd* parent = GetParent();
            if (parent != NULL)
                parent->PostMessage(WM_PHOTO_SELECTED, 0, 0);
        }
    }
    CWnd::OnLButtonDown(nFlags, point);
}

// WM_LBUTTONUP: ends the drag.
// 0x0040a8e0
void CPhotoWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_dragging) {
        ::ReleaseCapture();
        m_dragging = FALSE;
    }
    if (m_photos == NULL)
        return;
    CWnd::OnLButtonUp(nFlags, point);
}

// WM_MOUSEMOVE: scrolls the strip while it is dragged.
// 0x0040a910: dragging scrolls the strip with the mouse, from the first photo centred to the last one centred
void CPhotoWnd::OnMouseMove(UINT nFlags, CPoint point)
{
    CRect client;
    GetClientRect(&client);
    if (m_photos == NULL || m_photos->images.GetSize() == 0)
        return;

    if (m_dragging) {
        int dx = m_dragPoint.x - point.x;
        m_scroll += dx;
        int margin = (client.Width() - kPhotoWidth) / 2;
        if (m_scroll < -margin)
            m_scroll = -margin;
        int last = m_photos->images.GetSize() * kFrameWidth - margin - kFrameWidth;
        if (m_scroll > last)
            m_scroll = last;
        m_scrollTarget = m_scroll;
        m_dragPoint = point;
        if (dx != 0)
            RedrawWindow(NULL, NULL, kRedraw);
    }
    CWnd::OnMouseMove(nFlags, point);
}

// WM_SETCURSOR: shows the hand cursor over the strip.
// 0x0040a9e0
BOOL CPhotoWnd::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    HCURSOR cursor = ::LoadCursor(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDC_HAND_CURSOR));
    if (cursor != NULL) {
        ::SetCursor(cursor);
        return TRUE;
    }
    return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

// WM_LBUTTONDBLCLK: jumps to the photo under the mouse.
// 0x0040aa20: selects and centres the photo under the mouse
void CPhotoWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    int index = HitTest(point);
    if (m_photos == NULL || m_photos->images.GetSize() == 0)
        return;

    if (index != kNoSelection)
        Select(index, TRUE);
    CWnd::OnLButtonDblClk(nFlags, point);
}
