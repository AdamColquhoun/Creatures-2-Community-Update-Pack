// Object: the base class of everything in the world that is not background: toys, food, lifts, vehicles, the
// pointer (hand) and the creatures. It holds what every object shares: its classifier (family / genus / species),
// its handle in the object registry, the script variables, movement limits and velocity, its sound, and the
// links to an object that carries it (m_value2c). It also supplies the shared machinery: the object registry
// (g_objects, g_handleObjects), the update list, killing and deleting objects, the message dispatch that turns
// queued messages into script events, sound levels from the camera position, and the wall / floor tests that
// keep a moving object inside its room. Class declaration: src/object.h. Derived classes: src/simple_object.cpp,
// src/compound_object.cpp, src/skeleton.cpp (creatures), Scenery. Related: src/macro.cpp (scripts),
// src/message_queue.cpp, src/room.cpp and src/map_data.cpp (rooms, walls and doors).
//
// Technical notes:
// Expanded from IMPLEMENT_SERIAL(Object, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit), 0x00439960
// scalar deleting destructor. Not reconstructed: the Slot functions marked so in object.h. The message handlers
// Handle18 .. Handle3c share Handle14's code (0x00439be0).
// Several fields are still named after their offsets (m_value14, m_value2c, ...); object.h says what is known of each.
// m_value14 is the carry state: 0 free, 1 held by the pointer, 2 floating (flag 0x20), 3 resting on a compound object
// (vehicle), 4 held by a creature or vehicle (the carrier in m_value2c).
// m_flags bits (as far as they are known): 0x01 creatures may pick it up, 0x02 the hand may pick it up, 0x08 a surface
// other objects can rest on (compound objects), 0x10 invisible to creatures (CanSee), 0x20 floats, 0x40 room walls stop
// it, 0x80 moves under physics (may be in the update list).
#include <windows.h>
#include "object.h"
#include "map_data.h"
#include "room.h"
#include "macro.h"
#include "file_path.h"
#include "bubble.h"

// RE_CLASS(Object)
// RE_HOOK(CreateObject, 0x004372f0)
// RE_HOOK(GetRuntimeClass, 0x004377b0)
// RE_HOOK(Init, 0x00439610)
// RE_HOOK(Object, 0x00439870)
// RE_HOOK(Slot68, 0x004398d0)
// RE_HOOK(Slot6c, 0x004398e0)
// RE_HOOK(Slot94, 0x00439900)
// RE_HOOK(Slot9c, 0x00439910)
// RE_HOOK(GetPosition, 0x00439920)
// RE_HOOK(Object, 0x00439980)
// RE_HOOK(~Object, 0x004399e0)
// RE_HOOK(GetBound, 0x00439e20)
// RE_HOOK(GetCentre, 0x00439e30)
// RE_HOOK(Slot98, 0x0043a3f0)
// RE_HOOK(GetGenusIndex, 0x0043a400)
// RE_HOOK(GetClassifier, 0x00411830)
// RE_HOOK(Slotc0, 0x0043a770)
// RE_HOOK(Slotc8, 0x0043a790)
// RE_HOOK(Slotcc, 0x0043a7a0)
// RE_HOOK(Slotd0, 0x0043a7b0)
// RE_HOOK(Slotd4, 0x0043a7d0)
// RE_HOOK(StopSound, 0x004410d0)
// RE_HOOK(CancelSound, 0x00441110)
// RE_HOOK(Slot8c, 0x00441140)
// RE_HOOK(GetVelocity, 0x004113c0)
// RE_HOOK(AddVelocity, 0x004113e0)
// RE_HOOK(Slotbc, 0x00411460)
// RE_HOOK(FindByHandle, 0x00439800)
// RE_HOOK(DeleteKilled, 0x004396e0)
// RE_HOOK(ForgetAll, 0x00438280)
// RE_HOOK(RefersTo, 0x00440ec0)
// RE_HOOK(Forget, 0x00440f90)
// RE_HOOK(AddToUpdateList, 0x0043a7e0)
// RE_HOOK(RemoveFromUpdateList, 0x0043a830)
// RE_HOOK(Overlaps, 0x00441230)
// RE_HOOK(GetSoundLevels, 0x0043a090)
// RE_HOOK(GetAudibility, 0x0043a1d0)
// RE_HOOK(UpdateSound, 0x0043a2c0)
// RE_HOOK(PlaySound, 0x00440fd0)
// RE_HOOK(StartSound, 0x00441020)
// RE_HOOK(TestMoveX, 0x0043a8a0)
// RE_HOOK(TestMoveY, 0x0043aab0)
// RE_HOOK(FindFloorTop, 0x0043c7d0)
// RE_HOOK(SendEvent, 0x0043a6f0)
// RE_HOOK(Bump, 0x00439c50)
// RE_HOOK(Impact, 0x00439c70)
// RE_HOOK(Handle14, 0x00439be0)
// RE_HOOK(CanSee, 0x00441150)
// RE_HOOK(FindObjectUnder, 0x00439c80)
// RE_HOOK(IsUnreferenced, 0x00440de0)
// RE_HOOK(Kill, 0x00440ee0)
// RE_HOOK(Drop, 0x00439a50)
// RE_HOOK(UpdateLimits, 0x0043a430)
// RE_HOOK(GetRebound, 0x00439f70)
// RE_HOOK(GetReboundFactors, 0x0043a060)
// RE_HOOK(Serialize, 0x00437a90)
// RE_HOOK(operator>>, 0x00437370)
// RE_HOOK(Dispatch, 0x00439b10)
// RE_HOOK(HandleScriptMessage, 0x00439c10)
// RE_HOOK(GetFriction, 0x00439e80)
// RE_HOOK(MakeBubble, 0x0043a620)

// MFC run-time class plumbing (what IMPLEMENT_SERIAL would generate). Schema 0x80000002: versionable, version 2.
static CRuntimeClass* __stdcall Object_GetBaseClass()  // 0x0044b0d0 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Object::classObject = {
    "Object", sizeof(Object), 0x80000002, &Object::CreateObject, &Object_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Object(RUNTIME_CLASS(Object));

// Factory used by MFC when an Object is read from a saved world.
// 0x004372f0
CObject* __stdcall Object::CreateObject()
{
    return new Object;
}

// The MFC run-time class of Object.
// 0x004377b0
CRuntimeClass* Object::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Object::classObject;
}

