// The view camera: which part of the world a window shows (struct ViewCamera, declared in src/object.h; the main
// window's SFCView::m_camera and the creature eye view's own camera). Handles scrolling, smooth gliding and following
// the selected creature, and draws the world (background tiles, objects and creatures in plane order, weather) into
// the window's RenderTarget (src/render_target.cpp), either in full or only the queued dirty rectangles.
// Field names m_value40 .. m_value54 are the glide state: remaining distance (40 / 44), distance travelled (48 / 4c)
// and current speed (50 / 54), x and y respectively.
#include <windows.h>
#include <string.h>
#include "object.h"
#include "skeleton.h"
#include "creature.h"
#include "entity.h"
#include "world_geometry.h"
#include "sfc_view.h"
#include "macro.h"
#include "gallery.h"
#include "main_frame.h"
#include "map_data.h"
#include "room.h"
#include "weather_effect.h"
#include "image.h"
#include "render_target.h"

// RE_CLASS(ViewCamera)
// RE_HOOK(ScreenToWorld, 0x0041a0b0)
// RE_HOOK(ScrollBy, 0x0041a0e0)
// RE_HOOK(ScrollX, 0x0041a110)
// RE_HOOK(ScrollY, 0x0041a130)
// RE_HOOK(StopMomentum, 0x0041a2d0)
// RE_HOOK(Track, 0x0041a2f0)
// RE_HOOK(ScrollClamped, 0x0041a150)
// RE_HOOK(ScrollTo, 0x0041a3b0)
// RE_HOOK(JumpTo, 0x0041aa20)
// RE_HOOK(CentreOnTarget, 0x0041a4c0)
// RE_HOOK(JumpToTarget, 0x0041a580)
// RE_HOOK(CentreOn, 0x0041a640)
// RE_HOOK(FollowTarget, 0x0041a700)
// RE_HOOK(Glide, 0x0041a8c0)
// RE_HOOK(ViewCamera, 0x00419d40)
// RE_HOOK(~ViewCamera, 0x00419dc0)
// RE_HOOK(SetWindows, 0x00419df0)
// RE_HOOK(FreeSurfaces, 0x00419ea0)
// RE_HOOK(WriteRect, 0x00419ed0)
// RE_HOOK(Draw, 0x00419ef0)
// RE_HOOK(Resize, 0x00419f60)
// RE_HOOK(WorldToScreen, 0x0041a040)
// RE_HOOK(AddDirtyRect, 0x0041aab0)
// RE_HOOK(Update, 0x0041abe0)

// Converts a point in the window to world coordinates (wrapping x).
// 0x0041a0b0
POINT ViewCamera::ScreenToWorld(const POINT* screen)
{
    POINT world;
    int x = m_view.left + screen->x;
    int y = screen->y;
    int top = m_view.top;
    if (g_defaultEntityField10 <= x) {
        x = x - g_defaultEntityField10;
    }
    world.x = x;
    world.y = y + top;
    return world;
}

// Scrolls the view by (dx, dy), clamped to the world, and updates the main window's scroll bars.
// 0x0041a0e0
void ViewCamera::ScrollBy(int dx, int dy)
{
    if (dx == 0 && dy == 0) {
        return;
    }
    ScrollClamped(&dx, &dy);
    if (g_mainView != NULL) {
        ((SFCView*)g_mainView)->UpdateScrollRanges();
    }
}

// Scrolls horizontally; returns how far the view actually moved.
// 0x0041a110
int ViewCamera::ScrollX(int dx)
{
    int dy = 0;
    ScrollClamped(&dx, &dy);
    return dx;
}

// Scrolls vertically; returns how far the view actually moved (less at the top or bottom of the world).
// 0x0041a130
int ViewCamera::ScrollY(int dy)
{
    int dx = 0;
    ScrollClamped(&dx, &dy);
    return dy;
}

// Cancels any glide or follow in progress.
// 0x0041a2d0
void ViewCamera::StopMomentum()
{
    m_value40 = 0;
    m_value50 = 0;
    m_value48 = 0;
    m_value44 = 0;
    m_value54 = 0;
    m_value4c = 0;
    m_followed = NULL;
}

// TRUE when the selected creature is comfortably on screen (inside the middle two-thirds across and, away from
// the world's top and bottom, the middle half down), so following it needs no scroll.
// 0x0041a2f0
BOOL ViewCamera::Track()
{
    if (g_macroTarget == NULL) {
        return FALSE;
    }

    RECT zone;
    zone.top = m_view.top;
    zone.bottom = m_view.bottom;
    int sixth = (m_view.right - m_view.left) / 6;
    int height = m_view.bottom - m_view.top;
    zone.left = m_view.left + sixth;
    int quarter = height / 4;
    zone.right = m_view.right - sixth;

    if (m_view.bottom < g_defaultEntityField14) {
        zone.bottom -= quarter;
    }
    if (0 < m_view.top) {
        zone.top += quarter;
    }

    Creature* target = reinterpret_cast<Creature*>(g_macroTarget);
    POINT point;
    point.y = target->m_y;
    point.x = target->m_x;

    return PtInWorldRect(&zone, &point);
}

