// Creatures2.exe status bar panes: CPane. Class declarations: src/status_pane.h.
//
// A CPane draws one status bar pane: a block of colour and, on top of it, a row of CPaneItems (src/pane_item.cpp).
// The game builds temporary CPanes (see CMainFrame::OnCreate in src/main_frame.cpp and CEventStatusBar::UpdatePanes)
// and hands them to CBetterStatusBar::SetPane, which keeps a copy. Later calls on the stored copy start and stop
// animations or change texts and frames (the date, weather and health panes).
//
// IMPLEMENT_SERIAL(CPane, CObject, 1) is expanded by hand (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as
// source: 0x00402630 dynamic initializer (AFX_CLASSINIT -> AfxClassInit), 0x00403060 scalar deleting destructor.
// CPaneItem lives in src/pane_item.cpp (one RE_CLASS per file).
#include <windows.h>
#include <stdarg.h>
#include <mbstring.h>
#include "status_pane.h"

// RE_CLASS(CPane)
// RE_HOOK(CreateObject, 0x004025b0)
// RE_HOOK(GetRuntimeClass, 0x00402610)
// RE_HOOK(CPane, 0x00402fc0)
// RE_HOOK(CPane, 0x00403080)
// RE_HOOK(CPane, 0x00403140)
// RE_HOOK(~CPane, 0x00403280)
// RE_HOOK(Serialize, 0x00403310)
// RE_HOOK(AddItem, 0x004035a0)
// RE_HOOK(SetItemFrames, 0x00403610)
// RE_HOOK(SetItemText, 0x00403740)
// RE_HOOK(SetItemText, 0x00403850)
// RE_HOOK(Update, 0x00403910)
// RE_HOOK(Draw, 0x004039d0)
// RE_HOOK(StartItem, 0x00403b00)
// RE_HOOK(StopItem, 0x00403b50)
// RE_HOOK(SetItemFrame, 0x00403ba0)
// RE_HOOK(SetItemRate, 0x00403bf0)
// RE_HOOK(SetItemRange, 0x00403c10)

static CRuntimeClass* __stdcall CPane_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CPane::classCPane = {"CPane", sizeof(CPane), 1, &CPane::CreateObject, &CPane_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPane(RUNTIME_CLASS(CPane));

// MFC dynamic creation (DECLARE_SERIAL): a pane with 4 pixels of spacing.
// 0x004025b0
CObject* __stdcall CPane::CreateObject()
{
    return new CPane(4);
}

// MFC run-time type information: this class's CRuntimeClass.
// 0x00402610
CRuntimeClass* CPane::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPane::classCPane;
}

// A plain pane: `spacing` pixels between items and the single colour of a button face.
// 0x00402fc0
CPane::CPane(int spacing)
{
    m_index = -1;
    m_spacing = spacing;
    m_colourCount = 1;
    m_animating = FALSE;
    m_rate = 2;
    m_colour = 0;
    m_firstColour = 0;
    m_lastColour = 0;
    m_colours = new DWORD[1];
    m_colours[0] = GetSysColor(COLOR_BTNFACE);
}

// A pane with its own colour list. The colours follow `firstColour` as extra COLORREF arguments; `rate` is colour
// changes per 10 ticks. Example: the health pane passes face, full, full, half to flash red.
// 0x00403080
CPane::CPane(int spacing, int colourCount, BOOL animating, int rate, int firstColour, ...)
{
    m_spacing = spacing;
    m_animating = animating;
    // LOGIC NOTE: `firstColour` is both the starting colour index and the last named parameter, which va_start needs;
    // the colours themselves come after it.
    m_colour = firstColour;
    m_firstColour = firstColour;
    m_index = -1;
    m_colourCount = colourCount;
    m_rate = rate;
    m_lastColour = colourCount - 1;
    m_colours = (colourCount > 0) ? new DWORD[colourCount] : NULL;
    va_list colours;
    va_start(colours, firstColour);
    for (int k = 0; k < colourCount; ++k) {
        m_colours[k] = va_arg(colours, DWORD);
    }
    va_end(colours);
}

