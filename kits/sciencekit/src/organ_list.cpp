// ScienceKit.exe organ list control of the physical page: draws, scrolls and animates the organ rows.
// Class declaration: src/organ_list.h.
// Expanded from BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class has no IMPLEMENT_DYNAMIC.
// Compiler-generated, not reconstructed as source: 0x0040bac0 the scalar deleting destructor.
// Identical-code folding: OnKeyDown and OnChar are CGrapher::OnKeyDown (0x0040a940), OnKillFocus and OnSetFocus are
// CScienceSheet::OnTimer (0x0040ee80): all four are one Default() call. 0x0040bb60 (_GetBaseMessageMap) is also
// CGrapher's and CIconLabel's base-map getter.
#include <windows.h>
#include "organ_list.h"

// RE_CLASS(COrganList)
// RE_HOOK(COrganList, 0x0040ba10)
// RE_HOOK(~COrganList, 0x0040bae0)
// RE_HOOK(_GetBaseMessageMap, 0x0040bb60)
// RE_HOOK(GetMessageMap, 0x0040bb70)
// RE_HOOK(Create, 0x0040bb80)
// RE_HOOK(OnPaint, 0x0040bbf0)
// RE_HOOK(PreCreateWindow, 0x0040be10)
// RE_HOOK(OnVScroll, 0x0040be30)
// RE_HOOK(OnCreate, 0x0040bf20)
// RE_HOOK(OnTimer, 0x0040c0e0)
// RE_HOOK(SetOrgans, 0x0040c110)
// RE_HOOK(UpdateScrollBar, 0x0040c160)
// RE_HOOK(ScrollTo, 0x0040c1d0)
// RE_HOOK(SetSelection, 0x0040c250)
// RE_HOOK(DrawRow, 0x0040c270)
// RE_HOOK(OnLButtonDown, 0x0040c5a0)
// RE_HOOK(Animate, 0x0040c610)
// RE_HOOK(OnKeyUp, 0x0040c7c0)

static const UINT IDB_ORGAN_LEDS = 0x8a;             // LED images: dark, the flash steps, dead, stopped
static const int kLedSize = 16;
static const int kLedGrow = 8;
static const COLORREF kLedMask = RGB(255, 255, 255);
static const UINT kAnimationTimer = 12;
static const UINT kAnimationPeriod = 100;            // ms
static const int kRowHeight = 20;
static const int kNoSelection = -1;
static const int kNotFlashing = -1;                  // Organ::m_ledFrame
static const int kEndOfFlash = -1;
static const int kScrollToEnd = 50000;               // SB_BOTTOM: more than any list is high (ScrollTo clamps)
static const int kBarMargin = 2;                     // life-force bar: space above and below
static const int kMaxClockRate = 255;
static const int kSlowClockRate = 5;
static const int kHeartOrgan = 9;                    // its LED flashes are the page's heartbeats
static const int kLedDelayDivisor = 8;               // LED pause: (255 - clock rate) / 8 + 7 steps
static const int kLedMinimumDelay = 7;
static const DWORD kListStyle = WS_CHILD | WS_VISIBLE | WS_VSCROLL;
static const UINT kRedraw = RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE;
static const COLORREF kDeadColour = RGB(192, 192, 192);
static const COLORREF kShortTermColour = RGB(0, 255, 0);
static const COLORREF kLongTermColour = RGB(0, 192, 0);
static const COLORREF kLostColour = RGB(128, 128, 128);

// The LED images (between the flash steps 1..4 and 0)
enum { LED_DARK = 0, LED_DEAD = 5, LED_STOPPED = 6 };

// 0x00416a60 (.rdata): the images of one LED flash, brightening and fading
static const int kLedFrames[] = {1, 2, 3, 4, 3, 2, 1, 0, kEndOfFlash};

// 0x0041b70c (.data): an injured organ's row pulses through these, one step per animation step
static const int kInjuredColours = 16;
static COLORREF s_injuredColours[kInjuredColours] = {
    RGB(144, 0, 70), RGB(160, 0, 60), RGB(176, 0, 50), RGB(192, 0, 40), RGB(208, 0, 30), RGB(224, 0, 20),
    RGB(240, 0, 10), RGB(255, 0, 0), RGB(240, 0, 10), RGB(224, 0, 20), RGB(208, 0, 30), RGB(192, 0, 40),
    RGB(176, 0, 50), RGB(160, 0, 60), RGB(144, 0, 70), RGB(128, 0, 80)};