// Moves the view by *dx, *dy: x wraps round the world, y is clamped to it. Objects fixed to the screen (m_value14 1
// or 2, appears to mean screen-relative) are moved along with it. On return *dx / *dy hold the distance moved.
// 0x0041a150
void ViewCamera::ScrollClamped(int* dx, int* dy)
{
    int wrap = 0;
    int x = *dx + m_view.left;
    int y = m_view.top + *dy;

    if (x < 0) {
        x = x + g_defaultEntityField10;
        wrap = -1;
    } else if (g_defaultEntityField10 <= x) {
        x = x - g_defaultEntityField10;
        wrap = 1;
    }

    if (y < 0) {
        y = 0;
    } else if ((m_view.top - m_view.bottom) + g_defaultEntityField14 < y) {
        y = (m_view.top - m_view.bottom) + g_defaultEntityField14;
    }

    *dx = x - m_view.left;
    *dy = y - m_view.top;

    if (*dx != 0 || *dy != 0) {
        m_view.left = m_view.left + *dx;
        m_view.top = m_view.top + *dy;
        m_view.right = m_view.right + *dx;
        m_view.bottom = m_view.bottom + *dy;

        POSITION pos = g_objects.GetStartPosition();
        while (pos != NULL) {
            DWORD handle;
            Object* object;
            g_objects.GetNextAssoc(pos, handle, object);
            if (object == NULL) {  // FIXED (was ORIGINAL QUIRK): skip NULL map entries instead of aborting the walk early
                continue;
            }
            if (object->m_killed) {
                continue;
            }
            if (object->m_value14 == 2 || object->m_value14 == 1) {
                object->Slot68(*dx, *dy);
            }
        }
        m_moved = 1;
    }

    *dx = *dx + g_defaultEntityField10 * wrap;
}

// Starts a move of the view to (left, top), or centred on that point when mode != 0. Without smooth scrolling, or
// when the target is more than a screen away, it jumps; otherwise Glide carries it out over the next frames.
// 0x0041a3b0
void ViewCamera::ScrollTo(int left, int top, int mode)
{
    m_scrollMode = mode;
    if (mode != 0) {
        left -= (m_view.right - m_view.left) / 2;
        top -= (m_view.bottom - m_view.top) / 2;
    }
    if (!m_smooth && mode == 0) {
        // FIXED (was ORIGINAL QUIRK): clear glide state and return immediately after JumpTo.
        m_value40 = 0;
        m_value50 = 0;
        m_value48 = 0;
        m_value44 = 0;
        m_value54 = 0;
        m_value4c = 0;
        JumpTo(left, top);
        return;
    }
    int dx = left - m_view.left;
    int dy = top - m_view.top;
    if (dx <= -(g_defaultEntityField10 / 2)) {
        dx += g_defaultEntityField10;
    } else if (dx > g_defaultEntityField10 / 2) {
        dx -= g_defaultEntityField10;
    }
    if (mode == 0 && (dx > m_view.right - m_view.left || dx < m_view.left - m_view.right ||
                      dy > m_view.bottom - m_view.top || dy < m_view.top - m_view.bottom)) {
        m_value40 = 0;
        m_value50 = 0;
        m_value48 = 0;
        m_value44 = 0;
        m_value54 = 0;
        m_value4c = 0;
        JumpTo(left, top);
        return;
    }
    m_value40 = dx;
    m_value44 = dy;
    m_value50 = 0;
    m_value48 = 0;
    m_value54 = 0;
    m_value4c = 0;
}

// Moves the view straight to (left, top), keeping it inside the world vertically.
// 0x0041aa20
void ViewCamera::JumpTo(int left, int top)
{
    int oldRight = m_view.right;
    int oldLeft = m_view.left;
    int height = m_view.bottom - m_view.top;
    WrapX(&left);
    int newTop = top;
    if (top < 0) {
        newTop = 0;
    }
    if (g_defaultEntityField14 <= height + newTop) {
        newTop = g_defaultEntityField14 - height;
    }
    m_view.left = left;
    m_view.top = newTop;
    m_view.right = (oldRight - oldLeft) + left;
    m_view.bottom = height + newTop;
    m_moved = TRUE;
    if (g_mainView != NULL) {
        reinterpret_cast<SFCView*>(g_mainView)->UpdateScrollRanges();
    }
}

// Scrolls (gliding if enabled) so the selected creature sits centred across and 5/8 of the way down the view.
// 0x0041a4c0
void ViewCamera::CentreOnTarget()
{
    if (g_macroTarget == 0) {
        m_followed = NULL;
        return;
    }
    Creature* target = reinterpret_cast<Creature*>(g_macroTarget);
    int y = target->m_y;
    int x = target->m_x;
    RECT world;
    world.left = 0;
    world.top = 0;
    world.right = g_defaultEntityField10;
    world.bottom = g_defaultEntityField14;
    POINT point;
    point.x = target->m_x;
    point.y = target->m_y;
    if (PtInRect(&world, point)) {
        x = x - (m_view.right - m_view.left) / 2;
        int offset = (m_view.top - m_view.bottom) * 5;
        y = y + (offset / 8);
        if (x < 0) {
            ScrollTo(x + g_defaultEntityField10, y, 0);
            return;
        }
        if (g_defaultEntityField10 <= x) {
            x = x - g_defaultEntityField10;
        }
        ScrollTo(x, y, 0);
    }
}