// Copy constructor: a deep copy, with its own colour list and copies of every item (used by SetPane).
// 0x00403140
CPane::CPane(const CPane& other)
{
    m_index = other.m_index;
    m_spacing = other.m_spacing;
    m_colourCount = other.m_colourCount;
    m_animating = other.m_animating;
    m_rate = other.m_rate;
    m_colour = other.m_colour;
    m_firstColour = other.m_firstColour;
    m_lastColour = other.m_lastColour;
    m_colours = (m_colourCount > 0) ? new DWORD[m_colourCount] : NULL;
    for (int k = 0; k < m_colourCount; ++k) {
        m_colours[k] = other.m_colours[k];
    }
    const int count = other.m_items.GetSize();
    for (int i = 0; i < count; ++i) {
        CPaneItem* item = (CPaneItem*)other.m_items.GetAt(i);
        m_items.SetAtGrow(m_items.GetSize(), new CPaneItem(*item));
    }
}

// Frees the colour list and deletes every item, removing them from the front of the array one at a time.
// 0x00403280
CPane::~CPane()
{
    delete[] m_colours;
    int count = m_items.GetSize();
    if (count > 0) {
        do {
            CPaneItem* item = (CPaneItem*)m_items.GetAt(0);
            m_items.RemoveAt(0, 1);
            delete item;
            --count;
        } while (count != 0);
    }
}

// Saves or loads the pane's settings, colours and items.
// LOGIC NOTE: the panes are rebuilt by code at start-up, so this is only reached through CBetterStatusBar::Serialize,
// which the game never calls (see there).
// 0x00403310
void CPane::Serialize(CArchive& ar)
{
    int k;

    // The first six values go through the out-of-line CArchive::operator<<(int) / >>(int&) helper (0x00404ad0 /
    // 0x00404b00), the rest through the inlined DWORD operators.
    if (ar.IsStoring()) {
        ar << m_spacing;
        ar << m_colourCount;
        ar << m_animating;
        ar << m_rate;
        ar << m_colour;
        ar << m_firstColour;
        ar << (DWORD)m_lastColour;
        for (k = 0; k < m_colourCount; ++k) {
            ar << m_colours[k];
        }
        const int count = m_items.GetSize();
        ar << (DWORD)count;
        for (k = 0; k < count; ++k) {
            ((CPaneItem*)m_items.GetAt(k))->Serialize(ar);
        }
        return;
    }

    ar >> m_spacing;
    int colourCount = 0;
    ar >> (DWORD&)colourCount;
    ar >> (DWORD&)m_animating;
    ar >> (DWORD&)m_rate;
    ar >> (DWORD&)m_colour;
    ar >> (DWORD&)m_firstColour;
    ar >> (DWORD&)m_lastColour;
    // FIXED (was ORIGINAL BUG): reallocate m_colours and rebuild m_items to match the loaded counts instead of
    // overrunning existing buffers.
    if (colourCount < 0) {
        colourCount = 0;
    }
    delete[] m_colours;
    m_colourCount = colourCount;
    m_colours = (m_colourCount > 0) ? new DWORD[m_colourCount] : NULL;
    for (k = 0; k < m_colourCount; ++k) {
        ar >> m_colours[k];
    }
    DWORD count = 0;
    ar >> count;
    while (m_items.GetSize() > 0) {
        CPaneItem* oldItem = (CPaneItem*)m_items.GetAt(0);
        m_items.RemoveAt(0, 1);
        delete oldItem;
    }
    for (k = 0; k < (int)count; ++k) {
        CPaneItem* item = new CPaneItem;
        item->Serialize(ar);
        m_items.SetAtGrow(k, item);
    }
}

// Appends a new, empty item and returns its index for the SetItem... calls.
// 0x004035a0
int CPane::AddItem()
{
    CPaneItem* item = new CPaneItem;
    const int index = m_items.GetSize();
    m_items.SetAtGrow(index, item);
    return index;
}