// ---- message map ------------------------------------------------------------------------------------------------
const AFX_MSGMAP_ENTRY COrganList::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&COrganList::OnPaint},
    {WM_VSCROLL, 0, 0, 0, 29 /* AfxSig_vwwW */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&COrganList::OnVScroll},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&COrganList::OnCreate},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&COrganList::OnTimer},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&COrganList::OnLButtonDown},
    {WM_KEYDOWN, 0, 0, 0, 16 /* AfxSig_vwww */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&COrganList::OnKeyDown},
    {WM_KILLFOCUS, 0, 0, 0, 23 /* AfxSig_vW */, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&COrganList::OnKillFocus},
    {WM_SETFOCUS, 0, 0, 0, 23 /* AfxSig_vW */, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&COrganList::OnSetFocus},
    {WM_KEYUP, 0, 0, 0, 16 /* AfxSig_vwww */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&COrganList::OnKeyUp},
    {WM_CHAR, 0, 0, 0, 16 /* AfxSig_vwww */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&COrganList::OnChar},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP COrganList::messageMap = {&COrganList::_GetBaseMessageMap, &COrganList::_messageEntries[0]};

// An empty list with default column widths and no selection.
// 0x0040ba10
COrganList::COrganList()
{
    // FIXED (was ORIGINAL QUIRK): initialise m_scrollPos to 0
    m_scrollPos = 0;
    m_rowHeight = kRowHeight;
    m_paused = FALSE;
    m_timerId = 0;
    m_tick = 0;
    m_organs = NULL;
    m_selected = kNoSelection;
    // ORIGINAL QUIRK: default columns 4 pixels apart, always replaced by Create's (which leaves no gaps)
    m_columnWidth[COLUMN_NAME] = 120;
    m_columnWidth[COLUMN_COST] = 20;
    m_columnWidth[COLUMN_CLOCK] = 40;
    m_columnWidth[COLUMN_LIFE_FORCE] = 80;
    m_columnX[COLUMN_NAME] = 0;
    m_columnX[COLUMN_COST] = 124;
    m_columnX[COLUMN_CLOCK] = 148;
    m_columnX[COLUMN_LIFE_FORCE] = 192;
}

// Nothing to do: the members clean themselves up.
// 0x0040bae0
COrganList::~COrganList()
{
    // Intentionally empty: the compiler destroys m_bitmap and m_images, then the CWnd base.
}

// MFC message-map plumbing: the base map is CWnd's.
// 0x0040bb60
const AFX_MSGMAP* __stdcall COrganList::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// MFC message-map plumbing.
// 0x0040bb70
const AFX_MSGMAP* COrganList::GetMessageMap() const
{
    return &COrganList::messageMap;
}

// Lays the four columns out side by side from the page's widths and creates the window.
// 0x0040bb80
BOOL COrganList::Create(const RECT& rect, CWnd* pParentWnd, int nameWidth, int costWidth, int clockWidth,
                        int lifeForceWidth)
{
    m_columnWidth[COLUMN_NAME] = nameWidth;
    m_columnWidth[COLUMN_COST] = costWidth;
    m_columnWidth[COLUMN_CLOCK] = clockWidth;
    m_columnWidth[COLUMN_LIFE_FORCE] = lifeForceWidth;
    m_columnX[COLUMN_NAME] = 0;
    m_columnX[COLUMN_COST] = nameWidth;
    m_columnX[COLUMN_CLOCK] = nameWidth + costWidth;
    m_columnX[COLUMN_LIFE_FORCE] = nameWidth + costWidth + clockWidth;
    return CWnd::Create(NULL, "", kListStyle, rect, pParentWnd, 0, NULL);
}

