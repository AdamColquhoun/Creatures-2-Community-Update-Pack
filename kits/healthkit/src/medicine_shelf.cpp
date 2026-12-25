// HealthKit.exe medicine shelves control: draws the medicines on their shelves and lets the player pick one. Class
// declaration: src/medicine_shelf.h.
// Expanded from BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class has no IMPLEMENT_DYNAMIC.
// Compiler-generated, not reconstructed as source: 0x00404bc0 the scalar deleting destructor; m_positions is constructed
// inline (the CArray vtable 0x00410cc4 and four zeroes) and destroyed inline; its SetSize is inlined into SetMedicines
// (ConstructElements<CPoint> 0x004059f0, CArray<CPoint, CPoint>::~CArray 0x004057f0: both mfc-template).
// Identical-code folding: CMedicineShelf::_GetBaseMessageMap is CIconLabel::_GetBaseMessageMap (0x0040d830).
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include "medicine_shelf.h"
#include "kit.h"

// RE_CLASS(CMedicineShelf)
// RE_HOOK(CMedicineShelf, 0x00404b40)
// RE_HOOK(~CMedicineShelf, 0x00404be0)
// RE_HOOK(GetMessageMap, 0x00404c60)
// RE_HOOK(SetMedicines, 0x00404c70)
// RE_HOOK(GetItemRect, 0x00404f60)
// RE_HOOK(GetSelection, 0x00404fa0)
// RE_HOOK(UseSelected, 0x00404fc0)
// RE_HOOK(OnPaint, 0x00405010)
// RE_HOOK(Render, 0x00405180)
// RE_HOOK(OnCreate, 0x00405320)
// RE_HOOK(Create, 0x004053f0)
// RE_HOOK(PreCreateWindow, 0x00405430)
// RE_HOOK(OnMouseMove, 0x004054e0)
// RE_HOOK(OnLButtonDown, 0x00405500)
// RE_HOOK(SelectHighlighted, 0x00405520)
// RE_HOOK(TrackMouse, 0x004055f0)
// RE_HOOK(OnTimer, 0x00405730)
// RE_HOOK(AddShelf, 0x00405770)

static const int kNone = -1;                         // m_selected / m_hover
static const DWORD kDefaultStyle = WS_CHILD | WS_VISIBLE;
static const int kDefaultMargin = 16;                // AddShelf: left and right
static const int kDefaultGap = 8;
static const UINT kRepaintTimer = 0x2a;
static const UINT kRepaintPeriod = 1000;             // ms
static const int kDib24Bit = 6;                      // Dib::Create format
static const UINT kRedraw = RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE;
static const BYTE kAvailableAlpha = 200;             // Sprite::DrawBlended
static const BYTE kUnavailableAlpha = 64;
static const COLORREF kSelectionColour = RGB(255, 0, 0);
static const COLORREF kTimeColour = RGB(255, 0, 0);
static const int kSecondsShownPlain = 10;            // the time left: "mm:ss", the last ten seconds "s"
static const int kRandMax = 0x7fff;                  // MSVC's RAND_MAX (rand() is 0..32767)

// ---- message map ------------------------------------------------------------------------------------------------
static const AFX_MSGMAP* __stdcall CMedicineShelf_GetBaseMessageMap()  // folded into CIconLabel::_GetBaseMessageMap
{
    return &CWnd::messageMap;
}

const AFX_MSGMAP_ENTRY CMedicineShelf::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CMedicineShelf::OnPaint},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CMedicineShelf::OnCreate},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CMedicineShelf::OnMouseMove},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CMedicineShelf::OnLButtonDown},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CMedicineShelf::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CMedicineShelf::messageMap = {&CMedicineShelf_GetBaseMessageMap, &CMedicineShelf::_messageEntries[0]};

// No medicines, no shelves, nothing selected.
// 0x00404b40
CMedicineShelf::CMedicineShelf()
{
    m_cabinet = NULL;
    m_selected = kNone;
    m_hover = kNone;
    m_timerId = 0;
    m_background = NULL;
    m_shelfCount = 0;
}

// Nothing to do: the members clean themselves up.
// 0x00404be0
CMedicineShelf::~CMedicineShelf()
{
    // Intentionally empty: the compiler destroys m_buffer and m_positions, then the CWnd base.
}

