// Creatures2.exe status bar base class (CBetterStatusBar). Class declaration: src/better_status_bar.h.
//
// Keeps one CPane per owner-drawn pane, draws each pane off screen and copies it in (so animation does not flicker),
// paints the 3D pane frames and the size grip itself, and steps every pane's animation from Update. The panes'
// contents are described in src/status_pane.cpp and src/pane_item.cpp; the event panes in src/event_status_bar.cpp.
//
// IMPLEMENT_SERIAL(CBetterStatusBar, CStatusBar, 1) and its message map are expanded by hand (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00402330 dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x004023e0 scalar deleting destructor.
#include <windows.h>
#include "better_status_bar.h"
#include "status_pane.h"

// RE_CLASS(CBetterStatusBar)
// RE_HOOK(CreateObject, 0x00402510)
// RE_HOOK(GetRuntimeClass, 0x00402580)
// RE_HOOK(CBetterStatusBar, 0x00402360)
// RE_HOOK(~CBetterStatusBar, 0x00402400)
// RE_HOOK(Serialize, 0x004026f0)
// RE_HOOK(SetPane, 0x00402800)
// RE_HOOK(GetPane, 0x00402920)
// RE_HOOK(Update, 0x00402950)
// RE_HOOK(StartPane, 0x004029d0)
// RE_HOOK(StopPane, 0x00402a30)
// RE_HOOK(SetPaneColour, 0x00402a90)
// RE_HOOK(DrawItem, 0x00402af0)
// RE_HOOK(GetMessageMap, 0x004026e0)
// RE_HOOK(OnCreate, 0x00402f40)
// RE_HOOK(OnEraseBkgnd, 0x00404770)
// RE_HOOK(OnPaint, 0x00404780)

CBetterStatusBar* g_statusBar;  // 0x00475288
UINT CBetterStatusBar::s_tick;  // 0x00470428

static CRuntimeClass* __stdcall CBetterStatusBar_GetBaseClass()  // 0x00402570
{
    return RUNTIME_CLASS(CStatusBar);
}

const CRuntimeClass CBetterStatusBar::classCBetterStatusBar = {
    "CBetterStatusBar", sizeof(CBetterStatusBar), 1, &CBetterStatusBar::CreateObject, &CBetterStatusBar_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBetterStatusBar(RUNTIME_CLASS(CBetterStatusBar));

static const AFX_MSGMAP* __stdcall CBetterStatusBar_GetBaseMessageMap()  // 0x004026d0
{
    return &CStatusBar::messageMap;
}

// The window messages the status bar handles.
// 0x00463090: ON_WM_CREATE, ON_WM_ERASEBKGND, ON_WM_PAINT (signatures AfxSig_is 9, AfxSig_bD 1, AfxSig_vv 12)
static const AFX_MSGMAP_ENTRY CBetterStatusBar_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9, (AFX_PMSG)(int (CWnd::*)(LPCREATESTRUCT))(int (CBetterStatusBar::*)(LPCREATESTRUCT))&CBetterStatusBar::OnCreate},
    {WM_ERASEBKGND, 0, 0, 0, 1, (AFX_PMSG)(BOOL (CWnd::*)(CDC*))(BOOL (CBetterStatusBar::*)(CDC*))&CBetterStatusBar::OnEraseBkgnd},
    {WM_PAINT, 0, 0, 0, 12, (AFX_PMSG)(void (CWnd::*)())(void (CBetterStatusBar::*)())&CBetterStatusBar::OnPaint},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBetterStatusBar::messageMap = {&CBetterStatusBar_GetBaseMessageMap, CBetterStatusBar_messageEntries};

// MFC dynamic creation (DECLARE_SERIAL): a new, empty status bar.
// 0x00402510
CObject* __stdcall CBetterStatusBar::CreateObject()
{
    return new CBetterStatusBar;
}

// MFC run-time type information: this class's CRuntimeClass.
// 0x00402580
CRuntimeClass* CBetterStatusBar::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBetterStatusBar::classCBetterStatusBar;
}

// Nothing to do beyond constructing the members (the pane map and the two fonts).
// 0x00402360
CBetterStatusBar::CBetterStatusBar()
{
}

// Deletes every pane object the bar owns.
// LOGIC NOTE: removing the current key while walking the map is safe here: GetNextAssoc has already moved the
// position on to the next association before RemoveKey frees the current one.
// 0x00402400
CBetterStatusBar::~CBetterStatusBar()
{
    POSITION position = m_panes.GetStartPosition();
    CPane* pane = NULL;
    while (position != NULL) {
        WORD index;
        m_panes.GetNextAssoc(position, index, (void*&)pane);
        m_panes.RemoveKey(index);
        delete pane;
    }
}