// WM_PAINT: draws the visible organ rows.
// 0x0040bbf0: the visible rows are drawn into m_bitmap, the window colour below the last one, then copied to the screen
void COrganList::OnPaint()
{
    CDC memDC;
    CPaintDC dc(this);
    CRect client;
    GetClientRect(&client);
    if (m_organs == NULL || m_rowHeight <= 0)
    {
        dc.FillSolidRect(&client, GetSysColor(COLOR_WINDOW));
        return;
    }
    if (!memDC.CreateCompatibleDC(&dc))
        return;

    CBitmap* oldBitmap = memDC.SelectObject(&m_bitmap);
    CFont* oldFont = NULL;
    CWnd* parent = GetParent();
    if (parent != NULL)
        oldFont = memDC.SelectObject(parent->GetFont());

    int first = m_scrollPos / m_rowHeight;
    int last = (m_scrollPos + client.Height() + m_rowHeight - 1) / m_rowHeight;
    if (first < 0)
        first = 0;
    if (last > m_organs->m_count - 1)
        last = m_organs->m_count - 1;
    for (int row = first; row <= last; row++)
        DrawRow(&memDC, row);

    int end = (last + 1) * m_rowHeight - m_scrollPos;
    if (end < client.Height())
        memDC.FillSolidRect(0, end, client.Width(), client.Height() - end, GetSysColor(COLOR_WINDOW));

    dc.BitBlt(client.left, client.top, client.Width(), client.Height(), &memDC, 0, 0, SRCCOPY);
    if (oldFont != NULL)
        memDC.SelectObject(oldFont);
    if (oldBitmap != NULL)
        memDC.SelectObject(oldBitmap);
}

// Adds a thin sunken border.
// 0x0040be10: a sunken edge
BOOL COrganList::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.dwExStyle |= WS_EX_STATICEDGE;
    return CWnd::PreCreateWindow(cs);
}

// WM_VSCROLL: scrolls the list.
// 0x0040be30: a line is a row, a page the client height less a row
void COrganList::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    CRect client;
    GetClientRect(&client);
    switch (nSBCode)
    {
    case SB_LINEUP:
        ScrollTo(m_scrollPos - m_rowHeight);
        break;
    case SB_LINEDOWN:
        ScrollTo(m_scrollPos + m_rowHeight);
        break;
    case SB_PAGEUP:
        ScrollTo(m_scrollPos - (client.Height() - m_rowHeight));
        break;
    case SB_PAGEDOWN:
        ScrollTo(m_scrollPos + client.Height() - m_rowHeight);
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        ScrollTo((int)nPos);
        break;
    case SB_TOP:
        ScrollTo(0);
        break;
    case SB_BOTTOM:
        ScrollTo(kScrollToEnd);
        break;
    }
    CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

// WM_CREATE: sets up drawing and starts the LED animation.
// 0x0040bf20: the paint buffer, the LED images and the animation timer
int COrganList::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    CBitmap leds;
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    CRect client;
    GetClientRect(&client);
    CDC* dc = GetDC();
    if (dc == NULL)
        return -1;
    m_bitmap.CreateCompatibleBitmap(dc, client.Width(), client.Height());
    ReleaseDC(dc);
    if (m_bitmap.GetSafeHandle() == NULL)
        return -1;

    if (!m_images.Create(kLedSize, kLedSize, ILC_COLOR24 | ILC_MASK, 0, kLedGrow) || !leds.LoadBitmap(IDB_ORGAN_LEDS))
        return -1;
    m_images.Add(&leds, kLedMask);
    ScrollTo(0);
    m_timerId = SetTimer(kAnimationTimer, kAnimationPeriod, NULL);
    return 0;
}

// WM_TIMER: one animation step, unless the game is paused or there are no organs.
// 0x0040c0e0
void COrganList::OnTimer(UINT nIDEvent)
{
    if (!m_paused && nIDEvent == m_timerId && m_organs != NULL)
        Animate();
    CWnd::OnTimer(nIDEvent);
}

// Shows another creature's organs and scrolls to the top.
// 0x0040c110: every LED off and waiting to flash at the next step
void COrganList::SetOrgans(OrganTable* organs)
{
    m_organs = organs;
    if (organs != NULL)
    {
        for (int row = 0; row < m_organs->m_count; row++)
        {
            Organ& organ = m_organs->m_organs[row];
            organ.m_ledFrame = kNotFlashing;
            organ.m_ledDelay = 0;
            organ.m_slowClock = FALSE;
        }
    }
    ScrollTo(0);
}

