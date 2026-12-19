// CEyeView: the members of the creature's-view popup window (see eye_view.h): opening it where the
// player last left it, naming it after the selected creature, painting its camera, and following the
// creature each tick.
//
// Related files: eye_view.h, sfc_doc.cpp (creates the window, calls Track), creature.cpp and macro.cpp
// (call Retarget when the selection changes), registry.h ("EyePosn").
//
// Technical notes: Creatures2.exe class CEyeView. Class declaration: src/eye_view.h.
// The message map expanded (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x0041e860 scalar
// deleting destructor, 0x0041e9e0 _GetBaseMessageMap; 0x0041ee90 / 0x0041eea0 initialise a file-level CPoint (-1, -1).
#include <windows.h>
#include <string.h>
#include "eye_view.h"
#include "creature.h"
#include "macro.h"
#include "registry.h"
#include "world_geometry.h"

// RE_CLASS(CEyeView)
// RE_HOOK(CEyeView, 0x0041e7b0)
// RE_HOOK(~CEyeView, 0x0041e880)
// RE_HOOK(UpdateTitle, 0x0041e8f0)
// RE_HOOK(Retarget, 0x0041e9c0)
// RE_HOOK(GetMessageMap, 0x0041e9f0)
// RE_HOOK(OnPaint, 0x0041ea00)
// RE_HOOK(Open, 0x0041ea60)
// RE_HOOK(SavePosition, 0x0041ec10)
// RE_HOOK(OnSize, 0x0041ec50)
// RE_HOOK(OnQueryNewPalette, 0x0041ec80)
// RE_HOOK(Track, 0x0041ec90)

// MFC message map plumbing: messages the view does not handle go to CWnd.
static const AFX_MSGMAP* __stdcall CEyeView_GetBaseMessageMap()  // 0x0041e9e0
{
    return &CWnd::messageMap;
}

// The window messages the eye view handles.
// 0x00463e18: ON_WM_PAINT, ON_WM_SIZE, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE (AfxSig_vv 12, vwii 17, vW 23, bv 35)
static const AFX_MSGMAP_ENTRY CEyeView_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12, (AFX_PMSG)(void (CWnd::*)())(void (CEyeView::*)())&CEyeView::OnPaint},
    {WM_SIZE, 0, 0, 0, 17, (AFX_PMSG)(void (CWnd::*)(UINT, int, int))(void (CEyeView::*)(UINT, int, int))&CEyeView::OnSize},
    {WM_PALETTECHANGED, 0, 0, 0, 23, (AFX_PMSG)(void (CWnd::*)(CWnd*))(void (CEyeView::*)(CWnd*))&CEyeView::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, 35, (AFX_PMSG)(BOOL (CWnd::*)())(BOOL (CEyeView::*)())&CEyeView::OnQueryNewPalette},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CEyeView::messageMap = {&CEyeView_GetBaseMessageMap, CEyeView_messageEntries};

// Sets up the camera: centred on the selected creature's position, 128 x 128 pixels.
// LOGIC NOTE: g_macroTarget must already be set; it is not checked for NULL.
// 0x0041e7b0
CEyeView::CEyeView()
{
    m_y = 0;
    m_x = 0;
    m_tracking = 0;
    m_camera = new ViewCamera(this,
                              reinterpret_cast<Object*>(g_macroTarget)->Slota0(),
                              reinterpret_cast<Object*>(g_macroTarget)->Slota4(),
                              0x80, 0x80, 0, 0x62627562);  // the tag "bubb" (0x62627562) as a little-endian DWORD
}

// Deletes the camera the window owns.
// 0x0041e880
CEyeView::~CEyeView()
{
    delete m_camera;
}

static const UINT IDS_EYE_VIEW = 0xef26;  // the window title's prefix

// Sets the title bar to "<View> - <creature's name>", the prefix from the string table (translatable).
// LOGIC NOTE: the selected object is assumed to be a creature (only creatures can be viewed this way).
// 0x0041e8f0
void CEyeView::UpdateTitle()
{
    // "<title> - <the target creature's name>" (the name copied unchecked into 256 bytes)
    // ORIGINAL QUIRK: a name of 256 characters or more would overrun `name`; the game's naming paths keep names
    // far shorter, so this does not happen in practice.
    char name[0x100];
    strcpy(name, (LPCSTR)reinterpret_cast<Creature*>(g_macroTarget)->m_register.m_name);

    CString title;
    title.LoadString(IDS_EYE_VIEW);
    title += " - ";
    title += name;
    SetWindowText(title);
}

// A different creature was selected: retitle the window and jump to it on the next tick.
// 0x0041e9c0
void CEyeView::Retarget()
{
    UpdateTitle();
    m_tracking = 0;
}

// MFC message map lookup.
// 0x0041e9f0
const AFX_MSGMAP* CEyeView::GetMessageMap() const
{
    return &CEyeView::messageMap;
}

// Paints the window: the camera draws its part of the world.
// 0x0041ea00
void CEyeView::OnPaint()
{
    CPaintDC dc(this);
    m_camera->Draw(&dc);
}

