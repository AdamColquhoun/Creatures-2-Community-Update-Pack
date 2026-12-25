// NeuroscienceKit.exe level bar (the same code as EcologyKit.exe's; name ours): the horizontal or vertical bars on the
// Decisions page that show each decision's score. Class declaration: src/level_bar.h.
// BEGIN_MESSAGE_MAP(CLevelBar, CStatic) written out (MFC 4.2, _AFXDLL); the handlers are ClassWizard's.
// Compiler-generated neighbour: the scalar deleting destructor 0x00407f80.
// Identical-code folding: four members of this class have their bodies in other objects (copies without rows at the end):
// _GetBaseMessageMap 0x00408940 (CTipWnd's / CMeterWnd's object; also the base getter of CIconLabel's, CTipWnd's and the
// brain window's maps), OnCreate 0x004060c0 (CBrainLayoutPage's object), OnSize 0x00407340 and OnTimer 0x004073b0 (the
// brain window's object 0x004066b0..0x004073c0, whose map 0x0040cf98 sends three messages to 0x00407340). Map 0x0040d418,
// vtable 0x0040d4b0 (48 slots; compared slot by slot, 0x40d4b0 against EcologyKit.exe's 0x40dd00: all match, and the
// map has the same five entries).
#include <windows.h>
#include "level_bar.h"

// RE_CLASS(CLevelBar)
// RE_HOOK(CLevelBar, 0x00407f50)
// RE_HOOK(~CLevelBar, 0x00407fa0)
// (folded: _GetBaseMessageMap, body 0x00408940; copy without a row below)
// RE_HOOK(GetMessageMap, 0x00407fb0)
// RE_HOOK(SetImages, 0x00407fc0)
// (folded: OnTimer, body 0x004073b0; copy without a row below)
// RE_HOOK(OnPaint, 0x00408010)
// (folded: OnSize, body 0x00407340; copy without a row below)
// RE_HOOK(OnShowWindow, 0x00408200)
// (folded: OnCreate, body 0x004060c0; copy without a row below)
// RE_HOOK(PreCreateWindow, 0x00408210)
// RE_HOOK(SizeToImage, 0x00408220)
// RE_HOOK(SetValue, 0x00407fe0)  // from BreedersKit.exe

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
// 0x00407f50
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
// 0x00407fa0
CLevelBar::~CLevelBar()
{
}

// MFC message-map plumbing.
// 0x00407fb0
const AFX_MSGMAP* CLevelBar::GetMessageMap() const
{
    return &CLevelBar::messageMap;
}

// Sets the filled / empty pictures; the bar takes the filled picture's size.
// 0x00407fc0
void CLevelBar::SetImages(Dib* full, Dib* empty)
{
    m_full = full;
    m_empty = empty;
    if (m_hWnd != NULL)
        SizeToImage();
}

// Sets the value (clamped to the range) and repaints at once.
// 0x00407fe0
void CLevelBar::SetValue(int value)
{
    if (value < m_min)
        value = m_min;
    if (value > m_max)
        value = m_max;
    m_value = value;
    RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

// WM_PAINT: draws the filled part and the rest, from the pictures or in plain colours.
// 0x00408010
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
            // FIXED (was ORIGINAL QUIRK): source x is `filled`, not `client.left + filled`
            m_empty->Paint(&dc, client.left + filled, client.top, filled, 0, width - filled, height);
        else
            dc.FillSolidRect(client.left + filled, client.top, width - filled, height, kEmptyColour);
    }
}

// WM_SHOWWINDOW: default handling.
// 0x00408200
void CLevelBar::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CStatic::OnShowWindow(bShow, nStatus);
}

// Default window class settings.
// 0x00408210
BOOL CLevelBar::PreCreateWindow(CREATESTRUCT& cs)
{
    return CStatic::PreCreateWindow(cs);
}

// Resizes the window to the filled picture.
// 0x00408220: the window takes the size of the filled picture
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

// WM_SIZE: default handling.
// folded copy (no row here): NeuroscienceKit.exe's body is 0x00407340, in the brain window's object file (0x004066b0..0x004073c0): CBrainLayoutWnd::OnLButtonUp's row (CWnd::Default, ret 0xc);
// the relative's code (EcologyKit.exe 0x00405420)
void CLevelBar::OnSize(UINT nType, int cx, int cy)
{
    CStatic::OnSize(nType, cx, cy);
}

// WM_CREATE: default handling.
// folded copy (no row here): NeuroscienceKit.exe's body is 0x004060c0, in CBrainLayoutPage's object file (0x00405790..0x004066b0): CBrainLayoutPage::OnCreate's row;
// the relative's code (EcologyKit.exe 0x00405440)
int CLevelBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CStatic::OnCreate(lpCreateStruct) == -1)
        return -1;
    return 0;
}

// MFC message-map plumbing: CStatic has no map of its own, so this is CWnd's.
// folded copy (no row here): NeuroscienceKit.exe's body is 0x00408940, in CTipWnd's / CMeterWnd's object (0x00408540..0x00408a30): CTipWnd::_GetBaseMessageMap's row (tip_wnd.cpp);
// the relative's code (EcologyKit.exe's copy of its body 0x004065d0)
const AFX_MSGMAP* __stdcall CLevelBar::_GetBaseMessageMap()
{
    return &CStatic::messageMap;
}

// WM_TIMER: default handling (the bar sets no timer).
// folded copy (no row here): NeuroscienceKit.exe's body is 0x004073b0, in the brain window's object file (0x004066b0..0x004073c0): CBrainLayoutWnd::OnKillFocus's row;
// the relative's code (EcologyKit.exe's copy of its body 0x00407460)
void CLevelBar::OnTimer(UINT nIDEvent)
{
    CStatic::OnTimer(nIDEvent);
}
