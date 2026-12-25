// SFCView: the main world view, the window the player looks into the world through. It owns the camera (ViewCamera),
// scrolling (scroll bars, arrow keys, following the selected creature), mouse input and the software cursor, object
// tooltips and the focus-based pausing of sounds. Declared in src/sfc_view.h; the document is src/sfc_doc.cpp.
// IMPLEMENT_DYNCREATE(SFCView, CView) and its message map expanded (MFC 4.2, _AFXDLL). Compiler-generated, not
// reconstructed as source: 0x004516b0 scalar deleting destructor.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "sfc_view.h"
#include "main_frame.h"
#include "sfc_app.h"
#include "creature.h"
#include "macro.h"
#include "registry.h"
#include "file_path.h"
#include "pointer_tool.h"
#include "sound_manager.h"
#include "word_list.h"
#include "classifier.h"
#include "image.h"

// RE_CLASS(SFCView)
// RE_HOOK(CreateObject, 0x00451530)
// RE_HOOK(GetRuntimeClass, 0x004515a0)
// RE_HOOK(GetMessageMap, 0x004515c0)
// RE_HOOK(SFCView, 0x004515d0)
// RE_HOOK(~SFCView, 0x004516d0)
// RE_HOOK(PreCreateWindow, 0x004517b0)
// RE_HOOK(OnInitialUpdate, 0x004518f0)
// RE_HOOK(OnDraw, 0x004519a0)
// RE_HOOK(GetPointerPosition, 0x004519c0)
// RE_HOOK(OnSize, 0x004519f0)
// RE_HOOK(OnPaletteChanged, 0x00451a20)
// RE_HOOK(OnQueryNewPalette, 0x00451a40)
// RE_HOOK(OnMouseMove, 0x00451a60)
// RE_HOOK(OnLButtonDown, 0x00451e90)
// RE_HOOK(OnRButtonDown, 0x00451ee0)
// RE_HOOK(GetScrollVelocity, 0x00451f10)
// RE_HOOK(OnChar, 0x00451fa0)
// RE_HOOK(UpdateScrollRanges, 0x00451fc0)
// RE_HOOK(OnHScroll, 0x00452080)
// RE_HOOK(OnVScroll, 0x004521e0)
// RE_HOOK(OnWrapWorld, 0x00452320)
// RE_HOOK(OnUpdateWrapWorld, 0x004523b0)
// RE_HOOK(EnableSounds, 0x004523e0)
// RE_HOOK(DisableSounds, 0x00452410)
// RE_HOOK(ResumeSounds, 0x00452430)
// RE_HOOK(PauseSounds, 0x00452470)
// RE_HOOK(OnSetFocus, 0x004524b0)
// RE_HOOK(OnKillFocus, 0x004524f0)
// RE_HOOK(SetRedrawMode, 0x00452540)
// RE_HOOK(Tick, 0x00452570)
// RE_HOOK(KeyboardScroll, 0x004525c0)
// RE_HOOK(Redraw, 0x004527d0)
// RE_HOOK(OnTrackNorn, 0x00452800)
// RE_HOOK(OnUpdateTrackNorn, 0x00452820)
// RE_HOOK(OnSmoothScrolling, 0x00452880)
// RE_HOOK(OnUpdateSmoothScrolling, 0x004528f0)
// RE_HOOK(OnDestroy, 0x00452920)
// RE_HOOK(OnSetCursor, 0x00452930)
// RE_HOOK(GetToolTip, 0x004529a0)
// RE_HOOK(PreTranslateMessage, 0x00452c50)
// RE_HOOK(OnShowTips, 0x00452c80)
// RE_HOOK(OnUpdateShowTips, 0x00452ca0)
// RE_HOOK(OnActivateView, 0x00452cd0)

static CRuntimeClass* __stdcall SFCView_GetBaseClass()  // 0x00451590
{
    return RUNTIME_CLASS(CView);
}

const CRuntimeClass SFCView::classSFCView = {
    "SFCView", sizeof(SFCView), 0xFFFF, &SFCView::CreateObject, &SFCView_GetBaseClass, NULL};

static const AFX_MSGMAP* __stdcall SFCView_GetBaseMessageMap()  // 0x004515b0
{
    return &CView::messageMap;
}

