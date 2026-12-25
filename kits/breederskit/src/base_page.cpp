// BreedersKit.exe property-page base class (shared kit code, ported from ChroniclesKit.exe): tiled wallpaper background.
// Class declaration: src/base_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBasePage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004018a0 scalar deleting destructor.
// GetRuntimeClass (0x00401060) is shared by identical-code folding with the _GetBaseClass of the
// pages derived from CBasePage (they all return &CBasePage::classCBasePage).
#include <windows.h>
#include "base_page.h"

// RE_CLASS(CBasePage)
// RE_HOOK(CreateObject, 0x00401800)
// RE_HOOK(_GetBaseClass, 0x00401860)
// RE_HOOK(GetRuntimeClass, 0x00401060)
// RE_HOOK(CBasePage, 0x00401870)
// RE_HOOK(CBasePage, 0x004018c0)
// RE_HOOK(~CBasePage, 0x00401900)
// RE_HOOK(DoDataExchange, 0x00401910)
// RE_HOOK(_GetBaseMessageMap, 0x00401920)
// RE_HOOK(GetMessageMap, 0x00401930)
// RE_HOOK(SetBackground, 0x00401940)
// RE_HOOK(OnEraseBkgnd, 0x004019a0)
// RE_HOOK(BeginModalState, 0x004017a0)
// RE_HOOK(EndModalState, 0x004017b0)

const CRuntimeClass CBasePage::classCBasePage = {
    "CBasePage", sizeof(CBasePage), 0xFFFF, &CBasePage::CreateObject, &CBasePage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBasePage::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBasePage::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBasePage::messageMap = {&CBasePage::_GetBaseMessageMap, &CBasePage::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x00401060
CRuntimeClass* CBasePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBasePage);
}

// Greys the page out while a modal dialog is up.
// 0x004017a0
void CBasePage::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the page after a modal dialog.
// 0x004017b0
void CBasePage::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00401800
CObject* __stdcall CBasePage::CreateObject()
{
    return new CBasePage;
}

// MFC runtime-class plumbing: the base class is CPropertyPage.
// 0x00401860
CRuntimeClass* __stdcall CBasePage::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertyPage);
}

// A page with no background yet.
// 0x00401870
CBasePage::CBasePage()
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// A page for the given dialog template, with no background yet.
// 0x004018c0
CBasePage::CBasePage(UINT nIDTemplate, UINT nIDCaption)
    : CPropertyPage(nIDTemplate, nIDCaption)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Nothing to do: the background bitmap belongs to the sheet.
// 0x00401900
CBasePage::~CBasePage()
{
}

// No dialog data to exchange.
// 0x00401910
void CBasePage::DoDataExchange(CDataExchange* pDX)
{
}

// MFC message-map plumbing: the base map is CPropertyPage's.
// 0x00401920
const AFX_MSGMAP* __stdcall CBasePage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// MFC message-map plumbing.
// 0x00401930
const AFX_MSGMAP* CBasePage::GetMessageMap() const
{
    return &CBasePage::messageMap;
}

// Sets the bitmap tiled behind the page (NULL for none).
// 0x00401940
void CBasePage::SetBackground(HBITMAP hBitmap)
{
    BITMAP bm;

    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
    if (hBitmap != NULL && ::GetObject(hBitmap, sizeof(BITMAP), &bm) != 0 && bm.bmWidth > 0 && bm.bmHeight > 0) {
        m_hBackground = hBitmap;
        // FIXED (was ORIGINAL BUG): store bmWidth in m_tileWidth and bmHeight in m_tileHeight (they were swapped)
        m_tileWidth = bm.bmWidth;
        m_tileHeight = bm.bmHeight;
    }
}

// WM_ERASEBKGND: tiles the background bitmap over the page; default erase when there is none.
// 0x004019a0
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