// Sets every field to its starting value; shared by both constructors. The handle is left alone.
// 0x00439610
void Object::Init()
{
    m_value14 = 0;
    m_flags = 0;
    m_value20 = 0;
    m_value1c = 0;
    m_value24 = g_defaultEntityField10;
    // FIXED (was ORIGINAL QUIRK): use world height (g_defaultEntityField14) rather than width for the bottom limit.
    m_value28 = g_defaultEntityField14;
    m_value2c = 0;
    m_value34 = 0;
    m_gallery = NULL;
    for (int i = 0; i < 100; i++)
        m_vars[i] = 0;
    m_value1d8 = 0;
    m_value1dc = 0;
    m_value3c = 0;
    m_value40 = 0;
    m_value30 = 0;
    m_value1e0 = 0;
    m_velocity.x = 0;
    m_velocity.y = 0;
    m_value1ec = 0;
    m_value1f4 = 0;
    m_killed = 0;
    m_value214 = 0;
    m_value1f5 = 1;
    m_sound = -1;
    // permeability: walls and doors below 0x7f stop the object
    m_value1e4 = 0x7f;
    // default sight range for CanSee
    m_value1e8 = 500;
    m_updateIndex = -1;
    m_value1f8 = 10;
    // percentage of speed lost in a bounce (see SimpleObject::Slot68)
    m_value204 = 40;
    // friction / rebound percentage (GetFriction, GetRebound)
    m_value208 = 20;
    m_value20c = 4;
}

// Default constructor (used when loading): the field defaults, no gallery.
// 0x00439870
Object::Object()
{
    Init();
}

// Move-by hook for derived classes; a plain Object has nothing to move.
// 0x004398d0
void Object::Slot68(int a, int b)
{
}

// Moves the object by (a, b) through the virtual Slot68 (the derived class's move with bounce).
// 0x004398e0
void Object::Slot6c(int a, int b)
{
    Slot68(a, b);
}

// Drawing plane of the object; a plain Object has none (0).
// 0x00439900
int Object::Slot94()
{
    return 0;
}

// Point a creature should go to in order to act on the object; empty for a plain Object.
// 0x00439910
void Object::Slot9c(int* x, int* y, int c)
{
}

// The centre of the object with its x wrapped into the world.
// 0x00439920
CPoint Object::GetPosition()
{
    CPoint position = GetCentre();
    WrapX((int*)&position.x);
    return CPoint(position);   // MSVC 5: no NRVO, WrapX works on a local that is then copied out (0x00439950)
}

// Constructor for an object drawn from a sprite gallery (the gallery is released by the destructor).
// 0x00439980
Object::Object(CGallery* gallery)
{
    Init();
    m_gallery = gallery;
}

// Stops the object's sound and releases its sprite gallery.
// 0x004399e0
Object::~Object()
{
    // Compiler-generated, not written in source:
    //  - prologue: SEH frame (ExceptionList, handler 0x00461313, state = 1)
    //  - this->vfptr = Object_vftable (0x00464948), before the body runs
    if (m_sound >= 0) {
        // FIXED (was ORIGINAL QUIRK): pass 0 (immediate stop, no fade) instead of the sound handle as the fade flag.
        this->StopSound(0);
    }
    if (m_gallery != NULL) {
        ReleaseBacking(m_gallery);
        m_gallery = NULL;
    }
    // Compiler-generated after the body, in this order:
    //  - ~CClassifier(m_classifier): vptr = PTR_GetRuntimeClass_0046301c
    //  - ~PersistentObject(): this->vfptr = PTR_GetRuntimeClass_0046301c
    //  - epilogue: ExceptionList restored
}

// The object's rectangle in the world; a plain Object has none (empty).
// 0x00439e20
void Object::GetBound(RECT* rect)
{
    SetRectEmpty(rect);
}

// The centre of the object's rectangle (not wrapped).
// 0x00439e30
CPoint Object::GetCentre()
{
    RECT bound;
    GetBound(&bound);
    CPoint centre;
    centre.x = (bound.left + bound.right) / 2;
    centre.y = (bound.top + bound.bottom) / 2;
    return centre;
}

// Which activate message a click at (a, b) means; 0 for a plain Object (SimpleObject and CompoundObject override).
// 0x0043a3f0
int Object::Slot98(int a, int b)
{
    return 0;
}

// Returns a copy of the object's classifier (family, genus, species, event).
// 0x00411830
CClassifier Object::GetClassifier()
{
    return m_classifier;
}

// Index of the object's genus in a combined table: family 2 (objects) genus as is, family 3 genus + 25,
// family 4 (creatures) genus + 35; 0 for anything else.
// 0x0043a400
int Object::GetGenusIndex()
{
    // m_ids: family in the high byte, genus in the low byte
    BYTE family = (BYTE)(m_classifier.m_ids >> 8);
    if (family == 2) {
        return (BYTE)m_classifier.m_ids;
    }
    if (family == 3) {
        return (BYTE)m_classifier.m_ids + 25;
    }
    if (family == 4) {
        return (BYTE)m_classifier.m_ids + 35;
    }
    return 0;
}

// Animation script command for a plain Object: nothing to animate, so it just skips the "[...] " text.
// 0x0043a770
const char* Object::Slotc0(const char* text, int a)
{
    if (text == NULL) {
        return NULL;
    }
    while (*text != '\0' && *text != ']') {
        text++;
    }
    if (*text == ']') {
        return text[1] != '\0' ? text + 2 : text + 1;
    }
    return text;
}

// Pose script command for a plain Object: nothing to do; reports success.
// 0x0043a790
BOOL Object::Slotc8(int a, int b)
{
    return TRUE;
}

// Current pose (frame minus base); a plain Object has none.
// 0x0043a7a0
BOOL Object::Slotcc(int a)
{
    return FALSE;
}

// Preload-frames script command: a plain Object just skips the text, like Slotc0.
// 0x0043a7b0
const char* Object::Slotd0(const char* text, int a)
{
    // RECONSTRUCTION NOTE: virtual dispatch through the vtable at +0xc0 (Object::Slotc0, index 48);
    // must stay an unqualified virtual call, not Object::Slotc0.
    return this->Slotc0(text, a);
}

// Set-frame-base script command: nothing to do for a plain Object.
// 0x0043a7d0
void Object::Slotd4(int a, int b)
{
}

// Stops the object's own sound (fade: let it fade out) and forgets it, including a looping one.
// 0x004410d0
void Object::StopSound(int fade)
{
    if (m_sound >= 0 && g_objectSounds != NULL) {
        g_objectSounds->Stop(m_sound, fade);
    }
    m_sound = -1;
    m_value3c = 0;
    m_value40 = 0;
}

// Stops the object's sound now, but remembers a looping sound so UpdateSound restarts it when the object is
// heard again (used when it goes out of earshot).
// 0x00441110
void Object::CancelSound()
{
    if (m_sound >= 0) {
        if (g_objectSounds != NULL) {
            g_objectSounds->Stop(m_sound, 0);
        }
        m_sound = -1;
        if (m_value40 == 0) {
            m_value3c = 0;
        }
    }
}

// Lets go of the carrier: no carrier, carry state 0 (free).
// 0x00441140
void Object::Slot8c()
{
    m_value2c = 0;
    m_value14 = 0;
}