// Windows messages and commands the world view handles.
// 0x00466698
static const AFX_MSGMAP_ENTRY SFCView_messageEntries[] = {
    {WM_SIZE, 0, 0, 0, 0x11, (AFX_PMSG)(void (CWnd::*)(UINT, int, int))(void (SFCView::*)(UINT, int, int))&SFCView::OnSize},
    {WM_LBUTTONDOWN, 0, 0, 0, 0x31, (AFX_PMSG)(void (CWnd::*)(UINT, CPoint))(void (SFCView::*)(UINT, CPoint))&SFCView::OnLButtonDown},
    {WM_RBUTTONDOWN, 0, 0, 0, 0x31, (AFX_PMSG)(void (CWnd::*)(UINT, CPoint))(void (SFCView::*)(UINT, CPoint))&SFCView::OnRButtonDown},
    {WM_CHAR, 0, 0, 0, 0x10, (AFX_PMSG)(void (CWnd::*)(UINT, UINT, UINT))(void (SFCView::*)(UINT, UINT, UINT))&SFCView::OnChar},
    {WM_COMMAND, 0, 0x8006, 0x8006, 0x0c, (AFX_PMSG)&SFCView::OnWrapWorld},
    {WM_COMMAND, (UINT)-1, 0x8006, 0x8006, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCView::OnUpdateWrapWorld},
    {WM_MOUSEMOVE, 0, 0, 0, 0x31, (AFX_PMSG)(void (CWnd::*)(UINT, CPoint))(void (SFCView::*)(UINT, CPoint))&SFCView::OnMouseMove},
    {WM_HSCROLL, 0, 0, 0, 0x1d,
     (AFX_PMSG)(void (CWnd::*)(UINT, UINT, CScrollBar*))(void (SFCView::*)(UINT, UINT, CScrollBar*))&SFCView::OnHScroll},
    {WM_VSCROLL, 0, 0, 0, 0x1d,
     (AFX_PMSG)(void (CWnd::*)(UINT, UINT, CScrollBar*))(void (SFCView::*)(UINT, UINT, CScrollBar*))&SFCView::OnVScroll},
    {WM_SETFOCUS, 0, 0, 0, 0x17, (AFX_PMSG)(void (CWnd::*)(CWnd*))(void (SFCView::*)(CWnd*))&SFCView::OnSetFocus},
    {WM_KILLFOCUS, 0, 0, 0, 0x17, (AFX_PMSG)(void (CWnd::*)(CWnd*))(void (SFCView::*)(CWnd*))&SFCView::OnKillFocus},
    {WM_COMMAND, 0, 0x800f, 0x800f, 0x0c, (AFX_PMSG)&SFCView::OnTrackNorn},
    {WM_COMMAND, (UINT)-1, 0x800f, 0x800f, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCView::OnUpdateTrackNorn},
    {WM_COMMAND, 0, 0x8062, 0x8062, 0x0c, (AFX_PMSG)&SFCView::OnSmoothScrolling},
    {WM_COMMAND, (UINT)-1, 0x8062, 0x8062, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCView::OnUpdateSmoothScrolling},
    {WM_DESTROY, 0, 0, 0, 0x0c, (AFX_PMSG)(void (CWnd::*)())(void (SFCView::*)())&SFCView::OnDestroy},
    {WM_SETCURSOR, 0, 0, 0, 0x03,
     (AFX_PMSG)(BOOL (CWnd::*)(CWnd*, UINT, UINT))(BOOL (SFCView::*)(CWnd*, UINT, UINT))&SFCView::OnSetCursor},
    {WM_COMMAND, 0, 0x80ef, 0x80ef, 0x0c, (AFX_PMSG)&SFCView::OnShowTips},
    {WM_COMMAND, (UINT)-1, 0x80ef, 0x80ef, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCView::OnUpdateShowTips},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP SFCView::messageMap = {&SFCView_GetBaseMessageMap, SFCView_messageEntries};

// RenderSystem.h: a failed DirectDraw call records where it was and throws
static const char kRenderSystemFile[] = "C:\\C2Dev\\Small Furries\\RenderSystem.h";
#define RENDER_CHECK(expr, line)                                \
    g_renderResult = (expr);                                    \
    if (!DD_ACCEPTABLE(g_renderResult)) {                       \
        g_renderErrorLine = (line);                             \
        lstrcpynA(g_renderErrorFile, kRenderSystemFile, 0x104); \
        ThrowLastError();                                       \
        return;                                                 \
    }

// RenderSystem.h (inline): the cursor sprite moved to (x, y) of the render window: the screen under its old place
// restored, the screen under its new place saved, the sprite drawn
static inline void MoveCursorSprite(int x, int y)
{
    if (g_cursorImage < 0 || g_clipper == NULL || g_primary == NULL || g_cursorSave == NULL || g_cursorSurface == NULL) {
        return;
    }
    int left = g_cursorHotX + x;
    int top = g_cursorHotY + y;
    POINT origin = {0, 0};
    RENDER_CHECK(g_clipper->SetHWnd(0, g_renderWindow), 499);
    ClientToScreen(g_renderWindow, &origin);
    RECT client;
    GetClientRect(g_renderWindow, &client);
    if (g_cursorSaved) {
        g_cursorScreenRect.left += origin.x;
        g_cursorScreenRect.top += origin.y;
        g_cursorScreenRect.right += origin.x;
        g_cursorScreenRect.bottom += origin.y;
        RENDER_CHECK(g_primary->Blt(&g_cursorScreenRect, g_cursorSave, &g_cursorSourceRect, 0x1000200, NULL), 508);
    }
    RECT screen;
    if (left >= 0) {
        g_cursorScreenRect.left = left;
        screen.left = left + origin.x;
        g_cursorSourceRect.left = 0;
    } else {
        g_cursorScreenRect.left = 0;
        screen.left = origin.x;
        g_cursorSourceRect.left = -left;
    }
    g_cursorSourceRect.top = 0;
    if (top >= 0) {
        g_cursorScreenRect.top = top;
        screen.top = top + origin.y;
    } else {
        g_cursorScreenRect.top = 0;
        screen.top = origin.y;
        g_cursorSourceRect.top = -top;
    }
    int width = client.right - left - 1;
    if (width > 0x40) {
        width = 0x40;
    }
    g_cursorSourceRect.right = width;
    g_cursorScreenRect.right = width + left;
    screen.right = g_cursorScreenRect.right + origin.x;
    int height = client.bottom - top - 1;
    if (height > 0x40) {
        height = 0x40;
    }
    g_cursorSourceRect.bottom = height;
    g_cursorScreenRect.bottom = height + top;
    screen.bottom = g_cursorScreenRect.bottom + origin.y;
    RENDER_CHECK(g_cursorSave->Blt(&g_cursorSourceRect, g_primary, &screen, 0x1000200, NULL), 546);
    RENDER_CHECK(g_primary->Blt(&screen, g_cursorSurface, &g_cursorSourceRect, 0x1008200, NULL), 547);
    g_cursorSaved = TRUE;
}

// MFC dynamic creation of the world view.
// 0x00451530
CObject* __stdcall SFCView::CreateObject()
{
    return new SFCView;
}

// MFC run-time type information for SFCView.
// 0x004515a0
CRuntimeClass* SFCView::GetRuntimeClass() const
{
    return (CRuntimeClass*)&SFCView::classSFCView;
}

// The view's message map (above).
// 0x004515c0
const AFX_MSGMAP* SFCView::GetMessageMap() const
{
    return &SFCView::messageMap;
}

// Sets up the world view; the first one becomes g_mainView. Starts by following the selected creature (mode 2)
// and restores the next object handle from the registry ("Base object ID").
// 0x004515d0
SFCView::SFCView()
{
    if (g_mainView == NULL) {
        g_mainView = reinterpret_cast<MainView*>(this);
    }
    m_mouse.x = 0;
    m_clickVelocity.x = 0;
    m_velocity.x = 0;
    m_mouse.y = 0;
    m_clickVelocity.y = 0;
    m_velocity.y = 0;
    m_moveTick = 0;
    m_cameraReady = 0;
    m_buttons = 0;
    m_redrawMode = 2;
    m_value6c = 0;
    m_soundsOn = 1;
    m_activeSounds = 1;
    m_hasFocus = 1;
    m_scrollX = 0;
    m_scrollY = 0;
    m_camera = NULL;
    m_underPointer = NULL;
    m_showTips = 1;
    if (!g_registry.QueryDword(TRUE, "Base object ID", &g_nextHandle)) {
        g_nextHandle = 1;
    }
}

static const UINT IDR_MAINFRAME = 0x80;      // the application icon
static const UINT IDC_GAME_CURSOR = 0x87;    // the view's cursor
static const POINT DEFAULT_VIEW_SIZE = {700, 350};  // "MaxViewSize" default
static const int WORLD_WIDTH = 0x1130;       // the camera's world size
static const int WORLD_HEIGHT = 0x286;
static const int FIXED_HALF_WIDTH = 400;     // the scroll ranges when the world does not wrap
static const int FIXED_HALF_HEIGHT = 250;
static const int LINE_SCROLL = 0x10;         // one scroll-bar arrow click
static const int TICKS_PER_MINUTE = 600;     // a creature's age counts ticks (10 a second)
static const int TICKS_PER_HOUR = 36000;
static const BYTE FAMILY_CREATURE = 4;       // classifier family of the creatures
// tooltip age formats (string table): "<name> ... %d hour(s)" then "... %d minute(s)"
static const UINT IDS_AGE_ONE_HOUR = 0xea, IDS_AGE_HOURS = 0xec, IDS_AGE_ONE_MINUTE = 0xed, IDS_AGE_MINUTES = 0xeb;

// Saves the next object handle, the view size and the smooth-scrolling setting to the registry; deletes the camera.
// 0x004516d0
SFCView::~SFCView()
{
    g_registry.SetDword(TRUE, "Base object ID", g_nextHandle);
    ViewCamera* camera = m_camera;
    m_cameraReady = 0;
    if (camera != NULL) {
        POINT size;
        size.x = camera->m_width;
        size.y = camera->m_height;
        g_registry.SetPoint(TRUE, "MaxViewSize", size);
        g_registry.SetDword(TRUE, "SmoothScrolling", camera->m_smooth);
        delete camera;
    }
    m_camera = NULL;
}

// Registers the view's window class (game icon and cursor) and creates the camera, sized from the registry
// ("MaxViewSize", default 700 x 350).
// 0x004517b0
BOOL SFCView::PreCreateWindow(CREATESTRUCT& cs)
{
    HICON icon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    HCURSOR cursor = AfxGetApp()->LoadCursor(IDC_GAME_CURSOR);
    cs.lpszClass = AfxRegisterWndClass(CS_DBLCLKS | CS_VREDRAW | CS_HREDRAW, cursor, NULL, icon);
    BOOL created = CView::PreCreateWindow(cs);
    if (!created) {
        return FALSE;
    }
    try {
        POINT size = DEFAULT_VIEW_SIZE;
        DWORD smooth = 0;
        g_registry.GetPoint(TRUE, "MaxViewSize", &size, size);
        g_registry.GetDword(TRUE, "SmoothScrolling", &smooth, smooth);
        m_camera = new ViewCamera(this, WORLD_WIDTH, WORLD_HEIGHT, size.x, size.y, smooth, 0);
    } catch (CMemoryException* e) {
        e->ReportError();
        e->Delete();
        created = FALSE;
    }
    return created;
}

// First show: sets up the scroll bars, gives the camera its windows and creates the object tooltip.
// 0x004518f0
void SFCView::OnInitialUpdate()
{
    EnableScrollBarCtrl(SB_BOTH, TRUE);
    UpdateScrollRanges();
    if (m_camera != NULL && m_camera->m_value68 == 0) {
        HWND mainWnd = NULL;
        CWinThread* thread = AfxGetThread();
        if (thread != NULL) {
            CWnd* wnd = thread->GetMainWnd();
            if (wnd != NULL) {
                mainWnd = wnd->m_hWnd;
            }
        }
        m_cameraReady = m_camera->SetWindows(mainWnd, m_hWnd);
    }
    if (m_toolTip.m_hWnd == NULL) {
        EnableToolTips(TRUE);
        m_toolTip.Create(this, 2);
        SendMessageA(m_toolTip.m_hWnd, TTM_SETMAXTIPWIDTH, 0, 0x80);
        m_toolTip.AddTool(this, LPSTR_TEXTCALLBACK, NULL, 0);
    }
    CView::OnInitialUpdate();
}

// Paints the world through the camera once it is ready.
// 0x004519a0
void SFCView::OnDraw(CDC* pDC)
{
    if (m_cameraReady != 0) {
        m_camera->Draw(pDC);
    }
}

// The mouse position in world coordinates.
// 0x004519c0
void SFCView::GetPointerPosition(int* x, int* y)
{
    if (m_camera == NULL) {
        *x = 0;
        *y = 0;
        return;
    }
    POINT world = m_camera->ScreenToWorld(&m_mouse);
    *x = world.x;
    *y = world.y;
}

// Window resized: the camera resizes with it.
// 0x004519f0
void SFCView::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (m_cameraReady != 0 && m_camera != NULL) {
        m_camera->Resize(nType, cx, cy);
    }
}