// As CentreOnTarget, but jumps there at once.
// 0x0041a580
void ViewCamera::JumpToTarget()
{
    if (g_macroTarget == 0) {
        m_followed = NULL;
        return;
    }
    Creature* target = reinterpret_cast<Creature*>(g_macroTarget);
    int y = target->m_y;
    int x = target->m_x;
    RECT world;
    world.left = 0;
    world.top = 0;
    world.right = g_defaultEntityField10;
    world.bottom = g_defaultEntityField14;
    POINT point;
    point.x = target->m_x;
    point.y = target->m_y;
    if (PtInRect(&world, point)) {
        x = x - (m_view.right - m_view.left) / 2;
        int offset = (m_view.top - m_view.bottom) * 5;
        y = y + (offset / 8);
        if (x < 0) {
            JumpTo(x + g_defaultEntityField10, y);
            return;
        }
        if (g_defaultEntityField10 <= x) {
            x = x - g_defaultEntityField10;
        }
        JumpTo(x, y);
    }
}

// Jumps so the object is in the centre of the view.
// 0x0041a640
void ViewCamera::CentreOn(Object* object)
{
    if (object == NULL) {
        m_followed = NULL;
        return;
    }
    int x = object->Slota0();
    int y = object->Slota4();
    RECT world;
    world.left = 0;
    world.top = 0;
    world.right = g_defaultEntityField10;
    world.bottom = g_defaultEntityField14;
    POINT point;
    point.y = y;
    point.x = x;
    if (PtInRect(&world, point)) {
        x = x - (m_view.right - m_view.left) / 2;
        y = y - (m_view.bottom - m_view.top) / 2;
        if (x < 0) {
            JumpTo(x + g_defaultEntityField10, y);
            return;
        }
        if (g_defaultEntityField10 <= x) {
            x = x - g_defaultEntityField10;
        }
        JumpTo(x, y);
    }
}

// Called each tick to keep the selected creature in view: with plain scrolling it snaps once the creature leaves
// the Track zone; with smooth scrolling it accelerates (by 3, up to 25, scrolled at a third) towards it and slows down.
// 0x0041a700
void ViewCamera::FollowTarget()
{
    int dx = 0;
    if (g_macroTarget == 0) {
        m_followed = NULL;
        return;
    }
    if (m_followed != g_macroTarget) {
        m_followed = g_macroTarget;
    }
    Creature* target = reinterpret_cast<Creature*>(g_macroTarget);
    if (target == reinterpret_cast<Creature*>(g_object4805b0)) {
        return;
    }
    if (target->m_value14 == 1) {
        return;
    }
    if (m_smooth == 0 && Track()) {
        return;
    }
    int x = target->m_x - (m_view.right + m_view.left) / 2;
    int y = target->m_y - (m_view.bottom * 5 + m_view.top * 3) / 8;
    if (x < -(g_defaultEntityField10 / 2)) {
        x = x + g_defaultEntityField10;
    } else if (g_defaultEntityField10 / 2 <= x) {
        x = x - g_defaultEntityField10;
    }
    if (m_smooth == 0) {
        ScrollBy(x, y);
        return;
    }
    int dy = 0;
    if (x < -((m_view.right - m_view.left) / 4) && -0x19 < m_value50) {
        dx = -3;
    }
    if ((m_view.right - m_view.left) / 4 < x && m_value50 < 0x19) {
        dx = 3;
    }
    if (y < -((m_view.bottom - m_view.top) / 6) && -0x19 < m_value54) {
        dy = -3;
    }
    if ((m_view.bottom - m_view.top) / 6 < y && m_value54 < 0x19) {
        dy = 3;
    }
    dx = m_value50 + dx;
    dy = m_value54 + dy;
    m_value50 = dx;
    m_value54 = dy;
    ScrollBy(dx / 3, dy / 3);
    if (m_value50 > 0) {
        m_value50 = m_value50 - 1;
    } else if (m_value50 < 0) {
        m_value50 = m_value50 + 1;
    }
    if (m_value54 > 0) {
        m_value54 = m_value54 - 1;
        return;
    }
    if (m_value54 < 0) {
        m_value54 = m_value54 + 1;
    }
}