// Gives item `index` a bitmap animation. The bitmap resource ids follow `firstFrame` as extra arguments; the item
// starts on frame `firstFrame` and loops over all of them. The item is laid out again (its x is the widths of the
// items before it, each plus the spacing) and its area redrawn.
// LOGIC NOTE: here and in SetItemText, a temporary pane (m_index -1, before SetPane copies it) asks the bar for pane
// -1; the call fails and the invalidate uses an unset rectangle. That only causes a harmless extra repaint.
// 0x00403610
BOOL CPane::SetItemFrames(int index, int frameCount, BOOL transparent, BOOL animating, int rate, int firstFrame, ...)
{
    CPaneItem* item = (CPaneItem*)m_items.GetAt(index);
    // FIXED (was ORIGINAL BUG): free any earlier frame array before allocating a new one.
    delete[] item->m_frames;
    item->m_frames = (frameCount > 0) ? new DWORD[frameCount] : NULL;
    // ORIGINAL QUIRK: MFC's operator new throws CMemoryException instead of returning NULL, so this check never fires.
    if (frameCount > 0 && item->m_frames == NULL) {
        return FALSE;
    }
    item->m_transparent = transparent;
    item->m_frameCount = frameCount;
    item->m_frame = firstFrame;
    item->m_firstFrame = firstFrame;
    item->m_animating = animating;
    item->m_lastFrame = frameCount - 1;
    item->m_rate = rate;
    va_list frames;
    va_start(frames, firstFrame);
    for (int k = 0; k < frameCount; ++k) {
        item->m_frames[k] = va_arg(frames, DWORD);
    }
    va_end(frames);
    RECT pane;
    g_statusBar->GetItemRect(m_index, &pane);
    int x = 0;
    for (int i = 0; i < index; ++i) {
        CPaneItem* before = (CPaneItem*)m_items.GetAt(i);
        x += before->m_rect.right - before->m_rect.left + m_spacing;
    }
    item->Layout(x + m_spacing, 0);
    RECT rect = item->m_rect;
    OffsetRect(&rect, pane.left, pane.top);
    InvalidateRect(g_statusBar->m_hWnd, &rect, FALSE);
    return TRUE;
}

// Sets item `index`'s text from a string resource, lays the item out again and redraws it.
// 0x00403740
BOOL CPane::SetItemText(int index, UINT id)
{
    CPaneItem* item = (CPaneItem*)m_items.GetAt(index);
    item->m_text.LoadString(id);
    RECT pane;
    g_statusBar->GetItemRect(m_index, &pane);
    int x = 0;
    for (int i = 0; i < index; ++i) {
        CPaneItem* before = (CPaneItem*)m_items.GetAt(i);
        x += before->m_rect.right + m_spacing - before->m_rect.left;
    }
    item->Layout(x + m_spacing, 0);
    RECT rect = item->m_rect;
    OffsetRect(&rect, pane.left, pane.top);
    InvalidateRect(g_statusBar->m_hWnd, &rect, FALSE);
    return TRUE;
}

// Sets item `index`'s text, lays the item out again and redraws it (e.g. the date and the temperature).
// 0x00403850
BOOL CPane::SetItemText(int index, const char* text)
{
    CPaneItem* item = (CPaneItem*)m_items.GetAt(index);
    item->m_text = text;
    RECT pane;
    g_statusBar->GetItemRect(m_index, &pane);
    int x = 0;
    for (int i = 0; i < index; ++i) {
        CPaneItem* before = (CPaneItem*)m_items.GetAt(i);
        x += before->m_rect.right - before->m_rect.left + m_spacing;
    }
    item->Layout(x + m_spacing, 0);
    RECT rect = item->m_rect;
    OffsetRect(&rect, pane.left, pane.top);
    InvalidateRect(g_statusBar->m_hWnd, &rect, FALSE);
    return TRUE;
}