// Another window changed the palette (256-colour displays): the camera realises its own again.
// 0x00451a20
void SFCView::OnPaletteChanged(CWnd* pFocusWnd)
{
    Default();
    if (pFocusWnd != this && m_camera != NULL) {
        m_camera->OnPaletteChanged(pFocusWnd);
    }
}

// The view may set its palette: the camera realises it.
// 0x00451a40
BOOL SFCView::OnQueryNewPalette()
{
    Default();
    if (!m_cameraReady || m_camera == NULL) {
        return FALSE;
    }
    return m_camera->OnQueryNewPalette();
}

// Tracks the mouse: its speed (for throws and flicks), the software cursor sprite, and the object under the hand
// (the tooltip is switched on or off when that changes).
// 0x00451a60
void SFCView::OnMouseMove(UINT nFlags, CPoint point)
{
    m_moveTick = g_tick;
    // ORIGINAL QUIRK: m_moveTick was set to g_tick just above, so ticks is always 0, then 1: the speed is simply
    // the distance moved since the last mouse message.
    int ticks = g_tick - m_moveTick;
    if (ticks == 0) {
        ticks = 1;
    }
    m_velocity.x = (point.x - m_mouse.x) * ticks;
    int lastY = m_mouse.y;
    m_mouse.x = point.x;
    m_mouse.y = point.y;
    m_velocity.y = (point.y - lastY) * ticks;
    MoveCursorSprite(point.x, point.y);
    m_underPointer = g_pointer != NULL ? g_pointer->FindObjectUnder(0, 0) : NULL;
    if (m_underPointer == g_pointer) {
        m_underPointer = NULL;
    }
    if (m_underPointer != g_lastUnderPointer) {
        g_object480030 = m_underPointer;
        ::SendMessage(m_toolTip.m_hWnd, TTM_ACTIVATE, FALSE, 0);
        if (m_underPointer != NULL && m_showTips) {
            ::SendMessage(m_toolTip.m_hWnd, TTM_ACTIVATE, TRUE, 0);
        }
    }
    g_lastUnderPointer = m_underPointer;
    Default();
}

