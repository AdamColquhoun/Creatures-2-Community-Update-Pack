// EcologyKit.exe line-graph control, used only by the unfinished Growth page (the same code as BreedersKit.exe's and
// ScienceKit.exe's). Class declaration: src/grapher.h.
// Expanded from IMPLEMENT_DYNAMIC(CGrapher, CWnd) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the forwarding overrides are
// ClassWizard's.
// Compiler-generated, not reconstructed as source: 0x00406540 scalar deleting destructor, 0x00407350 PreSubclassWindow and
// 0x00407440 OnDestroy (both a jmp to the CWnd member), 0x00407610 CGdiObject's inline constructor (CBitmap locals),
// 0x00407620 the implicit CPen / CBitmap destructor (inline ~CGdiObject; the unwind funclets' copy), 0x00407670 / 0x00407690
// CFont's scalar deleting destructor / implicit destructor (its vtable 0x0040e3ec is emitted here: m_font is constructed
// inline).
// Identical-code folding (rows by object file): _GetBaseMessageMap 0x004065d0 and OnCaptureChanged
// (0x00407460) lie in this object, so they are CGrapher's rows; CLevelBar's _GetBaseMessageMap and OnTimer share these bodies
// (one `mov eax, [CWnd::messageMap]` / one Default() call: level_bar.cpp keeps its copies without rows).
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "grapher.h"

// RE_CLASS(CGrapher)
// RE_HOOK(_GetBaseClass, 0x00406480)
// RE_HOOK(GetRuntimeClass, 0x00406490)
// RE_HOOK(CGrapher, 0x004064a0)
// RE_HOOK(~CGrapher, 0x00406560)
// RE_HOOK(_GetBaseMessageMap, 0x004065d0)
// RE_HOOK(GetMessageMap, 0x004065e0)
// RE_HOOK(SetTrace, 0x004065f0)
// RE_HOOK(OnPaint, 0x00406600)
// RE_HOOK(Paint, 0x00406660)
// RE_HOOK(DrawCursorLabel, 0x00406a00)
// RE_HOOK(DrawAxes, 0x00406be0)
// RE_HOOK(DrawTrace, 0x004070f0)
// RE_HOOK(DrawGrid, 0x00407200)
// RE_HOOK(OnLButtonDown, 0x00407300)
// RE_HOOK(OnChildNotify, 0x00407330)
// (OnKeyDown: identical-code folded with CLevelBar::OnSize 0x00405420, level_bar.cpp's row)
// RE_HOOK(OnMouseMove, 0x00407360)
// RE_HOOK(Create, 0x004073a0)
// RE_HOOK(OnCreate, 0x004073e0)
// RE_HOOK(PreTranslateMessage, 0x00407450)
// RE_HOOK(OnCaptureChanged, 0x00407460)
// RE_HOOK(HitTest, 0x00407470)
// RE_HOOK(OnLButtonDblClk, 0x004075f0)

enum {
    IDS_GRAPH_MINUTES_SECONDS = 0x18fa,  // "%dmin, %dsecs"
    IDS_GRAPH_SECONDS = 0x18fb,          // "%dsecs"
};

static const int kNoTrace = -1;           // HitTest: no trace near the point
static const int kNoSample = -1;          // GraphTrace::Get: sample not held
static const int kNoCursor = -1;          // m_cursor before the first WM_MOUSEMOVE
static const int kNoSamplePeriod = -1;
static const int kMaxLevel = 255;         // a sample is a level 0..255 (the top of the plot)
static const int kLevelSteps = 256;       // DrawTrace scales by 256, HitTest by 255
static const int kMargin = 4;             // space around the plot, and between the axes and the plot
static const int kTickSize = 3;           // half length of an axis tick and of the cursor cross arms
static const int kLabelGap = 8;           // cursor label: gap between the cross and the name
static const int kHitTolerance = 32;      // cursor label: largest level distance that still finds a trace
static const int kLevelLabelHeight = 20;  // height of the "100% " label's rectangle
static const int kGridColumns = 16;
static const int kGridRows = 8;
static const int kMillisecondsPerSecond = 1000;
static const int kSecondsPerMinute = 60;
static const int kFontPointSize = 90;     // tenths of a point: 9 pt
static const COLORREF kGridColour = RGB(0, 64, 0);
static const char kFontFace[] = "MS Sans Serif";
static const char kLegendSpacer[] = " ";
static const char kTopLevelLabel[] = "100% ";
static const char kBottomLevelLabel[] = "0% ";
static const char kFontError[] = "Couldn't create font for graph";

