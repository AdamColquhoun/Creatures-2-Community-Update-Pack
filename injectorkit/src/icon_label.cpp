// InjectorKit.exe icon label (the same code as OwnerKit.exe's, _GetBaseMessageMap as HealthKit.exe's; OwnerKit's came from
// BreedersKit.exe / HealthKit.exe / ScienceKit.exe, which took it from ChroniclesKit.exe's statistics page). Class
// declaration: src/icon_label.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x0040a270 scalar deleting destructor.
// _GetBaseMessageMap 0x0040a2a0 (&CWnd::messageMap) belongs to this unit: it lies in icon_label.obj, between the destructor
// 0x0040a290 and GetMessageMap 0x0040a2b0 (OwnerKit.exe's copy was folded into its CScoreBar's object).
// One class per file: the validation tools attribute every RE_HOOK in a file to its first RE_CLASS.
// In InjectorKit.exe the only label is the Agents page's "Quantity remaining:" text, which never gets an icon.
#include <windows.h>
#include "icon_label.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x0040a250)
// RE_HOOK(~CIconLabel, 0x0040a290)
// RE_HOOK(GetMessageMap, 0x0040a2b0)
// RE_HOOK(OnPaint, 0x0040a2c0)
// RE_HOOK(_GetBaseMessageMap, 0x0040a2a0)  // from HealthKit.exe
// (not paired in InjectorKit.exe: SetIcon, OwnerKit.exe 0x0040c060)
// (not paired in InjectorKit.exe: SetIcon, ScienceKit.exe 0x0040ff30)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CIconLabel::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// A label with no icon.
// 0x0040a250
CIconLabel::CIconLabel()
{
    m_hIcon = NULL;
}

// Nothing to do by hand.
// 0x0040a290
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x0040d480) and the
    // CStatic::~CStatic call (0x0040aa0c) are compiler-generated.
}

// MFC message-map plumbing: the base map is CWnd's.
// 0x0040a2a0
const AFX_MSGMAP* __stdcall CIconLabel::_GetBaseMessageMap()
{
    return &CStatic::messageMap;  // CStatic has no map of its own: this is CWnd::messageMap
}

// MFC message-map plumbing.
// 0x0040a2b0
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// WM_PAINT: draws the icon (if any) at the left or right, then the text in the parent's font on a transparent background.
// 0x0040a2c0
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
            // RECONSTRUCTION NOTE: `&dc != NULL` is always true; it is CDC::GetSafeHdc's inline `this == NULL` test,
            // kept because the original compiler emitted it.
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
        // LOGIC NOTE: oldFont is only read when pOwner is non-NULL, the same condition under which it was set.
        if (oldFont != NULL)
        {
            dc.SelectObject(oldFont);
        }
    }
}