// Left click: bit 1 in m_buttons for the hand to act on; Shift+click in a privileged session also sets bit 4.
// The mouse speed at the click is kept.
// 0x00451e90
void SFCView::OnLButtonDown(UINT nFlags, CPoint point)
{
    Default();
    m_buttons |= 1;
    // nFlags 4 is MK_SHIFT
    if ((nFlags & 4) != 0 && g_app != NULL && reinterpret_cast<SFCApp*>(g_app)->m_privilege != 0) {
        m_buttons |= 4;
    }
    m_clickVelocity.x = m_velocity.x;
    m_clickVelocity.y = m_velocity.y;
}

// Right click: bit 2 in m_buttons; the mouse speed at the click is kept.
// 0x00451ee0
void SFCView::OnRButtonDown(UINT nFlags, CPoint point)
{
    Default();
    m_buttons |= 2;
    m_clickVelocity.x = m_velocity.x;
    m_clickVelocity.y = m_velocity.y;
}

// The mouse speed for a throw: per axis the larger of the current and the at-click speed, limited to +-50.
// 0x00451f10
CPoint SFCView::GetScrollVelocity()
{
    int vx = m_velocity.x;
    if (abs(vx) <= abs(m_clickVelocity.x)) {
        vx = m_clickVelocity.x;
    }
    int vy = m_velocity.y;
    if (abs(vy) <= abs(m_clickVelocity.y)) {
        vy = m_clickVelocity.y;
    }
    int signX = 1;
    if (vx < 0) {
        signX = -1;
    }
    int signY = 1;
    if (vy < 0) {
        signY = -1;
    }
    int ax = abs(vx);
    if (ax > 49) {
        ax = 50;
    }
    int ay = abs(vy);
    if (ay > 49) {
        ay = 50;
    }
    CPoint result;
    result.x = ax * signX;
    result.y = ay * signY;
    return result;
}