// ---- class records ---------------------------------------------------------------------------------------------
const CRuntimeClass CGrapher::classCGrapher = {
    "CGrapher", sizeof(CGrapher), 0xFFFF, NULL, &CGrapher::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CGrapher::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CGrapher::OnPaint},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CGrapher::OnLButtonDown},
    {WM_KEYDOWN, 0, 0, 0, 16 /* AfxSig_vwww */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&CGrapher::OnKeyDown},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CGrapher::OnMouseMove},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CGrapher::OnCreate},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CGrapher::OnDestroy},
    {WM_CAPTURECHANGED, 0, 0, 0, 44 /* AfxSig_vW */,
     (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CGrapher::OnCaptureChanged},
    {WM_LBUTTONDBLCLK, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CGrapher::OnLButtonDblClk},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGrapher::messageMap = {&CGrapher::_GetBaseMessageMap, &CGrapher::_messageEntries[0]};

// Message map plumbing (MFC macros written out): base map is CWnd's.
// 0x004065d0 (also CLevelBar's base-map getter: identical-code folding)
const AFX_MSGMAP* __stdcall CGrapher::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// Base class for MFC run-time type information: CWnd.
// 0x00406480
CRuntimeClass* __stdcall CGrapher::_GetBaseClass()
{
    return RUNTIME_CLASS(CWnd);
}

// Returns the class record (MFC run-time type information).
// 0x00406490
CRuntimeClass* CGrapher::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CGrapher);
}

// Constructor: sets the default colours and empties every slot.
// 0x004064a0: green, red, light blue, magenta, yellow and cyan lines in white-labelled black, labels shown
CGrapher::CGrapher()
{
    // FIXED (was ORIGINAL QUIRK): initialise m_range to kMaxPoints instead of leaving it uninitialised
    m_plotRect.SetRectEmpty();
    m_position = 0;
    m_range = kMaxPoints;
    m_samplePeriod = kNoSamplePeriod;
    m_cursor.x = kNoCursor;
    m_cursor.y = kNoCursor;
    m_background = RGB(0, 0, 0);
    m_colours[0] = RGB(0, 255, 0);
    m_colours[1] = RGB(255, 0, 0);
    m_colours[2] = RGB(64, 64, 255);
    m_colours[3] = RGB(255, 0, 255);
    m_colours[4] = RGB(255, 255, 0);
    m_colours[5] = RGB(0, 255, 255);
    m_foreground = RGB(255, 255, 255);
    m_showLabels = TRUE;
    memset(m_traces, 0, sizeof(m_traces));
}

// Destructor.
// 0x00406560
CGrapher::~CGrapher()
{
}

// Returns the control's message map.
// 0x004065e0
const AFX_MSGMAP* CGrapher::GetMessageMap() const
{
    return &CGrapher::messageMap;
}

// Puts a trace in one of the six graph slots (NULL clears it).
// 0x004065f0
void CGrapher::SetTrace(int slot, GraphTrace* trace)
{
    // FIXED (was ORIGINAL BUG): bounds-check slot against [0, kTraceSlots)
    if (slot < 0 || slot >= kTraceSlots)
        return;
    m_traces[slot] = trace;
}

// WM_PAINT: draws the graph.
// 0x00406600
void CGrapher::OnPaint()
{
    CPaintDC dc(this);
    Paint(&dc);
}

// Draws the graph, double-buffered.
// 0x00406660: draws the whole graph into a bitmap the size of the client area, then copies it to pDC. The plotting area
// is the client area less kMargin on every side, less what DrawAxes takes for the labels; it is remembered in m_plotRect
// for HitTest.
void CGrapher::Paint(CDC* pDC)
{
    if (pDC == NULL)
        return;
    CDC memDC;
    CBitmap bitmap;
    CPen axisPen(PS_SOLID, 1, m_foreground);
    CRect rect;
    GetClientRect(&rect);
    if (rect.Width() <= 0 || rect.Height() <= 0)
        return;
    if (!memDC.CreateCompatibleDC(pDC))
        return;
    if (!bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height()))
        return;

    CBitmap* oldBitmap = memDC.SelectObject(&bitmap);
    CFont* oldFont = memDC.SelectObject(&m_font);
    memDC.FillSolidRect(0, 0, rect.Width(), rect.Height(), m_background);
    rect.left += kMargin;
    rect.top += kMargin;
    rect.right -= kMargin;
    rect.bottom -= kMargin;
    CPen* oldPen = memDC.SelectObject(&axisPen);
    DrawAxes(&memDC, &rect);
    DrawGrid(&memDC, &rect);
    for (int slot = 0; slot < kTraceSlots; slot++)
    {
        if (m_traces[slot] != NULL)
        {
            CPen tracePen(PS_SOLID, 1, m_colours[slot]);
            memDC.SelectObject(&tracePen);
            DrawTrace(&memDC, m_traces[slot], &rect);
            memDC.SelectObject(&axisPen);
        }
    }
    m_plotRect = rect;
    DrawCursorLabel(&memDC);

    GetClientRect(&rect);
    pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);
    if (oldFont != NULL)
        memDC.SelectObject(oldFont);
    if (oldPen != NULL)
        memDC.SelectObject(oldPen);
    if (oldBitmap != NULL)
        memDC.SelectObject(oldBitmap);
    memDC.DeleteDC();
    bitmap.DeleteObject();
}

