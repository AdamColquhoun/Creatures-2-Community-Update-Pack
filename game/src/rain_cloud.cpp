// RainCloud: the members of the raining cloud (see rain_cloud.h): creating its rain on the first tick,
// moving the rain with the cloud, and reporting a size that includes the rain.
//
// Related files: rain_cloud.h, weather_effect.cpp (the rain), world_geometry.h (UnionWorldRect).
//
// Technical notes: Creatures2.exe class RainCloud. Class declaration: src/rain_cloud.h.
// Expanded from IMPLEMENT_SERIAL(RainCloud, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0043e030 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "rain_cloud.h"
#include "world_geometry.h"

// RE_CLASS(RainCloud)
// RE_HOOK(CreateObject, 0x004376b0)
// RE_HOOK(GetRuntimeClass, 0x00437720)
// RE_HOOK(~RainCloud, 0x0043e0d0)
// RE_HOOK(Serialize, 0x0043e110)
// RE_HOOK(Kill, 0x0043e0e0)
// RE_HOOK(Slot68, 0x0043e150)
// RE_HOOK(Slot70, 0x0043e180)
// RE_HOOK(GetBound, 0x0043e350)
// RE_HOOK(Slota8, 0x0043e3f0)
// RE_HOOK(Slotac, 0x0043e4e0)
// RE_HOOK(UpdateSound, 0x0043e1f0)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): RainCloud() 0x0043dff0,
// RainCloud(CGallery*, int, int, DWORD, BYTE, BYTE, BYTE, BYTE) 0x0043e050

// MFC run-time class plumbing: tells MFC that a RainCloud is a kind of SimpleObject.
static CRuntimeClass* __stdcall RainCloud_GetBaseClass()  // 0x00437710 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass RainCloud::classRainCloud = {
    "RainCloud", sizeof(RainCloud), 0x80000002, &RainCloud::CreateObject, &RainCloud_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_RainCloud(RUNTIME_CLASS(RainCloud));

// MFC factory: makes an empty cloud for the loader to fill in.
// 0x004376b0
CObject* __stdcall RainCloud::CreateObject()
{
    return new RainCloud;
}

// MFC run-time type information.
// 0x00437720
CRuntimeClass* RainCloud::GetRuntimeClass() const
{
    return RUNTIME_CLASS(RainCloud);
}

// An empty cloud for the loader: default rain kind (4) and height (250), no rain yet.
// 0x0043dff0
RainCloud::RainCloud()
{
    m_inset = 0;
    m_effect = NULL;
    m_density = 4;
    m_rainHeight = 250;
}

// A new cloud (family 2, genus 0, species 0) with the default rain; the rain itself is made on the first tick.
// 0x0043e050
RainCloud::RainCloud(CGallery* gallery, int x, int y, DWORD plane, BYTE b0, BYTE b1, BYTE b2, BYTE b3)
    : SimpleObject(gallery, x, y, plane, 0, CClassifier(2, 0, 0, 0), b0, b1, b2, b3)
{
    m_density = 4;
    m_rainHeight = 250;
    m_inset = 0;
    m_effect = NULL;
}

// Nothing here: the rain is deleted by Kill.
// LOGIC NOTE: a cloud deleted without Kill being called first would leave its rain on the global list.
// 0x0043e0d0
RainCloud::~RainCloud()
{
}

// Saves or loads the cloud and its rain.
// ORIGINAL BUG: m_inset is not saved (nor the rain kind and height, which never change from their defaults).
// After a load m_inset is 0 and, because the rain already exists, it is never worked out again, so when the
// cloud is moved to a new position (Slot70) the rain is placed a tenth of the cloud's width too far left.
// 0x0043e110
void RainCloud::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (!ar.IsStoring()) {
        ar >> m_effect;
        return;
    }
    ar.WriteObject(m_effect);
}

// Removes the cloud from the world, deleting its rain first.
// 0x0043e0e0
void RainCloud::Kill()
{
    if (m_effect != NULL) {
        delete m_effect;
    }
    m_effect = NULL;
    Object::Kill();
}

// Moves the cloud by an offset, and the rain with it.
// 0x0043e150
void RainCloud::Slot68(int dx, int dy)
{
    SimpleObject::Slot68(dx, dy);
    if (m_effect != NULL)
        m_effect->MoveBy(dx, dy);
}

// Moves the cloud to (x, y) and puts the rain just below it, inset by m_inset.
// 0x0043e180
void RainCloud::Slot70(int x, int y)
{
    // Ghidra labels 0x0043aee0 Scenery::Slot70; it is SimpleObject::Slot70 (folded code)
    SimpleObject::Slot70(x, y);
    if (m_effect != NULL) {
        Entity* part = m_part;
        int frame = (BYTE)part->m_flag8;
        CGallery* gallery = part->m_owner;
        if (gallery->m_size <= frame) {
            frame = gallery->m_size - 1;
        }
        m_effect->MoveTo(m_inset + x, (WORD)gallery->m_images[frame].m_dim12 + y);
    }
}

