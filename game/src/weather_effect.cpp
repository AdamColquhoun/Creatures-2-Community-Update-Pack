// CWeatherEffect: the members of a rain area (see weather_effect.h): creation and removal from the global
// list, saving / loading, the per-tick fall and wind drift, and drawing the rain texture into the screen
// buffer.
//
// Related files: weather_effect.h, rain_cloud.cpp (the owner), room.h (the wind, GetPoint80), gallery.h
// (AcquireBacking / ReleaseBacking), render_target.h (the screen buffer).
//
// Technical notes: Creatures2.exe class CWeatherEffect. Class declaration: src/weather_effect.h.
// Expanded from IMPLEMENT_SERIAL(CWeatherEffect, CObject, VERSIONABLE_SCHEMA | 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0045cef0 scalar deleting destructor, the exception frames.
#include <windows.h>
#include "weather_effect.h"
#include "object.h"
#include "room.h"
#include "entity.h"
#include "gallery.h"
#include "render_target.h"

// RE_CLASS(CWeatherEffect)
// RE_HOOK(CreateObject, 0x0045cde0)
// RE_HOOK(GetRuntimeClass, 0x0045ce40)
// RE_HOOK(CWeatherEffect, 0x0045ce90)
// RE_HOOK(CWeatherEffect, 0x0045cf10)
// RE_HOOK(~CWeatherEffect, 0x0045d040)
// RE_HOOK(Serialize, 0x0045d100)
// RE_HOOK(Update, 0x0045d860)
// RE_HOOK(MoveTo, 0x0045da00)
// RE_HOOK(MoveBy, 0x0045da70)
// RE_HOOK(operator>>, 0x0045ce70)
// RE_HOOK(Draw, 0x0045d3d0)

// MFC run-time class plumbing: tells MFC that a CWeatherEffect is a kind of CObject.
static CRuntimeClass* __stdcall CWeatherEffect_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CWeatherEffect::classCWeatherEffect = {
    "CWeatherEffect", sizeof(CWeatherEffect), 0x80000001, &CWeatherEffect::CreateObject, &CWeatherEffect_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CWeatherEffect(RUNTIME_CLASS(CWeatherEffect));

// MFC factory: makes an empty effect for the loader to fill in.
// 0x0045cde0
CObject* __stdcall CWeatherEffect::CreateObject()
{
    return new CWeatherEffect;
}

// MFC run-time type information.
// 0x0045ce40
CRuntimeClass* CWeatherEffect::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CWeatherEffect::classCWeatherEffect;
}

// An empty effect for the loader: a 100 x 100 area at (0, 0), rain off, no sprite file yet (Serialize
// loads it). It is put at the head of the global list.
// 0x0045ce90
CWeatherEffect::CWeatherEffect()
{
    m_width = 100;
    m_height = 100;
    m_next = NULL;
    m_backing = NULL;
    m_x = 0;
    m_y = 0;
    m_slant = 0;
    m_field20 = 0;
    m_field24 = 8;
    m_field28 = 0;
    m_field2c = 0;
    m_kind = 7;
    m_bounds.left = 0;
    m_bounds.right = 101;
    m_bounds.top = 0;
    m_bounds.bottom = 101;
    m_next = g_weatherEffects;
    g_weatherEffects = this;
}

// A new effect covering `area`, drawn with image `kind` of the shared "rain" sprite file (12 images),
// rain off. It is put at the head of the global list.
// 0x0045cf10
CWeatherEffect::CWeatherEffect(const RECT* area, int kind)
{
    m_field20 = 0;
    m_next = NULL;
    // FIXED (was ORIGINAL BUG): removed unchecked debug-string dereference of m_backing (which is NULL if
    // the 'rain' gallery failed to load).
    // FIXED (was ORIGINAL QUIRK): removed unused wsprintfA debug message that was built and never shown.
    m_backing = AcquireBacking(0x6e696172, 0, 0xc, 0);  // 'rain' (0x6e696172) as a little-endian DWORD
    m_x = area->left;
    m_y = area->top;
    m_width = area->right - area->left;
    m_slant = 0;
    m_height = area->bottom - area->top;
    m_field20 = 0;
    m_field24 = 8;
    m_field28 = 0;
    m_field2c = 0;
    m_kind = kind;
    // The covered rectangle. m_slant was just set to 0, so only the second branch can run (shared inline code).
    int slant = m_slant;
    int right;
    if (slant < 0) {
        m_bounds.left = ((m_height * slant) >> 8) + m_x;
        right = m_x + 1 + m_width;
    } else {
        m_bounds.left = m_x;
        right = ((m_height * slant) >> 8) + m_x + 1 + m_width;
    }
    m_bounds.right = right;
    m_bounds.top = m_y;
    m_bounds.bottom = m_y + 1 + m_height;
    m_next = g_weatherEffects;
    g_weatherEffects = this;
}