// Typed characters go to the game's key queue (read by scripts).
// 0x00451fa0
void SFCView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CWnd::Default();
    QueueKey((BYTE)nChar);
}

// Sets the scroll-bar ranges: the whole world when it wraps (thumb at the camera centre), otherwise a fixed
// 800 x 500 range with the thumb in the middle.
// 0x00451fc0
void SFCView::UpdateScrollRanges()
{
    int x, y;
    if (g_doc != NULL && ((SFCDoc*)g_doc)->m_wrapWorld && m_camera != NULL) {
        g_scrollHalfWidth = g_worldWidth / 2;
        g_scrollHalfHeight = g_worldHeight / 2;
        RECT* view = &m_camera->m_view;
        x = (view->left + view->right) / 2;
        y = (view->top + view->bottom) / 2;
    } else {
        y = FIXED_HALF_HEIGHT;
        g_scrollHalfHeight = FIXED_HALF_HEIGHT;
        g_scrollHalfWidth = FIXED_HALF_WIDTH;
        x = FIXED_HALF_WIDTH;
    }
    SetScrollRange(SB_HORZ, 0, g_scrollHalfWidth * 2, FALSE);
    SetScrollRange(SB_VERT, 0, g_scrollHalfHeight * 2, FALSE);
    SetScrollPos(SB_HORZ, x, TRUE);
    SetScrollPos(SB_VERT, y, TRUE);
}

// Horizontal scroll bar: moves the camera by a line (16), a page (a quarter of the range) or to the thumb;
// wraps round when the world wraps.
// 0x00452080
void SFCView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    int old = GetScrollPos(SB_HORZ);
    SetRedrawMode(TRUE);
    int pos = old;
    switch (nSBCode) {
    case SB_LINELEFT:
        pos = old - LINE_SCROLL;
        break;
    case SB_LINERIGHT:
        pos = old + LINE_SCROLL;
        break;
    case SB_PAGELEFT:
        pos = old - g_scrollHalfWidth / 2;
        break;
    case SB_PAGERIGHT:
        pos = g_scrollHalfWidth / 2 + old;
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        pos = nPos;
        break;
    case SB_LEFT:
        pos = 0;
        break;
    case SB_RIGHT:
        pos = g_scrollHalfWidth * 2;
        break;
    }
    if (((SFCDoc*)g_doc)->m_wrapWorld) {
        if (pos > g_scrollHalfWidth * 2) {
            pos -= g_scrollHalfWidth * 2;
        } else if (pos < 0) {
            pos += g_scrollHalfWidth * 2;
        }
    } else if (pos > g_scrollHalfWidth * 2) {
        pos = g_scrollHalfWidth * 2;
    } else if (pos < 0) {
        pos = 0;
    }
    if (pos != old) {
        if (!m_cameraReady) {
            return;
        }
        int moved = m_camera->ScrollX(pos - old);
        SetScrollPos(SB_HORZ, old + moved, TRUE);
        m_camera->m_moved = TRUE;
    }
    if (m_cameraReady) {
        try {
            m_camera->Update();
        } catch (CRenderException&) {
            ::PostMessage(((CMainFrame*)g_mainFrame)->m_hWnd, WM_CLOSE, 0, 0);
        }
    }
}

