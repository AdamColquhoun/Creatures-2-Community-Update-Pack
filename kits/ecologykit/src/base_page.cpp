// EcologyKit.exe: base class of the kit's property pages; tiles the shared wallpaper bitmap behind each page (shared
// library code, the same as OwnerKit.exe's). Class declaration: src/base_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBasePage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00402070 scalar deleting destructor.
// GetRuntimeClass (0x00402030) is shared by identical-code folding with the _GetBaseClass of the
// pages derived from CBasePage (they all return &CBasePage::classCBasePage).
#include <windows.h>
#include "base_page.h"

// RE_CLASS(CBasePage)
// RE_HOOK(CreateObject, 0x00401fc0)
// RE_HOOK(_GetBaseClass, 0x00402020)
// RE_HOOK(GetRuntimeClass, 0x00402030)
// RE_HOOK(CBasePage, 0x00402040)
// RE_HOOK(CBasePage, 0x00402090)
// RE_HOOK(~CBasePage, 0x004020d0)
// (not paired in EcologyKit.exe: DoDataExchange, OwnerKit.exe 0x00401120)
// (not paired in EcologyKit.exe: _GetBaseMessageMap, OwnerKit.exe 0x00401130)
// (not paired in EcologyKit.exe: GetMessageMap, OwnerKit.exe 0x00401140)
// RE_HOOK(SetBackground, 0x004020e0)
// RE_HOOK(OnEraseBkgnd, 0x00402140)
// RE_HOOK(BeginModalState, 0x00401670)
// RE_HOOK(EndModalState, 0x00401680)

const CRuntimeClass CBasePage::classCBasePage = {
    "CBasePage", sizeof(CBasePage), 0xFFFF, &CBasePage::CreateObject, &CBasePage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBasePage::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBasePage::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBasePage::messageMap = {&CBasePage::_GetBaseMessageMap, &CBasePage::_messageEntries[0]};

// Creates a page object for MFC's dynamic creation.
// 0x00401fc0
CObject* __stdcall CBasePage::CreateObject()
{
    return new CBasePage;
}

// Base class for MFC run-time type information: CPropertyPage.
// 0x00402020
CRuntimeClass* __stdcall CBasePage::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertyPage);
}

// Returns the class record (MFC run-time type information).
// 0x00402030
CRuntimeClass* CBasePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBasePage);
}

// Default constructor: no wallpaper.
// 0x00402040
CBasePage::CBasePage()
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Constructs the page from its dialog template; no wallpaper yet.
// 0x00402090
CBasePage::CBasePage(UINT nIDTemplate, UINT nIDCaption)
    : CPropertyPage(nIDTemplate, nIDCaption)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Destructor (nothing to free: the bitmap belongs to the sheet).
// 0x004020d0
CBasePage::~CBasePage()
{
}

// Sets the wallpaper bitmap to tile behind the page (NULL for none).
// 0x004020e0
void CBasePage::SetBackground(HBITMAP hBitmap)
{
    BITMAP bm;

    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
    if (hBitmap != NULL && ::GetObject(hBitmap, sizeof(BITMAP), &bm) != 0 && bm.bmWidth > 0 && bm.bmHeight > 0) {
        m_hBackground = hBitmap;
        // FIXED (was ORIGINAL BUG): store bmWidth in m_tileWidth and bmHeight in m_tileHeight
        m_tileWidth = bm.bmWidth;
        m_tileHeight = bm.bmHeight;
    }
}

// Tiles the wallpaper bitmap over the client area; with none, lets Windows erase normally.
// 0x00402140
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

// folded copy (no row here): EcologyKit.exe's body is 0x004055c0, in CDisastersPage's object (link order): CDisastersPage::DoDataExchange's row;
// the other kits' code. Does nothing.
void CBasePage::DoDataExchange(CDataExchange* pDX)  // 0x004055c0 (folded copy: see above)
{
}

// folded copy (no row here): EcologyKit.exe's body is 0x004055d0, in CDisastersPage's object (link order): CDisastersPage::_GetBaseMessageMap's row;
// the other kits' code. Base map is CPropertyPage's.
const AFX_MSGMAP* __stdcall CBasePage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// folded copy (no row here): EcologyKit.exe's body is 0x004087b0, in CLocationPage's object (link order): CLocationPage::_GetBaseMessageMap's row;
// the other kits' code. Returns the page's message map (WM_ERASEBKGND).
const AFX_MSGMAP* CBasePage::GetMessageMap() const
{
    return &CBasePage::messageMap;
}

// Disables the page while a modal dialog is up.
// 0x00401670
// The body sits in the first object file (0x00401000..0x00401fc0, after CAdvancedDialog::OnReset): MSVC emitted this
// one-line afxwin inline there and every window class's vtable (+0x90) shares it. The row stays CBasePage's, as in
// every kit (bytes = OwnerKit.exe 0x00401360).
void CBasePage::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the page after a modal dialog.
// 0x00401680
// As BeginModalState (vtable +0x94; bytes = OwnerKit.exe 0x00401370).
void CBasePage::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}