// Saves or loads the panes: a DWORD count, then each pane's own data.
// LOGIC NOTE: never reached in Creatures 2. The only status bar is a CEventStatusBar, whose Serialize replaces this one
// without calling it. If it were used, storing walks the map in hash order (newest pane first for small indices) while
// loading fills panes 0, 1, 2, ... in turn, so panes could come back swapped.
// 0x004026f0
void CBetterStatusBar::Serialize(CArchive& ar)
{
    CPane* pane = NULL;
    if (ar.IsStoring()) {
        DWORD count = m_panes.GetCount();
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(DWORD*)ar.m_lpBufCur = count;
        ar.m_lpBufCur += 4;
        POSITION position = m_panes.GetStartPosition();
        if (position != NULL) {
            do {
                WORD index;
                m_panes.GetNextAssoc(position, index, (void*&)pane);
                pane->Serialize(ar);
            } while (position != NULL);
        }
    } else {
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        int count = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        for (int k = 0; k < count; ++k) {
            // ORIGINAL BUG: the Lookup result is ignored. With no pane at index k, `pane` is still the previous one (or NULL on the
            // first pass) and the next line serialises into the wrong pane or dereferences NULL.
            m_panes.Lookup((WORD)k, (void*&)pane);
            pane->Serialize(ar);
        }
    }
}

// Installs a copy of `source` as the drawer of pane `index`, replacing (and deleting) any earlier one. A width of 0 means
// "fit the items": the pane's spacing plus each item's width and spacing. The pane is made owner drawn.
// 0x00402800
void CBetterStatusBar::SetPane(int index, UINT id, UINT style, int width, const CPane& source)
{
    CPane* pane = NULL;
    if (m_panes.Lookup((WORD)index, (void*&)pane)) {
        m_panes.RemoveKey((WORD)index);
        if (pane != NULL) {
            delete pane;
        }
    }
    pane = new CPane(source);
    pane->m_index = index;
    if (width == 0) {
        int k = 0;
        const int count = pane->m_items.GetSize();
        width = pane->m_spacing;
        if (0 < count) {
            do {
                RECT rect;
                ((CPaneItem*)pane->m_items.GetAt(k))->GetRect(&rect);
                width += pane->m_spacing - rect.left + rect.right;
                k++;
            } while (k < count);
        }
    }
    SetPaneInfo(index, id, style | 0x1000, width - 4);  // 0x1000 = SBT_OWNERDRAW; the 4 pixels taken off appear to allow for the pane borders
    m_panes[(WORD)index] = pane;
}

// The pane object drawing status bar pane `index`.
// ORIGINAL BUG: `pane` is not initialised and Lookup leaves it alone when there is no such pane, so a missing index
// returns stack garbage. Every caller in the game asks for a pane that exists, so it does not bite in practice.
// 0x00402920
CPane* CBetterStatusBar::GetPane(int index)
{
    void* pane;
    m_panes.Lookup((WORD)index, pane);
    return (CPane*)pane;
}

// Called on the game's timer: lets every pane advance its colour cycle and item animations for the current tick, then
// moves the shared tick on. Panes invalidate only the parts that change.
// 0x00402950
void CBetterStatusBar::Update()
{
    WORD index = 0;
    CPane* pane = NULL;
    POSITION position = m_panes.GetStartPosition();
    if (position == NULL) {
        ++s_tick;
        return;
    }
    do {
        m_panes.GetNextAssoc(position, index, (void*&)pane);
        pane->Update(s_tick);
    } while (position != NULL);
    ++s_tick;
    return;
}

// Starts pane `index`'s colour cycling (used, for example, to flash the health pane) and redraws it.
// ORIGINAL QUIRK: this and the two functions below use the global g_statusBar instead of `this`; they are the same
// object in the shipped game.
// 0x004029d0
void CBetterStatusBar::StartPane(int index)
{
    void* found = NULL;
    RECT rect;
    if (m_panes.Lookup((WORD)index, found)) {
        CPane* pane = (CPane*)found;
        pane->m_animating = TRUE;
        g_statusBar->GetItemRect(index, &rect);
        InvalidateRect(g_statusBar->m_hWnd, &rect, FALSE);
    }
}