// The object's velocity (pixels per tick).
// 0x004113c0
CPoint Object::GetVelocity()
{
    CPoint velocity;
    velocity.x = m_velocity.x;
    velocity.y = m_velocity.y;
    return velocity;
}

// Adds (dx, dy) to the velocity. With limit set the push is refused outright if either component would grow
// further in the direction it already has (so repeated pushes cannot build up speed).
// 0x004113e0
void Object::AddVelocity(int dx, int dy, BOOL limit)
{
    int iVar1;
    BYTE bVar2;
    BYTE bVar3;

    // RECONSTRUCTION NOTE: the gotos and labels reproduce the original branch layout instruction for instruction;
    // AddVelocityB8 in object.h is the same logic written plainly.
    if (limit == 0) goto LAB_00411437;
    if (m_velocity.x < 0) {
LAB_00411404:
        if (-1 < dx) goto LAB_00411408;
LAB_0041140f:
        bVar3 = 0;
    } else {
        if (0 < dx) {
            if (m_velocity.x < 1) goto LAB_00411404;
            goto LAB_0041140f;
        }
LAB_00411408:
        bVar3 = 1;
    }
    if (m_velocity.y < 0) {
LAB_00411426:
        if (-1 < dy) goto LAB_0041142a;
LAB_00411431:
        bVar2 = 0;
    } else {
        if (0 < dy) {
            if (m_velocity.y < 1) goto LAB_00411426;
            goto LAB_00411431;
        }
LAB_0041142a:
        bVar2 = 1;
    }
    if (!(bool)(bVar3 & bVar2)) {
        return;
    }
LAB_00411437:
    iVar1 = m_velocity.y;
    m_velocity.x = m_velocity.x + dx;
    m_velocity.y = iVar1 + dy;
    return;
}

// A per-object value (10 at first); SimpleObject::Slot68 uses it as the speed below which a bouncing object
// comes to rest.
// 0x00411460
int Object::Slotbc()
{
    return m_value1f8;
}

// Tells every other live object to forget `object` (it is going away), so no one keeps a dangling pointer.
// LOGIC NOTE: this walk, like the other g_objects walks (here and in simple_object.cpp), stops at the first NULL
// entry rather than skipping it. No code is known to store NULL in g_objects, so in practice every object is visited.
// 0x00438280
void __cdecl Object::ForgetAll(Object* object)
{
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* other;
        g_objects.GetNextAssoc(pos, handle, other);
        if (other == NULL) {
            continue;
        }
        if (other->m_killed) {
            continue;
        }
        if (other != object) {
            other->Forget(object);
        }
    }
    if (g_object480030 == object) {
        g_object480030 = NULL;
    }
}

// Deletes the objects killed since the last sweep, once more than 299 are waiting (or when forced, e.g. on
// world change). Also renumbers the high-bit handles after deleting killed Scenery.
// 0x004396e0
void __cdecl Object::DeleteKilled(BOOL force)
{
    if (g_killCount > 299u || force != 0) {
        POSITION pos = g_objects.GetStartPosition();
        while (pos != NULL) {
            DWORD handle;
            Object* object;
            g_objects.GetNextAssoc(pos, handle, object);
            if (object != NULL && object->m_killed) {
                if (object->m_updateIndex != -1) {
                    // LOGIC NOTE: RemoveFromUpdateList only acts with flag 0x80 set; it is forced on so an object whose flag was
                    // cleared after it was registered still leaves the list before it is deleted.
                    object->m_flags |= 0x80;
                    object->RemoveFromUpdateList();
                }
                delete object;
            }
        }
        // the high-bit handles are array indices, so after removals every survivor gets its new index as handle
        if (g_handlesDirty != 0) {
            int count = g_handleObjects.GetSize();
            for (int i = 0; i < count;) {
                Object* object = (Object*)g_handleObjects[i];
                if (object == NULL) {
                    i++;
                } else if (!object->m_killed) {
                    object->m_handle = i | 0x80000000;
                    i++;
                } else {
                    delete object;  // (Scenery's destructor takes it out of g_handleObjects)
                    count--;
                }
            }
            g_handlesDirty = 0;
        }
        g_killCount = 0;
    }
}

// Turns a handle into a live object: high-bit handles index g_handleObjects, the others are looked up in
// g_objects. NULL when unknown or killed.
// 0x00439800
Object* __cdecl Object::FindByHandle(DWORD handle)
{
    Object* object;

    if (handle & 0x80000000) {
        // FIXED (was ORIGINAL BUG): range-check the index against g_handleObjects.GetSize() before indexing.
        int index = (int)(handle & 0x7fffffff);
        if (index < 0 || index >= g_handleObjects.GetSize()) {
            return NULL;
        }
        object = (Object*)g_handleObjects[index];
        if (object == NULL || object->m_killed) {
            return NULL;
        }
        return object;
    }
    if (g_objects.Lookup(handle, object) && object != NULL && !object->m_killed) {
        return object;
    }
    return NULL;
}

// Registers the object for per-tick physics (only live objects with flag 0x80 that are free or resting on a
// compound object, and only once).
// 0x0043a7e0
void Object::AddToUpdateList()
{
    int index = g_updateList.GetSize();
    if (!m_killed && (m_flags & 0x80) && (m_value14 == 0 || m_value14 == 3) && m_updateIndex == -1) {
        g_updateList.SetAtGrow(index, this);
        m_updateIndex = index;
    }
}

// Takes the object out of the per-tick physics list and shifts down the stored index of every object after it.
// 0x0043a830
void Object::RemoveFromUpdateList()
{
    if ((m_flags & 0x80) && m_updateIndex >= 0 && m_updateIndex < g_updateList.GetSize()) {
        g_updateList.RemoveAt(m_updateIndex, 1);
        int count = g_updateList.GetSize();
        for (int i = m_updateIndex; i < count; i++)
            ((Object*)g_updateList[i])->m_updateIndex--;
        m_updateIndex = -1;
    }
}

// Whether this object holds a pointer to `object` (its carrier or its other linked object).
// 0x00440ec0
BOOL Object::RefersTo(Object* object)
{
    if (m_value2c == object || m_value30 == object)
        return TRUE;
    return FALSE;
}

// Drops every pointer this object holds to `object`. Losing its carrier makes it free again and puts it back
// under physics, so it falls.
// 0x00440f90
void Object::Forget(Object* object)
{
    if (m_value2c == object) {
        m_value2c = NULL;
        m_value14 = 0;
        AddToUpdateList();
    }
    if (m_value30 == object) {
        m_value30 = NULL;
    }
    if (g_object4805b8 == object) {
        g_object4805b8 = NULL;
    }
}

