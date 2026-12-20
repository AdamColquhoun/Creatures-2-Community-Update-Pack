// BreedersKit.exe icon label (shared kit code, ported from HealthKit.exe, which took it via ScienceKit.exe from
// ChroniclesKit.exe's statistics page). Class declaration: src/icon_label.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x0040ca10 scalar deleting destructor.
// Identical-code folding: CIconLabel::_GetBaseMessageMap is folded into CLevelBar::_GetBaseMessageMap 0x00407d10 (the
// kept copy sits in level_bar.obj, between ~CLevelBar and CLevelBar::GetMessageMap; icon_label.obj has none: ~CIconLabel
// 0x0040ca30 is directly followed by GetMessageMap 0x0040ca40). The row is CLevelBar's (HealthKit.exe's 0x0040d830 is in
// its icon_label.obj); this is the class's own copy, without a row. Four maps use the getter: CMedicineShelf's
// 0x0040fe68, CLevelBar's 0x00410160, CGrapher's 0x004102d0, CIconLabel's 0x00410710.
// RECONSTRUCTION NOTE: one class per file, because the validation tool (ReAgent) attributes every RE_HOOK in a file to
// its first RE_CLASS.
#include <windows.h>
#include "icon_label.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x0040c9f0)
// RE_HOOK(~CIconLabel, 0x0040ca30)
// RE_HOOK(GetMessageMap, 0x0040ca40)
// RE_HOOK(OnPaint, 0x0040ca50)
// (not paired in HealthKit.exe: SetIcon, ScienceKit.exe 0x0040ff30)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CIconLabel::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// folded into CLevelBar::_GetBaseMessageMap 0x00407d10 (that row's)
const AFX_MSGMAP* __stdcall CIconLabel::_GetBaseMessageMap()
{
    return &CStatic::messageMap;  // CStatic has no map of its own: this is CWnd::messageMap
}

// No icon.
// 0x0040c9f0
CIconLabel::CIconLabel()
{
    m_hIcon = NULL;
}

// Nothing to do.
// 0x0040ca30
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x00410748) and the
    // CStatic::~CStatic call (0x0040ce3c) are compiler-generated.
}

// MFC message-map plumbing.
// 0x0040ca40
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// WM_PAINT: draws the icon (left or right) and the text in the parent's font on a transparent background.
// 0x0040ca50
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