// MFC message-map plumbing.
// 0x00404c60
const AFX_MSGMAP* CMedicineShelf::GetMessageMap() const
{
    return &CMedicineShelf::messageMap;
}

// Puts the cabinet's medicines on the shelves.
// 0x00404c70: places the medicines one after another along the shelves (each round over the shelves shifted by half a
// medicine's width), or at random over the background when there are no shelves; clears the selection and repaints.
void CMedicineShelf::SetMedicines(MedicineCabinet* cabinet)
{
    m_cabinet = cabinet;
    if (cabinet != NULL) {
        CArray<Medicine*, Medicine*>& medicines = cabinet->m_medicines;
        m_positions.SetSize(medicines.GetSize());
        srand((unsigned)time(NULL));
        // ORIGINAL QUIRK: the first random number after seeding is thrown away
        rand();
        if (m_shelfCount == 0) {
            if (m_background != NULL && m_background->IsValid()) {
                for (int i = 0; i < medicines.GetSize(); i++) {
                    const Sprite& sprite = medicines[i]->m_sprite;
                    const BITMAPINFOHEADER& picture = m_background->info->bmiHeader;
                    CPoint& position = m_positions[i];
                    position.x = rand() * (picture.biWidth - sprite.width) / kRandMax;
                    position.y = rand() * (abs(picture.biHeight) - sprite.height) / kRandMax;
                }
            }
        } else {
            int shelf = 0;  // counts on past the last shelf: the next round starts again at the first
            int x = m_shelves[0].left;
            for (int i = 0; i < medicines.GetSize(); i++) {
                const Sprite& sprite = medicines[i]->m_sprite;
                if (x + sprite.width > m_shelves[shelf % m_shelfCount].right) {
                    shelf++;
                    x = m_shelves[shelf % m_shelfCount].left;
                }
                const Shelf& row = m_shelves[shelf % m_shelfCount];
                CPoint& position = m_positions[i];
                position.x = x;
                if (shelf >= m_shelfCount)
                    position.x += shelf / m_shelfCount * (sprite.width / 2);
                position.y = row.y - sprite.height;
                x += row.gap + sprite.width;
            }
        }
    }
    m_selected = kNone;
    m_hover = kNone;
    Render();
    RedrawWindow(NULL, NULL, kRedraw);
}

// The rectangle a medicine's picture occupies.
// 0x00404f60: the medicine's picture in client coordinates
void CMedicineShelf::GetItemRect(int index, LPRECT rect)
{
    if (rect == NULL)
        return;
    if (m_cabinet == NULL || index < 0 || index >= m_cabinet->m_medicines.GetSize() || index >= m_positions.GetSize()) {
        rect->left = rect->top = rect->right = rect->bottom = 0;
        return;
    }
    const CPoint& position = m_positions[index];
    const Sprite& sprite = m_cabinet->m_medicines[index]->m_sprite;
    rect->left = position.x;
    rect->top = position.y;
    rect->right = position.x + sprite.width;
    rect->bottom = position.y + sprite.height;
}

// The selected medicine, or NULL.
// 0x00404fa0
Medicine* CMedicineShelf::GetSelection()
{
    if (m_cabinet == NULL || m_selected < 0 || m_selected >= m_cabinet->m_medicines.GetSize())
        return NULL;
    return m_cabinet->m_medicines[m_selected];
}

// Gives the selected medicine to the game and clears the selection.
// 0x00404fc0
void CMedicineShelf::UseSelected(GameLink* game)
{
    if (m_cabinet == NULL || m_selected < 0 || m_selected >= m_cabinet->m_medicines.GetSize())
        return;
    m_cabinet->m_medicines[m_selected]->Use(game, TRUE);
    m_selected = kNone;
    Render();
    RedrawWindow(NULL, NULL, kRedraw);
}

// WM_PAINT: shows the buffer and the countdowns.
// 0x00405010: the buffer, then the time left over each medicine that is not ready
void CMedicineShelf::OnPaint()
{
    CPaintDC dc(this);
    m_buffer.Paint(&dc, 0, 0, 0, 0, -1, -1);
    if (m_cabinet == NULL)
        return;
    for (int i = 0; i < m_cabinet->m_medicines.GetSize(); i++) {
        Medicine* medicine = m_cabinet->m_medicines[i];
        if (medicine->IsAvailable())
            continue;
        CString text;
        CTimeSpan remaining = medicine->GetTimeRemaining();
        long minutes = remaining.GetTotalMinutes();
        int seconds = remaining.GetSeconds();
        RECT rect;
        GetItemRect(i, &rect);
        if (minutes == 0 && seconds <= kSecondsShownPlain)
            text.Format("%d", seconds);
        else
            text.Format("%02d:%02d", (int)minutes, seconds);
        dc.SetTextColor(kTimeColour);
        dc.SetBkMode(TRANSPARENT);
        dc.TextOut(rect.left, rect.top, text);
    }
}

