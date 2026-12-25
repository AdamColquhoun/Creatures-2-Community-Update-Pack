// Launcher.exe tiled-background tab control used by the World Switcher dialog. Class declaration:
// src/tiled_tab_ctrl.h. Expanded from BEGIN_MESSAGE_MAP(CTiledTabCtrl, CTabCtrl) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401dc0 scalar deleting destructor; 0x00402030 the scalar deleting
// destructor of the module-local CTabCtrl vtable copy 0x00409524. This unit is also where the linker kept the
// out-of-line copies of CObject::Serialize / Dump (0x00402000, `ret 4`) and CWnd::BeginModalState / EndModalState
// (0x00402010 / 0x00402020: rows in src/wnd_modal.cpp).
#include <windows.h>
#include <stdlib.h>
#include "tiled_tab_ctrl.h"
#include "mfc_gdi.h"

// RE_CLASS(CTiledTabCtrl)
// RE_HOOK(_GetBaseMessageMap, 0x00401e40)
// RE_HOOK(GetMessageMap, 0x00401e50)
// RE_HOOK(CTiledTabCtrl, 0x00401d70)
// RE_HOOK(~CTiledTabCtrl, 0x00401de0)
// RE_HOOK(OnEraseBkgnd, 0x00401e60)
// RE_HOOK(Create, 0x00401fd0)

const AFX_MSGMAP_ENTRY CTiledTabCtrl::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CTiledTabCtrl::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CTiledTabCtrl::messageMap = {&CTiledTabCtrl::_GetBaseMessageMap, &CTiledTabCtrl::_messageEntries[0]};

// The base class's message map (MFC message-map plumbing).
// 0x00401e40
const AFX_MSGMAP* __stdcall CTiledTabCtrl::_GetBaseMessageMap()
{
    return &CTabCtrl::messageMap;
}

// This class's message map (WM_ERASEBKGND only).
// 0x00401e50
const AFX_MSGMAP* CTiledTabCtrl::GetMessageMap() const
{
    return &CTiledTabCtrl::messageMap;
}

// Constructor.
// 0x00401d70: nothing but the base and member constructors (CWnd(), the CTabCtrl vtable, Dib() at +0x40)
CTiledTabCtrl::CTiledTabCtrl()
{
}

// Destructor.
// 0x00401de0: nothing but the member and base destructors (Dib::~Dib, then CTabCtrl::~CTabCtrl)
CTiledTabCtrl::~CTiledTabCtrl()
{
}

// Paints the tab's background.
// 0x00401e60: tiles the background bitmap over the client area from its top left corner. Without a bitmap it returns
// FALSE, so the default erase is used.
BOOL CTiledTabCtrl::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (pDC == NULL || m_background.hBitmap == NULL || m_background.info == NULL)  // always the case in Launcher.exe (see m_background)
        return FALSE;
    const int tileWidth = m_background.info->bmiHeader.biWidth;
    const int tileHeight = abs(m_background.info->bmiHeader.biHeight);  // negative for a top-down DIB
    // FIXED (was ORIGINAL BUG): guard against zero or negative tile dimensions to prevent infinite loops
    if (tileWidth <= 0 || tileHeight <= 0)
        return FALSE;
    if (!memDC.CreateCompatibleDC(pDC))
        return FALSE;
    CBitmap* oldBitmap = memDC.SelectObject(CBitmap::FromHandle(m_background.hBitmap));
    CRect client;
    GetClientRect(&client);
    for (int y = 0; y < client.Height(); y += tileHeight)
        for (int x = 0; x < client.Width(); x += tileWidth)
            pDC->BitBlt(x, y, tileWidth, tileHeight, &memDC, 0, 0, SRCCOPY);
    if (oldBitmap != NULL)
        memDC.SelectObject(oldBitmap);
    return TRUE;
}

// Creates the control window.
// 0x00401fd0: ClassWizard's override, left as generated
BOOL CTiledTabCtrl::Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect,
                           CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
    return CWnd::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}