// Updates the scroll bar to the list's height and position.
// 0x0040c160: the scroll bar spans every row, a page is the client height
void COrganList::UpdateScrollBar()
{
    if (m_organs == NULL)
        return;
    CRect client;
    GetClientRect(&client);
    SCROLLINFO info;
    info.cbSize = sizeof(info);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    info.nMin = 0;
    info.nMax = m_organs->m_count > 0 ? m_rowHeight * m_organs->m_count - 1 : 0;
    info.nPage = client.Height();
    info.nPos = m_scrollPos;
    SetScrollInfo(SB_VERT, &info, TRUE);
}

// Scrolls to a pixel position and repaints.
// 0x0040c1d0: no further than the last row at the bottom, no further up than the first
void COrganList::ScrollTo(int position)
{
    if (m_organs != NULL)
    {
        CRect client;
        GetClientRect(&client);
        int total = m_rowHeight * m_organs->m_count;
        if (position + client.Height() > total)
            position = total - client.Height();
        if (position < 0)
            position = 0;
        m_scrollPos = position;
    }
    else
    {
        m_scrollPos = 0;
    }
    RedrawWindow(NULL, NULL, kRedraw);
    UpdateScrollBar();
}

// Highlights a row (kNoSelection for none) and repaints.
// 0x0040c250
void COrganList::SetSelection(int row)
{
    m_selected = row;
    RedrawWindow(NULL, NULL, kRedraw);
}