// The area the cloud covers: the cloud and, while it is raining, the rain as well.
// 0x0043e350
void RainCloud::GetBound(RECT* rect)
{
    if (m_effect == NULL || m_effect->m_field28 == 0) {
        SimpleObject::GetBound(rect);
        return;
    }
    RECT rain = m_effect->m_bounds;
    RECT cloud;
    SimpleObject::GetBound(&cloud);
    *rect = UnionWorldRect(&rain, &cloud);
}

// The cloud's width: the sprite's, or the rain's if that is wider while it is raining.
// RECONSTRUCTION NOTE: the repeated frame look-ups match the original's code (each was an inline call).
// 0x0043e3f0
int RainCloud::Slota8()
{
    CGallery* gallery;
    int frame;
    int size;

    if (m_effect == NULL) {
        gallery = m_part->m_owner;
        frame = m_part->m_flag8;
        size = gallery->m_size;
        if (frame >= size) {
            frame = size - 1;
        }
        return gallery->m_images[frame].m_dim10;
    }
    if (m_effect->m_field28 != 0) {
        gallery = m_part->m_owner;
        frame = m_part->m_flag8;
        size = gallery->m_size;
        if (size <= frame) {
            frame = size - 1;
        }
        int rain = m_effect->m_bounds.right - m_effect->m_bounds.left;
        if (gallery->m_images[frame].m_dim10 < rain) {
            return rain;
        }
        frame = m_part->m_flag8;
        size = gallery->m_size;
        if (size <= frame) {
            frame = size - 1;
        }
        return gallery->m_images[frame].m_dim10;
    }
    gallery = m_part->m_owner;
    frame = m_part->m_flag8;
    size = gallery->m_size;
    if (frame >= size) {
        frame = size - 1;
    }
    return gallery->m_images[frame].m_dim10;
}

// The cloud's height: the sprite's, plus the rain's height while it is raining.
// 0x0043e4e0
int RainCloud::Slotac()
{
    // RECONSTRUCTION NOTE: effectObject is never used (compilers warn); it is kept as found, presumably
    // to reproduce the original function's stack frame.
    CObject* effectObject = NULL;
    CWeatherEffect* effect = m_effect;
    CGallery* gallery;
    UINT frame;
    int size;
    int clamped;

    if (effect == NULL) {
        frame = m_part->m_flag8;
        gallery = m_part->m_owner;
        size = gallery->m_size;
        if ((int)frame < size) goto done;
    } else {
        if (effect->m_field28 != 0) {
            frame = m_part->m_flag8;
            gallery = m_part->m_owner;
            clamped = gallery->m_size;
            if (clamped <= (int)frame) {
                frame = clamped - 1;
            }
            return ((UINT)gallery->m_images[frame].m_dim12 - effect->m_bounds.top) + effect->m_bounds.bottom;
        }
        frame = m_part->m_flag8;
        gallery = m_part->m_owner;
        size = gallery->m_size;
        if ((int)frame < size) goto done;
    }
    frame = size - 1;
done:
    return gallery->m_images[frame].m_dim12;
}

// The cloud's tick. The first time, makes the rain: a rectangle under the cloud's sprite, inset by a tenth of
// the sprite's width on each side and m_rainHeight tall. Then the rain and the cloud animate.
// 0x0043e1f0
void RainCloud::UpdateSound()
{
    if (m_effect == NULL) {
        try {
            int x = Slota0();
            int y = Slota4();
            CGallery* gallery = m_part->m_owner;
            int frame = m_part->m_flag8;
            if (gallery->m_size <= frame) {
                frame = gallery->m_size - 1;
            }
            UINT width = gallery->m_images[frame].m_dim10;
            frame = m_part->m_flag8;
            if (gallery->m_size <= frame) {
                frame = gallery->m_size - 1;
            }
            UINT height = gallery->m_images[frame].m_dim12;
            m_inset = width / 10;
            RECT area;
            area.left = m_inset + x;
            area.top = height + y;
            area.right = (width - m_inset) + x;
            area.bottom = m_rainHeight + height + y;
            m_effect = new CWeatherEffect(&area, m_density);
        } catch (CException* e) {
            e->ReportError();
        }
    }
    // ORIGINAL BUG: when the effect could not be made m_effect is still NULL here and is updated anyway
    // (a crash, just after the error has been reported)
    m_effect->Update();
    SimpleObject::UpdateSound();
}