// Vertical scroll bar, the same way; it never wraps.
// 0x004521e0
void SFCView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    int old = GetScrollPos(SB_VERT);
    SetRedrawMode(TRUE);
    int pos = old;
    switch (nSBCode) {
    case SB_LINEUP:
        pos = old - LINE_SCROLL;
        break;
    case SB_LINEDOWN:
        pos = old + LINE_SCROLL;
        break;
    case SB_PAGEUP:
        pos = old - g_scrollHalfHeight / 2;
        break;
    case SB_PAGEDOWN:
        pos = g_scrollHalfHeight / 2 + old;
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        pos = nPos;
        break;
    case SB_TOP:
        pos = 0;
        break;
    case SB_BOTTOM:
        pos = g_scrollHalfHeight * 2;
        break;
    }
    if (pos > g_scrollHalfHeight * 2) {
        pos = g_scrollHalfHeight * 2;
    } else if (pos < 0) {
        pos = 0;
    }
    if (pos != old) {
        if (!m_cameraReady) {
            return;
        }
        int moved = m_camera->ScrollY(pos - old);
        SetScrollPos(SB_VERT, old + moved, TRUE);
        m_camera->m_moved = TRUE;
    }
    if (m_cameraReady) {
        try {
            m_camera->Update();
        } catch (CRenderException&) {
            ::PostMessage(((CMainFrame*)g_mainFrame)->m_hWnd, WM_CLOSE, 0, 0);
        }
    }
}

// Command 0x8006: toggles m_wrapWorld and, with it, m_allNorns and all 20 tool permissions; then resets the
// scroll ranges and the creature menu.
// 0x00452320
void SFCView::OnWrapWorld()
{
    // RECONSTRUCTION NOTE: "wrap world" is a guess from the scrolling it changes; the command also unlocks every
    // tool and m_allNorns, so it may be a developer "everything on" switch.
    SFCDoc* doc = (SFCDoc*)g_doc;
    if (doc == NULL) {
        return;
    }
    BOOL wrap = FALSE;
    if (!doc->m_wrapWorld) {
        wrap = TRUE;
        for (int k = 0; k < 20; k++) {
            doc->m_tools[k].m_value04 = TRUE;
            doc->m_tools[k].m_value08 = TRUE;
        }
    } else {
        for (int k = 0; k < 20; k++) {
            doc->m_tools[k].m_value04 = FALSE;
            doc->m_tools[k].m_value08 = FALSE;
        }
    }
    doc->m_allNorns = wrap;
    doc->m_wrapWorld = wrap;
    UpdateScrollRanges();
    if (g_mainFrame != NULL) {
        ((CMainFrame*)g_mainFrame)->UpdateCreatureMenu();
    }
}

// Checked while m_wrapWorld is set.
// 0x004523b0
void SFCView::OnUpdateWrapWorld(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(g_doc != NULL && reinterpret_cast<SFCDoc*>(g_doc)->m_wrapWorld != 0);
}

// Sound setting on: object sounds start at once if the application is active or the view has focus.
// 0x004523e0
void SFCView::EnableSounds()
{
    m_soundsOn = TRUE;
    if ((m_activeSounds == 0 && m_hasFocus == 0) || g_objectSounds == NULL) {
        return;
    }
    g_objectSounds->Enable();
}

// Sound setting off: object sounds stop.
// 0x00452410
void SFCView::DisableSounds()
{
    m_soundsOn = FALSE;
    if (g_objectSounds != NULL) {
        g_objectSounds->Disable();
    }
}

// The application became active again: restarts the sounds when on and the view lacks focus (OnSetFocus covers
// the other case).
// 0x00452430
void SFCView::ResumeSounds()
{
    if (m_activeSounds == 0) {
        m_activeSounds = TRUE;
        if (m_soundsOn != 0 && m_hasFocus == 0 && g_objectSounds != NULL) {
            g_objectSounds->Enable();
            return;
        }
    }
    return;
}

// The application was deactivated: stops the sounds when on, unless the view still has focus.
// 0x00452470
void SFCView::PauseSounds()
{
    if (m_activeSounds == 0) {
        return;
    }
    m_activeSounds = 0;
    if (m_soundsOn == 0) {
        return;
    }
    if (m_hasFocus != 0) {
        return;
    }
    if (g_objectSounds != NULL) {
        g_objectSounds->Disable();
    }
}

// The view gains focus: object sounds and the sound manager resume when sounds are on.
// 0x004524b0
void SFCView::OnSetFocus(CWnd* pOldWnd)
{
    Default();
    m_hasFocus = TRUE;
    if (m_soundsOn != 0 && g_objectSounds != NULL) {
        g_objectSounds->Resume();
        if (g_soundManager != NULL) {
            g_soundManager->Resume();
        }
    }
}

// The view loses focus: they pause only if the application is inactive too.
// 0x004524f0
void SFCView::OnKillFocus(CWnd* pNewWnd)
{
    Default();
    m_hasFocus = 0;
    if (m_activeSounds == 0 && m_soundsOn != 0 && g_objectSounds != NULL) {
        g_objectSounds->Pause();
        if (g_soundManager != NULL) {
            g_soundManager->Pause();
        }
    }
}

