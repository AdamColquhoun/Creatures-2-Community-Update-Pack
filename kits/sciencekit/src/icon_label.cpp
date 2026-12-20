// ScienceKit.exe icon label (shared kit code, first seen in ChroniclesKit.exe's statistics page): a text label with an
// optional icon, used for the captions of the physical and syringe pages. Class declaration: src/icon_label.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x0040fd70 scalar deleting destructor.
// Identical-code folding: CIconLabel::_GetBaseMessageMap is the base-map getter 0x0040bb60 of COrganList
// (src/organ_list.cpp; ChroniclesKit.exe: CScoreBar's). One class per file: the validation tools attribute every
// RE_HOOK in a file to its first RE_CLASS.
#include <windows.h>
#include "icon_label.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x0040fd50)
// RE_HOOK(~CIconLabel, 0x0040fd90)
// RE_HOOK(GetMessageMap, 0x0040fda0)
// RE_HOOK(OnPaint, 0x0040fdb0)
// RE_HOOK(SetIcon, 0x0040ff30)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CIconLabel::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// identical-code folded into 0x0040bb60 (COrganList::_GetBaseMessageMap, the kept copy): no row of its own
const AFX_MSGMAP* __stdcall CIconLabel::_GetBaseMessageMap()
{
    return &CWnd::messageMap;  // CStatic has no message map of its own
}

// No icon.
// 0x0040fd50
CIconLabel::CIconLabel()
{
    m_hIcon = NULL;
}

// Nothing to do.
// 0x0040fd90
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x00417288) and the
    // CStatic::~CStatic call (0x00411de2) are compiler-generated.
}

// MFC message-map plumbing.
// 0x0040fda0
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// WM_PAINT: draws the icon (left or right) and the text in the parent's font on a transparent background.
// 0x0040fdb0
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

// 0x0040ff30 (ScienceKit only): loads icon resource iconId (LoadImage at the resource's own size; the label never
// destroys it), lays it out by the small-icon metrics and places it at the left of the text (align 1) or at its right
void CIconLabel::SetIcon(UINT iconId, int align)
{
    m_iconWidth = ::GetSystemMetrics(SM_CXSMICON);
    m_iconHeight = ::GetSystemMetrics(SM_CYSMICON);
    m_iconAlign = align;
    m_hIcon = (HICON)::LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(iconId), IMAGE_ICON, 0, 0, 0);
}