// Draws the shelves and medicines into the paint buffer.
// 0x00405180: the background, every other medicine faded, the selected one opaque in a red box, the highlighted one opaque
void CMedicineShelf::Render()
{
    if (m_background == NULL || !m_background->IsValid() || !m_buffer.IsValid())
        return;
    m_background->BlitTo(&m_buffer, 0, 0, 0, 0, -1, -1);
    if (m_cabinet == NULL)
        return;
    CArray<Medicine*, Medicine*>& medicines = m_cabinet->m_medicines;
    int count = medicines.GetSize();
    if (m_positions.GetSize() < count)
        count = m_positions.GetSize();
    for (int i = 0; i < count; i++) {
        const CPoint& position = m_positions[i];
        if (i == m_hover || i == m_selected)
            continue;
        Medicine* medicine = medicines[i];
        BYTE alpha = medicine->IsAvailable() ? kAvailableAlpha : kUnavailableAlpha;
        medicine->m_sprite.DrawBlended(&m_buffer, position.x, position.y, alpha);
    }
    if (m_selected >= 0 && m_selected < count) {
        Medicine* medicine = medicines[m_selected];
        CPoint position = m_positions[m_selected];
        RECT box;
        GetItemRect(m_selected, &box);
        int right = box.right - 1;
        int bottom = box.bottom - 1;
        m_buffer.DrawLine(box.left, box.top, right, box.top, kSelectionColour);
        m_buffer.DrawLine(right, box.top, right, bottom, kSelectionColour);
        m_buffer.DrawLine(right, bottom, box.left, bottom, kSelectionColour);
        m_buffer.DrawLine(box.left, bottom, box.left, box.top, kSelectionColour);
        medicine->m_sprite.Draw(&m_buffer, position.x, position.y);
    }
    if (m_hover >= 0 && m_hover < count) {
        const CPoint& position = m_positions[m_hover];
        medicines[m_hover]->m_sprite.Draw(&m_buffer, position.x, position.y);
    }
}

// WM_CREATE: makes the paint buffer and starts the repaint timer.
// 0x00405320: the paint buffer and the repaint timer. -1 when anything failed.
int CMedicineShelf::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    if (m_background == NULL || !m_background->IsValid())
        return -1;
    try
    {
        int width = m_background->info->bmiHeader.biWidth;
        int height = abs(m_background->info->bmiHeader.biHeight);
        // FIXED (was ORIGINAL BUG): use the background's height instead of its width for the buffer height
        m_buffer.Create(width, height, kDib24Bit);
        m_background->BlitTo(&m_buffer, 0, 0, 0, 0, -1, -1);
        m_timerId = SetTimer(kRepaintTimer, kRepaintPeriod, NULL);
        return 0;
    }
    catch (CKitException e)
    {
        e.Show();
    }
    catch (...)
    {
        AfxMessageBox("Unhandled exception", MB_OK, 0);
    }
    return -1;
}

// Creates the control over the given shelves picture.
// 0x004053f0
BOOL CMedicineShelf::Create(Dib* background, const RECT& rect, CWnd* pParentWnd, UINT nID, DWORD dwStyle,
                            LPCSTR lpszWindowName, CCreateContext* pContext)
{
    if (dwStyle == (DWORD)kDefault)
        dwStyle = kDefaultStyle;
    m_background = background;
    return CWnd::Create(NULL, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}

// Sizes the window to the shelves picture.
// 0x00405430: a static edge, and the window the background's size (with its frame), centred on the requested rectangle
BOOL CMedicineShelf::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.dwExStyle |= WS_EX_STATICEDGE;
    if (m_background != NULL && m_background->IsValid()) {
        const BITMAPINFOHEADER& picture = m_background->info->bmiHeader;
        CRect frame(0, 0, picture.biWidth, abs(picture.biHeight));
        ::AdjustWindowRectEx(&frame, cs.style, FALSE, cs.dwExStyle);
        cs.x += (cs.cx - frame.Width()) / 2;
        cs.cx = frame.Width();
        cs.y += (cs.cy - frame.Height()) / 2;
        cs.cy = frame.Height();
    }
    return CWnd::PreCreateWindow(cs);
}