// One animation step for the pane at time `tick`: when cycling and the rate says so, moves to the next colour; then
// lets every item update. Returns TRUE when anything was redrawn.
// LOGIC NOTE: a rate above 10 would make 10 / m_rate zero and the modulo divide by zero. The game only uses 1, 2 and 4.
// 0x00403910
BOOL CPane::Update(UINT tick)
{
    int k = 0;
    BOOL redrawn = FALSE;
    RECT pane;
    g_statusBar->GetItemRect(m_index, &pane);
    if (m_rate > 0 && 10 / m_rate > 0 && tick % (UINT)(10 / m_rate) == 0) {
        if (m_animating != 0) {
            m_colour = m_colour + 1;
            // the cycle always restarts at colour 0, not at m_firstColour
            if (m_colour == m_colourCount) {
                m_colour = 0;
            }
            redrawn = TRUE;
            InvalidateRect(g_statusBar->m_hWnd, &pane, FALSE);
        }
    }
    const int count = m_items.GetSize();
    int position[2];
    position[0] = 0;
    position[1] = 0;
    if (0 < count) {
        do {
            position[0] = position[0] + m_spacing;
            redrawn |= ((CPaneItem*)m_items.GetAt(k))->Update(tick, &pane, position);
            k = k + 1;
        } while (k < count);
    }
    return redrawn;
}

// Draws the pane into `rect`: a borderless rectangle in the current colour, then each item left to right.
// 0x004039d0
void CPane::Draw(CDC* dc, RECT* rect)
{
    CBrush brush(m_colours[m_colour]);
    CBrush* oldBrush = dc->SelectObject(&brush);
    CPen pen(PS_NULL, 1, m_colours[m_colour]);
    CPen* oldPen = dc->SelectObject(&pen);
    Rectangle(dc->m_hDC, rect->left, rect->top, rect->right, rect->bottom);
    dc->SelectObject(oldPen);
    dc->SelectObject(oldBrush);
    const int count = m_items.GetSize();
    int position[2];
    position[0] = rect->left;
    position[1] = rect->top;
    int k = 0;
    if (0 < count) {
        do {
            position[0] += m_spacing;
            ((CPaneItem*)m_items.GetAt(k))->Draw(dc, position);
            k++;
        } while (k < count);
    }
}

// Starts item `index`'s animation and redraws the pane.
// RECONSTRUCTION NOTE: reads m_pData directly where its neighbours call GetAt, as the binary does (same result).
// 0x00403b00
void CPane::StartItem(int index)
{
    ((CPaneItem*)m_items.m_pData[index])->m_animating = TRUE;
    RECT pane;
    g_statusBar->GetItemRect(m_index, &pane);
    InvalidateRect(g_statusBar->m_hWnd, &pane, FALSE);
}

// Stops item `index`'s animation, leaving its current frame showing, and redraws the pane.
// 0x00403b50
void CPane::StopItem(int index)
{
    ((CPaneItem*)m_items.GetAt(index))->m_animating = FALSE;
    RECT pane;
    g_statusBar->GetItemRect(m_index, &pane);
    InvalidateRect(g_statusBar->m_hWnd, &pane, FALSE);
}

// Shows frame `frame` of item `index` (e.g. the time-of-day picture) and redraws the pane.
// 0x00403ba0
void CPane::SetItemFrame(int index, int frame)
{
    ((CPaneItem*)m_items.m_pData[index])->m_frame = frame;
    RECT pane;
    g_statusBar->GetItemRect(m_index, &pane);
    InvalidateRect(g_statusBar->m_hWnd, &pane, FALSE);
}

// Sets item `index`'s animation speed (frames per 10 ticks). Takes effect on the next update.
// 0x00403bf0
void CPane::SetItemRate(int index, int rate)
{
    ((CPaneItem*)m_items.GetAt(index))->m_rate = rate;
}

// Limits item `index`'s animation loop to frames `first` .. `last`. Takes effect on the next update.
// 0x00403c10
void CPane::SetItemRange(int index, int first, int last)
{
    CPaneItem* item = (CPaneItem*)m_items.GetAt(index);
    item->m_firstFrame = first;
    item->m_lastFrame = last;
}
