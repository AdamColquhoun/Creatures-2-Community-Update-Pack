// ObservationKit.exe property-page base class (the same code as in the other kits): a page that tiles the sheet's
// wallpaper behind its controls. Class declaration: src/base_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBasePage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004036f0 scalar deleting destructor.
// GetRuntimeClass (0x00401280) is shared by identical-code folding with the _GetBaseClass of the
// pages derived from CBasePage (they all return &CBasePage::classCBasePage).
#include <windows.h>
#include "base_page.h"

// RE_CLASS(CBasePage)
// RE_HOOK(CreateObject, 0x00403650)
// RE_HOOK(_GetBaseClass, 0x004036b0)
// RE_HOOK(GetRuntimeClass, 0x00401280)
// RE_HOOK(CBasePage, 0x004036c0)
// RE_HOOK(CBasePage, 0x00403710)
// RE_HOOK(~CBasePage, 0x00403750)
// RE_HOOK(DoDataExchange, 0x00403760)
// RE_HOOK(_GetBaseMessageMap, 0x00403770)
// RE_HOOK(GetMessageMap, 0x004018e0)
// RE_HOOK(SetBackground, 0x00403780)
// RE_HOOK(OnEraseBkgnd, 0x004037e0)
// RE_HOOK(BeginModalState, 0x004035a0)
// RE_HOOK(EndModalState, 0x004035b0)

const CRuntimeClass CBasePage::classCBasePage = {
    "CBasePage", sizeof(CBasePage), 0xFFFF, &CBasePage::CreateObject, &CBasePage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBasePage::_messageEntries[] = {
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBasePage::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBasePage::messageMap = {&CBasePage::_GetBaseMessageMap, &CBasePage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00403650
CObject* __stdcall CBasePage::CreateObject()
{
    return new CBasePage;
}

// MFC runtime-class plumbing: the base class is CPropertyPage.
// 0x004036b0
CRuntimeClass* __stdcall CBasePage::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertyPage);
}

// MFC runtime-class plumbing.
// 0x00401280
CRuntimeClass* CBasePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBasePage);
}

// A page with no background yet.
// 0x004036c0
CBasePage::CBasePage()
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// A page for the given dialog template, with no background yet.
// 0x00403710
CBasePage::CBasePage(UINT nIDTemplate, UINT nIDCaption)
    : CPropertyPage(nIDTemplate, nIDCaption)
{
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
}

// Nothing to do: the background bitmap belongs to the sheet.
// 0x00403750
CBasePage::~CBasePage()
{
}

// No dialog data to exchange.
// 0x00403760
void CBasePage::DoDataExchange(CDataExchange* pDX)
{
}

// MFC message-map plumbing: the base map is CPropertyPage's.
// 0x00403770
const AFX_MSGMAP* __stdcall CBasePage::_GetBaseMessageMap()
{
    return &CPropertyPage::messageMap;
}

// MFC message-map plumbing.
// 0x004018e0
const AFX_MSGMAP* CBasePage::GetMessageMap() const
{
    return &CBasePage::messageMap;
}

// Sets the bitmap tiled behind the page (NULL for none).
// 0x00403780
void CBasePage::SetBackground(HBITMAP hBitmap)
{
    BITMAP bm;

    if (hBitmap == NULL) {
        m_tileWidth = 0;
        m_tileHeight = 0;
        m_hBackground = NULL;
    } else {
        if (::GetObject(hBitmap, sizeof(BITMAP), &bm) != 0) {
            m_hBackground = hBitmap;
            // ORIGINAL BUG: width and height are swapped; harmless for a square wallpaper, but a non-square one would be
            // tiled with gaps or overlaps
            m_tileWidth = bm.bmHeight;
            m_tileHeight = bm.bmWidth;
            return;
        }
    }
    return;
}

// WM_ERASEBKGND: tiles the background bitmap over the page; default erase when there is none.
// 0x004037e0
BOOL CBasePage::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (m_hBackground != NULL)
    {
        memDC.Attach(::CreateCompatibleDC(pDC->GetSafeHdc()));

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

        CDC::SelectGdiObject(memDC.m_hDC, pOld->GetSafeHandle());
        return TRUE;
    }
    return FALSE;
}

// Greys the page out while a modal dialog is up.
// 0x004035a0
void CBasePage::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the page after a modal dialog.
// 0x004035b0
void CBasePage::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}