// Whether the two objects' rectangles overlap, taking the world's horizontal wrap into account.
// 0x00441230
BOOL Object::Overlaps(Object* other)
{
    if (other == NULL || this == other) {
        return FALSE;
    }

    RECT mine;
    RECT theirs;
    GetBound(&mine);
    other->GetBound(&theirs);

    const int width = g_defaultEntityField10;
    // more than half the world apart horizontally: compare the wrapped rectangles instead
    const int delta = static_cast<int>(
        static_cast<UINT>(mine.left) - static_cast<UINT>(theirs.left));
    const int halfWidth = width / 2;

    if (delta >= halfWidth || delta < -halfWidth) {
        WrapRect(&mine);
        WrapRect(&theirs);
    }

    return WorldRectsOverlap(&mine, &theirs) != 0;
}

// Volume and stereo pan for a sound made by this object, from where it is relative to the camera view.
// Pan: -10000 (left) .. 10000 (right); attenuation 0 inside the view, down to -5000 (appears to be in
// hundredths of a decibel, as DirectSound uses) further away.
// 0x0043a090
void Object::GetSoundLevels(int* attenuation, int* pan)
{
    if (attenuation == NULL || pan == NULL) {
        return;
    }
    if (g_mainView == NULL || g_mainView->m_camera == NULL) {
        *attenuation = -5000;
        *pan = 0;
        return;
    }
    int x = Slota0();
    int y = Slota4();
    ViewCamera* camera = g_mainView->m_camera;
    int top = camera->m_view.top;
    int bottom = camera->m_view.bottom;
    int dx = x - (camera->m_view.right + camera->m_view.left) / 2;
    if (dx < g_defaultEntityField10 / 2) {
        if (dx <= -(g_defaultEntityField10 / 2)) {
            dx = dx + g_defaultEntityField10;
        }
    } else {
        dx = dx - g_defaultEntityField10;
    }
    int width = camera->m_view.right - camera->m_view.left;
    int height = bottom - top;
    if (width <= 0 || height <= 0) {
        *attenuation = -5000;
        *pan = 0;
        return;
    }
    int dy = y - (top + bottom) / 2;
    // half a view width off centre gives a pan of 2500
    int panValue = (dx * 5000) / width;
    *pan = panValue;
    if (panValue < -10000) {
        *pan = -10000;
    } else if (10000 < panValue) {
        *pan = 10000;
    }
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    if (dx < width / 2) {
        dx = 0;
    } else {
        dx = dx - width / 2;
    }
    if (dy < height / 2) {
        dy = 0;
    } else {
        dy = dy - height / 2;
    }
    // beyond the view: one view width (or height) further away costs 5000
    int level = (dx * -5000) / width - (dy * 5000) / height;
    *attenuation = level;
    if (level < -5000) {
        *attenuation = -5000;
    }
}

// How audible the object is: 1 when it is in the camera view, 2 when it is within half a view of it, 0 when
// it is further away (too far to be heard).
// 0x0043a1d0
int Object::GetAudibility()
{
    if (g_mainView == NULL || g_mainView->m_camera == NULL) {
        return 0;
    }
    RECT view = g_mainView->m_camera->m_view;
    RECT bound;
    GetBound(&bound);

    if (WorldRectsOverlap(&bound, &view)) {
        return 1;
    }

    RECT nearRect;
    int halfWidth = (view.right - view.left) / 2;
    int halfHeight = (view.bottom - view.top) / 2;

    nearRect.left = view.left - halfWidth;
    nearRect.right = view.right + halfWidth;
    nearRect.top = view.top - halfHeight;
    nearRect.bottom = view.bottom + halfHeight;

    if (nearRect.left < 0) {
        nearRect.left += g_defaultEntityField10;
        nearRect.right += g_defaultEntityField10;
    }
    if (nearRect.top < 0) {
        nearRect.top = 0;
    }
    // FIXED (was ORIGINAL QUIRK): clamp nearRect.bottom to world height (g_defaultEntityField14), not world width.
    if (g_defaultEntityField14 < nearRect.bottom) {
        nearRect.bottom = g_defaultEntityField14;
    }

    return WorldRectsOverlap(&bound, &nearRect) ? 2 : 0;
}

// Per-tick update shared by objects (the name is a guess from its first part): keeps the object's looping
// sound playing while it can be heard, with levels that follow the camera, then moves the object by its
// velocity through Slot74.
// 0x0043a2c0
void Object::UpdateSound()
{
    if (m_value3c != 0 && g_objectSounds != NULL) {
        if (m_sound < 0) {
            if (GetAudibility()) {
                int attenuation, pan, handle;
                GetSoundLevels(&attenuation, &pan);
                // not playing but should be: start it again once the object is in earshot
                if (g_objectSounds->Play(m_value3c, &handle, attenuation, pan, m_value40) == 0 && handle != -1) {
                    m_sound = handle;
                }
            }
        // a one-shot sound ended: forget it
        } else if (g_objectSounds->IsFinished(m_sound)) {
            g_objectSounds->Stop(m_sound, 0);
            m_sound = -1;
            m_value3c = 0;
        // still playing and audible: follow the camera
        } else if (GetAudibility()) {
            int attenuation, pan;
            GetSoundLevels(&attenuation, &pan);
            g_objectSounds->SetLevels(m_sound, attenuation, pan);
        } else {
            g_objectSounds->Stop(m_sound, 0);
            m_sound = -1;
            if (m_value40 == 0) {
                m_value3c = 0;
            }
        }
    }
    // moving: the derived class moves it and redraws (SimpleObject::Slot74, CompoundObject::Slot74)
    if (m_velocity.x != 0 || m_velocity.y != 0) {
        Slot74(m_velocity.x, m_velocity.y);
    }
}

// Plays a one-off sound effect at this object's position, if the object is within earshot.
// 0x00440fd0
void Object::PlaySound(unsigned int id, int mode)
{
    if (g_objectSounds != NULL && GetAudibility()) {
        int attenuation, pan;
        GetSoundLevels(&attenuation, &pan);
        g_objectSounds->PlayOrQueue(id, mode, attenuation, pan);
    }
}

// Makes `id` the object's own sound (replacing any it had). Out of earshot, a looping sound is remembered so
// UpdateSound can start it later; a one-shot sound out of earshot is simply not played.
// 0x00441020
void Object::StartSound(unsigned int id, int loop)
{
    if (g_objectSounds == NULL) {
        return;
    }
    if (GetAudibility()) {
        int attenuation, pan, handle;
        GetSoundLevels(&attenuation, &pan);
        if (g_objectSounds->Play(id, &handle, attenuation, pan, loop) == 0) {
            if (m_sound >= 0) {
                g_objectSounds->Stop(m_sound, 1);
            }
            m_value40 = loop;
            m_sound = handle;
            m_value3c = id;
            return;
        }
    } else if (loop) {
        if (m_sound >= 0) {
            g_objectSounds->Stop(m_sound, 1);
        }
        m_sound = -1;
        m_value3c = id;
        m_value40 = loop;
    }
    return;
}