// Labels the trace nearest the mouse.
// 0x00406a00: under the mouse, the nearest trace sample gets a cross in the trace's colour and the trace's name to its
// right
void CGrapher::DrawCursorLabel(CDC* pDC)
{
    if (m_cursor.x == kNoCursor || m_cursor.y == kNoCursor)
        return;
    CPoint point;
    int slot = HitTest(m_cursor.x, m_cursor.y, &point, kHitTolerance);
    if (slot == kNoTrace)
        return;

    CString name;
    name = m_traces[slot]->m_name;
    CSize size = pDC->GetOutputTextExtent(name);
    CPen pen(PS_SOLID, 1, m_colours[slot]);
    CPen* oldPen = pDC->SelectObject(&pen);
    pDC->MoveTo(point.x - kTickSize, point.y - kTickSize);
    pDC->LineTo(point.x + kTickSize, point.y + kTickSize);
    pDC->MoveTo(point.x + kTickSize, point.y - kTickSize);
    pDC->LineTo(point.x - kTickSize, point.y + kTickSize);

    point.x += kLabelGap;
    point.y -= size.cy / 2;
    CRect rect(point, size);
    pDC->SetTextColor(m_foreground);
    pDC->SetBkMode(TRANSPARENT);
    pDC->DrawText(name, name.GetLength(), &rect, DT_LEFT);
    if (oldPen != NULL)
        pDC->SelectObject(oldPen);
}

// Draws the legend, labels and axes.
// 0x00406be0: with labels shown, draws the legend along the top, the level labels at the left, the times of the first
// and last sample shown along the bottom and the axes, taking their room from *rect (the plot gets what is left)
void CGrapher::DrawAxes(CDC* pDC, CRect* rect)
{
    CPen pen(PS_SOLID, 1, m_foreground);
    CFont* oldFont = pDC->SelectObject(&m_font);
    CPen* oldPen = pDC->SelectObject(&pen);
    CSize spacing = pDC->GetOutputTextExtent(kLegendSpacer);
    // FIXED (was ORIGINAL QUIRK): merged the three separate `if (showLabels)` blocks into one
    if (m_showLabels)
    {
        // the trace names, right-aligned from the last slot leftwards, a space apart
        CString name;
        CRect label;
        label.top = rect->top;
        label.right = rect->right;
        label.bottom = rect->top + spacing.cy;
        for (int slot = kTraceSlots - 1; slot >= 0; slot--)
        {
            if (m_traces[slot] != NULL)
            {
                name = m_traces[slot]->m_name;
                CSize size = pDC->GetOutputTextExtent(name);
                label.left = label.right - size.cx;
                pDC->SetTextColor(m_colours[slot]);
                pDC->DrawText(name, name.GetLength(), &label, DT_LEFT);
                label.right = label.left - spacing.cx;
            }
        }
        rect->top += spacing.cy;

        // "100% " at the top left and "0% " one text line above the bottom, right-aligned in the width of "100% "
        CString text;
        pDC->SetTextColor(m_foreground);
        text = kTopLevelLabel;
        CSize levelSize = pDC->GetOutputTextExtent(text);
        CRect top(rect->left, rect->top, rect->left + levelSize.cx, rect->top + kLevelLabelHeight);
        pDC->DrawText(text, text.GetLength(), &top, DT_RIGHT);
        text = kBottomLevelLabel;
        CRect bottom(rect->left, rect->bottom - 2 * levelSize.cy, rect->left + levelSize.cx, rect->bottom - levelSize.cy);
        pDC->DrawText(text, text.GetLength(), &bottom, DT_RIGHT);
        rect->left += levelSize.cx;

        // the time of the oldest sample shown at the bottom left, of the newest at the bottom right
        int seconds = (m_position - m_range) * m_samplePeriod / kMillisecondsPerSecond;
        int minutes = seconds / kSecondsPerMinute;
        seconds %= kSecondsPerMinute;
        // FIXED (was ORIGINAL QUIRK): removed redundant text.Empty() before Format
        if (minutes != 0)
            text.Format(IDS_GRAPH_MINUTES_SECONDS, minutes, seconds);
        else
            text.Format(IDS_GRAPH_SECONDS, seconds);
        CSize timeSize = pDC->GetOutputTextExtent(text);
        CRect start(rect->left, rect->bottom - timeSize.cy, rect->left + timeSize.cx, rect->bottom);
        pDC->DrawText(text, text.GetLength(), &start, DT_LEFT);

        seconds = m_position * m_samplePeriod / kMillisecondsPerSecond;
        minutes = seconds / kSecondsPerMinute;
        seconds %= kSecondsPerMinute;
        if (minutes != 0)
            text.Format(IDS_GRAPH_MINUTES_SECONDS, minutes, seconds);
        else
            text.Format(IDS_GRAPH_SECONDS, seconds);
        timeSize = pDC->GetOutputTextExtent(text);
        CRect end(rect->right - timeSize.cx, rect->bottom - timeSize.cy, rect->right, rect->bottom);
        pDC->DrawText(text, text.GetLength(), &end, DT_LEFT);
        rect->bottom -= timeSize.cy;

        // the level axis down the left edge and the time axis along the bottom, each with a tick at its far end
        int left = rect->left;
        int topAxis = rect->top;
        int right = left + rect->Width() - 1;
        int bottomAxis = topAxis + rect->Height() - 1;
        pDC->MoveTo(left, topAxis);
        pDC->LineTo(left, bottomAxis);
        pDC->LineTo(right, bottomAxis);
        pDC->MoveTo(left - kTickSize, topAxis);
        pDC->LineTo(left + kTickSize, topAxis);
        pDC->MoveTo(right, bottomAxis - kTickSize);
        pDC->LineTo(right, bottomAxis + kTickSize);
        rect->left += kMargin;
        rect->bottom -= kMargin;
    }

    if (oldPen != NULL)
        pDC->SelectObject(oldPen);
    if (oldFont != NULL)
        pDC->SelectObject(oldFont);
}

