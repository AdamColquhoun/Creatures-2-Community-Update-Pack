// NeuroscienceKit.exe tooltip window (the same code as HealthKit.exe's): the small tooltip-coloured popup that names the neuron
// under the mouse on the brain pages. Class declaration: src/tip_wnd.h.
// Expanded from BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class has no IMPLEMENT_DYNAMIC.
// Compiler-generated, not reconstructed as source: 0x004085a0 the scalar deleting destructor.
// Identical-code folding: CTipWnd::_GetBaseMessageMap is the &CWnd::messageMap getter 0x00408940 (between
// OnMouseMove 0x00408920 and CMeterWnd::OnPaint 0x00408950: the last function of this object by link order, so its row is here;
// CIconLabel's and CLevelBar's maps reference the same body). vtable 0x0040d5d8 (compared slot by slot, 0x40d5d8 against
// HealthKit.exe's 0x4119b0: all 49 match), map 0x0040d570.
#include <windows.h>
#include "tip_wnd.h"

// RE_CLASS(CTipWnd)
// RE_HOOK(CTipWnd, 0x00408540)
// RE_HOOK(~CTipWnd, 0x004085c0)
// RE_HOOK(GetMessageMap, 0x00408620)
// RE_HOOK(Create, 0x00408630)
// RE_HOOK(Show, 0x00408670)
// RE_HOOK(Hide, 0x004086c0)
// RE_HOOK(OnPaint, 0x004086e0)
// RE_HOOK(OnTimer, 0x004087f0)
// RE_HOOK(OnMouseMove, 0x00408920)
// RE_HOOK(_GetBaseMessageMap, 0x00408940)

static const UINT kShowTimer = 0x356;
static const UINT kDefaultDelay = 100;                     // ms
static const UINT kClassStyle = CS_VREDRAW | CS_HREDRAW;
static const DWORD kStyle = WS_POPUP | WS_CLIPSIBLINGS | WS_BORDER;
static const DWORD kExStyle = WS_EX_TOOLWINDOW;
static const int kInitialSize = 10;                       // the window is sized to its text before it is shown
static const int kTextInset = 1;                          // OnPaint: the text rectangle inside the client rectangle
static const int kMargin = 2;                             // OnTimer: around the text
static const UINT kPaintFormat = DT_CENTER | DT_NOPREFIX;
static const UINT kMeasureFormat = DT_CALCRECT | DT_NOPREFIX;
static const UINT kShowFlags = SWP_SHOWWINDOW | SWP_NOACTIVATE;
static const UINT kRedraw = RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE;

// ---- message map ------------------------------------------------------------------------------------------------
// MFC message-map plumbing: the base map is CWnd's (this one body serves several classes' maps).
// 0x00408940 (mov eax, [0x0040c260] (the CWnd::messageMap import); ret)
const AFX_MSGMAP* __stdcall CTipWnd::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

const AFX_MSGMAP_ENTRY CTipWnd::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CTipWnd::OnPaint},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CTipWnd::OnTimer},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CTipWnd::OnMouseMove},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CTipWnd::messageMap = {&CTipWnd::_GetBaseMessageMap, &CTipWnd::_messageEntries[0]};

// No timer; a 100 ms show delay.
// 0x00408540
CTipWnd::CTipWnd()
{
    m_x = 0;
    m_y = 0;
    m_sticky = FALSE;
    m_timerId = 0;
    m_delay = kDefaultDelay;
}

// Nothing to do here.
// 0x004085c0
CTipWnd::~CTipWnd()
{
    // Intentionally empty: the compiler destroys m_text, then the CWnd base.
}

// MFC message-map plumbing.
// 0x00408620
const AFX_MSGMAP* CTipWnd::GetMessageMap() const
{
    return &CTipWnd::messageMap;
}

// Creates the hidden tooltip window.
// 0x00408630: a hidden tool-window popup owned by pParentWnd (which must not be NULL)
BOOL CTipWnd::Create(CWnd* pParentWnd)
{
    return CreateEx(kExStyle, AfxRegisterWndClass(kClassStyle, 0, 0, 0), NULL, kStyle, 0, 0, kInitialSize, kInitialSize,
                    pParentWnd->m_hWnd, NULL, NULL);
}

// Shows the text at screen position (x, y) after the short delay.
// 0x00408670
void CTipWnd::Show(LPCSTR text, int x, int y, BOOL sticky)
{
    m_text = text;
    m_x = x;
    m_y = y;
    m_sticky = sticky;
    Hide();
    m_timerId = ::SetTimer(m_hWnd, kShowTimer, m_delay, NULL);
}

// Hides the tooltip.
// 0x004086c0
void CTipWnd::Hide()
{
    if (m_timerId != 0) {
        // FIXED (was ORIGINAL QUIRK): clear m_timerId after killing the timer so a later Hide does not kill it again
        ::KillTimer(m_hWnd, m_timerId);
        m_timerId = 0;
    }
    ShowWindow(SW_HIDE);
}

// WM_PAINT: draws the text.
// 0x004086e0: the text centred in the parent's font, on the tooltip background
void CTipWnd::OnPaint()
{
    CPaintDC dc(this);
    CWnd* parent = GetParent();
    CFont* oldFont = NULL;
    if (parent != NULL) {
        CFont* font = parent->GetFont();
        if (font != NULL)
            oldFont = dc.SelectObject(font);
    }
    CRect rect;
    GetClientRect(&rect);
    dc.FillSolidRect(&rect, ::GetSysColor(COLOR_INFOBK));
    dc.SetBkColor(::GetSysColor(COLOR_INFOBK));
    dc.SetTextColor(::GetSysColor(COLOR_INFOTEXT));
    ::InflateRect(&rect, -kTextInset, -kTextInset);
    dc.DrawText(m_text, &rect, kPaintFormat);
    if (oldFont != NULL)
        dc.SelectObject(oldFont);
}

// WM_TIMER: the delay is over: sizes the window to the text and shows it.
// 0x004087f0: the show delay is over: sizes the window to the text and shows it at (m_x, m_y)
void CTipWnd::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId) {
        ::KillTimer(m_hWnd, m_timerId);
        m_timerId = 0;
        CWnd* parent = GetParent();
        if (parent != NULL) {
            int x = m_x;
            int y = m_y;
            CDC* pDC = GetDC();
            if (pDC != NULL) {
                CFont* font = parent->GetFont();
                CFont* oldFont = font != NULL ? pDC->SelectObject(font) : NULL;
                // FIXED (was ORIGINAL QUIRK): initialise the rectangle before passing it to DrawText(DT_CALCRECT)
                CRect rect(0, 0, 0, 0);
                pDC->DrawText(m_text, &rect, kMeasureFormat);
                if (oldFont != NULL)
                    pDC->SelectObject(oldFont);
                ReleaseDC(pDC);
                ::InflateRect(&rect, kMargin, kMargin);
                ::AdjustWindowRect(&rect, GetStyle(), FALSE);
                SetWindowPos(&wndTop, x, y, rect.Width(), rect.Height(), kShowFlags);
                ::RedrawWindow(m_hWnd, NULL, NULL, kRedraw);
            }
        }
    }
    CWnd::OnTimer(nIDEvent);
}

// WM_MOUSEMOVE: the mouse moved onto the tooltip; hides it unless it is sticky.
// 0x00408920
void CTipWnd::OnMouseMove(UINT nFlags, CPoint point)
{
    if (!m_sticky)
        ShowWindow(SW_HIDE);
    CWnd::OnMouseMove(nFlags, point);
}