// Draws one organ's row into the paint buffer.
// 0x0040c270: one row: name, energy cost, LED and clock rate, life-force bar
void COrganList::DrawRow(CDC* pDC, int row)
{
    CString text;
    CRect client;
    GetClientRect(&client);
    Organ* organ = &m_organs->m_organs[row];
    int state = organ->GetState();
    int y = m_rowHeight * row - m_scrollPos;

    COLORREF background = GetSysColor(row == m_selected ? COLOR_HIGHLIGHT : COLOR_WINDOW);
    if (state == ORGAN_INJURED)
        background = s_injuredColours[(UINT)m_tick % kInjuredColours];
    else if (state == ORGAN_DEAD)
        background = kDeadColour;
    pDC->FillSolidRect(0, y, client.Width(), m_rowHeight, background);
    pDC->SetTextColor(GetSysColor(row == m_selected ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
    pDC->SetBkMode(TRANSPARENT);

    organ->GetName(text);
    pDC->TextOut(m_columnX[COLUMN_NAME], y, text);
    text.Format("%d", organ->m_energyCost);
    pDC->TextOut(m_columnX[COLUMN_COST], y, text);

    int x = m_columnX[COLUMN_CLOCK];
    int led;
    int maxLedFrame = (int)(sizeof(kLedFrames) / sizeof(kLedFrames[0]));
    if (organ->m_ledFrame >= 0 && organ->m_ledFrame < maxLedFrame && kLedFrames[organ->m_ledFrame] != kEndOfFlash)
        led = kLedFrames[organ->m_ledFrame];
    else if (state == ORGAN_DEAD)
        led = LED_DEAD;
    else if (state == ORGAN_STOPPED)
        led = LED_STOPPED;
    else
        led = LED_DARK;
    POINT ledPosition = {x, y};
    m_images.Draw(pDC, led, ledPosition, ILD_NORMAL);
    if (state == ORGAN_DEAD || state == ORGAN_STOPPED)
        text.Format("0%%");
    else
        text.Format("%d%%", organ->m_clockRate * 100 / kMaxClockRate);
    pDC->TextOut(x + kLedSize, y, text);

    // the bar is the initial life force; the short-term part is never longer than the long-term one, and both show
    // at least a pixel unless the organ is dead
    int width = m_columnWidth[COLUMN_LIFE_FORCE];
    x = m_columnX[COLUMN_LIFE_FORCE];
    int initial = (int)organ->m_initialLifeForce;
    int shortTerm;
    int longTerm;
    if (initial != 0)
    {
        shortTerm = (int)organ->m_shortTermLifeForce * width / initial;
        longTerm = (int)organ->m_longTermLifeForce * width / initial;
        if (shortTerm > longTerm)
            shortTerm = longTerm;
    }
    else
    {
        shortTerm = 1;
        longTerm = 1;
    }
    if (state != ORGAN_DEAD)
    {
        if (shortTerm < 1)
            shortTerm = 1;
        if (longTerm < 1)
            longTerm = 1;
    }
    if (shortTerm < 0)
        shortTerm = 0;
    else if (shortTerm > width)
        shortTerm = width;
    if (longTerm < shortTerm)
        longTerm = shortTerm;
    else if (longTerm > width)
        longTerm = width;
    y += kBarMargin;
    int height = m_rowHeight - 2 * kBarMargin;
    pDC->FillSolidRect(x, y, shortTerm, height, kShortTermColour);
    pDC->FillSolidRect(x + shortTerm, y, longTerm - shortTerm, height, kLongTermColour);
    pDC->FillSolidRect(x + longTerm, y, width - longTerm, height, kLostColour);
}

// WM_LBUTTONDOWN: selects an organ.
// 0x0040c5a0: selects the row under the mouse (none below the last) and tells the parent
void COrganList::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (m_organs != NULL)
    {
        SetFocus();
        int row = (m_scrollPos + point.y) / m_rowHeight;
        SetSelection(row >= 0 && row < m_organs->m_count ? row : kNoSelection);
        CWnd* parent = GetParent();
        if (parent != NULL)
            parent->PostMessage(WM_ORGAN_SELECTED);
    }
    CWnd::OnLButtonDown(nFlags, point);
}

// One LED animation step for every organ.
// 0x0040c610: every LED steps through its flash; a working organ's LED flashes again once its pause (longer for a
// slower clock) has run out, the heart's as a heartbeat to the parent
void COrganList::Animate()
{
    if (m_organs == NULL)
        return;
    m_tick++;
    for (int row = 0; row < m_organs->m_count; row++)
    {
        Organ* organ = &m_organs->m_organs[row];
        if (organ->m_ledFrame != kNotFlashing)
        {
            organ->m_ledFrame++;
            if (kLedFrames[organ->m_ledFrame] == kEndOfFlash)
                organ->m_ledFrame = kNotFlashing;
        }
        if (--organ->m_ledDelay < 0 && organ->GetState() != ORGAN_STOPPED && organ->GetState() != ORGAN_DEAD)
        {
            organ->m_ledFrame = 0;
            organ->m_ledDelay = (kMaxClockRate - organ->m_clockRate) / kLedDelayDivisor + kLedMinimumDelay;
            if (organ->m_type == kHeartOrgan)
            {
                CWnd* parent = GetParent();
                if (parent != NULL)
                    parent->PostMessage(WM_HEARTBEAT);
            }
        }

        int top = m_rowHeight * row - m_scrollPos;
        if (organ->m_ledFrame != kNotFlashing)
        {
            CRect led(m_columnX[COLUMN_CLOCK], top, m_columnX[COLUMN_CLOCK] + m_columnWidth[COLUMN_CLOCK],
                      top + m_rowHeight);
            InvalidateRect(&led, FALSE);
        }
        CRect line;
        GetClientRect(&line);
        line.top = top;
        line.bottom = top + m_rowHeight;
        // ORIGINAL QUIRK: the whole row is invalidated at every step whatever the clock rate; m_slowClock is never read
        organ->m_slowClock = organ->m_clockRate < kSlowClockRate;
        InvalidateRect(&line, FALSE);
    }
    UpdateWindow();
}

// WM_KEYUP: keyboard scrolling.
// 0x0040c7c0: the up and down keys scroll by a row
void COrganList::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    if (nChar == VK_UP)
        ScrollTo(m_scrollPos - m_rowHeight);
    else if (nChar == VK_DOWN)
        ScrollTo(m_scrollPos + m_rowHeight);
    CWnd::OnKeyUp(nChar, nRepCnt, nFlags);
}

// folded into 0x0040a940 in the binary (CGrapher::OnKeyDown, the same single Default() call)
void COrganList::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

// folded into 0x0040a940 in the binary
void COrganList::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CWnd::OnChar(nChar, nRepCnt, nFlags);
}

// folded into 0x0040ee80 in the binary (CScienceSheet::OnTimer, the same single Default() call)
void COrganList::OnKillFocus(CWnd* pNewWnd)
{
    CWnd::OnKillFocus(pNewWnd);
}

// folded into 0x0040ee80 in the binary
void COrganList::OnSetFocus(CWnd* pOldWnd)
{
    CWnd::OnSetFocus(pOldWnd);
}
