// EcologyKit.exe level bar: a picture-filled bar control, used as the weather map's colour key (the same code as
// BreedersKit.exe's). Class declaration: src/level_bar.h.
// BEGIN_MESSAGE_MAP(CLevelBar, CStatic) written out (MFC 4.2, _AFXDLL); the handlers are ClassWizard's.
// Compiler-generated neighbour: the scalar deleting destructor 0x004051d0.
// Identical-code folding: _GetBaseMessageMap 0x004065d0 is also the base-map getter of CMedicineShelf's (BreedersKit.exe 0x0040fe68),
// CGrapher's (0x0040e248) and CIconLabel's (BreedersKit.exe 0x00410710) maps; the row is this object's. OnTimer 0x00407460 is also CAphrodisiacPage's WM_TIMER handler.
#include <windows.h>
#include "level_bar.h"

// RE_CLASS(CLevelBar)
// RE_HOOK(CLevelBar, 0x004051a0)
// RE_HOOK(~CLevelBar, 0x004051f0)
// (not paired in EcologyKit.exe: _GetBaseMessageMap, BreedersKit.exe 0x00407d10)
// RE_HOOK(GetMessageMap, 0x00405200)
// RE_HOOK(SetImages, 0x00405210)
// (not paired in EcologyKit.exe: SetValue, BreedersKit.exe 0x00407d50)
// (not paired in EcologyKit.exe: OnTimer, BreedersKit.exe 0x00407d80)
// RE_HOOK(OnPaint, 0x00405230)
// RE_HOOK(OnSize, 0x00405420)
// RE_HOOK(OnShowWindow, 0x00405430)
// RE_HOOK(OnCreate, 0x00405440)
// RE_HOOK(PreCreateWindow, 0x00405450)
// RE_HOOK(SizeToImage, 0x00405460)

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

// Constructor: range 0..255, empty, horizontal, no pictures.
// 0x004051a0
CLevelBar::CLevelBar()
{
    m_value = 0;
    m_min = 0;
    m_full = NULL;
    m_empty = NULL;
    m_vertical = FALSE;
    m_max = 0xff;
}

// Destructor (the pictures belong to the owner).
// 0x004051f0
CLevelBar::~CLevelBar()
{
}

// Returns the control's message map.
// 0x00405200
const AFX_MSGMAP* CLevelBar::GetMessageMap() const
{
    return &CLevelBar::messageMap;
}

// Sets the pictures for the filled and empty parts and resizes the control to fit.
// 0x00405210
void CLevelBar::SetImages(Dib* full, Dib* empty)
{
    m_full = full;
    m_empty = empty;
    if (m_hWnd != NULL)
        SizeToImage();
}

// Draws the bar: the filled part in proportion to the value, the rest as empty.
// 0x00405230
void CLevelBar::OnPaint()
{
    CPaintDC dc(this);
    RECT client;
    ::GetClientRect(m_hWnd, &client);
    int width = client.right - client.left;
    int height = client.bottom - client.top;

    // FIXED (was ORIGINAL QUIRK): guard against zero/negative range and clamp m_value to [m_min, m_max]
    int range = m_max - m_min;
    if (range <= 0)
        return;
    int clamped = m_value;
    if (clamped < m_min)
        clamped = m_min;
    else if (clamped > m_max)
        clamped = m_max;

    if (m_vertical)
    {
        int filled = (clamped - m_min) * height / range;
        if (m_empty != NULL)
            m_empty->Paint(&dc, client.left, client.top, 0, 0, width, height - filled);
        else
            dc.FillSolidRect(client.left, client.top, width, height - filled, kEmptyColour);
        if (m_full != NULL)
            m_full->Paint(&dc, client.left, client.top + height - filled, 0, height - filled, width, filled);
        else
            dc.FillSolidRect(client.left, client.bottom - filled, width, filled, kFullColour);
    }
    else
    {
        int filled = (clamped - m_min) * width / range;
        if (m_full != NULL)
            m_full->Paint(&dc, client.left, client.top, 0, 0, filled, height);
        else
            dc.FillSolidRect(client.left, client.top, filled, height, kFullColour);
        if (m_empty != NULL)
            // FIXED (was ORIGINAL QUIRK): pass source x = filled directly without adding client.left
            m_empty->Paint(&dc, client.left + filled, client.top, filled, 0, width - filled, height);
        else
            dc.FillSolidRect(client.left + filled, client.top, width - filled, height, kEmptyColour);
    }
}

// Default sizing (ClassWizard stub).
// 0x00405420
void CLevelBar::OnSize(UINT nType, int cx, int cy)
{
    CStatic::OnSize(nType, cx, cy);
}

// Default show/hide handling (ClassWizard stub).
// 0x00405430
void CLevelBar::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CStatic::OnShowWindow(bShow, nStatus);
}

// Default creation (ClassWizard stub).
// 0x00405440
int CLevelBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CStatic::OnCreate(lpCreateStruct) == -1)
        return -1;
    return 0;
}

// Default window class (ClassWizard stub).
// 0x00405450
BOOL CLevelBar::PreCreateWindow(CREATESTRUCT& cs)
{
    return CStatic::PreCreateWindow(cs);
}

// Resizes the control to the filled picture.
// 0x00405460: the window takes the size of the filled picture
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

// folded copy (no row here): EcologyKit.exe's body is 0x004065d0, in grapher.obj (link order): CGrapher::_GetBaseMessageMap's row;
// the other kits' code. Base map is CStatic's.
const AFX_MSGMAP* __stdcall CLevelBar::_GetBaseMessageMap()
{
    return &CStatic::messageMap;
}

// folded copy (no row here): EcologyKit.exe's body is 0x00407460, in grapher.obj (link order): CGrapher::OnCaptureChanged's row;
// the other kits' code. Default timer handling.
void CLevelBar::OnTimer(UINT nIDEvent)
{
    CStatic::OnTimer(nIDEvent);
}
