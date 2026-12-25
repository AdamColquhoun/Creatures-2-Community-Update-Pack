// HealthKit.exe level bar: the horizontal (or vertical) gauge of the drives page. Class declaration: src/level_bar.h.
// BEGIN_MESSAGE_MAP(CLevelBar, CStatic) written out (MFC 4.2, _AFXDLL); the handlers are ClassWizard's.
// Compiler-generated neighbour: the scalar deleting destructor 0x004076f0.
#include <windows.h>
#include "level_bar.h"

// RE_CLASS(CLevelBar)
// RE_HOOK(CLevelBar, 0x004076c0)
// RE_HOOK(~CLevelBar, 0x00407710)
// RE_HOOK(GetMessageMap, 0x00407720)
// RE_HOOK(SetImages, 0x00407730)
// RE_HOOK(SetValue, 0x00407750)
// RE_HOOK(OnTimer, 0x00407780)
// RE_HOOK(OnPaint, 0x00407790)
// RE_HOOK(OnSize, 0x00407980)
// RE_HOOK(OnShowWindow, 0x00407990)
// RE_HOOK(SizeToImage, 0x004079a0)

static const COLORREF kFullColour = RGB(0, 0, 255);
static const COLORREF kEmptyColour = RGB(192, 192, 192);

static const AFX_MSGMAP* __stdcall CLevelBar_GetBaseMessageMap()  // folded into CIconLabel::_GetBaseMessageMap
{
    return &CStatic::messageMap;
}

const AFX_MSGMAP_ENTRY CLevelBar::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CLevelBar::OnTimer},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CLevelBar::OnPaint},
    {WM_SIZE, 0, 0, 0, 17 /* AfxSig_vwii */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CLevelBar::OnSize},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CLevelBar::OnShowWindow},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CLevelBar::OnCreate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CLevelBar::messageMap = {&CLevelBar_GetBaseMessageMap, &CLevelBar::_messageEntries[0]};

// Empty bar, range 0..255, filling from the left, no pictures.
// 0x004076c0
CLevelBar::CLevelBar()
{
    m_value = 0;
    m_min = 0;
    m_full = NULL;
    m_empty = NULL;
    m_vertical = FALSE;
    m_max = 0xff;
}

// Nothing to do: the pictures belong to the owner.
// 0x00407710
CLevelBar::~CLevelBar()
{
}

// MFC message-map plumbing.
// 0x00407720
const AFX_MSGMAP* CLevelBar::GetMessageMap() const
{
    return &CLevelBar::messageMap;
}

// Sets the filled / empty pictures; the bar takes the filled picture's size.
// 0x00407730
void CLevelBar::SetImages(Dib* full, Dib* empty)
{
    m_full = full;
    m_empty = empty;
    if (m_hWnd != NULL)
        SizeToImage();
}

// Sets the value (clamped to the range) and repaints at once.
// 0x00407750
void CLevelBar::SetValue(int value)
{
    if (value < m_min)
        value = m_min;
    if (value > m_max)
        value = m_max;
    m_value = value;
    RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

// WM_TIMER: default handling (the bar has no timer of its own).
// 0x00407780
void CLevelBar::OnTimer(UINT nIDEvent)
{
    CStatic::OnTimer(nIDEvent);
}

// WM_PAINT: draws the filled part and the rest, from the pictures or in plain colours.
// 0x00407790
void CLevelBar::OnPaint()
{
    CPaintDC dc(this);
    RECT client;
    ::GetClientRect(m_hWnd, &client);
    int width = client.right - client.left;
    int height = client.bottom - client.top;

    int range = m_max - m_min;
    if (m_vertical)
    {
        int filled = range != 0 ? (m_value - m_min) * height / range : 0;
        if (m_empty != NULL && m_empty->IsValid())
            m_empty->Paint(&dc, client.left, client.top, 0, 0, width, height - filled);
        else
            dc.FillSolidRect(client.left, client.top, width, height - filled, kEmptyColour);
        if (m_full != NULL && m_full->IsValid())
            m_full->Paint(&dc, client.left, client.top + height - filled, 0, height - filled, width, filled);
        else
            dc.FillSolidRect(client.left, client.bottom - filled, width, filled, kFullColour);
    }
    else
    {
        int filled = range != 0 ? (m_value - m_min) * width / range : 0;
        if (m_full != NULL && m_full->IsValid())
            m_full->Paint(&dc, client.left, client.top, 0, 0, filled, height);
        else
            dc.FillSolidRect(client.left, client.top, filled, height, kFullColour);
        if (m_empty != NULL && m_empty->IsValid())
            // FIXED (was ORIGINAL QUIRK): use `filled` (not `client.left + filled`) as the source x offset
            m_empty->Paint(&dc, client.left + filled, client.top, filled, 0, width - filled, height);
        else
            dc.FillSolidRect(client.left + filled, client.top, width - filled, height, kEmptyColour);
    }
}

// WM_SIZE: default handling.
// 0x00407980
void CLevelBar::OnSize(UINT nType, int cx, int cy)
{
    CStatic::OnSize(nType, cx, cy);
}

// WM_SHOWWINDOW: default handling.
// 0x00407990
void CLevelBar::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CStatic::OnShowWindow(bShow, nStatus);
}

// Resizes the window to the filled picture.
// 0x004079a0: the window takes the size of the filled picture
void CLevelBar::SizeToImage()
{
    if (m_full == NULL || !m_full->IsValid())
        return;

    RECT rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = m_full->info->bmiHeader.biWidth;
    rect.bottom = abs(m_full->info->bmiHeader.biHeight);
    DWORD style = ::GetWindowLong(m_hWnd, GWL_STYLE);
    DWORD exStyle = ::GetWindowLong(m_hWnd, GWL_EXSTYLE);
    if (AdjustWindowRectEx(&rect, style, FALSE, exStyle))
        SetWindowPos(NULL, 0, 0, rect.right - rect.left, rect.bottom - rect.top, SWP_NOMOVE | SWP_NOZORDER);
}

// WM_CREATE: identical-code folded into CDoctorsPage::OnCreate 0x00407d50 (that row's)
int CLevelBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CStatic::OnCreate(lpCreateStruct) == -1)
        return -1;
    return 0;
}

// vtable +0x64: identical-code folded into CWaitDialog::PreCreateWindow 0x00405b00 (that row's)
BOOL CLevelBar::PreCreateWindow(CREATESTRUCT& cs)
{
    return CStatic::PreCreateWindow(cs);
}