// Camera mode: 0 still, 1 free (momentum, Track), 2 following the selected creature. Any change stops the
// camera's momentum.
// 0x00452540
void SFCView::SetRedrawMode(BOOL on)
{
    // LOGIC NOTE: once the mode is 0 this does nothing; only Redraw (mode 2) leaves it.
    if (m_redrawMode != 0) {
        m_redrawMode = (on != 0);
        if (m_camera != NULL) {
            m_camera->StopMomentum();
        }
        m_value6c = 0;
    }
}

// Per tick: keyboard scrolling, then the camera glides; when it is not gliding, mode 1 runs Track and mode 2
// follows the selected creature.
// 0x00452570
void SFCView::Tick()
{
    KeyboardScroll();
    if (m_camera != NULL && !m_camera->Glide()) {
        if (m_redrawMode == 1) {
            if (!m_camera->Track()) {
                m_value6c = 0;
            }
        } else if (m_redrawMode == 2) {
            m_camera->FollowTarget();
        }
    }
}

// Arrow-key scrolling with acceleration (2 a tick, 6 with Shift) that eases off by a quarter a tick when released;
// only while the main frame is active and no menu is open.
// 0x004525c0
void SFCView::KeyboardScroll()
{
    if (g_mainFrame == NULL || g_doc == NULL || CWnd::FromHandle(::GetActiveWindow()) != (CWnd*)g_mainFrame) {
        return;
    }
    CMainFrame* frame = (CMainFrame*)g_mainFrame;
    int step = 2;
    if ((GetKeyState(VK_SHIFT) & 0x8000) && !frame->m_inMenu) {
        step = 6;
    }
    if ((GetKeyState(VK_LEFT) & 0x8000) && !((CMainFrame*)g_mainFrame)->m_inMenu) {
        m_scrollX -= step;
    } else if ((GetKeyState(VK_RIGHT) & 0x8000) && !((CMainFrame*)g_mainFrame)->m_inMenu) {
        m_scrollX += step;
    } else {
        m_scrollX = m_scrollX * 3 / 4;
    }
    if ((GetKeyState(VK_UP) & 0x8000) && !((CMainFrame*)g_mainFrame)->m_inMenu) {
        m_scrollY -= step;
    } else if ((GetKeyState(VK_DOWN) & 0x8000) && !((CMainFrame*)g_mainFrame)->m_inMenu) {
        m_scrollY += step;
    } else {
        m_scrollY = m_scrollY * 3 / 4;
    }
    int oldX = GetScrollPos(SB_HORZ);
    int oldY = GetScrollPos(SB_VERT);
    int y = m_scrollY + oldY;
    int x = m_scrollX + oldX;
    if (!((SFCDoc*)g_doc)->m_wrapWorld) {
        if (x > g_scrollHalfWidth * 2 || x < 0) {
            int limit = x < 0 ? 0 : g_scrollHalfWidth * 2;
            m_scrollX = m_scrollX * 3 / 4;
            x = limit;
        }
    } else if (x > g_scrollHalfWidth * 2) {
        x -= g_scrollHalfWidth * 2;
    } else if (x < 0) {
        x += g_scrollHalfWidth * 2;
    }
    if (y > g_scrollHalfHeight * 2 || y < 0) {
        int limit = y < 0 ? 0 : g_scrollHalfHeight * 2;
        m_scrollY = m_scrollY * 3 / 4;
        y = limit;
    }
    if ((m_scrollX != 0 || m_scrollY != 0) && m_cameraReady) {
        SetRedrawMode(TRUE);
        m_camera->ScrollBy(x - oldX, y - oldY);
        SetScrollPos(SB_HORZ, x, TRUE);
        SetScrollPos(SB_VERT, y, TRUE);
        m_camera->m_moved = TRUE;
    }
}

// Starts following the selected creature: centres the camera on it and repaints the main toolbar.
// 0x004527d0
void SFCView::Redraw()
{
    m_redrawMode = 2;
    if (m_camera != NULL) {
        m_camera->CentreOnTarget();
    }
    if (g_mainToolBar != NULL) {
        ::InvalidateRect(g_mainToolBar->m_hWnd, NULL, FALSE);
    }
}

// "Track norn": stops or starts following the selected creature.
// 0x00452800
void SFCView::OnTrackNorn()
{
    // m_redrawMode is the int at this + 0x68
    if (m_redrawMode == 2) {
        SetRedrawMode(0);
        return;
    }
    Redraw();
}

// Track norn: checked while following; needs a selected creature not held by the hand, while running.
// 0x00452820
void SFCView::OnUpdateTrackNorn(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_redrawMode == 2);
    if (g_macroTarget == NULL || g_value481e34 != 0 || ((Creature*)g_macroTarget)->m_value14 == 1) {
        pCmdUI->Enable(FALSE);
        return;
    }
    pCmdUI->Enable(TRUE);
}