// Stops pane `index`'s colour cycling, leaving it on its current colour, and redraws it.
// 0x00402a30
void CBetterStatusBar::StopPane(int index)
{
    CPane* pane = NULL;
    if (m_panes.Lookup((WORD)index, (void*&)pane)) {
        pane->m_animating = FALSE;
        RECT rect;
        g_statusBar->GetItemRect(index, &rect);
        InvalidateRect(g_statusBar->m_hWnd, &rect, FALSE);
    }
}

// Sets pane `index`'s current colour (an index into its colour list) and redraws it.
// 0x00402a90
void CBetterStatusBar::SetPaneColour(int index, int colour)
{
    void* pane;
    if (m_panes.Lookup((WORD)index, pane)) {
        ((CPane*)pane)->m_colour = colour;
        RECT rect;
        g_statusBar->GetItemRect(index, &rect);
        InvalidateRect(g_statusBar->m_hWnd, &rect, FALSE);
    }
}

// Draws one owner-drawn pane. Everything is drawn into an off-screen bitmap that starts as a copy of the screen and is
// copied back in one go, which avoids flicker. A pane with a CPane draws itself; otherwise (pane 2 of the game's bar,
// the plain stretch pane) the pane's text is drawn on the button-face colour.
// 0x00402af0
void CBetterStatusBar::DrawItem(LPDRAWITEMSTRUCT item)
{
    RECT rect;
    CopyRect(&rect, &item->rcItem);

    CDC dc;
    dc.Attach(item->hDC);

    CDC memory;
    memory.Attach(::CreateCompatibleDC(dc.GetSafeHdc()));

    CBitmap bitmap;
    const int bits = GetDeviceCaps(dc.m_hAttribDC, BITSPIXEL);
    bitmap.Attach(CreateBitmap(rect.right - rect.left, rect.bottom - rect.top, GetDeviceCaps(dc.m_hAttribDC, PLANES), bits, NULL));

    CBitmap* oldBitmap = memory.SelectObject(&bitmap);
    ::BitBlt(memory.m_hDC, 0, 0, rect.right - rect.left, rect.bottom - rect.top, dc.GetSafeHdc(), rect.left, rect.top, SRCCOPY);

    CFont* oldFont = memory.SelectObject(&m_font);

    RECT paneRect;
    paneRect.right = rect.right - rect.left;
    paneRect.bottom = rect.bottom - rect.top;

    CPane* pane = NULL;
    paneRect.left = 0;
    paneRect.top = 0;

    if (m_panes.Lookup((WORD)item->itemID, (void*&)pane))
    {
        pane->Draw(&memory, &paneRect);
    }
    else
    {
        CBrush brush(GetSysColor(COLOR_BTNFACE));
        CBrush* oldBrush = memory.SelectObject(&brush);
        CPen pen(PS_NULL, 1, GetSysColor(COLOR_BTNFACE));
        CPen* oldPen = memory.SelectObject(&pen);

        InflateRect(&paneRect, 1, 0);
        Rectangle(memory.m_hDC, paneRect.left, paneRect.top, paneRect.right, paneRect.bottom);

        CString text = GetPaneText(item->itemID);

        int horz, vert, spacing;
        GetStatusBarCtrl().GetBorders(horz, vert, spacing);

        SIZE size;
        GetTextExtentPoint32(memory.m_hDC, text, text.GetLength(), &size);

        // the text centred vertically, allowing for the bar's top border
        int y = (rect.bottom - rect.top) / 2 - size.cy / 2 - vert / 2;
        const int oldMode = memory.SetBkMode(TRANSPARENT);
        y += paneRect.top;
        memory.TextOut(paneRect.left + 4, y, text, text.GetLength());
        memory.SetBkMode(oldMode);

        memory.SelectObject(oldPen);
        memory.SelectObject(oldBrush);
    }

    ::BitBlt(dc.m_hDC, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, memory.GetSafeHdc(), 0, 0, SRCCOPY);

    memory.SelectObject(oldFont);
    memory.SelectObject(oldBitmap);
    memory.DeleteDC();
    bitmap.DeleteObject();
    dc.Detach();
}

