// Creatures2.exe status bar pane items: CPaneItem. Class declaration: src/status_pane.h.
//
// A CPaneItem is one element inside a status bar pane: an optional bitmap (one frame of a list of bitmap resources,
// which it can step through as an animation) followed by an optional text, both centred vertically in the bar. It is
// owned and positioned by its CPane (src/status_pane.cpp); all measuring and drawing goes through the global
// g_statusBar (src/better_status_bar.h).
//
// IMPLEMENT_SERIAL(CPaneItem, CObject, 1) is expanded by hand (MFC 4.2, _AFXDLL). Compiler-generated, not
// reconstructed as source: 0x004026c0 dynamic initializer (AFX_CLASSINIT -> AfxClassInit), 0x00403cc0 scalar deleting
// destructor.
// Split from status_pane.cpp: one RE_CLASS per file (re-agent maps every RE_HOOK in a file to its first RE_CLASS).
#include <windows.h>
#include <stdarg.h>
#include <mbstring.h>
#include "status_pane.h"

// RE_CLASS(CPaneItem)
// RE_HOOK(CreateObject, 0x00402640)
// RE_HOOK(GetRuntimeClass, 0x004026a0)
// RE_HOOK(CPaneItem, 0x00403c30)
// RE_HOOK(CPaneItem, 0x00403ce0)
// RE_HOOK(~CPaneItem, 0x00403dc0)
// RE_HOOK(Serialize, 0x00403e20)
// RE_HOOK(Update, 0x004040b0)
// RE_HOOK(Draw, 0x004041a0)
// RE_HOOK(GetRect, 0x00404360)
// RE_HOOK(GetTextRect, 0x00404380)
// RE_HOOK(GetBitmapRect, 0x004044f0)
// RE_HOOK(Layout, 0x00404690)

static CRuntimeClass* __stdcall CPaneItem_GetBaseClass()  // 0x0044b0d0 (shared with CPane)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CPaneItem::classCPaneItem = {"CPaneItem", sizeof(CPaneItem), 1, &CPaneItem::CreateObject, &CPaneItem_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPaneItem(RUNTIME_CLASS(CPaneItem));

// MFC dynamic creation (DECLARE_SERIAL): a new, empty item.
// 0x00402640
CObject* __stdcall CPaneItem::CreateObject()
{
    return new CPaneItem;
}

// MFC run-time type information: this class's CRuntimeClass.
// 0x004026a0
CRuntimeClass* CPaneItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPaneItem::classCPaneItem;
}

// An empty item: no text, no frames, not laid out.
// 0x00403c30
CPaneItem::CPaneItem()
{
    m_rect.left = 0;
    m_rect.top = 0;
    m_rect.right = 0;
    m_rect.bottom = 0;
    m_text = "";
    m_frameCount = 0;
    m_transparent = FALSE;
    m_animating = FALSE;
    m_rate = 0;
    m_frame = 0;
    m_firstFrame = 0;
    m_lastFrame = 0;
    m_frames = NULL;
}

// Copy constructor: copies the settings and gives the copy its own frame list.
// FIXED (was ORIGINAL QUIRK): only allocate m_frames when m_frameCount > 0.
// 0x00403ce0
CPaneItem::CPaneItem(const CPaneItem& other)
{
    m_rect.left = other.m_rect.left;
    m_rect.top = other.m_rect.top;
    m_rect.right = other.m_rect.right;
    m_rect.bottom = other.m_rect.bottom;
    m_text = other.m_text;
    m_frameCount = other.m_frameCount;
    m_transparent = other.m_transparent;
    m_animating = other.m_animating;
    m_rate = other.m_rate;
    m_frame = other.m_frame;
    m_firstFrame = other.m_firstFrame;
    m_lastFrame = other.m_lastFrame;
    if (m_frameCount > 0 && other.m_frames != NULL) {
        m_frames = new DWORD[m_frameCount];
        for (int k = 0; k < m_frameCount; ++k) {
            m_frames[k] = other.m_frames[k];
        }
    } else {
        m_frameCount = 0;
        m_frames = NULL;
    }
}

// Frees the frame list.
// 0x00403dc0
CPaneItem::~CPaneItem()
{
    delete[] m_frames;
}