// Horizontal wall test for a move of *delta pixels from (x, y). Returns 1 when the move crosses the room's
// side (or the object's own limit) and nothing stops it; returns 0 when the move stays inside, or when a wall or door
// whose permeability is below the object's m_value1e4 stops it, in which case *delta is cut to reach the edge.
// flags 1: measure from the bound's edge rather than from x; flags 2: use the room's sloped edge (GetEdge).
// Objects without flag 0x40 ignore walls (always 1).
// 0x0043a8a0
int Object::TestMoveX(int* delta, int x, int y, int flags, BOOL* wall)
{
    if ((m_flags & 0x40) == 0) {
        return 1;
    }
    int result = 0;
    if (delta == NULL || *delta == 0) {
        return 0;
    }
    RECT bound;
    GetBound(&bound);
    BOOL localWall = FALSE;
    BOOL* wallOut = wall != NULL ? wall : &localWall;
    *wallOut = FALSE;
    int permeability = 0;
    CRoom* room = g_map != NULL ? g_map->RoomAt(x, y) : NULL;
    int from = x;
    int side;
    int edge;
    int found = flags;
    // moving left (side 0)
    if (*delta < 1) {
        if ((flags & 1) != 0) {
            from = bound.left;
        }
        edge = m_value1c;
        side = 0;
        if (room != NULL) {
            if (m_value14 != 3) {
                edge = room->GetRect()->left;
                if ((flags & 2) != 0) {
                    found = room->GetEdge(x, y, 0, wallOut);
                }
            }
            if (*wallOut == 0) {
                CDoor* door = room->DoorAt(side, y);
                if (door != NULL) {
                    permeability = door->m_flags;
                }
            } else {
                permeability = *room->GetValue70();
                edge = found;
            }
        }
    } else {
        if ((flags & 1) != 0) {
            from = bound.right;
        }
        edge = m_value24;
        side = 1;
        if (room != NULL) {
            if (m_value14 != 3) {
                edge = room->GetRect()->right;
                if ((flags & 2) != 0) {
                    found = room->GetEdge(x, y, 1, wallOut);
                }
            }
            if (*wallOut == 0) {
                CDoor* door = room->DoorAt(side, y);
                if (door != NULL) {
                    permeability = door->m_flags;
                }
            } else {
                permeability = *room->GetValue70();
                edge = found;
            }
        }
    }
    int half = g_defaultEntityField10 / 2;
    // edge and start more than half the world apart: shift both by half a world so the comparison does not
    // straddle the wrap
    if (half <= edge - from || edge - from < -half) {
        int adjust = half;
        if (half <= edge) {
            adjust = -half;
        }
        edge = edge + adjust;
        if (from < half) {
            from = half + from;
        } else {
            from = from - half;
        }
    }
    int distance = edge - from;
    if ((flags & 1) == 0) {
        if (side != 1) {
            // measured from the centre: stop one pixel short of the edge
            distance = distance + 1;
        } else {
            distance = distance - 1;
        }
    }
    if (side == 0) {
        if (edge <= *delta + from) {
            return result;
        }
    } else {
        // FIXED (was ORIGINAL QUIRK): removed dead `if (side != 1)` branch (side is always 1 here).
        if (*delta + from < edge) {
            return result;
        }
    }
    result = 1;
    // the wall is too solid for this object, or it sits on a compound object (state 3): stop at the edge
    if (permeability < m_value1e4) {
        result = 0;
        *delta = distance;
    } else if (m_value14 == 3) {
        result = 0;
        *delta = distance;
    }
    return result;
}

// Vertical counterpart of TestMoveX: side 2 is the ceiling, side 3 the floor (flags 2: the room's sloped floor,
// GetFloorY). Same return value and *delta cutting. Without flag 0x40 the object's own limits still apply.
// 0x0043aab0
int Object::TestMoveY(int* delta, int x, int y, int flags, BOOL* floor)
{
    int result = 0;
    if (delta == NULL || *delta == 0) {
        return 0;
    }
    RECT bound;
    GetBound(&bound);
    BOOL localFloor = FALSE;
    BOOL* floorOut = floor != NULL ? floor : &localFloor;
    *floorOut = FALSE;
    BYTE permeability = 0;
    CRoom* room = g_map != NULL ? g_map->RoomAt(x, y) : NULL;
    int from = y;
    BOOL exact = (flags & 1) != 0;
    int side, edge;
    int found = flags;
    if (*delta > 0) {
        if (exact) {
            from = bound.bottom;
        }
        edge = m_value28;
        side = 3;
        if (room != NULL && m_value14 != 3 && (m_flags & 0x40)) {
            edge = room->GetRect()->bottom;
            if (flags & 2) {
                found = room->GetFloorY(x, y, floorOut, NULL);
            }
        }
    } else {
        if (exact) {
            from = bound.top;
        }
        edge = m_value20;
        side = 2;
        if (room != NULL && m_value14 != 3 && (m_flags & 0x40)) {
            edge = room->GetRect()->top;
        }
    }
    if (room != NULL) {
        if (*floorOut) {
            edge = found;
            permeability = *room->GetValue70();
        } else {
            CDoor* door = room->DoorAt(side, x);
            if (door != NULL) {
                permeability = door->m_flags;
            }
        }
    }
    int distance = edge - from;
    int target = *delta + from;
    if (!exact) {
        distance += side != 3 ? 1 : -1;
    }
    if (side == 2 ? target < edge : target >= edge) {
        result = 1;
        if (permeability < m_value1e4 || m_value14 == 3) {
            result = 0;
            *delta = distance;
        }
    }
    return result;
}

// Finds where the object should come to rest on the floor: sets *top to the floor height minus the object's
// height when it should stand on the floor (or, when held by a creature, on the floor under the creature).
// Returns whether the room has a type (m_value568 != 0); 0 when there is no room.
// 0x0043c7d0
BOOL Object::FindFloorTop(int* top)
{
    if (g_map == NULL || top == NULL) {
        return FALSE;
    }
    RECT bound;
    GetBound(&bound);

    int type = 0;

    if (m_value2c != NULL && HIBYTE(m_value2c->m_classifier.m_ids) == 4) {
        CPoint position = GetPosition();
        CPoint carrier = m_value2c->GetPosition();
        int centreX = (bound.left + bound.right) / 2;
        // RECONSTRUCTION NOTE: a Creature field read by raw offset (appears to be the creature's feet y)
        int carrierY = *reinterpret_cast<int*>(reinterpret_cast<BYTE*>(m_value2c) + 0x250);

        CRoom* room = g_map->RoomAt(carrier.x, carrier.y);
        if (room != NULL) {
            BOOL above, carrierAbove, unused;
            room->GetFloorY(position.x, position.y, &above, NULL);
            room->GetFloorY(carrier.x, carrier.y, &carrierAbove, NULL);
            int floor = room->GetFloorY(centreX, carrierY, &unused, NULL);
            type = room->m_value568;

            BOOL snap = carrierAbove
                ? (type == 1 && !above && *room->GetValue70() < m_value1e4)
                : (carrier.y < position.y);
            if (snap)
                *top = bound.top - bound.bottom + floor;
        }
    } else {
        CPoint position = GetPosition();
        CRoom* room = g_map->RoomAt(position.x, position.y);
        if (room != NULL) {
            BOOL above, hasFloor;
            int floor = room->GetFloorY(position.x, position.y, &above, &hasFloor);
            type = room->m_value568;
            if (type == 1 && !above && hasFloor && *room->GetValue70() < m_value1e4)
                *top = bound.top - bound.bottom + floor;
        }
    }

    return type != 0;
}