// WM_MOUSEMOVE: highlights what is under the mouse.
// 0x004054e0
void CMedicineShelf::OnMouseMove(UINT nFlags, CPoint point)
{
    TrackMouse(point);
    CWnd::OnMouseMove(nFlags, point);
}

// WM_LBUTTONDOWN: selects the highlighted medicine.
// 0x00405500
void CMedicineShelf::OnLButtonDown(UINT nFlags, CPoint point)
{
    SelectHighlighted(point);
    CWnd::OnLButtonDown(nFlags, point);
}

// Makes the highlighted medicine the selection.
// 0x00405520: the highlighted medicine (or none) becomes the selection; the parent hears of a change
// FIXED (was ORIGINAL QUIRK): update the highlight from `point` so clicking without a prior mouse move selects the item under the cursor
void CMedicineShelf::SelectHighlighted(CPoint point)
{
    BOOL changed = FALSE;
    if (m_cabinet == NULL)
        return;
    TrackMouse(point);
    RECT rect;
    if (m_hover != kNone) {
        GetItemRect(m_hover, &rect);
        InvalidateRect(&rect, TRUE);
    }
    if (m_selected != kNone) {
        GetItemRect(m_selected, &rect);
        InvalidateRect(&rect, TRUE);
    }
    if (m_selected != m_hover) {
        m_selected = m_hover;
        changed = TRUE;
    }
    Render();
    UpdateWindow();
    if (changed) {
        CWnd* parent = GetParent();
        if (parent != NULL)
            parent->PostMessage(WM_MEDICINE_SELECTED, 0, 0);
    }
}

// Moves the highlight to the medicine under the mouse.
// 0x004055f0: highlights the first medicine under point that can be given and is not the selection
void CMedicineShelf::TrackMouse(CPoint point)
{
    if (m_cabinet == NULL)
        return;
    CRect rect;
    int hit = kNone;
    for (int i = 0; i < m_cabinet->m_medicines.GetSize(); i++) {
        Medicine* medicine = m_cabinet->m_medicines[i];
        GetItemRect(i, &rect);
        if (medicine->IsAvailable() && rect.PtInRect(point) && i != m_selected) {
            hit = i;
            break;
        }
    }
    if (hit == kNone) {
        if (m_hover != kNone) {
            GetItemRect(m_hover, &rect);
            InvalidateRect(&rect, TRUE);
            // FIXED (was ORIGINAL BUG): clear m_hover before Render() so the unhovered medicine is redrawn faded
            m_hover = kNone;
            Render();
            UpdateWindow();
        }
        return;
    }
    if (hit != m_hover) {
        GetItemRect(hit, &rect);
        InvalidateRect(&rect, TRUE);
        if (m_hover != kNone) {
            GetItemRect(m_hover, &rect);
            InvalidateRect(&rect, TRUE);
        }
        m_hover = hit;
        Render();
        UpdateWindow();
    }
    RedrawWindow(NULL, NULL, kRedraw);
}

// WM_TIMER: repaints once a second so the countdowns move.
// 0x00405730
void CMedicineShelf::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId) {
        Render();
        RedrawWindow(NULL, NULL, kRedraw);
    }
    CWnd::OnTimer(nIDEvent);
}

// Adds a shelf line the medicines stand on.
// 0x00405770: at most 32 shelves (more are ignored)
void CMedicineShelf::AddShelf(int y, int left, int rightMargin, int gap)
{
    if (left == kDefault)
        left = kDefaultMargin;
    if (rightMargin == kDefault)
        rightMargin = kDefaultMargin;
    if (gap == kDefault)
        gap = kDefaultGap;
    if (m_shelfCount >= kMaxShelves || m_background == NULL || !m_background->IsValid())
        return;
    Shelf& shelf = m_shelves[m_shelfCount++];
    shelf.y = y;
    shelf.left = left;
    shelf.right = m_background->info->bmiHeader.biWidth - rightMargin;
    shelf.gap = gap;
}