// Saves or loads the item's layout, text and animation settings.
// Only reachable through CBetterStatusBar::Serialize, which the game never calls.
// 0x00403e20
void CPaneItem::Serialize(CArchive& ar)
{
    int k;
    if (ar.IsStoring()) {
        ar.Write(&m_rect, sizeof m_rect);
        ar << m_text;
        ar << m_frameCount;
        ar << m_transparent;
        ar << m_animating;
        ar << m_rate;
        ar << m_frame;
        ar << m_firstFrame;
        ar << m_lastFrame;
        for (k = 0; k < m_frameCount; ++k) {
            ar << m_frames[k];
        }
    } else {
        ar.Read(&m_rect, sizeof m_rect);
        ar >> m_text;
        ar >> m_frameCount;
        ar >> m_transparent;
        ar >> m_animating;
        ar >> m_rate;
        ar >> m_frame;
        ar >> m_firstFrame;
        ar >> m_lastFrame;
        // FIXED (was ORIGINAL BUG): reallocate m_frames to match the loaded m_frameCount instead of overrunning it.
        if (m_frameCount < 0) {
            m_frameCount = 0;
        }
        delete[] m_frames;
        m_frames = (m_frameCount > 0) ? new DWORD[m_frameCount] : NULL;
        for (k = 0; k < m_frameCount; ++k) {
            ar >> m_frames[k];
        }
    }
}

// One animation step at time `tick`. Lays the item out again at x[0], x[1]; if it animates and the rate says so,
// moves to the next frame (wrapping from m_lastFrame to m_firstFrame). If the item moved or changed frame, its area
// is invalidated. Advances x[0] past the item and returns TRUE when it changed.
// 0x004040b0
int CPaneItem::Update(UINT tick, RECT* pane, int* x)
{
    if (x == NULL) {
        return FALSE;
    }
    int changed = Layout(x[0], x[1]);
    if (m_frameCount > 0 && m_rate > 0 && 10 / m_rate > 0) {
        if (tick % (UINT)(10 / m_rate) == 0 && m_animating) {
            if (m_frame >= m_lastFrame) {
                m_frame = m_firstFrame;
            } else {
                m_frame++;
            }
            changed = TRUE;
        } else if (!changed) {
            x[0] += m_rect.right - m_rect.left;
            return changed;
        }
        if (pane != NULL && g_statusBar != NULL && g_statusBar->m_hWnd != NULL) {
            RECT rect = m_rect;
            OffsetRect(&rect, pane->left, pane->top);
            InflateRect(&rect, 0, 1);
            InvalidateRect(g_statusBar->m_hWnd, &rect, FALSE);
        }
    }
    x[0] += m_rect.right - m_rect.left;
    return changed;
}

// Draws the item at position[0], position[1]: the current bitmap frame (loaded from the resources each time, drawn
// transparently if asked), then the text in the bar's small font. Advances position[0] past the item.
// 0x004041a0
void CPaneItem::Draw(CDC* dc, int* position)
{
    if (dc == NULL || position == NULL) {
        return;
    }
    Layout(position[0], position[1]);
    RECT bitmapRect = GetBitmapRect();
    if (m_frameCount > 0 && m_frames != NULL && m_frame >= 0 && m_frame < m_frameCount)
    {
        OffsetRect(&bitmapRect, position[0], position[1]);
        const int x = bitmapRect.left;
        const int y = bitmapRect.top;
        CBetterBitmap bitmap;
        LPCSTR name = MAKEINTRESOURCE(LOWORD(m_frames[m_frame]));
        HBITMAP hBmp = LoadBitmap(AfxFindResourceHandle(name, RT_BITMAP), name);
        if (hBmp != NULL) {
            bitmap.Attach(hBmp);
            bitmap.Draw(dc->GetSafeHdc(), x, y, m_transparent);
            bitmap.DeleteObject();
        }
    }
    if (_mbscmp((const unsigned char*)(LPCSTR)m_text, (const unsigned char*)"") != 0)
    {
        RECT textRect = GetTextRect(bitmapRect.right - bitmapRect.left);
        OffsetRect(&textRect, position[0], position[1]);
        const int x = textRect.left;
        const int y = textRect.top;
        const int oldMode = dc->SetBkMode(TRANSPARENT);
        dc->TextOut(x, y, m_text, m_text.GetLength());
        dc->SetBkMode(oldMode);
    }
    position[0] += m_rect.right - m_rect.left;
}

