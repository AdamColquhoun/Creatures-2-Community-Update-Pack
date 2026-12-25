// OwnerKit.exe score bar (ChroniclesKit.exe's CScoreBar, see src/score_bar.h): dead code kept by the linker.
// Class declaration: src/score_bar.h. Message map from BEGIN_MESSAGE_MAP(CScoreBar, CWnd) (MFC 4.2, _AFXDLL).
// Only the members OwnerKit.exe still contains are written here: the linker discarded the rest of the unit (nothing in
// OwnerKit.exe creates a score bar).
#include <windows.h>
#include "score_bar.h"

// RE_CLASS(CScoreBar)
// RE_HOOK(_GetBaseMessageMap, 0x0040c0b0)
// RE_HOOK(OnPaint, 0x0040c0c0)

static const COLORREF kShadowColour = RGB(0, 0, 0);
static const COLORREF kTextColour = RGB(255, 255, 255);
static const int kTextY = 3;  // the shadow is drawn at kTextY + 1

const AFX_MSGMAP_ENTRY CScoreBar::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CScoreBar::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CScoreBar::messageMap = {&CScoreBar::_GetBaseMessageMap, &CScoreBar::_messageEntries[0]};

// MFC message-map plumbing: the base map is CWnd's (shared with three other classes by identical-code folding).
// 0x0040c0b0
const AFX_MSGMAP* __stdcall CScoreBar::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// WM_PAINT: draws the bar and its number with a drop shadow.
// 0x0040c0c0: the bar picture, then the score in white over a black shadow
void CScoreBar::OnPaint()
{
    CString text;
    CPaintDC dc(this);

    if (m_image.IsValid())
        m_image.Paint(&dc, 0, 0, 0, 0, -1, -1);
    text.Format("%d", m_score);
    dc.SetBkMode(TRANSPARENT);
    dc.SetTextColor(kShadowColour);
    dc.TextOut(m_textX + 1, kTextY + 1, text, text.GetLength());
    dc.SetTextColor(kTextColour);
    dc.TextOut(m_textX, kTextY, text, text.GetLength());
}