// One frame of a glide started by ScrollTo, per axis: speeds up by 2 while the distance left exceeds speed plus
// distance travelled, then slows by 2 (not below 4), and covers the last 1 or 2 pixels exactly. TRUE while moving.
// 0x0041a8c0
BOOL ViewCamera::Glide()
{
    if (m_smooth != 0 || m_scrollMode != 0) {
        if (m_value40 != 0 || m_value44 != 0) {
            int target = m_value40;
            int step;
            if (target < 0) {
                if (target < -2) {
                    step = m_value50;
                    if (target < step + -2 + m_value48) {
                        m_value50 = step + -2;
                    } else if (step + 2 < -3) {
                        m_value50 = step + 2;
                    } else {
                        m_value50 = -4;
                    }
                } else {
                    m_value50 = target;
                }
            } else if (target < 1) {
                m_value50 = 0;
            } else if (target < 3) {
                m_value50 = target;
            } else {
                step = m_value50;
                if (step + 2 + m_value48 < target) {
                    m_value50 = step + 2;
                } else if (step + -2 < 4) {
                    m_value50 = 4;
                } else {
                    m_value50 = step + -2;
                }
            }

            target = m_value44;
            if (target < 0) {
                if (target < -2) {
                    step = m_value54;
                    if (target < m_value4c + -2 + step) {
                        m_value54 = step + -2;
                    } else if (step + 2 < -3) {
                        m_value54 = step + 2;
                    } else {
                        m_value54 = -4;
                    }
                } else {
                    m_value54 = target;
                }
            } else if (target < 1) {
                m_value54 = 0;
            } else if (target < 3) {
                m_value54 = target;
            } else {
                step = m_value54;
                if (m_value4c + 2 + step < target) {
                    m_value54 = step + 2;
                } else if (step + -2 < 4) {
                    m_value54 = 4;
                } else {
                    m_value54 = step + -2;
                }
            }

            ScrollBy(m_value50, m_value54);
            m_value48 = m_value48 + m_value50;
            m_value4c = m_value4c + m_value54;
            m_value40 = m_value40 - m_value50;
            m_value44 = m_value44 - m_value54;
            return 1;
        }
        if (m_scrollMode != 0) {
            m_scrollMode = 0;
        }
    }
    return 0;
}

// Sets up a camera showing a width x height area at (left, top). `smooth` turns on gliding; `tag` names a gallery
// whose image, picked by the selected creature's genus, is drawn in the view's corner (the eye view; 0 for none).
// 0x00419d40
ViewCamera::ViewCamera(CWnd* owner, int left, int top, int width, int height, int smooth, DWORD tag)
{
    m_owner = owner;
    m_view.top = top;
    m_height = height;
    m_view.left = left;
    m_width = width;
    m_ready = 0;
    m_view.right = left + width;
    m_view.bottom = top + height;
    SetRectEmpty(&m_dirty);
    m_value40 = 0;
    m_value50 = 0;
    m_smooth = smooth;
    m_value44 = 0;
    m_value54 = 0;
    m_followed = NULL;
    m_tag = tag;
    m_backing = NULL;
    m_value68 = NULL;
    m_showMap = 0;
}

// Frees the tag image and the render target.
// 0x00419dc0
ViewCamera::~ViewCamera()
{
    if (m_backing != NULL) {
        ReleaseBacking(m_backing);
        m_backing = NULL;
    }
    FreeSurfaces();
    m_ready = 0;
}

// Creates the camera's render target for its window; a failure is fatal (ThrowLastError).
// 0x00419df0
BOOL ViewCamera::SetWindows(HWND window, HWND palette)
{
    // FIXED (was ORIGINAL QUIRK): removed unused GetWindowRect call; delete caught CMemoryException.
    (void)window;
    FreeSurfaces();
    BOOL created;
    try {
        m_value68 = new RenderTarget;
        created = m_value68->Create(palette);
    } catch (CMemoryException* e) {
        e->ReportError(MB_OK, 0);
        e->Delete();
        created = FALSE;
    }
    if (!created) {
        ThrowLastError();
    }
    return created;
}

// Deletes the render target.
// 0x00419ea0
void ViewCamera::FreeSurfaces()
{
    if (m_value68 != NULL) {
        delete m_value68;
        m_value68 = NULL;
    }
}

// Saves a rectangle of the drawn view to a file (see RenderTarget::WriteRect).
// 0x00419ed0
BOOL ViewCamera::WriteRect(CFile* file, RECT* rect)
{
    if (m_value68 == NULL) {
        return FALSE;
    }
    return m_value68->WriteRect(file, rect);
}

// The window's paint handler: forces a full redraw; a fatal render error closes the game.
// 0x00419ef0
void ViewCamera::Draw(CDC* dc)
{
    (void)dc;
    m_ready = TRUE;
    m_moved = TRUE;
    try {
        Update();
    } catch (CRenderException&) {
        if (g_mainFrame != NULL && ((CWnd*)g_mainFrame)->m_hWnd != NULL) {
            PostMessageA(((CWnd*)g_mainFrame)->m_hWnd, WM_CLOSE, 0, 0);
        }
    }
}

// Follows the window's new size: resizes the view (kept above the world's bottom) and its surface, then redraws.
// 0x00419f60
void ViewCamera::Resize(UINT type, int cx, int cy)
{
    (void)type;
    if (cx == 0 || cy == 0) {
        return;
    }
    try {
        m_view.right = m_view.left + cx;
        m_view.bottom = m_view.top + cy;
        if (m_view.bottom > g_defaultEntityField14) {
            m_view.top = m_view.top - m_view.bottom + g_defaultEntityField14;
            m_view.bottom = g_defaultEntityField14;
        }
        m_moved = TRUE;
        if (m_value68 == NULL) {
            return;
        }
        if (!m_value68->Resize()) {
            ThrowLastError();
            return;
        }
        Update();
    } catch (CRenderException&) {
        if (g_mainFrame != NULL && ((CWnd*)g_mainFrame)->m_hWnd != NULL) {
            PostMessageA(((CWnd*)g_mainFrame)->m_hWnd, WM_CLOSE, 0, 0);
        }
    }
}

