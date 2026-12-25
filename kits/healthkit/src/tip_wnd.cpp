// HealthKit.exe tooltip window: the little yellow label naming the body part under the mouse on the fitness page.
// Class declaration: src/tip_wnd.h.
// Expanded from BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class has no IMPLEMENT_DYNAMIC.
// Compiler-generated, not reconstructed as source: 0x0040a250 the scalar deleting destructor.
// Identical-code folding: CTipWnd::_GetBaseMessageMap is CIconLabel::_GetBaseMessageMap (0x0040d830).
#include <windows.h>
#include "tip_wnd.h"

// RE_CLASS(CTipWnd)
// RE_HOOK(CTipWnd, 0x0040a1f0)
// RE_HOOK(~CTipWnd, 0x0040a270)
// RE_HOOK(GetMessageMap, 0x0040a2d0)
// RE_HOOK(Create, 0x0040a2e0)
// RE_HOOK(Show, 0x0040a320)
// RE_HOOK(Hide, 0x0040a370)
// RE_HOOK(OnPaint, 0x0040a390)
// RE_HOOK(OnTimer, 0x0040a4a0)
// RE_HOOK(OnMouseMove, 0x0040a5d0)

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
static const AFX_MSGMAP* __stdcall CTipWnd_GetBaseMessageMap()  // folded into CIconLabel::_GetBaseMessageMap
{
    return &CWnd::messageMap;
}

const AFX_MSGMAP_ENTRY CTipWnd::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CTipWnd::OnPaint},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CTipWnd::OnTimer},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CTipWnd::OnMouseMove},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CTipWnd::messageMap = {&CTipWnd_GetBaseMessageMap, &CTipWnd::_messageEntries[0]};

// No timer; a 100 ms show delay.
// 0x0040a1f0
CTipWnd::CTipWnd()
{
    m_timerId = 0;
    m_delay = kDefaultDelay;
    m_x = 0;
    m_y = 0;
    m_sticky = FALSE;
}

// Nothing to do here.
// 0x0040a270
CTipWnd::~CTipWnd()
{
    // Intentionally empty: the compiler destroys m_text, then the CWnd base.
}

// MFC message-map plumbing.
// 0x0040a2d0
const AFX_MSGMAP* CTipWnd::GetMessageMap() const
{
    return &CTipWnd::messageMap;
}

// Creates the hidden tooltip window.
// 0x0040a2e0: a hidden tool-window popup owned by pParentWnd (which must not be NULL)
BOOL CTipWnd::Create(CWnd* pParentWnd)
{
    return CreateEx(kExStyle, AfxRegisterWndClass(kClassStyle, 0, 0, 0), NULL, kStyle, 0, 0, kInitialSize, kInitialSize,
                    pParentWnd->m_hWnd, NULL, NULL);
}

// Shows the text at screen position (x, y) after the short delay.
// 0x0040a320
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
// 0x0040a370
void CTipWnd::Hide()
{
    if (m_timerId != 0) {
        ::KillTimer(m_hWnd, m_timerId);
        // FIXED (was ORIGINAL QUIRK): clear m_timerId so a subsequent Hide does not kill the dead timer again
        m_timerId = 0;
    }
    ShowWindow(SW_HIDE);
}

// WM_PAINT: draws the text.
// 0x0040a390: the text centred in the parent's font, on the tooltip background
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
// 0x0040a4a0: the show delay is over: sizes the window to the text and shows it at (m_x, m_y)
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
                // FIXED (was ORIGINAL QUIRK): initialise rect before DT_CALCRECT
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
// 0x0040a5d0
void CTipWnd::OnMouseMove(UINT nFlags, CPoint point)
{
    if (!m_sticky)
        ShowWindow(SW_HIDE);
    CWnd::OnMouseMove(nFlags, point);
}
