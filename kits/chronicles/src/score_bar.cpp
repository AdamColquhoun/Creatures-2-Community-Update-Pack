// ChroniclesKit.exe statistics page score bar: shows a score as a row of sprites with the number over it.
// Class declaration: src/stats_controls.h.
// Message map from BEGIN_MESSAGE_MAP(CScoreBar, CWnd) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00408ab0 scalar deleting destructor; library code:
// 0x00408a30 CStatic scalar deleting destructor.
#include <windows.h>
#include "stats_controls.h"
#include "kit.h"

// RE_CLASS(CScoreBar)
// RE_HOOK(CScoreBar, 0x00408a50)
// RE_HOOK(~CScoreBar, 0x00408ad0)
// RE_HOOK(Create, 0x00408b30)
// RE_HOOK(_GetBaseMessageMap, 0x00408c20)
// RE_HOOK(GetMessageMap, 0x00408c30)
// RE_HOOK(SetScore, 0x00408c40)
// RE_HOOK(Render, 0x00408d20)
// RE_HOOK(OnPaint, 0x00408dd0)

const AFX_MSGMAP_ENTRY CScoreBar::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CScoreBar::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CScoreBar::messageMap = {&CScoreBar::_GetBaseMessageMap, &CScoreBar::_messageEntries[0]};

static const int kScoreTextX = 100;

// An empty bar; nothing is drawn until Create.
// 0x00408a50
CScoreBar::CScoreBar()
{
    m_background = NULL;
    m_sprite = NULL;
    m_overflowSprite = NULL;
    m_score = 0;
    // FIXED (was ORIGINAL BUG): initialise m_score and m_textX so score == 0 draws the number at a valid x
    m_textX = kScoreTextX;
}

// Nothing to free (the Dib member cleans up itself).
// 0x00408ad0
CScoreBar::~CScoreBar()
{
}

// Copies the background into the bar's own image and creates the child window; shows the error and fails on a CKitException.
// 0x00408b30
BOOL CScoreBar::Create(Dib* background, Sprite* sprite, Sprite* overflowSprite, const RECT& rect, CWnd* pParentWnd,
                       DWORD dwStyle, UINT nID, CCreateContext* pContext)
{
    if (dwStyle == (DWORD)-1) {
        dwStyle = WS_CHILD | WS_VISIBLE;
    }

    try {
        if (background == NULL || !background->IsValid()) {
            return FALSE;
        }
        m_sprite = sprite;
        m_background = background;
        m_overflowSprite = overflowSprite;
        m_image.CopyFrom(background, TRUE);
    }
    catch (CKitException e) {
        e.Show();
        return FALSE;
    }

    if (!CWnd::Create(NULL, "", dwStyle, rect, pParentWnd, nID, pContext)) {
        return FALSE;
    }

    ModifyStyleEx(0, WS_EX_STATICEDGE);
    SetScore(0);
    return TRUE;
}

// The base message map (CWnd's); also used by CIconLabel through code folding.
// 0x00408c20
const AFX_MSGMAP* __stdcall CScoreBar::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// Returns this class's message map (WM_PAINT only).
// 0x00408c30
const AFX_MSGMAP* CScoreBar::GetMessageMap() const
{
    return &CScoreBar::messageMap;
}

// Sets the score: resizes the window to fit the image if needed, redraws the units and repaints at once.
// 0x00408c40
void CScoreBar::SetScore(int score)
{
    if (m_hWnd == NULL || !m_image.IsValid())
        return;

    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    if (rc.right - rc.left != m_image.info->bmiHeader.biWidth ||
        rc.bottom - rc.top != abs(m_image.info->bmiHeader.biHeight))
    {
        DWORD dwStyle = GetStyle();
        DWORD dwExStyle = GetExStyle();
        rc.right = m_image.info->bmiHeader.biWidth + rc.left;
        rc.bottom = abs(m_image.info->bmiHeader.biHeight) + rc.top;
        ::AdjustWindowRectEx(&rc, dwStyle, FALSE, dwExStyle);
        SetWindowPos(NULL, 0, 0, rc.right - rc.left, rc.bottom - rc.top, SWP_NOMOVE | SWP_NOZORDER);
    }
    m_score = score;
    Render();
    ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

// Redraws the image: background, then one sprite per point, packed closer as the score grows.
// 0x00408d20
void CScoreBar::Render()
{
    const int kMarginX = 4;          // x of the first unit
    const int kMarginY = 3;          // y of every unit
    const int kRightMargin = 8;      // space kept free at the bar's right end
    const int kUnitGap = 2;          // largest gap between two units
    const int kMinStep = 2;          // closer than this, the units are replaced by one unit + the overflow sprite
    const int kOverflowGap = 8;      // x of the overflow sprite, after the unit
    const int kOverflowY = 0x11;

    if (m_background == NULL || !m_background->IsValid() || !m_image.IsValid())
        return;

    m_background->BlitTo(&m_image, 0, 0, 0, 0, -1, -1);
    // FIXED (was ORIGINAL BUG): always set m_textX before early returns (also initialised in constructor)
    m_textX = kScoreTextX;
    int score = m_score;
    // FIXED (was ORIGINAL QUIRK): do not draw unit / overflow sprites for zero or negative scores
    if (score <= 0 || m_sprite == NULL)
        return;

    int unitWidth = m_sprite->width;
    int step = (m_image.info->bmiHeader.biWidth - unitWidth - kRightMargin) / score;
    if (step > unitWidth + kUnitGap)
        step = unitWidth + kUnitGap;

    if (step < kMinStep)
    {
        m_sprite->Draw(&m_image, kMarginX, kMarginY);
        if (m_overflowSprite != NULL)
            m_overflowSprite->Draw(&m_image, m_sprite->width + kOverflowGap, kOverflowY);
    }
    else
    {
        int x = kMarginX;
        for (int i = 0; i < m_score; ++i)
        {
            m_sprite->Draw(&m_image, x, kMarginY);
            x += step;
        }
    }
}

// Paints the image and the score number in white with a black drop shadow.
// 0x00408dd0
void CScoreBar::OnPaint()
{
    CString text;
    CPaintDC dc(this);

    if (m_image.IsValid())
        m_image.Paint(&dc, 0, 0, 0, 0, -1, -1);
    text.Format("%d", m_score);
    dc.SetBkMode(TRANSPARENT);
    dc.SetTextColor(RGB(0, 0, 0));
    dc.TextOut(m_textX + 1, 4, text, text.GetLength());
    dc.SetTextColor(RGB(255, 255, 255));
    dc.TextOut(m_textX, 3, text, text.GetLength());
}