// Draws one trace as a line.
// 0x004070f0: one polyline through the samples m_position - m_range .. m_position (those the trace still holds), the
// plot's width holding m_range samples; a sample of 255 is the top row, a missing sample (none here) the bottom one.
// At most kMaxPoints points; a single point draws nothing.
void CGrapher::DrawTrace(CDC* pDC, GraphTrace* trace, CRect* rect)
{
    if (trace == NULL || m_range <= 0 || rect->Width() <= 0 || rect->Height() <= 0)
        return;
    int first = m_position - m_range;
    if (first < trace->m_dropped)
        first = trace->m_dropped;
    int last = m_position;
    if (last > trace->m_dropped + trace->m_count - 1)
        last = trace->m_dropped + trace->m_count - 1;

    int count = 0;
    for (int index = first; index <= last; index++)
    {
        if (count >= kMaxPoints)
            break;
        int x = (rect->Width() - 1) * (index - first) / m_range;
        int sample = trace->Get(index);
        if (sample == kNoSample)
            sample = 0;
        m_points[count].x = rect->left + x;
        m_points[count].y = rect->top + rect->Height() * (kMaxLevel - sample) / kLevelSteps;
        count++;
    }
    if (count > 1)
        pDC->Polyline(m_points, count);
}

// Draws the background grid.
// 0x00407200: dark green lines every 16th of the width and every 8th of the height, edges included
void CGrapher::DrawGrid(CDC* pDC, CRect* rect)
{
    CPen pen(PS_SOLID, 1, kGridColour);
    CPen* oldPen = pDC->SelectObject(&pen);
    // FIXED (was ORIGINAL BUG): clamp grid steps to at least 1 so narrow/short plots do not loop forever
    int stepX = rect->Width() / kGridColumns;
    if (stepX < 1)
        stepX = 1;
    for (int x = rect->left; x <= rect->right; x += stepX)
    {
        pDC->MoveTo(x, rect->top);
        pDC->LineTo(x, rect->bottom);
    }
    int stepY = rect->Height() / kGridRows;
    if (stepY < 1)
        stepY = 1;
    for (int y = rect->top; y <= rect->bottom; y += stepY)
    {
        pDC->MoveTo(rect->left, y);
        pDC->LineTo(rect->right, y);
    }
    if (oldPen != NULL)
        pDC->SelectObject(oldPen);
}