// The item's rectangle as last laid out, relative to its pane.
// 0x00404360
void CPaneItem::GetRect(RECT* rect)
{
    if (rect != NULL) {
        *rect = m_rect;
    }
}

// Where the text goes, relative to the item: to the right of nothing, centred across `width` (the bitmap's width, or
// the text's own) and centred vertically in the bar. Empty when there is no text.
// 0x00404380
RECT CPaneItem::GetTextRect(int width)
{
    RECT rect = {0, 0, 0, 0};
    if (m_text.GetLength() != 0 && g_statusBar != NULL && g_statusBar->m_hWnd != NULL)
    {
        HDC hDC = ::GetDC(g_statusBar->m_hWnd);
        if (hDC == NULL)
        {
            return rect;
        }
        CDC* dc = CDC::FromHandle(hDC);
        if (dc != NULL)
        {
            CFont* oldFont = dc->SelectObject(&g_statusBar->m_font);
            int horz = 0, vert = 0, spacing = 0;
            g_statusBar->GetStatusBarCtrl().GetBorders(horz, vert, spacing);
            RECT pane = {0, 0, 0, 0};
            g_statusBar->GetItemRect(0, &pane);
            SIZE size = {0, 0};
            GetTextExtentPoint32(dc->m_hAttribDC, m_text, m_text.GetLength(), &size);
            if (width == 0)
            {
                width = size.cx;
            }
            // before the bar is shown its panes have no height yet: use the text's own height
            if (pane.bottom - pane.top == 0)
            {
                SetRect(&pane, 0, 0, 0, size.cy + vert);
            }
            const int left = width / 2 - size.cx / 2;
            const int top = (pane.bottom - pane.top) / 2 - size.cy / 2 - vert / 2;
            SetRect(&rect, left, top, size.cx + left, size.cy + top);
            if (oldFont != NULL)
            {
                dc->SelectObject(oldFont);
            }
        }
        ::ReleaseDC(g_statusBar->m_hWnd, hDC);
    }
    return rect;
}

// Where the bitmap goes, relative to the item: the size of the first frame, centred vertically in the bar. Empty when
// there are no frames.
// FIXED (was ORIGINAL QUIRK): removed no-op GetDC/DPtoLP/ReleaseDC and duplicate GetHeight() call.
// 0x004044f0
RECT CPaneItem::GetBitmapRect()
{
    RECT rect = {0, 0, 0, 0};
    if (m_frameCount > 0 && m_frames != NULL && g_statusBar != NULL)
    {
        CBetterBitmap bitmap;
        LPCSTR name = MAKEINTRESOURCE(LOWORD(m_frames[0]));
        HBITMAP hBmp = LoadBitmap(AfxFindResourceHandle(name, RT_BITMAP), name);
        if (hBmp != NULL)
        {
            bitmap.Attach(hBmp);
            const int width = bitmap.GetWidth();
            const int height = bitmap.GetHeight();
            int horz = 0, vert = 0, spacing = 0;
            g_statusBar->GetStatusBarCtrl().GetBorders(horz, vert, spacing);
            RECT pane = {0, 0, 0, 0};
            g_statusBar->GetItemRect(0, &pane);
            const int top = (pane.bottom - pane.top) / 2 - vert / 2 - height / 2;
            SetRect(&rect, 0, top, width, height + top);
            bitmap.DeleteObject();
        }
    }
    return rect;
}

// Positions the item at x, y: the union of its bitmap and text rectangles, moved there. Returns TRUE if that changed
// the item's rectangle (so the caller knows to repaint).
// 0x00404690
BOOL CPaneItem::Layout(int x, int y)
{
    RECT bitmapRect = GetBitmapRect();
    RECT textRect = GetTextRect(bitmapRect.right - bitmapRect.left);
    RECT rect;
    UnionRect(&rect, &bitmapRect, &textRect);
    OffsetRect(&rect, x, y);
    RECT old = m_rect;
    m_rect = rect;
    return !EqualRect(&m_rect, &old);
}