// Converts a world rectangle to window coordinates, moving it by a world width if that brings it on screen.
// 0x0041a040
RECT ViewCamera::WorldToScreen(const RECT* world)
{
    int x = world->left - m_view.left;
    if (x > m_view.left - m_view.right + g_defaultEntityField10) {
        x -= g_defaultEntityField10;
    } else if (x < m_view.right - g_defaultEntityField10 - m_view.left) {
        x += g_defaultEntityField10;
    }
    RECT screen;
    screen.left = x;
    screen.top = world->top - m_view.top;
    screen.right = world->right - world->left + x;
    screen.bottom = world->bottom - m_view.top;
    return screen;
}

RECT g_dirtyRects[640];  // 0x00477188
int g_dirtyRectCount;    // 0x00479990

// Queues a world rectangle for redrawing on the next frame (e.g. where an object was and now is).
// FIXED (was ORIGINAL BUG): bounds-check g_dirtyRectCount against 640; when full, merge into the last entry and
// request a full redraw instead of writing past g_dirtyRects.
// 0x0041aab0
void ViewCamera::AddDirtyRect(RECT* rect)
{
    // Moved by a world width when it is more than half a world from the view (the world wraps), made exclusive, and
    // dropped when it misses the view. Otherwise the first queued rectangle it overlaps grows to cover it, or it is
    // queued.
    int left = rect->left;
    int top = rect->top;
    int bottom = rect->bottom + 1;
    int dx = left - m_view.left;
    if (dx > g_defaultEntityField10 / 2) {
        left -= g_defaultEntityField10;
    } else if (dx < -(g_defaultEntityField10 / 2)) {
        left += g_defaultEntityField10;
    }
    int right = rect->right - rect->left + 1 + left;
    if (left > m_view.right || top > m_view.bottom || right < m_view.left || bottom < m_view.top) {
        return;
    }
    RECT* queued = g_dirtyRects;
    for (int n = g_dirtyRectCount; n != 0; n--, queued++) {
        // (a grown rectangle is not re-checked against the others, so the queue can hold overlapping ones)
        if (left <= queued->right && top <= queued->bottom && right >= queued->left && bottom >= queued->top) {
            if (queued->left < left) left = queued->left;
            queued->left = left;
            queued->top = queued->top < top ? queued->top : top;
            queued->right = queued->right > right ? queued->right : right;
            queued->bottom = queued->bottom > bottom ? queued->bottom : bottom;
            return;
        }
    }
    if (g_dirtyRectCount >= 640) {
        RECT* last = &g_dirtyRects[639];
        if (left < last->left) last->left = left;
        if (top < last->top) last->top = top;
        if (right > last->right) last->right = right;
        if (bottom > last->bottom) last->bottom = bottom;
        m_moved = TRUE;
        return;
    }
    queued->left = left;
    queued->top = top;
    queued->right = right;
    queued->bottom = bottom;
    g_dirtyRectCount++;
}

// The world renderer (0x0041abe0) and its data. The render system's globals it uses: the main view's tile size and
// columns (src/sfc_doc.h), the flash count, the cursor surfaces (src/sfc_view.h).
extern int g_value480518;  // 0x00480518 the tile height (0x96)
extern int g_value48051c;  // 0x0048051c the tile width (0x90)
extern int g_value482ce4;  // 0x00482ce4 the screen flashes left (Update shows one per call)
int g_renderReady = 1;     // 0x00471568 the render system is up (Update draws nothing while 0)
DWORD g_flashColours[7] = {0, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0};  // 0x0047156c by flashes left
DdSurface* g_backSurface;  // 0x00480000 the surface the cursor sprite is drawn on and restored from
int g_entityViewIndex[640];  // 0x00476788 Update's entities in view: their g_entities indices
int g_entityViewPlane[640];  // 0x00475d88 and planes (0x7fff once drawn)

// RenderSystem.h's DirectDraw check (inlined): a failed call records where it was, ThrowLastError, and Update returns
static const char kRenderSystemFile[] = "C:\\C2Dev\\Small Furries\\RenderSystem.h";
static const int RENDER_ERROR_FILE_SIZE = 0x104;
#define RENDER_CHECK(expr, line)                                          \
    g_renderResult = (expr);                                              \
    if (!DD_ACCEPTABLE(g_renderResult)) {                                 \
        g_renderErrorLine = (line);                                       \
        lstrcpynA(g_renderErrorFile, kRenderSystemFile, RENDER_ERROR_FILE_SIZE); \
        ThrowLastError();                                                 \
        return;                                                           \
    }

static const DWORD SURFACE_DESC_SIZE = 0x6c;           // sizeof (DDSURFACEDESC) on the target
static const DWORD BLT_WAIT_ASYNC = 0x1000200;          // DDBLT_WAIT | DDBLT_ASYNC
static const DWORD BLT_WAIT_ASYNC_KEYSRC = 0x1008200;   // DDBLT_WAIT | DDBLT_KEYSRC | DDBLT_ASYNC
static const int CURSOR_SIZE = 0x40;                    // the cursor sprite is at most 64 x 64
static const int PLANE_DRAWN = 0x7fff;                  // g_entityViewPlane: drawn (and above every real plane)
static const int MAP_SLOT_COUNT = 300;                  // MapData::m_slots
static const DWORD OBJECT_FLAG_CARRIER = 8;             // Object::m_flags: a vehicle (its carrying area is outlined)

