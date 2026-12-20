// OwnerKit.exe icon label (shared kit code, as in HealthKit.exe and ScienceKit.exe, which took it from ChroniclesKit.exe's
// statistics page): a static text with an icon before or after it. Class declaration: src/icon_label.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x0040bea0 scalar deleting destructor.
// Identical-code folding: CIconLabel::_GetBaseMessageMap is folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (the
// kept copy sits in score_bar.obj, right before CScoreBar::OnPaint 0x0040c0c0; icon_label.obj has none:
// ~CIconLabel 0x0040bec0 is directly followed by GetMessageMap 0x0040bed0; the port's comment named BreedersKit's
// CLevelBar, which OwnerKit.exe does not link). This is the class's own copy, without a row. Four maps use the getter:
// CNameEdit's 0x0040fef8, the photo page film strip's 0x00410920, CIconLabel's 0x00410bf8, CScoreBar's 0x00410cf0.
// RECONSTRUCTION NOTE: one class per file, because the validation tool attributes every RE_HOOK in a file to its first
// RE_CLASS.
#include <windows.h>
#include "icon_label.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x0040be80)
// RE_HOOK(~CIconLabel, 0x0040bec0)
// RE_HOOK(GetMessageMap, 0x0040bed0)
// RE_HOOK(OnPaint, 0x0040bee0)
// RE_HOOK(SetIcon, 0x0040c060)  // from ScienceKit.exe
// (not paired in OwnerKit.exe: SetIcon, ScienceKit.exe 0x0040ff30)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CIconLabel::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// folded into CScoreBar::_GetBaseMessageMap 0x0040c0b0 (that row's)
const AFX_MSGMAP* __stdcall CIconLabel::_GetBaseMessageMap()
{
    return &CStatic::messageMap;  // CStatic has no map of its own: this is CWnd::messageMap
}

// No icon.
// 0x0040be80
CIconLabel::CIconLabel()
{
    m_hIcon = NULL;
}

// Nothing to do.
// 0x0040bec0
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x00410c30) and the
    // CStatic::~CStatic call (0x0040c7a4) are compiler-generated.
}

// MFC message-map plumbing.
// 0x0040bed0
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// WM_PAINT: draws the icon (left or right) and the text in the parent's font on a transparent background.
// 0x0040bee0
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
        if (m_iconAlign == 1)  // icon before the text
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

// Sets the label's icon and which side of the text it goes.
// 0x0040c060 (ScienceKit only): loads icon resource iconId (LoadImage at the resource's own size; the label never
// destroys it), lays it out by the small-icon metrics and places it at the left of the text (align 1) or at its right
void CIconLabel::SetIcon(UINT iconId, int align)
{
    m_iconWidth = ::GetSystemMetrics(SM_CXSMICON);
    m_iconHeight = ::GetSystemMetrics(SM_CYSMICON);
    m_iconAlign = align;
    m_hIcon = (HICON)::LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(iconId), IMAGE_ICON, 0, 0, 0);
}

