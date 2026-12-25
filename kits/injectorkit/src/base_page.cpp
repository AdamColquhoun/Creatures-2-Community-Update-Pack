// InjectorKit.exe property-page base class (the same library as in the other kits): every page of the kit window
// derives from it to get the tiled wallpaper background. Class declaration: src/base_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBasePage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00402420 scalar deleting destructor.
// GetRuntimeClass (0x00401060) is shared by identical-code folding with the _GetBaseClass of the
// pages derived from CBasePage (they all return &CBasePage::classCBasePage).
#include <windows.h>
#include "base_page.h"

// RE_CLASS(CBasePage)
// RE_HOOK(CreateObject, 0x00402380)
// RE_HOOK(_GetBaseClass, 0x004023e0)
// (folded: GetRuntimeClass, body 0x00401060 in the first object (CAnalysisPage's row); copy without a row below)
// RE_HOOK(CBasePage, 0x004023f0)
// RE_HOOK(CBasePage, 0x00402440)
// RE_HOOK(~CBasePage, 0x00402480)
// (folded: GetMessageMap, body 0x004013b0 in the first object (CAnalysisPage's row); copy without a row below)
// RE_HOOK(SetBackground, 0x004024b0)
// RE_HOOK(OnEraseBkgnd, 0x00402510)
// RE_HOOK(BeginModalState, 0x00402320)
// RE_HOOK(EndModalState, 0x00402330)
// RE_HOOK(DoDataExchange, 0x00402490)  // from OwnerKit.exe
// RE_HOOK(_GetBaseMessageMap, 0x004024a0)  // from OwnerKit.exe

const CRuntimeClass CBasePage::classCBasePage = {
    "CBasePage", sizeof(CBasePage), 0xFFFF, &CBasePage::CreateObject, &CBasePage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBasePage::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBasePage::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBasePage::messageMap = {&CBasePage::_GetBaseMessageMap, &CBasePage::_messageEntries[0]};

// Greys the page out while a modal dialog is up.
// 0x00402320
// The body sits in the first object file (CAnalysisPage's, 0x00401000..0x00402380, after the CGdiObject inlines
// 0x00402240..0x00402315): MSVC emitted this one-line afxwin inline there and every window class's vtable (+0x90) shares
// it. It is listed as CBasePage's, as in every kit (bytes = EcologyKit.exe 0x00401670 / OwnerKit.exe
// 0x00401360).
void CBasePage::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the page after a modal dialog.
// 0x00402330
// As BeginModalState (vtable +0x94; bytes = OwnerKit.exe 0x00401370).
void CBasePage::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00402380
CObject* __stdcall CBasePage::CreateObject()
{
    return new CBasePage;
}

// MFC runtime-class plumbing: the base class is CPropertyPage.
// 0x004023e0
CRuntimeClass* __stdcall CBasePage::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertyPage);
}

// A page with no background yet.
// 0x004023f0
CBasePage::CBasePage()
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// A page for the given dialog template, with no background yet.
// 0x00402440
CBasePage::CBasePage(UINT nIDTemplate, UINT nIDCaption)
    : CPropertyPage(nIDTemplate, nIDCaption)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Nothing to do: the background bitmap belongs to the sheet.
// 0x00402480
CBasePage::~CBasePage()
{
}

// No dialog data to exchange.
// 0x00402490
void CBasePage::DoDataExchange(CDataExchange* pDX)
{
}

// MFC message-map plumbing: the base map is CPropertyPage's.
// 0x004024a0
const AFX_MSGMAP* __stdcall CBasePage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// Sets the bitmap tiled behind the page (NULL for none).
// 0x004024b0
void CBasePage::SetBackground(HBITMAP hBitmap)
{
    BITMAP bm;

    if (hBitmap == NULL) {
        m_tileWidth = 0;
        m_tileHeight = 0;
        m_hBackground = NULL;
    } else {
        if (::GetObject(hBitmap, sizeof(BITMAP), &bm) != 0 && bm.bmWidth > 0 && bm.bmHeight > 0) {
            m_hBackground = hBitmap;
            // FIXED (was ORIGINAL BUG): assign bmWidth to m_tileWidth and bmHeight to m_tileHeight
            m_tileWidth = bm.bmWidth;
            m_tileHeight = bm.bmHeight;
            return;
        }
    }
    return;
}

// WM_ERASEBKGND: tiles the background bitmap over the page; default erase when there is none.
// 0x00402510
BOOL CBasePage::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (pDC != NULL && m_hBackground != NULL && m_tileWidth > 0 && m_tileHeight > 0)
    {
        HDC hMemDC = ::CreateCompatibleDC(pDC->GetSafeHdc());
        if (hMemDC == NULL)
            return FALSE;
        memDC.Attach(hMemDC);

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

// MFC runtime-class plumbing.
// folded copy (no row here): InjectorKit.exe's body is 0x00401060, in the first object file (CAnalysisPage's range
// from 0x00401000 to 0x00402380: CAnalysisPage::_GetBaseClass), where the link order puts it; this is the same code.
CRuntimeClass* CBasePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBasePage);
}

// MFC message-map plumbing.
// folded copy (no row here): InjectorKit.exe's body is 0x004013b0, in the first object file (CAnalysisPage's
// range, 0x00401000..0x00402380: CAnalysisPage::_GetBaseMessageMap, where the link order puts it); also the base
// getter of CCoverPage's / CInjectorPage's maps
const AFX_MSGMAP* CBasePage::GetMessageMap() const
{
    return &CBasePage::messageMap;
}
