// NeuroscienceKit.exe meter window (the same code as HealthKit.exe's): dead code, see src/meter_wnd.h. Expanded from
// BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class has no IMPLEMENT_DYNAMIC.
// Identical-code folding: CMeterWnd::_GetBaseMessageMap is the &CWnd::messageMap getter 0x00408940 (CTipWnd's row).
// Dead here too: map 0x0040d6a0 (one entry, WM_PAINT -> 0x00408950) has no getter and no vtable.
#include <windows.h>
#include "meter_wnd.h"

// RE_CLASS(CMeterWnd)
// RE_HOOK(OnPaint, 0x00408950)

static const COLORREF kEnabledFill = RGB(64, 64, 255);
static const COLORREF kEnabledEmpty = RGB(255, 255, 255);
static const COLORREF kDisabledFill = RGB(0, 0, 200);
static const COLORREF kDisabledEmpty = RGB(220, 220, 220);

// ---- message map ------------------------------------------------------------------------------------------------
static const AFX_MSGMAP* __stdcall CMeterWnd_GetBaseMessageMap()  // folded into CIconLabel::_GetBaseMessageMap
{
    return &CWnd::messageMap;
}

const AFX_MSGMAP_ENTRY CMeterWnd::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CMeterWnd::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CMeterWnd::messageMap = {&CMeterWnd_GetBaseMessageMap, &CMeterWnd::_messageEntries[0]};

// MFC message-map plumbing; not in the program (discarded with the class's unreferenced vtable).
const AFX_MSGMAP* CMeterWnd::GetMessageMap() const
{
    return &CMeterWnd::messageMap;
}

// WM_PAINT: fills the bar in proportion to the value.
// 0x00408950
void CMeterWnd::OnPaint()
{
    CPaintDC dc(this);
    COLORREF fill, empty;
    if (m_enabled) {
        fill = kEnabledFill;
        empty = kEnabledEmpty;
    } else {
        fill = kDisabledFill;
        empty = kDisabledEmpty;
    }
    CRect rect;
    GetClientRect(&rect);
    // FIXED (was ORIGINAL BUG): guard against division by zero when m_max == m_min and clamp filled width
    int range = m_max - m_min;
    int filled = range != 0 ? (m_value - m_min) * rect.Width() / range : 0;
    if (filled < 0)
        filled = 0;
    else if (filled > rect.Width())
        filled = rect.Width();
    dc.FillSolidRect(rect.left, rect.top, filled, rect.Height(), fill);
    dc.FillSolidRect(rect.left + filled, rect.top, rect.Width() - filled, rect.Height(), empty);
}
