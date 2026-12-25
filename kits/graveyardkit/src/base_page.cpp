// GraveyardKit.exe: base class for the kit's property pages; draws the tiled background. Shared kit
// code (this copy came from InjectorKit.exe). Class declaration: src/base_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBasePage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004010b0 scalar deleting destructor.
// GetRuntimeClass (0x00401070) is shared by identical-code folding with the _GetBaseClass of the
// pages derived from CBasePage (they all return &CBasePage::classCBasePage).
#include <windows.h>
#include "base_page.h"

// RE_CLASS(CBasePage)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(_GetBaseClass, 0x00401060)
// RE_HOOK(CBasePage, 0x00401080)
// RE_HOOK(CBasePage, 0x004010d0)
// RE_HOOK(~CBasePage, 0x00401110)
// RE_HOOK(SetBackground, 0x00401150)
// RE_HOOK(OnEraseBkgnd, 0x004011b0)
// RE_HOOK(BeginModalState, 0x00401360)
// RE_HOOK(EndModalState, 0x00401370)
// RE_HOOK(DoDataExchange, 0x00401120)
// RE_HOOK(_GetBaseMessageMap, 0x00401130)
// RE_HOOK(GetRuntimeClass, 0x00401070)  // from EcologyKit.exe
// RE_HOOK(GetMessageMap, 0x00401140)  // from OwnerKit.exe

const CRuntimeClass CBasePage::classCBasePage = {
    "CBasePage", sizeof(CBasePage), 0xFFFF, &CBasePage::CreateObject, &CBasePage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBasePage::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBasePage::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBasePage::messageMap = {&CBasePage::_GetBaseMessageMap, &CBasePage::_messageEntries[0]};

// MFC factory (IMPLEMENT_DYNCREATE): makes a blank page.
// 0x00401000
CObject* __stdcall CBasePage::CreateObject()
{
    return new CBasePage;
}

// MFC runtime-class boilerplate: base class is CPropertyPage.
// 0x00401060
CRuntimeClass* __stdcall CBasePage::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertyPage);
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x00401070
CRuntimeClass* CBasePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBasePage);
}

// Default constructor: no background.
// 0x00401080
CBasePage::CBasePage()
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Constructor for a page built from a dialog template; no background yet.
// 0x004010d0
CBasePage::CBasePage(UINT nIDTemplate, UINT nIDCaption)
    : CPropertyPage(nIDTemplate, nIDCaption)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Nothing to free: the background bitmap belongs to the caller.
// 0x00401110
CBasePage::~CBasePage()
{
}

// No dialog controls to exchange at this level.
// 0x00401120
void CBasePage::DoDataExchange(CDataExchange* pDX)
{
}

// MFC message-map boilerplate: base map is CPropertyPage's.
// 0x00401130
const AFX_MSGMAP* __stdcall CBasePage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// MFC message-map boilerplate: returns this class's map (WM_ERASEBKGND only).
// 0x00401140
const AFX_MSGMAP* CBasePage::GetMessageMap() const
{
    return &CBasePage::messageMap;
}

// Sets (or clears, with NULL) the bitmap tiled behind the page.
// 0x00401150
void CBasePage::SetBackground(HBITMAP hBitmap)
{
    BITMAP bm;
    // FIXED (was ORIGINAL BUG): store bmWidth in m_tileWidth and bmHeight in m_tileHeight (and require positive dimensions).

    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
    if (hBitmap != NULL && ::GetObject(hBitmap, sizeof(BITMAP), &bm) != 0 && bm.bmWidth > 0 && bm.bmHeight > 0) {
        m_hBackground = hBitmap;
        m_tileWidth = bm.bmWidth;
        m_tileHeight = bm.bmHeight;
    }
}

// Paints the page background by tiling the bitmap; falls back to the default erase if none is set.
// 0x004011b0
BOOL CBasePage::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (pDC != NULL && m_hBackground != NULL && m_tileWidth > 0 && m_tileHeight > 0)
    {
        HDC hMemDC = ::CreateCompatibleDC(pDC->GetSafeHdc());
        if (hMemDC == NULL)
            return FALSE;
        if (!memDC.Attach(hMemDC)) {
            ::DeleteDC(hMemDC);
            return FALSE;
        }

        CGdiObject* pOld = CDC::SelectGdiObject(
            memDC.m_hDC, CGdiObject::FromHandle(m_hBackground)->GetSafeHandle());

        RECT rc;
        ::GetClientRect(m_hWnd, &rc);

        for (int y = 0; y < rc.bottom - rc.top; y += m_tileHeight)
        {
            for (int x = 0; x < rc.right - rc.left; x += m_tileWidth)
            {
                pDC->BitBlt(x, y, m_tileWidth, m_tileHeight, &memDC, 0, 0, SRCCOPY);
            }
        }

        if (pOld != NULL)
            CDC::SelectGdiObject(memDC.m_hDC, pOld->GetSafeHandle());
        return TRUE;
    }
    return FALSE;
}

// Disables the page while a modal dialog is up.
// 0x00401360
// RECONSTRUCTION NOTE: the body sits in CBasePage's own object file (0x00401000..0x00401380, after the CG inlines 0x00401330..0x00401350):
// MSVC emitted this one-line afxwin inline there and every window class's vtable (+0x90) shares it. The row is CBasePage's,
// as in every kit (standing decision; bytes = InjectorKit.exe 0x00402320 / OwnerKit.exe 0x00401360).
void CBasePage::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the page after a modal dialog.
// 0x00401370
// As BeginModalState (vtable +0x94; bytes = OwnerKit.exe 0x00401370).
void CBasePage::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}
