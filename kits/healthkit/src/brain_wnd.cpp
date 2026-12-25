// HealthKit.exe brain picture window (dead code, see src/brain_wnd.h). Expanded from
// BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class has no IMPLEMENT_DYNAMIC.
// Identical-code folding: CBrainWnd::_GetBaseMessageMap is CIconLabel::_GetBaseMessageMap (0x0040d830).
#include <windows.h>
#include <stdlib.h>
#include "brain_wnd.h"
#include "kit.h"

// RE_CLASS(CBrainWnd)
// RE_HOOK(OnCreate, 0x004049d0)
// RE_HOOK(OnPaint, 0x00404ad0)

static const char kBrainFile[] = "Brain.bmp";
static const char kLobeImagesFile[] = "Lobes.s16";
static const UINT kSizeOnly = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;

// ---- message map ------------------------------------------------------------------------------------------------
static const AFX_MSGMAP* __stdcall CBrainWnd_GetBaseMessageMap()  // folded into CIconLabel::_GetBaseMessageMap
{
    return &CWnd::messageMap;
}

const AFX_MSGMAP_ENTRY CBrainWnd::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CBrainWnd::OnCreate},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CBrainWnd::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBrainWnd::messageMap = {&CBrainWnd_GetBaseMessageMap, &CBrainWnd::_messageEntries[0]};

// not in HealthKit.exe (discarded with the class's unreferenced vtable)
const AFX_MSGMAP* CBrainWnd::GetMessageMap() const
{
    return &CBrainWnd::messageMap;
}

// WM_CREATE: loads the brain picture and sizes the window to it.
// 0x004049d0: loads the picture and the lobe images, then sizes the window to the picture. -1 when anything failed.
int CBrainWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    try
    {
        m_brain.LoadBmp(m_directory + kBrainFile);
        m_lobeImages.Load(m_directory + kLobeImagesFile);
        ModifyStyleEx(0, WS_EX_STATICEDGE, 0);
        const BITMAPINFOHEADER& picture = m_brain.info->bmiHeader;
        SetWindowPos(NULL, 0, 0, picture.biWidth, abs(picture.biHeight), kSizeOnly);
        return 0;
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return -1;
}

// WM_PAINT: draws the brain picture.
// 0x00404ad0
void CBrainWnd::OnPaint()
{
    CPaintDC dc(this);
    if (m_brain.IsValid())
        m_brain.Paint(&dc, 0, 0, 0, 0, -1, -1);
}