// Runs this object's script for an event (its classifier with the event number), e.g. 7 bump, 8 impact.
// 0x0043a6f0
BOOL Object::SendEvent(UINT event, Object* from, BOOL forceNew, int param1, int param2)
{
    CClassifier script(m_classifier);
    script.SetEvent(event);
    return FireScript(this, from, script, forceNew, param1, param2);
}

// The object hit a wall: recompute its limits (it may have entered a new room), then run its bump script.
// 0x00439c50
void Object::Bump()
{
    UpdateLimits();
    SendEvent(7, this, FALSE, 0, 0);
}

// The object landed or hit something: run its impact script (event 8).
// 0x00439c70
void Object::Impact()
{
    SendEvent(8, this, FALSE, 0, 0);
}

// Default handler for every activate-style message: the object has no response, so a creature that sent it
// gets stimulus 0 (appears to mean "nothing happened"). ApplyStimulus ignores senders that are not creatures.
// 0x00439be0
void Object::Handle14(void* message)
{
    Object* from = FindByHandle(*static_cast<DWORD*>(message));
    if (from != NULL)
        ApplyStimulus(this, from, 0);
}

// Whether this object can see `other` (a creature looking at an object, or an object looking for creatures):
// a line of sight through the rooms, stopped by walls below this object's permeability, within range
// (-1: the object's own sight range m_value1e8). Objects with flag 0x10 are never seen.
// 0x00441150
BOOL Object::CanSee(Object* other, int range)
{
    if (other == NULL || g_map == NULL) {
        return FALSE;
    }
    if (range == -1) {
        range = m_value1e8;
    }
    if (other == this || (other->m_flags & 0x10) != 0) {
        return FALSE;
    }
    int x, y;
    if (this == g_pointer) {
        // the pointer's position is its hot spot, not its centre
        y = Slota4();
        x = Slota0();
    } else {
        CPoint centre = GetCentre();
        x = centre.x;
        y = centre.y;
    }
    int otherX, otherY;
    if (other == g_pointer) {
        otherY = other->Slota4();
        otherX = other->Slota0();
    } else {
        CPoint centre = other->GetCentre();
        otherX = centre.x;
        otherY = centre.y;
    }
    return g_map->CanSee(x, y, otherX, otherY, m_value1e4, range);
}

// Finds the topmost object (highest plane) under this object's hot spot whose flags match (flags & mask ==
// value): the tip of the pointer, or the middle of this object's bottom edge. Used for dropping onto vehicles
// (mask 8) and for the hand's clicks.
// 0x00439c80
Object* Object::FindObjectUnder(DWORD mask, DWORD value)
{
    int bestPlane = -1;
    Object* best = NULL;
    POINT hot;
    if (this == g_pointer) {
        BYTE* pointer = reinterpret_cast<BYTE*>(g_pointer);
        // RECONSTRUCTION NOTE: the pointer is a SimpleObject-derived class; +0x218 is its sprite (m_part), +0x250 /
        // +0x254 the tip offset within the sprite (fields of the pointer class, not reconstructed)
        BYTE* part = *reinterpret_cast<BYTE**>(pointer + 0x218);
        if (part == NULL) {
            return NULL;
        }
        hot.x = *reinterpret_cast<int*>(part + 0x10) + *reinterpret_cast<int*>(pointer + 0x250);
        hot.y = *reinterpret_cast<int*>(part + 0x14) + *reinterpret_cast<int*>(pointer + 0x254);
    } else {
        RECT bound;
        GetBound(&bound);
        hot.x = (bound.right - bound.left) / 2 + bound.left;
        hot.y = bound.bottom;
    }
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* other;
        g_objects.GetNextAssoc(pos, handle, other);
        if (other == NULL)
            continue;
        if (other->m_killed)
            continue;
        if (other != this && (other->m_flags & mask) == value && bestPlane < other->Slot94()) {
            RECT rect;
            if ((value & 8) == 0)
                other->GetBound(&rect);
            else
                other->GetCompoundBound(&rect);
            if (PtInWorldRect(&rect, &hot) != 0) {
                bestPlane = other->Slot94();
                best = other;
            }
        }
    }
    return best;
}

// Whether nothing refers to this object any more: no live object (this one included) and no macro holds a
// pointer to it.
// 0x00440de0
BOOL Object::IsUnreferenced()
{
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* other;
        g_objects.GetNextAssoc(pos, handle, other);
        if (other == NULL) continue;
        if (other->m_killed) continue;
        if (other->RefersTo(this)) return FALSE;
    }
    // FIXED (was ORIGINAL BUG): scan all 320 slots of g_macros and skip NULL (free) slots rather than
    // indexing only [0..g_macroCount) without a NULL check.
    for (int i = 0; i < (int)(sizeof(g_macros) / sizeof(g_macros[0])); i++) {
        if (g_macros[i] != NULL && g_macros[i]->RefersTo(this)) return FALSE;
    }
    return TRUE;
}

// Kills the object: it leaves every list (update list, held object, the object list at 0x00481e2c), is moved
// out of the way, every script and object forgets it, its queued stimuli are cancelled, and it is marked dead.
// The memory is freed later by DeleteKilled; until then FindByHandle and the g_objects walks skip it.
// 0x00440ee0
void Object::Kill()
{
    if (m_killed) {
        return;
    }
    if (g_object4805b0 == this) {
        g_object4805b0 = NULL;
    }
    if (g_list481e2c != NULL) {
        g_list481e2c->Remove(this, TRUE);
    }
    // limits twice the world width wide, so the move below is never stopped
    int limit = g_defaultEntityField10 * 2;
    m_value1c = 0;
    m_value20 = 0;
    m_value24 = limit;
    m_value28 = limit;
    if (g_mainView != NULL) {
        // moved (with redraw) to (width, width), well outside the world, so it vanishes from the screen
        Slot78(g_defaultEntityField10, g_defaultEntityField10);
    }
    RemoveFromUpdateList();
    m_value1f5 = 0;
    ReleaseMacrosOf(this);
    ForgetInMacros(this);
    ForgetAll(this);
    CancelMessagesFor(this);
    m_killed = 1;
    if (m_handle & 0x80000000) {
        g_handlesDirty = 1;
    }
    g_killCount++;
}

