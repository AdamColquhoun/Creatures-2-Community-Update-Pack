// Creatures2.exe tooltip control (CBetterToolTipCtrl). Class declaration: src/better_tool_tip.h.
// Its message map is expanded by hand (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x00405970
// scalar deleting destructor.
#include <windows.h>
#include "better_tool_tip.h"

// RE_CLASS(CBetterToolTipCtrl)
// RE_HOOK(CBetterToolTipCtrl, 0x00405950)
// RE_HOOK(~CBetterToolTipCtrl, 0x00405990)
// RE_HOOK(GetMessageMap, 0x004059b0)
// RE_HOOK(OnShowWindow, 0x004059c0)

static const AFX_MSGMAP* __stdcall CBetterToolTipCtrl_GetBaseMessageMap()  // 0x004059a0
{
    return &CToolTipCtrl::messageMap;
}

// The window messages the tooltip handles.
// 0x00463590: ON_WM_SHOWWINDOW (AfxSig_vbw 14)
static const AFX_MSGMAP_ENTRY CBetterToolTipCtrl_messageEntries[] = {
    {WM_SHOWWINDOW, 0, 0, 0, 14, (AFX_PMSG)(void (CWnd::*)(BOOL, UINT))(void (CBetterToolTipCtrl::*)(BOOL, UINT))&CBetterToolTipCtrl::OnShowWindow},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBetterToolTipCtrl::messageMap = {&CBetterToolTipCtrl_GetBaseMessageMap, CBetterToolTipCtrl_messageEntries};

// Nothing to construct beyond the base tooltip.
// 0x00405950
CBetterToolTipCtrl::CBetterToolTipCtrl()
{
}

// Nothing to destroy beyond the base tooltip.
// 0x00405990
CBetterToolTipCtrl::~CBetterToolTipCtrl()
{}

// MFC message map lookup: this class's map (WM_SHOWWINDOW).
// 0x004059b0
const AFX_MSGMAP* CBetterToolTipCtrl::GetMessageMap() const
{
    return &CBetterToolTipCtrl::messageMap;
}

// WM_SHOWWINDOW: shows or hides the tip as usual; when it hides, the whole world view is invalidated and repainted at
// once so no trace of the tip is left.
// 0x004059c0
void CBetterToolTipCtrl::OnShowWindow(BOOL show, UINT status)
{
    Default();
    if (!show) {
        ::InvalidateRect(g_mainView->m_hWnd, NULL, TRUE);
        ::UpdateWindow(g_mainView->m_hWnd);
    }
}
