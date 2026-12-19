// NeuroscienceKit.exe icon label: a static text with a small icon beside it, used for captions on the brain pages.
// The same code as GraveyardKit.exe / InjectorKit.exe / OwnerKit.exe (BreedersKit.exe, HealthKit.exe and ScienceKit.exe
// took it from ChroniclesKit.exe's statistics page; _GetBaseMessageMap as HealthKit.exe's). Class declaration: src/icon_label.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x00409ec0 scalar deleting destructor.
// _GetBaseMessageMap (&CWnd::messageMap) is folded: its body 0x00408940 lies in CTipWnd's / CMeterWnd's object (between
// CTipWnd::OnMouseMove 0x00408920 and CMeterWnd::OnPaint 0x00408950; the maps 0x0040cf98, 0x0040d418, 0x0040d570,
// 0x0040d6a0 and this class's 0x0040daa8 use it): CTipWnd::_GetBaseMessageMap's row (tip_wnd.cpp); copy without a row below.
// One class per file: the validation tools attribute every RE_HOOK in a file to its first RE_CLASS.
#include <windows.h>
#include "icon_label.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x00409ea0)
// RE_HOOK(~CIconLabel, 0x00409ee0)
// RE_HOOK(GetMessageMap, 0x00409ef0)
// RE_HOOK(OnPaint, 0x00409f00)
// RE_HOOK(SetIcon, 0x0040a080)  // from OwnerKit.exe
// (folded: _GetBaseMessageMap, body 0x00408940 in CTipWnd's / CMeterWnd's object; copy without a row below)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CIconLabel::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// No icon.
// 0x00409ea0
CIconLabel::CIconLabel()
{
    m_hIcon = NULL;
}

// Nothing to do.
// 0x00409ee0
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x0040dae0) and the
    // CStatic::~CStatic call (0x0040a4aa) are compiler-generated.
}

// MFC message-map plumbing.
// 0x00409ef0
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// WM_PAINT: draws the icon (left or right) and the text in the parent's font on a transparent background.
// 0x00409f00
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

// Gives the label a small icon from the program's resources, at the left (align 1) or right of the text.
// 0x0040a080 (OwnerKit.exe's body; ScienceKit's member, linked here too): loads icon resource iconId (LoadImage at the resource's own size; the label never
// destroys it), lays it out by the small-icon metrics and places it at the left of the text (align 1) or at its right
void CIconLabel::SetIcon(UINT iconId, int align)
{
    m_iconWidth = ::GetSystemMetrics(SM_CXSMICON);
    m_iconHeight = ::GetSystemMetrics(SM_CYSMICON);
    m_iconAlign = align;
    m_hIcon = (HICON)::LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(iconId), IMAGE_ICON, 0, 0, 0);
}

// MFC message-map plumbing.
// folded copy (no row here): NeuroscienceKit.exe's body is 0x00408940, in CTipWnd's / CMeterWnd's object (0x00408540..0x00408a30): CTipWnd::_GetBaseMessageMap's row (tip_wnd.cpp);
// the relative's code (GraveyardKit.exe 0x0040a030)
const AFX_MSGMAP* __stdcall CIconLabel::_GetBaseMessageMap()
{
    return &CStatic::messageMap;  // CStatic has no map of its own: this is CWnd::messageMap
}