// The rebound percentages: x 4/3 and y twice the object's friction value (m_value208).
// 0x0043a060
void Object::GetReboundFactors(int* x, int* y)
{
    *x = (m_value208 << 2) / 3;
    *y = m_value208 << 1;
}

// The velocity change when entering a type 2 room (appears to be water or another medium that slows things):
// minus the velocity scaled by the rebound percentages (at most 100), at least 1 in each moving direction.
// 0x00439f70
CPoint Object::GetRebound()
{
    int factorX, factorY;
    GetReboundFactors(&factorX, &factorY);

    int vy = m_velocity.y;
    int dy = 0;
    if (factorY > 100) {
        factorY = 100;
    }
    if (vy > 0) {
        dy = vy * factorY / 100;
        if (dy < 1) {
            dy = 1;
        }
    } else if (vy < 0) {
        dy = vy * factorY / 100;
        if (dy > -1) {
            dy = -1;
        }
    }

    int vx = m_velocity.x;
    int dx = 0;
    if (factorX > 100) {
        factorX = 100;
    }
    if (vx > 0) {
        dx = vx * factorX / 100;
        if (dx < 1) {
            dx = 1;
        }
    } else if (vx < 0) {
        dx = vx * factorX / 100;
        if (dx > -1) {
            dx = -1;
        }
    }

    CPoint rebound;
    rebound.x = -dx;
    rebound.y = -dy;
    return rebound;
}

// Recomputes the area the object may move in (m_value1c .. m_value28) and the room it is in, from its carry
// state: free objects keep to their room, floating or pointer-held ones are unlimited, objects on or in a
// carrier share the carrier's area. Entering a type 2 room from another type slows the object (GetRebound).
// 0x0043a430
void Object::UpdateLimits()
{
    RECT bound;
    GetBound(&bound);
    if (m_flags & 0x20)
        m_value14 = 2;
    if (g_object4805b0 == this) {
        m_value1c = 0;
        m_value20 = 0;
        m_value24 = g_defaultEntityField10;
        m_value28 = g_defaultEntityField10;
        return;
    }
    int oldType = -1;
    if (m_value1ec != NULL)
        oldType = *m_value1ec->GetType();
    CPoint position = GetPosition();
    CRoom* room = g_map != NULL ? g_map->RoomAt(position.x, position.y) : NULL;
    m_value1ec = room;
    switch (m_value14) {
    case 0:
        if ((bound.left == 0 && bound.right == 0 && bound.top == 0 && bound.bottom == 0) || (m_flags & 0x40) == 0) {
            // m_value1c .. m_value28 are laid out like a RECT (left, top, right, bottom).
            // FIXED (was ORIGINAL QUIRK): use world height (g_defaultEntityField14) rather than width for the bottom limit.
            SetRect(reinterpret_cast<RECT*>(&m_value1c), 0, 0, g_defaultEntityField10, g_defaultEntityField14);
        } else if (room != NULL) {
            RECT* rect = room->GetRect();
            m_value1c = rect->left;
            m_value20 = rect->top;
            m_value24 = rect->right;
            m_value28 = rect->bottom;
        }
        break;
    case 1:
    // FIXED (was ORIGINAL QUIRK): removed wasted RoomAt() call in case 1 that was immediately overwritten with NULL below.
    case 2:
        m_value20 = 0;
        m_value1c = 0;
        m_value24 = 0x7fff;
        m_value28 = 0x7fff;
        m_value1ec = NULL;
        break;
    case 3:
        // resting on a compound object: the carrier's carrying area
        if (m_value2c != NULL) {
            m_value2c->GetCompoundBound(reinterpret_cast<RECT*>(&m_value1c));
            m_value1ec = m_value2c->m_value1ec;
        }
        break;
    case 4:
        // held by a carrier: the carrier's own limits
        if (m_value2c != NULL) {
            m_value1c = m_value2c->m_value1c;
            m_value20 = m_value2c->m_value20;
            m_value24 = m_value2c->m_value24;
            m_value28 = m_value2c->m_value28;
            m_value1ec = m_value2c->m_value1ec;
        }
        break;
    }
    if (m_value1ec != NULL && oldType != 2 && *m_value1ec->GetType() == 2) {
        CPoint rebound = GetRebound();
        AddVelocity(rebound.x, rebound.y, FALSE);
    }
}

// The hand lets go of the object. Over no room, or over a room with no type while the int at g_app +0xc8 is
// 0, the drop is refused: the object stays held, flags a 5-tick refusal (m_value214) and the hand plays its
// "excl" sound. Otherwise the object gets its limits back and an impact message, and is let go.
// 0x00439a50
void Object::Drop()
{
    CPoint position = GetPosition();
    CRoom* room = g_map != NULL ? g_map->RoomAt(position.x, position.y) : NULL;
    int privilege = g_app != NULL ? *reinterpret_cast<int*>(g_app + 0xc8) : 0;
    // RECONSTRUCTION NOTE: the int at g_app +0xc8 is a field of the application object whose meaning is not known yet
    if (room == NULL || (room->m_value568 == 0 && privilege == 0)) {
        m_value214 = 5;
        g_object480030 = this;
        // The value 0x6c637865 is "excl" as a four-character sound name (stored back to front)
        if (g_pointer != NULL) {
            g_pointer->PlaySound(0x6c637865, 0);
        }
        return;
    }
    if (m_flags & 0x20)
        m_value14 = 2;
    UpdateLimits();
    // message 8: Bump (Dispatch)
    PostObjectMessage(this, this, 8, 0, 0, 0);
    if (privilege == 0)
        Slot5c(0);
    g_object4805b0 = NULL;
}