// Takes the effect off the global list and releases its share of the rain sprite file.
// FIXED (was ORIGINAL QUIRK): removed unused wsprintfA debug messages that were built and never shown.
// FIXED (was ORIGINAL BUG): do not dereference m_backing when NULL, and guard list unlink and ReleaseBacking.
// 0x0045d040
CWeatherEffect::~CWeatherEffect()
{
    if (g_weatherEffects == this) {
        g_weatherEffects = m_next;
    } else if (g_weatherEffects != NULL) {
        CWeatherEffect* prev = g_weatherEffects;
        CWeatherEffect* cur = g_weatherEffects->m_next;
        while (cur != NULL && cur != this) {
            prev = cur;
            cur = cur->m_next;
        }
        if (cur == this) {
            prev->m_next = m_next;
        }
    }
    if (m_backing != NULL) {
        ReleaseBacking(m_backing);
        m_backing = NULL;
    }
}

// Loads an effect pointer from a saved world (MFC's typed extraction operator).
// 0x0045ce70
CArchive& __stdcall operator>>(CArchive& ar, CWeatherEffect*& pOb)
{
    pOb = (CWeatherEffect*)ar.ReadObject(RUNTIME_CLASS(CWeatherEffect));
    return ar;
}

// Saves or loads the effect: the lightning flash count, the sprite file, the area, the motion fields, the
// covered rectangle and the image number.
// LOGIC NOTE: g_value482ce4 is a single global (the screen flashes still to show), yet every effect saves and
// loads it, so the value from the last effect loaded is the one that counts.
// FIXED (was ORIGINAL QUIRK): removed unused "Serializing" debug message that was built and never shown.
// 0x0045d100
void CWeatherEffect::Serialize(CArchive& ar)
{
    if (ar.IsLoading()) {
        ar >> g_value482ce4;
        ar >> m_backing;
        ar >> m_x >> m_y >> m_width >> m_height;
        ar >> m_slant >> m_field20 >> m_field24;
        ar >> m_field28;
        ar >> m_field2c;
        ar.Read(&m_bounds, sizeof(RECT));
        ar >> m_kind;
    } else {
        ar << g_value482ce4;
        ar << m_backing;
        ar << m_x << m_y << m_width << m_height;
        ar << m_slant << m_field20 << m_field24;
        ar << m_field28;
        ar << m_field2c;
        ar.Write(&m_bounds, sizeof(RECT));
        ar << m_kind;
    }
}

// The rain's tick. Nothing while off. Starting: the front falls m_field24 pixels a tick until it reaches the
// bottom, then the rain is simply on. Stopping: the tail falls the same way until the rain is off. The slant
// moves a tenth of the way towards three times the wind of the room at the area's centre, the covered
// rectangle follows it, the old and new areas are redrawn, and the texture scrolls down by the fall speed.
// 0x0045d860
void CWeatherEffect::Update()
{
    RECT dirty = m_bounds;
    if (m_field28 == 0) {
        return;
    }
    if (m_field28 == 2) {
        m_field2c += m_field24;
        if (m_field2c > m_height) {
            m_field2c = 0;
            m_field28 = 1;
        }
    } else if (m_field28 == 3) {
        m_field2c += m_field24;
        if (m_field2c > m_height) {
            m_field2c = 0;
            m_field28 = 0;
        }
    }
    CRoom* room = g_map->RoomAt((m_x * 2 + m_width) / 2, (m_y + m_height + m_y) / 2);
    if (room != NULL) {
        POINT wind;
        room->GetPoint80(&wind);
        m_slant = (wind.x * 3 - m_slant) / 10 + m_slant;
    }
    if (m_slant < 0) {
        m_bounds.left = (m_slant * m_height >> 8) + m_x;
        m_bounds.right = m_x + 1 + m_width;
    } else {
        m_bounds.left = m_x;
        m_bounds.right = (m_slant * m_height >> 8) + m_x + 1 + m_width;
    }
    m_bounds.top = m_y;
    m_bounds.bottom = m_y + 1 + m_height;
    if (m_bounds.left < dirty.left) {
        dirty.left = m_bounds.left;
    }
    if (dirty.right < m_bounds.right) {
        dirty.right = m_bounds.right;
    }
    // Subtracting moves the texture's starting row back, so the drops move down the screen.
    m_field20 = (m_field20 - m_field24) & 0x3f;
    g_mainView->m_camera->AddDirtyRect(&dirty);
}