// Click: shows or hides the labels and axes.
// 0x00407300
void CGrapher::OnLButtonDown(UINT nFlags, CPoint point)
{
    m_showLabels = !m_showLabels;
    CWnd::OnLButtonDown(nFlags, point);
    RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

// Default child notification handling (ClassWizard stub).
// 0x00407330
BOOL CGrapher::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
    return CWnd::OnChildNotify(message, wParam, lParam, pResult);
}

// Default key handling (ClassWizard stub).
// Identical-code folded: the linker kept one body for this handler and CLevelBar::OnSize (0x00405420, that unit's row)
void CGrapher::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

// Default subclassing (ClassWizard stub).
// Compiler-generated jmp in the binary (0x00407350).
void CGrapher::PreSubclassWindow()
{
    CWnd::PreSubclassWindow();
}

// Mouse moved: redraws so the cursor label follows.
// 0x00407360: the cursor label follows the mouse
void CGrapher::OnMouseMove(UINT nFlags, CPoint point)
{
    m_cursor = point;
    RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    CWnd::OnMouseMove(nFlags, point);
}

// Creates the window with its own plain window class.
// 0x004073a0: a plain window class (no class style, cursor, background brush or icon)
BOOL CGrapher::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
    return CWnd::Create(AfxRegisterWndClass(0), NULL, dwStyle, rect, pParentWnd, nID, pContext);
}

// Creates the 9-point MS Sans Serif label font; -1 aborts the window if that fails.
// 0x004073e0
int CGrapher::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    if (!m_font.CreatePointFont(kFontPointSize, kFontFace))
    {
        AfxMessageBox(kFontError, MB_OK, 0);
        return -1;
    }
    SetFont(&m_font);
    return 0;
}

// Default destruction (ClassWizard stub).
// Compiler-generated jmp in the binary (0x00407440).
void CGrapher::OnDestroy()
{
    CWnd::OnDestroy();
}

// Default message pre-translation (ClassWizard stub).
// 0x00407450
BOOL CGrapher::PreTranslateMessage(MSG* pMsg)
{
    return CWnd::PreTranslateMessage(pMsg);
}

// Finds the trace sample nearest a point in the plot.
// 0x00407470: the trace slot whose sample at the column under (x, y) is nearest in level to y (the higher slot on a
// tie), with *pPoint set to that sample's position in the plot; kNoTrace outside the last painted plot, when no trace
// holds a sample there, or when the nearest is more than `tolerance` levels away (*pPoint unchanged then)
int CGrapher::HitTest(int x, int y, CPoint* pPoint, int tolerance)
{
    int found = kNoTrace;
    int nearest = INT_MAX;
    // FIXED (was ORIGINAL BUG): initialise hit and reject when no sample was found (even if tolerance == INT_MAX)
    CPoint hit = {0, 0};
    if (m_plotRect.IsRectNull() || m_plotRect.Width() <= 0 || m_plotRect.Height() <= 0 || m_range <= 0)
        return found;
    POINT point = {x, y};
    if (!m_plotRect.PtInRect(point))
        return kNoTrace;

    int index = (x - m_plotRect.left) * m_range / m_plotRect.Width() + m_position - m_range;
    int level = (m_plotRect.Height() - y + m_plotRect.top) * kMaxLevel / m_plotRect.Height();
    for (int slot = kTraceSlots - 1; slot >= 0; slot--)
    {
        if (m_traces[slot] == NULL)
            continue;
        int sample = m_traces[slot]->Get(index);
        if (sample == kNoSample)
            continue;
        int distance = abs(level - sample);
        if (distance < nearest)
        {
            nearest = distance;
            hit.x = x;
            found = slot;
            hit.y = m_plotRect.Height() * (kMaxLevel - sample) / kMaxLevel + m_plotRect.top;
        }
    }
    if (found == kNoTrace || nearest > tolerance)
        return kNoTrace;
    if (pPoint != NULL)
        *pPoint = hit;
    return found;
}

// Double-click: beeps.
// 0x004075f0
void CGrapher::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    // FIXED (was ORIGINAL QUIRK): removed 1-second blocking debug Beep on double click
    CWnd::OnLButtonDblClk(nFlags, point);
}

// Default WM_CAPTURECHANGED handling.
// 0x00407460: CWnd's afxwin2.inl WM_CAPTURECHANGED default, one Default() call (also CLevelBar::OnTimer: identical-code
// folding)
void CGrapher::OnCaptureChanged(CWnd* pWnd)
{
    CWnd::OnCaptureChanged(pWnd);
}

