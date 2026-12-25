// ChroniclesKit.exe property-page base class: background tiling and modal-state handling for the kit's pages.
// Class declaration: src/base_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBasePage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401310 scalar deleting destructor.
// GetRuntimeClass (0x00405d10) is shared by identical-code folding with the _GetBaseClass of the
// pages derived from CBasePage (they all return &CBasePage::classCBasePage).
#include <windows.h>
#include "base_page.h"

// RE_CLASS(CBasePage)
// RE_HOOK(CreateObject, 0x00401270)
// RE_HOOK(_GetBaseClass, 0x004012d0)
// RE_HOOK(GetRuntimeClass, 0x00405d10)
// RE_HOOK(CBasePage, 0x004012e0)
// RE_HOOK(CBasePage, 0x00401330)
// RE_HOOK(~CBasePage, 0x00401370)
// RE_HOOK(DoDataExchange, 0x00401380)
// RE_HOOK(_GetBaseMessageMap, 0x00401390)
// RE_HOOK(GetMessageMap, 0x004013a0)
// RE_HOOK(SetBackground, 0x004013b0)
// RE_HOOK(OnEraseBkgnd, 0x00401410)
// RE_HOOK(BeginModalState, 0x00401590)
// RE_HOOK(EndModalState, 0x004015a0)

const CRuntimeClass CBasePage::classCBasePage = {
    "CBasePage", sizeof(CBasePage), 0xFFFF, &CBasePage::CreateObject, &CBasePage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBasePage::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBasePage::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBasePage::messageMap = {&CBasePage::_GetBaseMessageMap, &CBasePage::_messageEntries[0]};

// MFC factory (DECLARE_DYNCREATE).
// 0x00401270
CObject* __stdcall CBasePage::CreateObject()
{
    return new CBasePage;
}

// The base class record (CPropertyPage).
// 0x004012d0
CRuntimeClass* __stdcall CBasePage::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertyPage);
}

// Returns the class record for MFC run-time type checks.
// 0x00405d10
CRuntimeClass* CBasePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBasePage);
}

// A page with no dialog template and no background.
// 0x004012e0
CBasePage::CBasePage()
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// A page built from a dialog template, with no background yet.
// 0x00401330
CBasePage::CBasePage(UINT nIDTemplate, UINT nIDCaption)
    : CPropertyPage(nIDTemplate, nIDCaption)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Nothing to free (the bitmap belongs to the caller).
// 0x00401370
CBasePage::~CBasePage()
{
}

// No dialog data to exchange.
// 0x00401380
void CBasePage::DoDataExchange(CDataExchange* pDX)
{
}

// The base message map (CPropertyPage's).
// 0x00401390
const AFX_MSGMAP* __stdcall CBasePage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// Returns this class's message map (WM_ERASEBKGND).
// 0x004013a0
const AFX_MSGMAP* CBasePage::GetMessageMap() const
{
    return &CBasePage::messageMap;
}

// Sets the bitmap to tile behind the page (NULL for the default background).
// 0x004013b0
void CBasePage::SetBackground(HBITMAP hBitmap)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
    if (hBitmap == NULL) {
        return;
    }

    BITMAP bm;
    if (::GetObject(hBitmap, sizeof(bm), &bm) == 0 || bm.bmWidth <= 0 || bm.bmHeight <= 0)
        return;

    m_hBackground = hBitmap;
    // FIXED (was ORIGINAL BUG): store bmWidth in m_tileWidth and bmHeight in m_tileHeight (they were transposed)
    m_tileWidth = bm.bmWidth;
    m_tileHeight = bm.bmHeight;
}

// Paints the background by tiling the bitmap across the page; FALSE (default erase) when there is none.
// 0x00401410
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
// 0x00401590
void CBasePage::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the page.
// 0x004015a0
void CBasePage::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}