// The entities overlapping the view into g_entityViewIndex / g_entityViewPlane; their count
static int CollectEntities(RECT* view)
{
    int count = 0;
    for (int k = 0; k < g_entities.m_nSize; k++) {
        Entity* ent = (Entity*)g_entities.m_pData[k];
        if (ent != NULL && ent->IsInView(view)) {
            if (count >= 640) {
                break;
            }
            g_entityViewIndex[count] = k;
            g_entityViewPlane[count] = ent->GetPlane();
            count++;
        }
    }
    return count;
}

// The collected entity of the lowest plane below 0x7fff (its slot in *slot), NULL when none is left
static Entity* LowestEntity(int count, int* slot)
{
    int lowest = PLANE_DRAWN;
    for (int k = 0; k < count; k++) {
        if (g_entityViewPlane[k] < lowest) {
            lowest = g_entityViewPlane[k];
            *slot = k;
        }
    }
    if (lowest == PLANE_DRAWN) {
        return NULL;
    }
    return (Entity*)g_entities.m_pData[g_entityViewIndex[*slot]];
}

// Draws one frame of the view.
// 0x0041abe0
void ViewCamera::Update()
{
    // Nothing until the camera and the render system are ready. `screen` is the cursor sprite's rectangle moved by the main
    // camera's view (this camera's own view for the main camera; else the difference of the two views' corners, both
    // wrapped). While screen flashes are left, one is shown instead (everything is redrawn afterwards). Otherwise the
    // surface is locked and drawn: everything (m_moved), or only the queued dirty rectangles; then unlocked and put on
    // the window. The map overlay (m_showMap: room outlines and lines, the vehicles' carrying areas) and m_dirty's outline
    // follow.
    if (!m_ready || !g_renderReady || m_value68 == NULL || g_mainView == NULL || g_mainView->m_camera == NULL) {
        return;
    }
    RECT screen;
    CopyRect(&screen, &g_cursorScreenRect);
    int dx;
    int dy;
    if (g_mainView->m_camera == this) {
        dx = m_view.left;
        dy = m_view.top;
    } else {
        RECT main = g_mainView->m_camera->m_view;
        RECT mine = m_view;
        WrapRect(&main);
        WrapRect(&mine);
        dx = main.left - mine.left;
        dy = main.top - mine.top;
    }
    screen.left += dx;
    screen.right += dx;
    screen.top += dy;
    screen.bottom += dy;
    if (g_value482ce4 != 0) {
        g_dirtyRectCount = 0;
        m_moved = TRUE;
        if (!m_value68->Flash(g_flashColours[g_value482ce4])) {
            ThrowLastError();
        }
        g_value482ce4--;
        return;
    }
    RenderTarget* target = m_value68;
    if (target->m_surface == NULL) {
        return;
    }
    DdSurfaceDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = SURFACE_DESC_SIZE;
    desc.lpSurface = NULL;
    RENDER_CHECK(target->m_surface->Lock(NULL, &desc, 0, NULL), 0x104);
    if (desc.lpSurface == NULL) {
        target->m_surface->Unlock(NULL);
        return;
    }
    target->m_bits = (WORD*)desc.lpSurface;
    target->m_pitch = desc.lPitch >> 1;
    int slot = 0;
    if (m_moved) {
        // everything: the tiles (columns wrapped to the map), the entities in plane order, the weather
        if (g_mainView->m_camera == this) {
            g_dirtyRectCount = 0;
        }
        if (g_map != NULL && g_map->m_backing != NULL && g_value480518 > 0 && g_value48051c > 0 && g_mapHeight > 0) {
            for (int row = m_view.top / g_value480518; row <= (m_view.bottom - 1) / g_value480518; row++) {
                for (int column = m_view.left / g_value48051c; column <= (m_view.right - 1) / g_value48051c; column++) {
                    // RECONSTRUCTION NOTE: g_mapHeight is in fact the number of tile columns and g_mapWidth the number of
                    // rows (the world width is g_mapHeight * tile width); the names are early guesses kept for consistency.
                    int wrapped = column % g_mapHeight;
                    if (wrapped < 0) wrapped += g_mapHeight;
                    g_map->m_backing->Image(wrapped * g_mapWidth + row).Draw(m_value68, g_value48051c * wrapped,
                                                                             g_value480518 * row, &m_view);
                }
            }
        }
        int count = CollectEntities(&m_view);
        for (Entity* entity; (entity = LowestEntity(count, &slot)) != NULL;) {
            entity->m_owner->Image(entity->m_flag8).DrawMasked(m_value68, entity->m_field10, entity->m_field14, &m_view);
            g_entityViewPlane[slot] = PLANE_DRAWN;
        }
        for (CWeatherEffect* effect = g_weatherEffects; effect != NULL;) {
            effect = effect->Draw(m_value68, &m_view, 0, 0);
        }
        if (g_mainView->m_camera == this) {
            // the main view: unlocked, the cursor sprite saved and drawn, the whole surface shown; the cursor's place queued
            m_value68->m_bits = NULL;
            RENDER_CHECK(m_value68->m_surface->Unlock(NULL), 0x10c);
            if (g_cursorSave != NULL && g_backSurface != NULL && g_cursorSurface != NULL) {
                RENDER_CHECK(g_cursorSave->Blt(&g_cursorSourceRect, g_backSurface, &g_cursorScreenRect, BLT_WAIT_ASYNC, NULL), 0x1bf);
                RENDER_CHECK(g_backSurface->Blt(&g_cursorScreenRect, g_cursorSurface, &g_cursorSourceRect, BLT_WAIT_ASYNC_KEYSRC, NULL), 0x1c0);
                g_cursorSaved = TRUE;
            }
            if (!m_value68->PresentWindow()) {
                ThrowLastError();
                return;
            }
            RECT dirty = screen;
            g_mainView->m_camera->AddDirtyRect(&dirty);
        } else {
            // another view: unlocked, the cursor sprite (up to 64 x 64, clipped to the view) drawn at its place, the tag
            // image (m_tag: frame = the macro target's genus - 1, at the view's corner), the whole surface shown
            m_value68->m_bits = NULL;
            RENDER_CHECK(m_value68->m_surface->Unlock(NULL), 0x10c);
            DdSurface* surface = m_value68->m_surface;
            int width = m_view.right - m_view.left;
            int height = m_view.bottom - m_view.top;
            RECT from;
            RECT to;
            if (screen.left < 0) {
                to.left = 0;
                from.left = -screen.left;
            } else {
                to.left = screen.left;
                from.left = 0;
            }
            if (screen.top < 0) {
                to.top = 0;
                from.top = -screen.top;
            } else {
                to.top = screen.top;
                from.top = 0;
            }
            // (when the cursor is off this view the rectangle comes out inverted; Blt then fails with
            // DDERR_INVALIDRECT, which DD_ACCEPTABLE lets pass)
            int across = width - screen.left - 1;
            if (across > CURSOR_SIZE) {
                across = CURSOR_SIZE;
            }
            to.right = screen.left + across;
            from.right = across;
            int down = height - screen.top - 1;
            if (down > CURSOR_SIZE) {
                down = CURSOR_SIZE;
            }
            from.bottom = down;
            to.bottom = down + screen.top;
            if (g_cursorSurface != NULL) {
                RENDER_CHECK(surface->Blt(&to, g_cursorSurface, &from, BLT_WAIT_ASYNC_KEYSRC, NULL), 0x1e7);
            }
            if (m_tag != 0 && g_macroTarget != NULL) {
                memset(&desc, 0, sizeof(desc));
                desc.dwSize = SURFACE_DESC_SIZE;
                desc.lpSurface = NULL;
                RENDER_CHECK(m_value68->m_surface->Lock(NULL, &desc, 0, NULL), 0x104);
                if (desc.lpSurface != NULL) {
                    m_value68->m_bits = (WORD*)desc.lpSurface;
                    m_value68->m_pitch = desc.lPitch >> 1;
                    if (m_backing == NULL) {
                        m_backing = AcquireBacking(m_tag, 0, 3, 0);
                        if (m_backing != NULL) {
                            CClassifier classifier = ((Object*)g_macroTarget)->GetClassifier();
                            m_backing->Image((classifier.m_ids & 0xff) - 1).DrawMasked(m_value68, m_view.left, m_view.top,
                                                                                        &m_view);
                        } else {
                            m_tag = 0;
                        }
                    } else {
                        CClassifier classifier = ((Object*)g_macroTarget)->GetClassifier();
                        CImage& image = m_backing->Image((classifier.m_ids & 0xff) - 1);
                        if (image.Lock()) {
                            DrawPixelsMasked(&image.m_data, m_value68, m_view.left, m_view.top, image.m_dim10, image.m_dim12,
                                             &m_view);
                        }
                    }
                }
                m_value68->m_bits = NULL;
                RENDER_CHECK(m_value68->m_surface->Unlock(NULL), 0x10c);
            }
            if (!m_value68->PresentWindow()) {
                ThrowLastError();
                return;
            }
        }
        m_moved = FALSE;
    } else {
        // the dirty rectangles (the cursor's place queued first), last first, each clipped to the view: its tiles, its
        // entities in plane order (both placed at the rectangle's offset in the view); then the weather and the tag image
        RECT dirty = screen;
        g_mainView->m_camera->AddDirtyRect(&dirty);
        if (g_dirtyRectCount != 0) {
            RECT* queued = &g_dirtyRects[g_dirtyRectCount - 1];
            for (int n = g_dirtyRectCount; n != 0; n--, queued--) {
                RECT clip = *queued;
                if (clip.left < m_view.left) {
                    clip.left = m_view.left;
                }
                if (clip.top < m_view.top) {
                    clip.top = m_view.top;
                }
                if (clip.right > m_view.right) {
                    clip.right = m_view.right;
                }
                if (clip.bottom > m_view.bottom) {
                    clip.bottom = m_view.bottom;
                }
                int offsetX = clip.left - m_view.left;
                int offsetY = clip.top - m_view.top;
                if (g_map != NULL && g_map->m_backing != NULL && g_value480518 > 0 && g_value48051c > 0 && g_mapHeight > 0) {
                    for (int row = clip.top / g_value480518; row <= (clip.bottom - 1) / g_value480518; row++) {
                        for (int column = clip.left / g_value48051c; column <= (clip.right - 1) / g_value48051c; column++) {
                            int wrapped = column % g_mapHeight;
                            if (wrapped < 0) wrapped += g_mapHeight;
                            CImage& tile = g_map->m_backing->Image(wrapped * g_mapWidth + row);
                            if (tile.Lock()) {
                                DrawPixelsAt(&tile.m_data, m_value68, wrapped * g_value48051c, g_value480518 * row, tile.m_dim10,
                                             tile.m_dim12, &clip, offsetX, offsetY);
                            }
                        }
                    }
                }
                int count = CollectEntities(&clip);
                for (Entity* entity; (entity = LowestEntity(count, &slot)) != NULL;) {
                    entity->m_owner->Image(entity->m_flag8).DrawMaskedAt(m_value68, entity->m_field10, entity->m_field14, &clip,
                                                                        offsetX, offsetY);
                    g_entityViewPlane[slot] = PLANE_DRAWN;
                }
            }
        }
        for (CWeatherEffect* effect = g_weatherEffects; effect != NULL;) {
            effect = effect->Draw(m_value68, &m_view, 0, 0);
        }
        if (m_tag != 0 && g_macroTarget != NULL) {
            if (m_backing == NULL) {
                m_backing = AcquireBacking(m_tag, 0, 3, 0);
                if (m_backing == NULL) {
                    m_tag = 0;
                }
            }
            if (m_backing != NULL) {
                CClassifier classifier = ((Object*)g_macroTarget)->GetClassifier();
                CImage& image = m_backing->Image((classifier.m_ids & 0xff) - 1);
                if (image.Lock()) {
                    DrawPixelsMasked(&image.m_data, m_value68, m_view.left, m_view.top, image.m_dim10, image.m_dim12, &m_view);
                }
            }
        }
        m_value68->m_bits = NULL;
        RENDER_CHECK(m_value68->m_surface->Unlock(NULL), 0x10c);
        // shown rectangle by rectangle (relative to the view); the main view saves and
        // draws the cursor sprite first, and queues the cursor's place again afterwards
        if (g_mainView->m_camera == this && g_cursorSave != NULL && g_backSurface != NULL && g_cursorSurface != NULL) {
            RENDER_CHECK(g_cursorSave->Blt(&g_cursorSourceRect, g_backSurface, &g_cursorScreenRect, BLT_WAIT_ASYNC, NULL), 0x1bf);
            RENDER_CHECK(g_backSurface->Blt(&g_cursorScreenRect, g_cursorSurface, &g_cursorSourceRect, BLT_WAIT_ASYNC_KEYSRC, NULL), 0x1c0);
            g_cursorSaved = TRUE;
        }
        if (g_dirtyRectCount != 0) {
            RECT* queued = &g_dirtyRects[g_dirtyRectCount - 1];
            for (int n = g_dirtyRectCount; n != 0; n--, queued--) {
                RECT shown = *queued;
                if (shown.left < m_view.left) {
                    shown.left = m_view.left;
                }
                if (shown.top < m_view.top) {
                    shown.top = m_view.top;
                }
                if (shown.right > m_view.right) {
                    shown.right = m_view.right;
                }
                if (shown.bottom > m_view.bottom) {
                    shown.bottom = m_view.bottom;
                }
                shown.left -= m_view.left;
                shown.top -= m_view.top;
                shown.right -= m_view.left;
                shown.bottom -= m_view.top;
                if (!m_value68->PresentRect(&shown)) {
                    ThrowLastError();
                    return;
                }
            }
        }
        if (g_mainView->m_camera == this) {
            g_dirtyRectCount = 0;
            RECT again = screen;
            g_mainView->m_camera->AddDirtyRect(&again);
        }
    }
    if (m_showMap && g_map != NULL) {
        m_value68->BeginOverlay();
        for (int k = 0; k < MAP_SLOT_COUNT; k++) {
            CRoom* room = (CRoom*)g_map->m_slots[k];
            if (room == NULL) {
                continue;
            }
            RECT* bound = room->GetRect();
            RECT corners = *bound;
            if (m_value68->OutlineRect(m_view, *bound)) {
                POINT origin = {m_view.left, m_view.top};
                POINT corner = {corners.left, corners.bottom};
                m_value68->MoveTo(&origin, &corner);
                for (int i = 0; i < room->GetPointCount(); i++) {
                    CPoint* point = room->GetPoint(&i);
                    m_value68->LineTo(origin, point->x + corner.x, corner.y - point->y);
                }
            }
        }
        POSITION position = g_objects.GetStartPosition();
        while (position != NULL) {
            DWORD handle;
            Object* object;
            g_objects.GetNextAssoc(position, handle, object);
            if (object == NULL) {
                continue;
            }
            if (object->m_killed) {
                continue;
            }
            if (object->m_flags & OBJECT_FLAG_CARRIER) {
                RECT area;
                object->GetCompoundBound(&area);
                m_value68->OutlineRect(m_view, area);
            }
        }
        m_value68->EndOverlay();
    }
    if (m_dirty.left < m_dirty.right) {
        m_value68->OutlineRectOnce(&m_dirty, &m_view);
    }
}
