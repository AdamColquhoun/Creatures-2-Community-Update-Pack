// NornVerter.exe's cut-down copy of CWeatherEffect (an area of falling rain) from Creatures 2. Class declaration and
// overview: src/weather_effect.h. Expanded from IMPLEMENT_SERIAL(CWeatherEffect, CObject, VERSIONABLE_SCHEMA | 1)
// (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT ->
// AfxClassInit), the scalar deleting destructor 0x00412e90, the exception frames.
#include <windows.h>
#include "weather_effect.h"
#include "object.h"
#include "room.h"
#include "entity.h"
#include "gallery.h"
#include "render_target.h"

// RE_CLASS(CWeatherEffect)
// RE_HOOK(CreateObject, 0x00412da0)
// RE_HOOK(GetRuntimeClass, 0x00412e00)
// RE_HOOK(CWeatherEffect, 0x00412e50)
// (not linked into NornVerter.exe: CWeatherEffect, Creatures2.exe 0x0045cf10)
// RE_HOOK(~CWeatherEffect, 0x00412eb0)
// RE_HOOK(Serialize, 0x00412f00)
// (not linked into NornVerter.exe: Update, Creatures2.exe 0x0045d860)
// (not linked into NornVerter.exe: MoveTo, Creatures2.exe 0x0045da00)
// (not linked into NornVerter.exe: MoveBy, Creatures2.exe 0x0045da70)
// RE_HOOK(operator>>, 0x00412e30)
// (not linked into NornVerter.exe: Draw, Creatures2.exe 0x0045d3d0)

// MFC run-time class plumbing: tells MFC that a CWeatherEffect is a kind of CObject.
static CRuntimeClass* __stdcall CWeatherEffect_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CWeatherEffect::classCWeatherEffect = {
    "CWeatherEffect", sizeof(CWeatherEffect), 0x80000001, &CWeatherEffect::CreateObject, &CWeatherEffect_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CWeatherEffect(RUNTIME_CLASS(CWeatherEffect));

// MFC factory: makes an empty effect for the loader to fill in.
// 0x00412da0
CObject* __stdcall CWeatherEffect::CreateObject()
{
    return new CWeatherEffect;
}

// MFC run-time type information.
// 0x00412e00
CRuntimeClass* CWeatherEffect::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CWeatherEffect::classCWeatherEffect;
}

// An empty effect for the loader: a 100 x 100 area at (0, 0), rain off, no sprite file yet (Serialize
// loads it).
// 0x00412e50
// NornVerter.exe neither sets m_bounds nor puts the effect on g_weatherEffects (Creatures2.exe does both)
CWeatherEffect::CWeatherEffect()
{
    m_next = NULL;
    m_backing = NULL;
    m_x = 0;
    m_y = 0;
    m_width = DEFAULT_SIZE;
    m_height = DEFAULT_SIZE;
    m_slant = 0;
    m_field20 = 0;
    m_field24 = 8;
    m_field28 = 0;
    m_field2c = 0;
    m_bounds.left = 0;
    m_bounds.top = 0;
    m_bounds.right = 0;
    m_bounds.bottom = 0;
    m_kind = DEFAULT_KIND;
}

// Releases the effect's share of the rain sprite file.
// FIXED (was ORIGINAL BUG): check m_backing != NULL before calling ReleaseBacking (which also now guards NULL).
// 0x00412eb0
// NornVerter.exe only drops the backing (no g_weatherEffects unlinking, no debug text)
CWeatherEffect::~CWeatherEffect()
{
    if (m_backing != NULL) {
        ReleaseBacking(m_backing);
        m_backing = NULL;
    }
}

// Loads an effect pointer from a saved world (MFC's typed extraction operator).
// 0x00412e30 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CWeatherEffect*& pOb)
{
    pOb = (CWeatherEffect*)ar.ReadObject(RUNTIME_CLASS(CWeatherEffect));
    return ar;
}

// Saves or loads the effect: the lightning flash count, the sprite file, the area, the motion fields, the
// covered rectangle and the image number.
// LOGIC NOTE: g_value482ce4 is a single global (the screen flashes still to show), yet every effect saves and
// loads it, so the value from the last effect loaded is the one that counts.
// 0x00412f00
// the screen flashes left first, then the backing, the area and its state, the covered rectangle and the kind
void CWeatherEffect::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << g_value482ce4;
        ar << m_backing;
        ar << m_x << m_y << m_width << m_height;
        ar << m_slant << m_field20 << m_field24;
        ar << m_field28;
        ar << m_field2c;
        ar.Write(&m_bounds, sizeof(m_bounds));
        ar << m_kind;
    } else {
        ar >> g_value482ce4;
        ar >> m_backing;
        ar >> m_x >> m_y >> m_width >> m_height;
        ar >> m_slant >> m_field20 >> m_field24;
        ar >> m_field28;
        ar >> m_field2c;
        ar.Read(&m_bounds, sizeof(m_bounds));
        ar >> m_kind;
    }
}
