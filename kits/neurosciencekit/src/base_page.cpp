// NeuroscienceKit.exe property-page base class (the same code as in the other kits): every page of the sheet derives
// from it to get the tiled wallpaper behind its controls. Class declaration: src/base_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBasePage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004010e0 scalar deleting destructor.
// GetRuntimeClass (0x00401080) is shared by identical-code folding with the _GetBaseClass of the
// pages derived from CBasePage (they all return &CBasePage::classCBasePage).
#include <windows.h>
#include "base_page.h"

// RE_CLASS(CBasePage)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(_GetBaseClass, 0x00401070)
// RE_HOOK(CBasePage, 0x00401090)
// RE_HOOK(CBasePage, 0x00401100)
// RE_HOOK(~CBasePage, 0x00401140)
// RE_HOOK(SetBackground, 0x00401170)
// RE_HOOK(OnEraseBkgnd, 0x004011d0)
// RE_HOOK(BeginModalState, 0x00401350)
// RE_HOOK(EndModalState, 0x00401360)
// RE_HOOK(DoDataExchange, 0x00401150)
// RE_HOOK(_GetBaseMessageMap, 0x00401160)
// RE_HOOK(GetRuntimeClass, 0x00401080)
// (folded: GetMessageMap, body 0x00407540 in CCoverPage's object (CCoverPage::_GetBaseMessageMap's row); copy without a row below)

const CRuntimeClass CBasePage::classCBasePage = {
    "CBasePage", sizeof(CBasePage), 0xFFFF, &CBasePage::CreateObject, &CBasePage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBasePage::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBasePage::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBasePage::messageMap = {&CBasePage::_GetBaseMessageMap, &CBasePage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00401000
CObject* __stdcall CBasePage::CreateObject()
{
    return new CBasePage;
}

// MFC runtime-class plumbing: the base class is CPropertyPage.
// 0x00401070
CRuntimeClass* __stdcall CBasePage::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertyPage);
}

// MFC runtime-class plumbing.
// 0x00401080
CRuntimeClass* CBasePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBasePage);
}

// A page with no background yet.
// 0x00401090
CBasePage::CBasePage()
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// A page for the given dialog template, with no background yet.
// 0x00401100
CBasePage::CBasePage(UINT nIDTemplate, UINT nIDCaption)
    : CPropertyPage(nIDTemplate, nIDCaption)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Nothing to do: the background bitmap belongs to the sheet.
// 0x00401140
CBasePage::~CBasePage()
{
}

// No dialog data to exchange.
// 0x00401150
void CBasePage::DoDataExchange(CDataExchange* pDX)
{
}

// MFC message-map plumbing: the base map is CPropertyPage's.
// 0x00401160
const AFX_MSGMAP* __stdcall CBasePage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// Sets the bitmap tiled behind the page (NULL for none).
// 0x00401170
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
            // FIXED (was ORIGINAL BUG): store bmWidth in m_tileWidth and bmHeight in m_tileHeight (previously swapped)
            m_tileWidth = bm.bmWidth;
            m_tileHeight = bm.bmHeight;
            return;
        }
    }
    return;
}

// WM_ERASEBKGND: tiles the background bitmap over the page; default erase when there is none.
// 0x004011d0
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

// Greys the page out while a modal dialog is up.
// 0x00401350
// The body sits in CBasePage's own object file (0x00401000..0x00401370, after CBasePage::OnEraseBkgnd): MSVC emitted this
// one-line afxwin inline there and every window class's vtable (+0x90) shares it. The row is CBasePage's, as in every kit
// (standing decision; bytes = GraveyardKit.exe 0x00401360 / OwnerKit.exe 0x00401360).
void CBasePage::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the page after a modal dialog.
// 0x00401360
// As BeginModalState (vtable +0x94; bytes = OwnerKit.exe 0x00401370).
void CBasePage::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}

// MFC message-map plumbing.
// folded copy (no row here): NeuroscienceKit.exe's body is 0x00407540, in CCoverPage's object file (0x004073c0..0x00407730, between CCoverPage::DoDataExchange 0x00407530 and
// CCoverPage::GetMessageMap 0x00407550; CBasePage's vtable 0x0040c560 +0x30 points there): identical-code folding kept
// that copy, CCoverPage::_GetBaseMessageMap's row (cover_page.cpp);
// the relative's code (GraveyardKit.exe 0x00401140)
const AFX_MSGMAP* CBasePage::GetMessageMap() const
{
    return &CBasePage::messageMap;
}
