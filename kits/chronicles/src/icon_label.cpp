// ChroniclesKit.exe statistics page icon label: a static text control with an optional icon beside the text.
// Class declaration: src/stats_controls.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x00407d10 scalar deleting destructor.
// Identical-code folding: CIconLabel::_GetBaseMessageMap is CScoreBar::_GetBaseMessageMap (0x00408c20, in
// src/score_bar.cpp). One class per file: the validation tools attribute every RE_HOOK in a file to its first RE_CLASS.
#include <windows.h>
#include "stats_controls.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x00407cf0)
// RE_HOOK(~CIconLabel, 0x00407d30)
// RE_HOOK(GetMessageMap, 0x00407d40)
// RE_HOOK(OnPaint, 0x00407d50)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CScoreBar::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// A label with no icon.
// 0x00407cf0
CIconLabel::CIconLabel()
{
    m_iconAlign = 0;
    m_hIcon = NULL;
    m_iconWidth = 0;
    m_value4c = 0;
}

// Nothing to free.
// 0x00407d30
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x0040c400) and the
    // CStatic::~CStatic call (0x004094d2) are compiler-generated.
}

// Returns this class's message map (WM_PAINT only).
// 0x00407d40
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// Draws the icon at the left or right, then the window text in the parent's font on a transparent background.
// 0x00407d50
void CIconLabel::OnPaint()
{
    const int kIconGap = 2;  // pixels between a left-aligned icon and the text
    CPaintDC dc(this);
    CString text;
    RECT rect;
    CFont* oldFont = NULL;

    ::GetClientRect(m_hWnd, &rect);

    if (m_hIcon != NULL)
    {
        if (m_iconAlign == 1)
        {
            ::DrawIconEx(dc.GetSafeHdc(), rect.left, rect.top, m_hIcon, 0, 0, 0, NULL, DI_NORMAL);
            rect.left += m_iconWidth + kIconGap;
        }
        else
        {
            ::DrawIconEx(dc.GetSafeHdc(), rect.right - m_iconWidth, rect.top, m_hIcon, 0, 0, 0, NULL, DI_NORMAL);
            rect.right -= m_iconWidth;
        }
    }

    GetWindowText(text);

    // the text is drawn in the parent's font
    CWnd* pOwner = GetParentOwner();
    if (pOwner != NULL)
    {
        HGDIOBJ hFont = (HGDIOBJ)::SendMessageA(pOwner->m_hWnd, WM_GETFONT, 0, 0);
        oldFont = dc.SelectObject((CFont*)CGdiObject::FromHandle(hFont));
    }

    dc.SetBkMode(TRANSPARENT);
    dc.DrawText(text, text.GetLength(), &rect, 0);

    // LOGIC NOTE: oldFont is only set when pOwner is non-NULL, and the && checks pOwner first, so it is
    // never read uninitialised (the compiler's warning is a false alarm).
    if (pOwner != NULL && oldFont != NULL)
        dc.SelectObject(oldFont);
}
