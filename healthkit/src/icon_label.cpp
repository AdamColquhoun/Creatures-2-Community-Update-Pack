// HealthKit.exe icon label (shared kit code, as in ScienceKit.exe and ChroniclesKit.exe's statistics page): a static
// text with an icon, used for the drives page's labels. Class declaration: src/icon_label.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x0040d800 scalar deleting destructor.
// Identical-code folding: CIconLabel::_GetBaseMessageMap 0x0040d830 is also the base-map getter of five other message
// maps (0x00410b18, 0x00410b68, 0x00410eb0, 0x00411948, 0x00411a78: the CWnd / CStatic controls of the pages); the kept
// copy sits in this unit, between the destructor and GetMessageMap (ScienceKit.exe: COrganList's, ChroniclesKit.exe:
// CScoreBar's).
// RECONSTRUCTION NOTE: one class per file, because the validation tool attributes every RE_HOOK in a file to its
// first RE_CLASS.
#include <windows.h>
#include "icon_label.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x0040d7e0)
// RE_HOOK(~CIconLabel, 0x0040d820)
// RE_HOOK(_GetBaseMessageMap, 0x0040d830)
// RE_HOOK(GetMessageMap, 0x0040d840)
// RE_HOOK(OnPaint, 0x0040d850)
// (not paired in HealthKit.exe: SetIcon, ScienceKit.exe 0x0040ff30)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CIconLabel::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// No icon.
// 0x0040d7e0
CIconLabel::CIconLabel()
{
    m_hIcon = NULL;
}

// Nothing to do.
// 0x0040d820
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x00411cc0) and the
    // CStatic::~CStatic call (0x0040de2e) are compiler-generated.
}

// MFC message-map plumbing: the base map is CStatic's (that is, CWnd's).
// 0x0040d830
const AFX_MSGMAP* __stdcall CIconLabel::_GetBaseMessageMap()
{
    return &CStatic::messageMap;  // CStatic has no map of its own: this is CWnd::messageMap
}

// MFC message-map plumbing.
// 0x0040d840
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// WM_PAINT: draws the icon (left or right) and the text in the parent's font on a transparent background.
// 0x0040d850
void CIconLabel::OnPaint()
{
    CPaintDC dc(this);
    CString text;
    RECT rect;
    CFont* oldFont;
    HDC hdc;

    ::GetClientRect(m_hWnd, &rect);

    if (m_hIcon != NULL)
    {
        if (m_iconAlign == 1)
        {
            // RECONSTRUCTION NOTE: `&dc != NULL` is the inlined CDC::GetSafeHdc's `this != NULL` test, kept for the
            // original code shape; it is always true here
            hdc = NULL;
            if (&dc != NULL)
                hdc = dc.m_hDC;
            ::DrawIconEx(hdc, rect.left, rect.top, m_hIcon, 0, 0, 0, NULL, DI_NORMAL);
            rect.left = rect.left + 2 + m_iconWidth;
        }
        else
        {
            hdc = NULL;
            if (&dc != NULL)
                hdc = dc.m_hDC;
            ::DrawIconEx(hdc, rect.right - m_iconWidth, rect.top, m_hIcon, 0, 0, 0, NULL, DI_NORMAL);
            rect.right = rect.right - m_iconWidth;
        }
    }

    GetWindowText(text);

    CWnd* pOwner = GetParentOwner();
    if (pOwner != NULL)
    {
        HGDIOBJ hFont = (HGDIOBJ)::SendMessageA(pOwner->m_hWnd, WM_GETFONT, 0, 0);
        oldFont = dc.SelectObject((CFont*)CGdiObject::FromHandle(hFont));
    }

    dc.SetBkMode(TRANSPARENT);
    dc.DrawText(text, text.GetLength(), &rect, 0);

    if (pOwner != NULL)
    {
        if (oldFont != NULL)
        {
            dc.SelectObject(oldFont);
        }
    }
}