// WM_CREATE: makes the bar at least 16 pixels tall, creates the 8 pt font the panes draw with and the 10 pt font for the
// bar itself, and registers this bar as g_statusBar for the pane classes.
// 0x00402f40
int CBetterStatusBar::OnCreate(LPCREATESTRUCT cs)
{
    if (CStatusBar::OnCreate(cs) == -1) {
        return -1;
    }
    SendMessage(m_hWnd, SB_SETMINHEIGHT, 16, 0);
    m_font.CreatePointFont(80, "MS Sans Serif");
    m_bigFont.CreatePointFont(100, "MS Sans Serif");
    SetFont(&m_bigFont, FALSE);
    g_statusBar = this;
    return 0;
}

// MFC message map lookup: this class's map (WM_CREATE, WM_ERASEBKGND, WM_PAINT).
// 0x004026e0
const AFX_MSGMAP* CBetterStatusBar::GetMessageMap() const
{
    return &CBetterStatusBar::messageMap;
}

// WM_ERASEBKGND: the default erase. Overriding it with nothing extra appears to be a leftover; the result is the same
// as not handling the message.
// 0x00404770
BOOL CBetterStatusBar::OnEraseBkgnd(CDC* dc)
{
    return (BOOL)Default();
}

// WM_PAINT: paints the whole bar by hand instead of letting the common control do it. Each part is drawn through
// DrawItem (unless disabled), given a raised or sunken 3D frame by its style, and finally the diagonal size grip is
// drawn in the bottom-right corner.
// 0x00404780
void CBetterStatusBar::OnPaint()
{
    CPaintDC dc(this);
    DRAWITEMSTRUCT item;
    item.hDC = dc.GetSafeHdc();
    const int count = (int)SendMessage(m_hWnd, 0x406, 0, 0);  // 0x406 = SB_GETPARTS: the number of parts
    int horz, vert, spacing;
    GetStatusBarCtrl().GetBorders(horz, vert, spacing);
    RECT rect;
    int i = 0;
    if (0 < count)
    {
        do
        {
            RECT pane;
            GetItemRect(i, &pane);
            if (IsRectEmpty(&pane))
            {
                break;
            }
            rect = pane;
            const UINT style = GetPaneStyle(i);
            if ((style & 0x4000000) == 0)  // 0x4000000 = SBPS_DISABLED: a disabled pane is left blank
            {
                RECT itemRect = rect;
                OffsetRect(&itemRect, 0, 1);
                item.rcItem = itemRect;
                item.itemID = i;
                DrawItem(&item);
            }
            if ((style & 0x200) != 0)  // 0x200 = SBPS_POPOUT: raised frame
            {
                const COLORREF shadow = GetSysColor(COLOR_BTNSHADOW);
                dc.Draw3dRect(&rect, GetSysColor(COLOR_BTNHIGHLIGHT), shadow);
            }
            else if ((style & 0x100) == 0)  // 0x100 = SBPS_NOBORDERS: no frame; otherwise sunken
            {
                const COLORREF highlight = GetSysColor(COLOR_BTNHIGHLIGHT);
                dc.Draw3dRect(&rect, GetSysColor(COLOR_BTNSHADOW), highlight);
            }
            i = i + 1;
        } while (i < count);
    }
    GetSystemMetrics(SM_CXFRAME);  // ORIGINAL QUIRK: the result is thrown away
    const int scroll = GetSystemMetrics(SM_CXVSCROLL);
    RECT client;
    ::GetClientRect(m_hWnd, &client);
    int x = client.right;
    int y = client.bottom;
    // The size grip: pairs of shadow and highlight diagonals, 5 pixels apart, from the corner leftwards until they reach
    // the last part (plus half a scroll bar width and the border).
    CPen highlightPen(PS_SOLID, 1, GetSysColor(COLOR_BTNHIGHLIGHT));
    CPen shadowPen(PS_SOLID, 1, GetSysColor(COLOR_BTNSHADOW));
    // ORIGINAL BUG: `rect` is only set inside the loop. With no parts, or with an empty first part (e.g. a bar of zero
    // width), the size grip loop below compares against an uninitialised rect.right and may draw garbage or spin for a
    // long time.
    if (rect.right + scroll / 2 + horz < x)
    {
        do
        {
            x -= 3;
            y -= 3;
            CPen* oldPen = dc.SelectObject(&shadowPen);
            dc.MoveTo(x, client.bottom);
            dc.LineTo(client.right, y);
            dc.SelectObject(oldPen);
            x -= 2;
            y -= 2;
            oldPen = dc.SelectObject(&highlightPen);
            dc.MoveTo(x, client.bottom);
            dc.LineTo(client.right, y);
            dc.SelectObject(oldPen);
        } while (rect.right + scroll / 2 + horz < x);
    }
}