// Saves or loads the shared object fields. Loading also gives the object a handle (a new one when the saved
// one is 0 or already taken), enters it in g_objects, re-registers it for physics if it was registered,
// and loads the scripts of its classifier. Only schema 2 is accepted.
// 0x00437a90
void Object::Serialize(CArchive& ar)
{
    const UINT kLimitsSize = 4 * sizeof(int);  // m_value1c .. m_value28, the move limits
    const int kVars = sizeof(m_vars) / sizeof(m_vars[0]);
    const int kOldVars = 3;                    // schema 1 files hold fewer variables
    int i;

    m_value1e0 = ar.GetObjectSchema();
    if (ar.IsStoring()) {
        m_classifier.Serialize(ar);
        ar << m_handle;
        ar << m_value14;
        ar << (DWORD)m_flags;
        ar.Write(&m_value1c, kLimitsSize);
        ar.WriteObject(m_value2c);
        ar << m_value34;
        ar.WriteObject(m_gallery);
        ar << (DWORD)m_value1d8;
        ar << (DWORD)m_value1dc;
        ar.WriteObject(m_value30);
        // the sound only when it loops
        // the sound only when it loops (a one-shot sound is not worth saving)
        ar << (DWORD)(m_value40 != 0 ? m_value3c : 0);
        for (i = 0; i < kVars; i++) {
            ar << (DWORD)m_vars[i];
        }
        ar << m_value1e4;
        ar << (DWORD)m_value1e8;
        ar << (DWORD)m_updateIndex;
        ar << (DWORD)m_value1f8;
        POINT velocity = m_velocity;
        ar.Write(&velocity, sizeof(velocity));
        ar << (DWORD)m_value204;
        ar << (DWORD)m_value208;
        ar.WriteObject(m_value1ec);
        ar << (DWORD)m_value20c;
        ar << m_value1f4;
        ar << m_value1f5;
        SaveScripts(ar, m_classifier);
        return;
    }

    // ORIGINAL QUIRK: schema 1 is refused here, so the schema-1 paths below are never taken
    if (m_value1e0 != 2)
        throw new CImportException;

    m_classifier.Serialize(ar);
    ar >> m_handle;
    // Scenery keeps its saved high-bit handle and is not entered in g_objects
    if (!IsKindOf((const CRuntimeClass*)&g_classScenery)) {
        // a handle missing or already taken: the next free one
        UINT hash;
        Object* existing;
        if (m_handle == 0 || g_objects.GetAssocAt(m_handle, hash) != NULL) {
            while (g_objects.Lookup(g_nextHandle, existing)) {
                g_nextHandle++;
                if (g_nextHandle == 0x80000000)
                    g_nextHandle = 1;
            }
            m_handle = g_nextHandle++;
            if (g_nextHandle == 0x80000000)
                g_nextHandle = 1;
        }
        g_objects[m_handle] = this;
    }

    ar >> m_value14;
    if (m_value1e0 == 2) {
        ar >> m_flags;
    } else {
        BYTE flags;
        ar >> flags;
        m_flags = flags;
    }
    ar.Read(&m_value1c, kLimitsSize);
    ar >> m_value2c;
    ar >> m_value34;
    ar >> m_gallery;
    ar >> m_value1d8;
    ar >> m_value1dc;
    ar >> m_value30;
    ar >> m_value3c;
    if (m_value1e0 != 2)
        m_flags |= 0x80;
    // LOGIC NOTE: only looping sounds are saved, so any loaded sound is marked as looping
    m_value40 = (UINT)(m_value3c != 0);
    m_sound = -1;

    int vars = m_value1e0 == 2 ? kVars : kOldVars;
    for (i = 0; i < vars; i++) {
        ar >> m_vars[i];
    }

    if (m_value1e0 == 2) {
        ar >> m_value1e4;
        ar >> m_value1e8;
        ar >> m_updateIndex;
        if (m_updateIndex >= 0) {
            // a saved update index registers the object again
            m_updateIndex = -1;
            AddToUpdateList();
        }
        ar >> m_value1f8;
        ar.Read(&m_velocity, sizeof(m_velocity));
        ar >> m_value204;
        ar >> m_value208;
        ar >> m_value1ec;
        ar >> m_value20c;
        ar >> m_value1f4;
        ar >> m_value1f5;
    }

    LoadScripts(ar, m_value1e0 != 2);
}

// Reads an Object pointer from a saved world.
// 0x00437370 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Object*& pOb)
{
    pOb = (Object*)ar.ReadObject(RUNTIME_CLASS(Object));
    return ar;
}

// Delivers a queued message to the object: messages 0 .. 12 go to the built-in handlers (0 activate 1,
// 1 activate 2, 2 deactivate, 3 hit, 4 pick up, 5 drop, 8 bump, 9 impact), anything higher runs the script of that event number.
// 0x00439b10
void Object::Dispatch(ObjectMessage* message)
{
    switch (message->m_message) {
    case 0:
        Handle14(message);
        break;
    case 1:
        Handle18(message);
        break;
    case 2:
        Handle1c(message);
        break;
    case 3:
        // LOGIC NOTE: 3 and 4 do not go to the next slots in order: 3 -> +0x28, 4 -> +0x20, 5 -> +0x24
        Handle28(message);
        break;
    case 4:
        Handle20(message);
        break;
    case 5:
        Handle24(message);
        break;
    case 6:
        Handle2c(message);
        break;
    case 7:
        Handle30(message);
        break;
    case 8:
        Bump();
        break;
    case 9:
        Impact();
        break;
    case 10:
        Handle34(message);
        break;
    case 11:
        Handle38(message);
        break;
    case 12:
        Handle3c(message);
        break;
    default:
        HandleScriptMessage(message);
        break;
    }
}

// A message numbered above 12: runs the receiver's script for that event (low 16 bits of the number),
// with the sender as _FROM_ and the two parameters as _P1_ / _P2_. Nothing when the sender is gone.
// 0x00439c10
void Object::HandleScriptMessage(ObjectMessage* message)
{
    message->m_message = (WORD)message->m_message;  // the queued message itself is changed
    Object* from = FindByHandle(message->m_from);
    if (from != NULL) {
        SendEvent(message->m_message, from, TRUE, message->m_param1, message->m_param2);
    }
}

// Friction: the velocity change that slows the object by m_value208 percent (at most 100), at least 1 in each
// moving direction, so it always comes to a stop.
// 0x00439e80
CPoint Object::GetFriction()
{
    int percent = m_value208;
    if (percent > 100) {
        percent = 100;
    }

    int vy = m_velocity.y;
    int dy = 0;
    if (vy > 0) {
        dy = vy * percent / 100;
        if (dy < 1) {
            dy = 1;
        }
    } else if (vy < 0) {
        dy = vy * percent / 100;
        if (dy > -1) {
            dy = -1;
        }
    }

    int vx = m_velocity.x;
    int dx = 0;
    if (vx > 0) {
        dx = vx * percent / 100;
        if (dx < 1) {
            dx = 1;
        }
    } else if (vx < 0) {
        dx = vx * percent / 100;
        if (dx > -1) {
            dx = -1;
        }
    }

    CPoint friction;
    friction.x = -dx;
    friction.y = -dy;
    return friction;
}

// Creates a speech bubble for the object; it appears on the left when the object is in the left half of the
// view. Used for the hand's and creatures' speech.
// 0x0043a620
Bubble* Object::MakeBubble(const char* text, BYTE duration, BOOL typing, int a, int plane)
{
    BOOL left = FALSE;
    if (g_mainView != NULL && g_mainView->m_camera != NULL) {
        const RECT& view = g_mainView->m_camera->m_view;
        int middle = (view.right - view.left) / 2 + view.left;
        left = Slota0() <= middle;
    }
    return new Bubble(this, duration, text, typing, left, a, plane);
}