// Toggles smooth scrolling. Switching it on resizes the frame to its own size (SWP flags 0x66: no move, no
// z-order, frame changed, show), which appears to make the camera rebuild its surfaces.
// 0x00452880
void SFCView::OnSmoothScrolling()
{
    if (m_camera == NULL) {
        return;
    }
    m_camera->m_smooth = (m_camera->m_smooth == 0);
    if (m_camera->m_smooth != 0 && g_mainFrame != NULL) {
        RECT rect;
        CMainFrame* frame = reinterpret_cast<CMainFrame*>(g_mainFrame);
        ::GetWindowRect(frame->m_hWnd, &rect);
        frame->SetWindowPos(&CWnd::wndTop, 0, 0, rect.right - rect.left, rect.bottom - rect.top, 0x66);
    }
}

// Smooth scrolling: checked while on; disabled while paused.
// 0x004528f0
void SFCView::OnUpdateSmoothScrolling(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_camera != NULL && m_camera->m_smooth != 0);
    pCmdUI->Enable(g_value481e34 == 0);
}

// Nothing beyond CView's own handling.
// 0x00452920
void SFCView::OnDestroy()
{
    CView::OnDestroy();
}

// Hides the Windows cursor over the view (the game draws its own cursor sprite); elsewhere the default cursor.
// 0x00452930
BOOL SFCView::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
    POINT point;
    RECT rect;

    // RECONSTRUCTION NOTE: the result is unused; a remnant of an inlined MFC helper, kept to match the original.
    AfxGetModuleState();
    ::GetClientRect(this->m_hWnd, &rect);
    this->CWnd::ClientToScreen(&rect);
    ::GetCursorPos(&point);
    if (::PtInRect(&rect, point) == TRUE) {
        ::SetCursor(NULL);
        return 1;
    }
    return this->CWnd::Default();
}

// Tooltip text for the object under the hand: a creature's age in hours and minutes (with its word-list entry 16);
// for other objects the vocab name of its genus, prefixed by the selected creature's own word for it.
// 0x004529a0
BOOL SFCView::GetToolTip(char* text)
{
    BOOL shown = FALSE;
    if (m_underPointer == NULL || text == NULL) {
        return FALSE;
    }
    try {
        CString tip;
        if (HIBYTE(m_underPointer->GetClassifier().m_ids) == FAMILY_CREATURE) {
            Creature* creature = (Creature*)m_underPointer;
            int hours = creature->m_value1a94 / TICKS_PER_HOUR;
            int minutes = creature->m_value1a94 / TICKS_PER_MINUTE - hours * 60;
            CString age;
            if (hours == 1) {
                age.Format(IDS_AGE_ONE_HOUR, creature->m_entries[16].m_spoken, hours);
            } else {
                age.Format(IDS_AGE_HOURS, creature->m_entries[16].m_spoken, hours);
            }
            if (minutes == 1) {
                tip.Format(IDS_AGE_ONE_MINUTE, (LPCSTR)age, minutes);
            } else {
                tip.Format(IDS_AGE_MINUTES, (LPCSTR)age, minutes);
            }
        } else {
            CClassifier pattern(2, 1, 0, 0);
            if (m_underPointer->GetClassifier().Match(pattern, 1, 1, 0, 0) == 0 && g_doc != NULL) {
                int entryIdx = m_underPointer->GetGenusIndex() + 0x10;
                WordList names((LPCSTR)((SFCDoc*)g_doc)->m_objectNames, 0);
                names.GetItem(entryIdx, tip);
                if (g_macroTarget != NULL && g_macroTarget->m_kind == FAMILY_CREATURE &&
                    entryIdx >= 0 && entryIdx < 86) {
                    CString word(((Creature*)g_macroTarget)->m_entries[entryIdx].m_spoken);
                    tip = word + " [" + tip + "]";
                }
            }
        }
        // FIXED (was ORIGINAL BUG): limit the copy to the 80-byte TOOLTIPTEXTA::szText buffer using lstrcpynA.
        lstrcpynA(text, (LPCSTR)tip, 80);
        shown = TRUE;
    } catch (CMemoryException* e) {
        e->ReportError();
        e->Delete();
    }
    return shown;
}

// Passes every message to the tooltip control so it knows when to show.
// 0x00452c50
BOOL SFCView::PreTranslateMessage(MSG* pMsg)
{
    // m_toolTip is at +0x88 and CWnd::m_hWnd is at +0x20 within it, so
    // m_toolTip.m_hWnd is the HWND the binary loads from this + 0xa8.
    // TTM_RELAYEVENT == WM_USER + 7 == 0x407.
    SendMessageA(m_toolTip.m_hWnd, TTM_RELAYEVENT, 0, (LPARAM)pMsg);
    return CWnd::PreTranslateMessage(pMsg);
}

// Toggles the object tooltips.
// 0x00452c80
void SFCView::OnShowTips()
{
    m_showTips = (m_showTips == 0);
}

// Show tips: always enabled; checked while on.
// 0x00452ca0
void SFCView::OnUpdateShowTips(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(TRUE);
    pCmdUI->SetCheck(m_showTips != 0);
}

// Repaints the view when it becomes the active view.
// 0x00452cd0
void SFCView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
    if (bActivate != 0 && pActivateView != NULL) {
        InvalidateRect(pActivateView->m_hWnd, NULL, FALSE);
    }
    CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}
