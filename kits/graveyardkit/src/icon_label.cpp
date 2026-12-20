// GraveyardKit.exe: the icon label control, shared kit code (ported from InjectorKit.exe, whose code came from OwnerKit.exe;
// _GetBaseMessageMap from HealthKit.exe; OwnerKit's code came from BreedersKit.exe / HealthKit.exe / ScienceKit.exe, which took it from
// ChroniclesKit.exe's statistics page). Class declaration: src/icon_label.h.
// Message map from BEGIN_MESSAGE_MAP(CIconLabel, CStatic) (MFC 4.2, _AFXDLL; CStatic has no message map of
// its own, so the base resolves to CWnd::messageMap).
// Compiler-generated, not reconstructed as source: 0x0040a000 scalar deleting destructor.
// _GetBaseMessageMap 0x0040a030 (&CWnd::messageMap) is this unit's row: it lies in icon_label.obj, between the destructor
// 0x0040a020 and GetMessageMap 0x0040a040 (OwnerKit.exe's copy was folded into its CScoreBar's object).
// One class per file: the validation tools attribute every RE_HOOK in a file to its first RE_CLASS.
#include <windows.h>
#include "icon_label.h"

// RE_CLASS(CIconLabel)
// RE_HOOK(CIconLabel, 0x00409fe0)
// RE_HOOK(~CIconLabel, 0x0040a020)
// RE_HOOK(GetMessageMap, 0x0040a040)
// RE_HOOK(OnPaint, 0x0040a050)
// RE_HOOK(_GetBaseMessageMap, 0x0040a030)
// (not paired in GraveyardKit.exe: SetIcon, OwnerKit.exe 0x0040c060)
// (not paired in GraveyardKit.exe: SetIcon, ScienceKit.exe 0x0040ff30)

const AFX_MSGMAP_ENTRY CIconLabel::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CIconLabel::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CIconLabel::messageMap = {&CIconLabel::_GetBaseMessageMap, &CIconLabel::_messageEntries[0]};

// No icon until SetIcon (which GraveyardKit.exe does not link, so the label never shows one).
// 0x00409fe0
CIconLabel::CIconLabel()
{
    m_hIcon = NULL;
}

// Nothing to free (the icon is a shared resource).
// 0x0040a020
CIconLabel::~CIconLabel()
{
    // Body is empty: the vtable store (CIconLabel_vftable, 0x0040d858) and the
    // CStatic::~CStatic call (0x0040a838) are compiler-generated.
}

// MFC message-map boilerplate: base map is CWnd's.
// 0x0040a030
const AFX_MSGMAP* __stdcall CIconLabel::_GetBaseMessageMap()
{
    return &CStatic::messageMap;  // CStatic has no map of its own: this is CWnd::messageMap
}

// MFC message-map boilerplate: returns this class's map.
// 0x0040a040
const AFX_MSGMAP* CIconLabel::GetMessageMap() const
{
    return &CIconLabel::messageMap;
}

// WM_PAINT: draws the optional icon, then the text transparently in the parent window's font.
// 0x0040a050
void CIconLabel::OnPaint()
{
    CPaintDC dc(this);
    CString text;
    RECT rect;
    CFont* oldFont;
    HDC hdc;

    ::GetClientRect(m_hWnd, &rect);

    // ORIGINAL QUIRK: never true in GraveyardKit.exe (nothing sets m_hIcon), so the icon code is dead here.
    if (m_hIcon != NULL)
    {
        if (m_iconAlign == 1)
        {
            hdc = NULL;
            // RECONSTRUCTION NOTE: `&dc != NULL` is MFC's inline GetSafeHdc() (`this == NULL ? NULL : m_hDC`)
            // written out; the test is always true. Same at the second DrawIconEx.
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