// Moves the area's top-left corner to (x, y); the covered rectangle follows (allowing for the slant).
// 0x0045da00
void CWeatherEffect::MoveTo(int x, int y)
{
    int slant = m_slant;
    m_x = x;
    m_y = y;
    if (slant < 0) {
        m_bounds.top = y;
        m_bounds.left = (m_height * slant >> 8) + x;
        m_bounds.right = m_width + 1 + x;
        m_bounds.bottom = m_height + 1 + y;
        return;
    }
    m_bounds.left = x;
    m_bounds.top = y;
    m_bounds.bottom = m_height + 1 + y;
    m_bounds.right = (m_height * slant >> 8) + m_width + 1 + x;
}

// Moves the area by an offset, wrapping x round the world; the covered rectangle follows.
// 0x0045da70
void CWeatherEffect::MoveBy(int dx, int dy)
{
    int y = m_y + dy;
    int x = m_x + dx;
    m_y = y;
    m_x = x;

    if (x < 0) {
        m_x = x + g_defaultEntityField10;
    } else if (x > g_defaultEntityField10) {
        m_x = x - g_defaultEntityField10;
    }

    int slant = m_slant;
    if (slant < 0) {
        m_bounds.top = y;
        m_bounds.left = (m_height * slant >> 8) + m_x;
        m_bounds.right = m_width + 1 + m_x;
        m_bounds.bottom = m_height + 1 + y;
        return;
    }
    m_bounds.top = y;
    m_bounds.left = m_x;
    m_bounds.bottom = m_height + 1 + y;
    m_bounds.right = (m_height * slant >> 8) + m_width + 1 + m_x;
}

// Draws the rain into the screen buffer `target`, whose top-left shows the world point (view->left, view->top);
// (a, b) is where the view starts in the buffer. Each row of the area copies the matching row of the 64 x 64
// texture, repeated across the width and shifted sideways by the slant (1/256 pixel per row); pixels of value
// 0 are transparent. Starting rain draws only the rows above the front; stopping rain skips the rows above the
// tail. Everything is clipped to the view, and x is taken the shorter way round the wrapping world.
// 0x0045d3d0
CWeatherEffect* CWeatherEffect::Draw(RenderTarget* target, RECT* view, int a, int b)
{
    if (m_backing == NULL || m_backing->m_size <= 0) {
        return m_next;
    }
    CImage& img = m_backing->Image(m_kind);
    if (!img.Lock() || img.m_data == NULL) {
        return m_next;
    }
    const WORD* texture = (const WORD*)img.m_data;
    if (m_field28 != 0) {
        int x = m_bounds.left - view->left;
        if (x > g_defaultEntityField10 / 2) {
            x -= g_defaultEntityField10;
        } else if (x < -(g_defaultEntityField10 / 2)) {
            x += g_defaultEntityField10;
        }
        // FIXED (was ORIGINAL QUIRK): use the full view width / height (exclusive upper bounds) so rain
        // also draws on the view's bottom row and right-hand column.
        int maxX = view->right - view->left;
        x += a;
        int y = m_bounds.top - view->top + b;
        WORD* line = target->m_bits;
        int pitch = target->m_pitch;
        int maxY = view->bottom - view->top;
        int drift = m_slant < 0 ? -(m_height * m_slant) : 0;
        int rows;
        int row;
        int clippedTop = 0;
        if (y < 0) {
            clippedTop = -y;
            rows = m_height + y;
            row = (m_field20 - y) & 0x3f;
            drift -= m_slant * y;
            y = 0;
        } else {
            rows = m_height;
            line += pitch * y;
            row = m_field20;
        }
        // FIXED (was ORIGINAL QUIRK): subtract rows clipped above the top of the view from m_field2c
        // so starting / stopping rain fronts line up accurately when the area's top is above the view.
        int front = m_field2c - clippedTop;
        if (front < 0) {
            front = 0;
        }
        if (m_field28 == 2 && front < rows) {
            rows = front;
        } else if (m_field28 == 3) {
            rows -= front;
            line += front * pitch;
            row = (row + front) & 0x3f;
            drift += front * m_slant;
            y += front;
        }
        if (rows + y > maxY) {
            rows = maxY - y;
        }
        const WORD* source = texture + row * 64;
        for (; rows > 0; rows--) {
            int left = (drift >> 8) + x;
            int count;
            int column;
            WORD* out;
            if (left < 0) {
                count = m_width + left;
                if (count > maxX) {
                    count = maxX;
                }
                column = -left & 0x3f;
                out = line;
            } else {
                column = 0;
                count = maxX - left;
                if (count > m_width) {
                    count = m_width;
                }
                out = line + left;
            }
            for (; count > 0; count--) {
                WORD pixel = source[column];
                if (pixel != 0) {
                    *out = pixel;
                }
                out++;
                column = (column + 1) & 0x3f;
            }
            row = (row + 1) & 0x3f;
            source = row == 0 ? texture : source + 64;
            drift += m_slant;
            line += pitch;
        }
    }
    // FIXED (was ORIGINAL QUIRK): removed redundant second Lock() call at end of Draw.
    return m_next;
}