// Creates the popup window, sizes it so its inside is 128 x 128 pixels, places it at the position saved in the
// registry ("EyePosn", default 0, 0) moved back inside the screen's work area if needed, and gives the camera
// the window to draw into. Returns TRUE when both the window and the camera are ready.
// 0x0041ea60
BOOL CEyeView::Open(LPCSTR title)
{
    POINT pos = {0, 0};
    HICON icon = AfxGetApp()->LoadIcon(0x80);
    HCURSOR cursor = AfxGetApp()->LoadStandardCursor(IDC_ARROW);
    BOOL created = CreateEx(0,
                            AfxRegisterWndClass(CS_VREDRAW | CS_HREDRAW, cursor, NULL, icon),
                            title, 0x90c00000, 0, 0, 0, 0,  // WS_POPUP | WS_VISIBLE | WS_CAPTION
                            g_mainFrame->m_hWnd, NULL, NULL);

    RECT rect = {0, 0, 0x80, 0x80};
    CalcWindowRect(&rect, 0);

    g_registry.GetPoint(FALSE, "EyePosn", &pos, pos);

    rect.right += pos.x - rect.left;
    rect.bottom += pos.y - rect.top;
    rect.left = pos.x;
    rect.top = pos.y;

    RECT work;
    if (SystemParametersInfo(SPI_GETWORKAREA, 0, &work, 0)) {
        if (work.right < rect.right) {
            OffsetRect(&rect, work.right - rect.right, 0);
        }
        if (work.bottom < rect.bottom) {
            OffsetRect(&rect, 0, work.bottom - rect.bottom);
        }
        if (rect.left < work.left) {
            OffsetRect(&rect, work.left - rect.left, 0);
        }
        if (rect.top < work.top) {
            OffsetRect(&rect, 0, work.top - rect.top);
        }
    }

    MoveWindow(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);
    UpdateTitle();
    // LOGIC NOTE: a bitwise AND of the two BOOLs; correct as long as both are 0 or 1.
    return m_camera->SetWindows(GetSafeHwnd(), GetSafeHwnd()) & created;
}

// Closing: remembers where the window was (for next time), then destroys it.
// 0x0041ec10
void CEyeView::SavePosition()
{
    RECT rect;
    ::GetWindowRect(m_hWnd, &rect);
    POINT topLeft;
    topLeft.x = rect.left;
    topLeft.y = rect.top;
    g_registry.SetPoint(FALSE, "EyePosn", topLeft);
    DestroyWindow();
}

// The window changed size: the camera's drawing surface follows.
// 0x0041ec50
void CEyeView::OnSize(UINT type, int cx, int cy)
{
    CWnd::Default();
    m_camera->Resize(type, cx, cy);
}

// Another program changed the palette: nothing to do.
// folded with 0x0041a030 (the in-image CWnd::DoDataExchange copy: `ret 4`)
void CEyeView::OnPaletteChanged(CWnd* focus)
{
}

// The window is getting focus: reports that it handled the palette (it does nothing).
// 0x0041ec80
BOOL CEyeView::OnQueryNewPalette()
{
    return TRUE;
}

// Called every tick. Finds the point to follow: the point where the creature holds what it carries (if it
// carries something and is awake and conscious, and the point is inside the world), otherwise the middle of
// the creature. The view then glides 16 pixels a tick towards it; on the first tick after a retarget, or
// when the target is more than 3/4 of the main view's width away, it jumps there instead.
// 0x0041ec90
void CEyeView::Track()
{
    Skeleton* target = reinterpret_cast<Skeleton*>(g_macroTarget);
    if (target == NULL) {
        return;
    }

    int x;
    int y;
    bool useCentre = true;

    if (target->m_carried != 0) {
        Object* carried = Object::FindByHandle(target->m_carried);
        if (carried == NULL) {
            target->m_carried = 0;
        // m_value352: asleep; m_value354: unconscious (see creature.h)
        } else if (target->m_value352 == 0 && target->m_value354 == 0 &&
                   g_defaultEntityField14 >= target->m_carryY) {
            x = target->m_carryX;
            y = target->m_carryY;
            useCentre = false;
        }
    }

    if (useCentre) {
        Object* object = reinterpret_cast<Object*>(g_macroTarget);
        int width = object->Slota8();
        x = object->Slota0();
        x = width / 2 + x;
        WrapX(&x);
        int height = object->Slotac();
        int top = object->Slota4();
        y = height / 2 + top;
    }

    // The horizontal distance the shorter way round the wrapping world.
    int delta = x - m_x;
    if (delta < -(g_defaultEntityField10 / 2)) {
        delta += g_defaultEntityField10;
    } else if (g_defaultEntityField10 / 2 < delta) {
        delta -= g_defaultEntityField10;
    }

    int viewWidth = (g_mainView->m_camera->m_view.right - g_mainView->m_camera->m_view.left) * 3;
    int absDelta = delta < 0 ? -delta : delta;

    if (m_tracking == 0 || viewWidth / 4 < absDelta) {
        m_x = x;
        m_y = y;
        m_tracking = 1;
    } else {
        // ORIGINAL QUIRK: the step is limited by comparing x and m_x directly, not the wrapped way. When the
        // shorter way crosses the world's seam (x is numerically on the other side), the first step overshoots
        // the comparison and the view snaps straight to the target instead of gliding. Only a visual jolt.
        if (delta > 0) {
            int next = m_x + 0x10;
            m_x = next;
            if (x < next) {
                m_x = x;
            }
        } else if (delta < 0) {
            int next = m_x - 0x10;
            m_x = next;
            if (next < x) {
                m_x = x;
            }
        }

        int cy = m_y;
        if (cy < y) {
            m_y = cy + 0x10;
            if (y < cy + 0x10) {
                m_y = y;
            }
        } else if (y < cy) {
            m_y = cy - 0x10;
            if (cy - 0x10 < y) {
                m_y = y;
            }
        }
    }

    // A 128 x 128 view centred on the point; a negative left edge is wrapped round the world.
    m_camera->m_view.left = m_x - 0x40;
    if (m_camera->m_view.left < 0) {
        m_camera->m_view.left += g_defaultEntityField10;
    }
    m_camera->m_view.top = m_y - 0x40;
    m_camera->m_view.right = m_camera->m_view.left + 0x80;
    m_camera->m_view.bottom = m_camera->m_view.top + 0x80;
}
