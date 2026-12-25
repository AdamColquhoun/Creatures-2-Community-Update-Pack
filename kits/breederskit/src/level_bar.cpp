// BreedersKit.exe level bar (shared with HealthKit.exe): the fertility bar of the reproductive page. Class declaration:
// src/level_bar.h. BEGIN_MESSAGE_MAP(CLevelBar, CStatic) written out (MFC 4.2, _AFXDLL); the handlers are ClassWizard's.
// Compiler-generated neighbour: the scalar deleting destructor 0x00407ce0.
// Identical-code folding: _GetBaseMessageMap 0x00407d10 is also the base-map getter of CMedicineShelf's (0x0040fe68),
// CGrapher's (0x004102d0) and CIconLabel's (0x00410710) maps; the row is this object's. OnTimer 0x00407d80 is also
// CAphrodisiacPage's WM_TIMER handler.
#include <windows.h>
#include "level_bar.h"

// RE_CLASS(CLevelBar)
// RE_HOOK(CLevelBar, 0x00407cb0)
// RE_HOOK(~CLevelBar, 0x00407d00)
// RE_HOOK(_GetBaseMessageMap, 0x00407d10)
// RE_HOOK(GetMessageMap, 0x00407d20)
// RE_HOOK(SetImages, 0x00407d30)
// RE_HOOK(SetValue, 0x00407d50)
// RE_HOOK(OnTimer, 0x00407d80)
// RE_HOOK(OnPaint, 0x00407d90)
// RE_HOOK(OnSize, 0x00407f80)
// RE_HOOK(OnShowWindow, 0x00407f90)
// RE_HOOK(OnCreate, 0x00407fa0)
// RE_HOOK(PreCreateWindow, 0x00407fb0)
// RE_HOOK(SizeToImage, 0x00407fc0)

static const COLORREF kFullColour = RGB(0, 0, 255);
static const COLORREF kEmptyColour = RGB(192, 192, 192);

const AFX_MSGMAP_ENTRY CLevelBar::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CLevelBar::OnTimer},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CLevelBar::OnPaint},
    {WM_SIZE, 0, 0, 0, 17 /* AfxSig_vwii */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CLevelBar::OnSize},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CLevelBar::OnShowWindow},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CLevelBar::OnCreate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CLevelBar::messageMap = {&CLevelBar::_GetBaseMessageMap, &CLevelBar::_messageEntries[0]};

// Empty bar, range 0..255, filling from the left, no pictures.
// 0x00407cb0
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
// 0x00407d00
CLevelBar::~CLevelBar()
{
}

// MFC message-map plumbing: the base map is CStatic's (that is, CWnd's).
// 0x00407d10
const AFX_MSGMAP* __stdcall CLevelBar::_GetBaseMessageMap()
{
    return &CStatic::messageMap;
}

// MFC message-map plumbing.
// 0x00407d20
const AFX_MSGMAP* CLevelBar::GetMessageMap() const
{
    return &CLevelBar::messageMap;
}

// Sets the filled / empty pictures; the bar takes the filled picture's size.
// 0x00407d30
void CLevelBar::SetImages(Dib* full, Dib* empty)
{
    m_full = full;
    m_empty = empty;
    if (m_hWnd != NULL)
        SizeToImage();
}

// Sets the value (clamped to the range) and repaints at once.
// 0x00407d50
void CLevelBar::SetValue(int value)
{
    if (value < m_min)
        value = m_min;
    if (value > m_max)
        value = m_max;
    m_value = value;
    if (m_hWnd != NULL)
        RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

// WM_TIMER: default handling (the bar has no timer of its own).
// 0x00407d80
void CLevelBar::OnTimer(UINT nIDEvent)
{
    CStatic::OnTimer(nIDEvent);
}

// WM_PAINT: draws the filled part and the rest, from the pictures or in plain colours.
// 0x00407d90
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
        int filled = range > 0 ? (m_value - m_min) * height / range : 0;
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
        int filled = range > 0 ? (m_value - m_min) * width / range : 0;
        if (m_full != NULL && m_full->IsValid())
            m_full->Paint(&dc, client.left, client.top, 0, 0, filled, height);
        else
            dc.FillSolidRect(client.left, client.top, filled, height, kFullColour);
        if (m_empty != NULL && m_empty->IsValid())
            // FIXED (was ORIGINAL QUIRK): source x is filled (matching the vertical branch, without adding client.left)
            m_empty->Paint(&dc, client.left + filled, client.top, filled, 0, width - filled, height);
        else
            dc.FillSolidRect(client.left + filled, client.top, width - filled, height, kEmptyColour);
    }
}

// WM_SIZE: default handling.
// 0x00407f80
void CLevelBar::OnSize(UINT nType, int cx, int cy)
{
    CStatic::OnSize(nType, cx, cy);
}

// WM_SHOWWINDOW: default handling.
// 0x00407f90
void CLevelBar::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CStatic::OnShowWindow(bShow, nStatus);
}

// Resizes the window to the filled picture.
// 0x00407fc0: the window takes the size of the filled picture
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

// WM_CREATE: default handling.
// 0x00407fa0
int CLevelBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CStatic::OnCreate(lpCreateStruct) == -1)
        return -1;
    return 0;
}

// Default window creation.
// 0x00407fb0
BOOL CLevelBar::PreCreateWindow(CREATESTRUCT& cs)
{
    return CStatic::PreCreateWindow(cs);
}

