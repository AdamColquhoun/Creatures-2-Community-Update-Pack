// SimpleObject: an ordinary one-sprite object such as a toy, a piece of food or a ball, and the base of the
// pointer (the hand). It owns one Entity (m_part) for its picture, reacts to the activate / deactivate / hit /
// pickup / drop messages by running its scripts, can be carried by the hand, a creature or a vehicle, falls and
// bounces under its velocity, and keeps two tables of points per frame: where it is held (m_outlineA) and where it
// carries things (m_outlineB). Class declaration: src/simple_object.h. Related: src/object.cpp (the base),
// src/entity.cpp (the sprite), src/compound_object.cpp (the multi-sprite equivalent), src/macro.cpp (scripts).
//
// Technical notes:
// Expanded from IMPLEMENT_SERIAL(SimpleObject, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0043b450. Every other member is reconstructed.
#include <windows.h>
#include "simple_object.h"
#include "file_path.h"
#include "map_data.h"

// RE_CLASS(SimpleObject)
// RE_HOOK(CreateObject, 0x00437420)
// RE_HOOK(GetRuntimeClass, 0x00437710)
// RE_HOOK(Init, 0x0043afd0)
// RE_HOOK(Drop, 0x0043b7a0)
// RE_HOOK(Forget, 0x0043b3e0)
// RE_HOOK(Slot98, 0x0043c3a0)
// RE_HOOK(Slotc4, 0x0043cf90)
// RE_HOOK(Slotcc, 0x0043d020)
// RE_HOOK(Slotd0, 0x0043d040)
// RE_HOOK(Slotd4, 0x0043d060)
// RE_HOOK(SetPlane, 0x0043b3f0)
// RE_HOOK(Handle14, 0x0043bd20)
// RE_HOOK(Handle18, 0x0043bd90)
// RE_HOOK(Handle1c, 0x0043be00)
// RE_HOOK(Handle28, 0x0043be60)
// RE_HOOK(Handle3c, 0x0043c340)
// RE_HOOK(Handle24, 0x0043c250)
// RE_HOOK(Slotc0, 0x0043cf20)
// RE_HOOK(Slotc8, 0x0043cfa0)
// RE_HOOK(Slot78, 0x0043ba70)
// RE_HOOK(Slot74, 0x0043bb90)
// RE_HOOK(Slot9c, 0x0043c9b0)
// RE_HOOK(UpdateSound, 0x0043bc90)
// RE_HOOK(FollowPointer, 0x0043c410)
// RE_HOOK(FollowCreature, 0x0043ca40)
// RE_HOOK(FollowVehicle, 0x0043cc90)
// RE_HOOK(Slot5c, 0x0043c640)
// RE_HOOK(ActivateUnderPointer, 0x0043c4a0)
// RE_HOOK(~SimpleObject, 0x0043b670)
// RE_HOOK(Slot68, 0x0043b7c0)
// RE_HOOK(Handle20, 0x0043bed0)
// RE_HOOK(AttachToPointer, 0x0043c5f0)
// RE_HOOK(BuildOutline, 0x0043b060)
// RE_HOOK(Serialize, 0x00438370)
// RE_HOOK(FireToolEvent, 0x0043d570)
// RE_HOOK(FindPickable, 0x0043d6a0)
// RE_HOOK(operator>>, 0x004374a0)
// Also here, installed by hand (constructor overloads): SimpleObject() 0x0043b340, SimpleObject(CGallery*, ...) 0x0043b470

// MFC run-time class plumbing (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall SimpleObject_GetBaseClass()  // 0x004377b0 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass SimpleObject::classSimpleObject = {
    "SimpleObject", sizeof(SimpleObject), 0x80000002, &SimpleObject::CreateObject, &SimpleObject_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_SimpleObject(RUNTIME_CLASS(SimpleObject));

// Factory used by MFC when a SimpleObject is read from a saved world.
// 0x00437420
CObject* __stdcall SimpleObject::CreateObject()
{
    return new SimpleObject;
}

// The MFC run-time class of SimpleObject.
// 0x00437710
CRuntimeClass* SimpleObject::GetRuntimeClass() const
{
    return RUNTIME_CLASS(SimpleObject);
}

// Default constructor (used when loading): no sprite yet, no outline points.
// 0x0043b340
SimpleObject::SimpleObject()
{
    Init(0);
    UpdateLimits();
}

// Field defaults: no sprite, family 2 (simple objects), the per-state values 0xff 0xff 0xff and permission
// bits 0, and an outline table with room for `outline` frames.
// 0x0043afd0
void SimpleObject::Init(int outline)
{
    m_part = NULL;
    m_classifier.Assign(CClassifier(2, 0, 0, 0));
    m_bytes220[2] = 0xff;
    m_bytes220[1] = 0xff;
    m_bytes220[0] = 0xff;
    m_plane = 0;
    m_bytes220[3] = 0;
    BuildOutline(outline);
}

// The hand lets go of the object: it becomes free (unless the g_app +0xc8 setting is on), then the shared drop.
// 0x0043b7a0
void SimpleObject::Drop()
{
    if (*reinterpret_cast<int*>(g_app + 0xc8) == 0) {
        m_value14 = 0;
    }
    Object::Drop();
}

// Forgets a vanishing object; nothing to add to Object's.
// 0x0043b3e0
void SimpleObject::Forget(Object* object)
{
    Object::Forget(object);
}

// The activate message a pointer-tool click at (a, b) means for this object in its current state
// (m_bytes220[m_value34], signed: 0xff gives -1, no message). While a refused drop counts down it
// returns 0x7fffffff instead.
// 0x0043c3a0
int SimpleObject::Slot98(int a, int b)
{
    int plane = (m_value34 < 3) ? (char)m_bytes220[m_value34] : -1;
    if (m_value214 != 0) {
        plane = 0x7fffffff;
        // LOGIC NOTE: a query with a side effect; each call uses up one tick of the refused-drop countdown
        m_value214--;
    }
    return plane;
}

// Whether the object's animation has finished (scripts wait on it).
// 0x0043cf90
BOOL SimpleObject::Slotc4(int a)
{
    return m_part != NULL ? m_part->IsAnimationDone() : TRUE;
}

// The pose the object shows: its frame number relative to the frame base.
// 0x0043d020
BOOL SimpleObject::Slotcc(int a)
{
    if (m_part == NULL) {
        return 0;
    }
    return (int)m_part->m_flag8 - (int)m_part->m_flag9;
}

// Preloads the frames an animation string names.
// 0x0043d040
const char* SimpleObject::Slotd0(const char* text, int a)
{
    if (m_part == NULL) {
        return Object::Slotc0(text, a);
    }
    return m_part->LoadFrames(text);
}

// Sets the frame base of the object's sprite.
// 0x0043d060
void SimpleObject::Slotd4(int a, int b)
{
    if (m_part != NULL) {
        m_part->SetFrameBase((BYTE)a);
    }
}

// Moves the object to another drawing plane (depth).
// 0x0043b3f0
void SimpleObject::SetPlane(DWORD plane)
{
    m_plane = plane;
    if (m_part != NULL) {
        m_part->m_field0c = plane;
    }
}

// Activate 1 (message 0): unless already in state 1, a sender that is allowed to (anything but a creature, or
// a creature when permission bit 0x01 is set) switches the object to state 1 and runs its activate-1 script.
// Otherwise a creature that tried gets stimulus 0.
// 0x0043bd20
void SimpleObject::Handle14(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) return;
    if (m_value34 != 1 && (HIBYTE(from->m_classifier.m_ids) != 4 || (m_bytes220[3] & 0x01) != 0)) {
        m_value34 = 1;
        SendEvent(1, from, FALSE, m[3], m[4]);
        return;
    }
    ApplyStimulus(this, from, 0);
}

// Activate 2 (message 1): as Handle14, state 2, permission bit 0x02, event 2.
// 0x0043bd90
void SimpleObject::Handle18(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) return;
    // RECONSTRUCTION NOTE: the family is read with a shift here instead of HIBYTE to match the original's code
    if (m_value34 != 2 && ((BYTE)(from->m_classifier.m_ids >> 8) != 4 || (m_bytes220[3] & 0x02) != 0)) {
        m_value34 = 2;
        SendEvent(2, from, FALSE, m[3], m[4]);
        return;
    }
    ApplyStimulus(this, from, 0);
}

// Deactivate (message 2): as Handle14, state 0, permission bit 0x04, event 0.
// 0x0043be00
void SimpleObject::Handle1c(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) return;
    if (m_value34 != 0 && (HIBYTE(from->m_classifier.m_ids) != 4 || (m_bytes220[3] & 0x04) != 0)) {
        m_value34 = 0;
        SendEvent(0, from, FALSE, m[3], m[4]);
        return;
    }
    ApplyStimulus(this, from, 0);
}

// Hit (message 3): as Handle14, state 3, permission bit 0x08, event 3.
// 0x0043be60
void SimpleObject::Handle28(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) {
        return;
    }
    if (m_value34 != 3 && (HIBYTE(from->m_classifier.m_ids) != 4 || (m_bytes220[3] & 0x08) != 0)) {
        m_value34 = 3;
        SendEvent(3, from, FALSE, m[3], m[4]);
        return;
    }
    ApplyStimulus(this, from, 0);
}

// Message 12: as Handle14, state 4, permission bit 0x40, event 12 (appears to be "eat").
// 0x0043c340
void SimpleObject::Handle3c(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) return;
    if (m_value34 != 4 && (HIBYTE(from->m_classifier.m_ids) != 4 || (m_bytes220[3] & 0x40) != 0)) {
        m_value34 = 4;
        SendEvent(12, from, FALSE, m[3], m[4]);
        return;
    }
    ApplyStimulus(this, from, 0);
}

// Drop (message 5): the sender wants the object put down. Held by the hand: over a room with no type the drop
// is refused (the hand says "excl"); otherwise the object is put down and the hand is told it is empty.
// Held by the sending creature: put down when the room has a type.
// 0x0043c250
void SimpleObject::Handle24(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL)
        return;
    CPoint position = GetPosition();
    CRoom* room = g_map != NULL ? g_map->RoomAt(position.x, position.y) : NULL;
    if (m_value14 == 1 && room != NULL) {
        if (room->m_value568 == 0) {
            m_value214 = 5;
            g_object480030 = this;
            g_pointer->PlaySound(0x6c637865, 0);  // "excl"
            return;
        }
        m_value214 = 0;
        Slot5c(from);
        g_object4805b8 = NULL;
        PostObjectMessage(this, g_pointer, 4, 0, 0, 0);
        return;
    }
    if (m_value14 == 4 && m_value2c == from && room != NULL && room->m_value568 != 0)
        Slot5c(from);
}

// Starts a sprite animation from script text "[digits]" (the ANIM command).
// 0x0043cf20
const char* SimpleObject::Slotc0(const char* text, int a)
{
    // FIXED (was ORIGINAL QUIRK): removed unused CClassifier temporaries.
    if (m_part == NULL) {
        return Object::Slotc0(text, a);
    }
    return m_part->SetAnimation(text);
}

// Shows a fixed frame (the POSE command) and redraws.
// 0x0043cfa0
BOOL SimpleObject::Slotc8(int a, int b)
{
    if (m_part != NULL) {
        m_part->SetFrameAndDirty((char)a);
    }
    return TRUE;
}

// Moves the object to (x, y) and queues the screen areas it left and entered for redrawing.
// 0x0043ba70
void SimpleObject::Slot78(int x, int y)
{
    RECT before;
    GetBound(&before);
    Slot70(x, y);
    RECT after;
    GetBound(&after);
    if (g_mainView == NULL || g_mainView->m_camera == NULL) {
        return;
    }
    if (WorldRectsOverlap(&before, &after)) {
        RECT dirty = UnionWorldRect(&after, &before);
        g_mainView->m_camera->AddDirtyRect(&dirty);
    } else {
        RECT dirty = before;
        g_mainView->m_camera->AddDirtyRect(&dirty);
        dirty = after;
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// Moves the object by (dx, dy) with walls and bounce (Slot68) and queues the changed screen areas for redrawing.
// 0x0043bb90
void SimpleObject::Slot74(int dx, int dy)
{
    RECT before;
    GetBound(&before);
    Slot68(dx, dy);
    RECT after;
    GetBound(&after);
    if (g_mainView == NULL || g_mainView->m_camera == NULL) {
        return;
    }
    if (WorldRectsOverlap(&before, &after)) {
        RECT dirty = UnionWorldRect(&after, &before);
        g_mainView->m_camera->AddDirtyRect(&dirty);
    } else {
        RECT dirty = before;
        g_mainView->m_camera->AddDirtyRect(&dirty);
        dirty = after;
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// The middle of the frame shown, in world coordinates: where a creature aims to act on the object.
// 0x0043c9b0
void SimpleObject::Slot9c(int* x, int* y, int c)
{
    if (x == NULL || y == NULL) {
        return;
    }
    Entity* part = m_part;
    if (part == NULL || part->m_owner == NULL || part->m_owner->m_size <= 0) {
        *x = 0;
        *y = 0;
        return;
    }
    int frame = part->m_flag8;
    int size = part->m_owner->m_size;
    if (size <= frame) {
        frame = size - 1;
    }
    *x = (part->m_owner->m_images[frame].m_dim10 >> 1) + part->m_field10;
    WrapX(x);
    *y = (part->m_owner->m_images[frame].m_dim12 >> 1) + part->m_field14;
}

// The object's per-tick update: sound and movement (Object::UpdateSound), following whoever carries it,
// the next animation frame, then the script timer.
// 0x0043bc90
void SimpleObject::UpdateSound()
{
    Object::UpdateSound();
    if (m_value14 == 1) {
        FollowPointer();
    } else if (m_value14 == 4 && m_value2c != NULL) {
        BYTE family = HIBYTE(m_value2c->m_classifier.m_ids);
        if (family == 4) {
            FollowCreature();
        } else if (family == 2) {
            FollowVehicle();
        }
    }
    if (m_part != NULL) {
        m_part->StepAnimationAndDirty();
    }
    // the script timer (TICK): event 9 every m_value1d8 ticks
    if (m_value1d8 > 0 && --m_value1dc < 1) {
        SendEvent(9, this, FALSE, 0, 0);
        m_value1dc = m_value1d8;
    }
}

// Held by the hand: handles a click the hand has queued, then moves with the pointer position. For the hand
// itself that is all; any other held object moves the hand and then places itself (FollowVehicle, with the
// hand as the carrier).
// 0x0043c410
void SimpleObject::FollowPointer()
{
    if (g_mainView->m_valuef0 != 0)
        ActivateUnderPointer();
    // FIXED (was ORIGINAL QUIRK): removed unused m_part->GetBound(&bound) call.
    int x, y;
    g_mainView->GetPointerPosition(&x, &y);
    m_part->StepAnimation();
    if (this == g_pointer) {
        Slot70(x, y);
        return;
    }
    g_pointer->Slot70(x, y);
    FollowVehicle();
}

// Held by a creature: places the object so that its hold point for the current frame sits on the creature's
// carry point, on the creature's plane, kept inside the compound object the creature stands on (if any), then
// redraws.
// 0x0043ca40
void SimpleObject::FollowCreature()
{
    if (m_part == NULL || m_value2c == NULL) {
        return;
    }
    RECT before;
    m_part->GetBound(&before);
    m_part->StepAnimation();
    // FIXED (was ORIGINAL BUG): clamp frame index against m_outlineA.GetSize() so an out-of-range frame
    // does not read past the hold-point table.
    int hx = g_invalidPoint.x;
    int hy = g_invalidPoint.y;
    int sizeA = m_outlineA.GetSize();
    if (sizeA > 0) {
        CPoint* points = m_outlineA.m_pData;
        int idx = m_part->m_flag8 + 1;
        if (idx >= sizeA) {
            idx = sizeA - 1;
        }
        hx = points[idx].x;
        hy = points[idx].y;
        if (hx == g_invalidPoint.x && hy == g_invalidPoint.y) {
            hx = points[0].x;
            hy = points[0].y;
        }
    }
    if (hx == g_invalidPoint.x && hy == g_invalidPoint.y) {
        // no hold point at all: hold it by the middle of its top edge, 2 pixels down
        hy = 2;
        hx = (before.right - before.left) / 2;
    }
    int x, y, plane;
    m_value2c->GetCarryPoint(&x, &y, &plane);
    x -= hx;
    y -= hy;
    WrapX(&x);
    m_part->SetPosition(x, y);
    m_part->m_field0c = plane;
    RECT after;
    m_part->GetBound(&after);
    if (m_value2c->m_value14 == 3 && m_value2c->m_value2c != NULL) {
        RECT limit;
        m_value2c->m_value2c->GetCompoundBound(&limit);
        // FIXED (was ORIGINAL BUG): test limit.right < after.right (not after.right < limit.right)
        // so objects sticking past the right edge are clamped inside rather than vice versa.
        if (after.left < limit.left) {
            x = limit.left;
        } else if (limit.right < after.right) {
            x = limit.right - after.right + after.left;
        }
        if (after.bottom < limit.bottom) {
            if (after.top < limit.top) {
                y = limit.top;
            }
        } else {
            y = after.top - after.bottom + limit.bottom;
        }
        m_part->SetPosition(x, y);
        m_part->GetBound(&after);
    }
    if (WorldRectsOverlap(&before, &after)) {
        RECT dirty = UnionWorldRect(&after, &before);
        g_mainView->m_camera->AddDirtyRect(&dirty);
    } else {
        RECT dirty = before;
        g_mainView->m_camera->AddDirtyRect(&dirty);
        dirty = after;
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// Carried by a vehicle (or by the hand, see FollowPointer): places the object so that its hold point sits on
// the carrier's carry point for the carrier's current frame (else the middle of the carrier), then redraws.
// 0x0043cc90
void SimpleObject::FollowVehicle()
{
    SimpleObject* vehicle = static_cast<SimpleObject*>(m_value2c);
    if (m_part == NULL || vehicle == NULL) {
        return;
    }
    RECT before;
    m_part->GetBound(&before);
    RECT carrier;
    vehicle->GetBound(&carrier);
    m_part->StepAnimation();
    // FIXED (was ORIGINAL BUG): clamp both frame numbers against m_outlineA / m_outlineB sizes before indexing.
    int hx = g_invalidPoint.x;
    int hy = g_invalidPoint.y;
    int sizeA = m_outlineA.GetSize();
    if (sizeA > 0) {
        CPoint* points = m_outlineA.m_pData;
        int idx = m_part->m_flag8 + 1;
        if (idx >= sizeA) {
            idx = sizeA - 1;
        }
        hx = points[idx].x;
        hy = points[idx].y;
        if (hx == g_invalidPoint.x && hy == g_invalidPoint.y) {
            hx = points[0].x;
            hy = points[0].y;
        }
    }
    if (hx == g_invalidPoint.x && hy == g_invalidPoint.y) {
        hy = 2;
        hx = (before.right - before.left) / 2;
    }
    int sx = g_invalidPoint.x;
    int sy = g_invalidPoint.y;
    int sizeB = vehicle->m_outlineB.GetSize();
    if (sizeB > 0 && vehicle->m_part != NULL) {
        CPoint* seats = vehicle->m_outlineB.m_pData;
        int idx = vehicle->m_part->m_flag8 + 1;
        if (idx >= sizeB) {
            idx = sizeB - 1;
        }
        sx = seats[idx].x;
        sy = seats[idx].y;
        if (sx == g_invalidPoint.x && sy == g_invalidPoint.y) {
            sx = seats[0].x;
            sy = seats[0].y;
        }
    }
    int x, y;
    if (sx == g_invalidPoint.x && sy == g_invalidPoint.y) {
        x = (carrier.left + carrier.right) / 2 - hx;
        y = (carrier.top + carrier.bottom) / 2 - hy;
    } else {
        x = sx - hx + carrier.left;
        y = sy - hy + carrier.top;
    }
    WrapX(&x);
    m_part->SetPosition(x, y);
    RECT after;
    m_part->GetBound(&after);
    // FIXED (was ORIGINAL BUG): populate `after` with GetBound before clamping, and fix the reversed right-edge test
    // (limit.right < after.right).
    if (m_value2c->m_value14 == 3 && m_value2c->m_value2c != NULL) {
        RECT limit;
        m_value2c->m_value2c->GetCompoundBound(&limit);
        if (after.left < limit.left) x = limit.left;
        else if (limit.right < after.right) x = limit.right - after.right + after.left;
        if (after.bottom < limit.bottom) {
            if (after.top < limit.top) y = limit.top;
        } else {
            y = after.top - after.bottom + limit.bottom;
        }
        m_part->SetPosition(x, y);
        m_part->GetBound(&after);
    }
    if (WorldRectsOverlap(&before, &after)) {
        RECT dirty = UnionWorldRect(&after, &before);
        g_mainView->m_camera->AddDirtyRect(&dirty);
    } else {
        RECT dirty = before;
        g_mainView->m_camera->AddDirtyRect(&dirty);
        dirty = after;
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// Puts the object down. A floating object (flag 0x20) just floats where it is. Otherwise it lands on a
// compound object under it (kept inside its area), or else falls to the floor below. Then runs the drop
// script (event 5) and gets the pointer's fling speed when it moves under physics.
// 0x0043c640
void SimpleObject::Slot5c(Object* object)
{
    if (m_part == NULL) {
        return;
    }
    int x = m_part->m_field10;
    int y = m_part->m_field14;
    if (m_flags & 0x20) {
        m_value2c = NULL;
        m_value14 = 2;
        UpdateLimits();
        m_part->m_field0c = m_plane;
        Slot74(0, 0);
        return;
    }
    // a compound object (flag 8) under its bottom edge to rest on
    Object* under = FindObjectUnder(8, 8);
    if (under != NULL) {
        m_value14 = 3;
        m_value2c = under;
        m_part->m_field0c = under->GetCompoundPlane();
        UpdateLimits();
        if (x < m_value1c) {
            x = m_value1c;
        } else {
            CGallery* gallery = m_part->m_owner;
            if (gallery != NULL && gallery->m_size > 0) {
                int frame = m_part->m_flag8;
                if (gallery->m_size <= frame) {
                    frame = gallery->m_size - 1;
                }
                if (m_value24 < gallery->m_images[frame].m_dim10 + x) {
                    x = m_value24 - gallery->m_images[frame].m_dim10;
                }
            }
        }
    } else {
        FindFloorTop(&y);
        m_value2c = NULL;
        m_value14 = 0;
        m_part->m_field0c = m_plane;
        UpdateLimits();
    }
    SendEvent(5, object, FALSE, 0, 0);
    Slot78(x, y);
    UpdateLimits();
    AddToUpdateList();
    if (m_flags & 0x80) {
        // thrown: the speed the pointer was moving at
        CPoint velocity = g_mainView->GetScrollVelocity();
        m_velocity.x = velocity.x;
        m_velocity.y = velocity.y;
    }
}

// Acts on a click the view has queued in m_valuef0 (then clears it). Bit 4 (the hand): pick up what is
// under the tip. Bit 2: a held object drops itself; the hand sends "pick up" (message 4) to a hand-pickable
// object (flag 2) under it. Bit 1, the pointer only: the object under the tip (flag 4) says which message that
// spot means (Slot98); it is sent and the matching tool event is fired.
// 0x0043c4a0
void SimpleObject::ActivateUnderPointer()
{
    DWORD mode = g_mainView->m_valuef0;
    if (mode & 4) {
        if (this == g_pointer) {
            g_object4805b0 = FindPickable();
            if (g_object4805b0 != NULL) {
                g_object4805b0->UpdateLimits();
                g_mainView->m_valuef0 = 0;
                return;
            }
        }
    } else if (mode & 2) {
        if (this != g_pointer) {
            PostObjectMessage(this, this, 5, 0, 0, 0);
            g_mainView->m_valuef0 = 0;
            return;
        }
        Object* target = FindObjectUnder(2, 2);
        if (target != NULL) {
            PostObjectMessage(this, target, 4, 0, 0, 0);
            g_mainView->m_valuef0 = 0;
            return;
        }
    // 0x2010001: family 2, genus 1, species 1, the pointer
    } else if ((mode & 1) && ((m_classifier.m_codes >> 16) | ((DWORD)m_classifier.m_ids << 16)) == 0x2010001) {
        Object* target = FindObjectUnder(4, 4);
        if (target != NULL) {
            BYTE* tool = reinterpret_cast<BYTE*>(this);
            // RECONSTRUCTION NOTE: +0x250 / +0x254 are the pointer's tip offset (fields of the pointer class)
            int message = target->Slot98(*reinterpret_cast<int*>(tool + 0x250) + m_part->m_field10,
                                         *reinterpret_cast<int*>(tool + 0x254) + m_part->m_field14);
            if (message != -1) {
                PostObjectMessage(this, target, message, 0, 0, 0);
                static_cast<SimpleObject*>(g_pointer)->FireToolEvent(target, message);
            }
        }
    }
    g_mainView->m_valuef0 = 0;
}

// Deletes the sprite and takes the object out of the registry.
// 0x0043b670
SimpleObject::~SimpleObject()
{
    if (m_part != NULL) {
        delete m_part;
    }
    m_part = NULL;
    if (m_handle != 0) {
        g_objects.RemoveKey(m_handle);
        m_handle = 0;
    }
}

// The physics step: moves by (dx, dy) one axis at a time, testing walls and floors. Crossing into another
// room refreshes the limits; being stopped by a wall bounces: the bounce script runs (event 6 with the side
// hit), the velocity is reversed and loses m_value204 percent, and landing slowly enough stops the object.
// 0x0043b7c0
void SimpleObject::Slot68(int dx, int dy)
{
    if (m_part == NULL) {
        return;
    }
    int originalDx = dx;
    int originalDy = dy;
    BOOL wall;
    CPoint position = GetPosition();
    // LOGIC NOTE: despite the names, blockedX / blockedY are TRUE when the move crossed the edge unhindered (into the
    // next room), which is why the limits are recomputed; a cut delta (dx changed) is the real "blocked" case.
    BOOL blockedX = TestMoveX(&dx, position.x, position.y, 3, &wall);
    m_part->MoveBy(dx, 0);
    BOOL bounceX = FALSE;
    if (blockedX)
        UpdateLimits();
    else if (dx != originalDx)
        bounceX = TRUE;
    position = GetPosition();
    BOOL blockedY = TestMoveY(&dy, position.x, position.y, 3, &wall);
    m_part->MoveBy(0, dy);
    BOOL bounceY = FALSE;
    if (blockedY)
        UpdateLimits();
    else if (dy != originalDy)
        bounceY = TRUE;
    if (blockedX)
        AddToUpdateList();
    if (bounceX) {
        m_value20c = m_velocity.x > 0 ? 1 : 0;
        SendEvent(6, this, FALSE, m_value20c, 0);
        int elasticity = m_value204;
        int vx = m_velocity.x;
        // LOGIC NOTE: m_value204 is the share of speed lost: the new speed is -(v - v * m_value204 / 100), at least 1
        // lost whatever the direction
        int rebound = elasticity * vx / 100;
        if (vx < 0 && rebound == 0 && elasticity != 0)
            rebound = -1;
        if (vx > 0 && rebound == 0 && elasticity != 0)
            rebound = 1;
        m_velocity.x = rebound - vx;
    }
    if (bounceY) {
        m_value20c = m_velocity.y > 0 ? 3 : 2;
        SendEvent(6, this, FALSE, m_value20c, 0);
        int elasticity = m_value204;
        int vx = m_velocity.x;
        // a floor or ceiling hit also slows the sideways speed by a fifth of that percentage
        int friction = elasticity / 5 * vx / 100;
        int rebound = elasticity * m_velocity.y / 100;
        if (vx < 0 && friction == 0 && elasticity != 0)
            friction = -1;
        if (vx > 0 && friction == 0 && elasticity != 0)
            friction = 1;
        if (m_velocity.y < 0 && rebound == 0 && elasticity != 0)
            rebound = -1;
        if (m_velocity.y > 0 && rebound == 0 && elasticity != 0)
            rebound = 1;
        int vy = rebound - m_velocity.y;
        m_velocity.y = vy;
        if (m_flags & 0x80) {
            m_velocity.x = vx - friction;
            // slow enough after landing on the floor (side 3): the object comes to rest and leaves the physics list
            int rest = m_value1f8 - m_value1f8 * elasticity / 100;
            if (vy <= rest && -rest <= vy && m_value20c == 3) {
                RemoveFromUpdateList();
                m_velocity.x = 0;
                m_velocity.y = 0;
            }
        }
    }
}

// Makes the two point tables (hold points A, carry points B) one entry per frame plus a default entry 0,
// all "no point" (g_invalidPoint) until scripts set them.
// 0x0043b060
void SimpleObject::BuildOutline(int count)
{
    m_outlineB.RemoveAll();
    m_outlineA.RemoveAll();
    if (count == 0)
        return;
    m_outlineB.Add(g_invalidPoint);
    m_outlineA.Add(g_invalidPoint);
    for (int i = 0; i < count; i++) {
        m_outlineB.Add(g_invalidPoint);
        m_outlineA.Add(g_invalidPoint);
    }
}

// The hand takes the object: it leaves the physics list, records the hand as carrier, is drawn on top of
// everything (plane 9999) and jumps to the pointer.
// 0x0043c5f0
void SimpleObject::AttachToPointer()
{
    RemoveFromUpdateList();
    m_value14 = 1;
    // FIXED (was ORIGINAL QUIRK): removed redundant m_value2c = g_pointer in Handle20 before calling AttachToPointer.
    m_value2c = g_pointer;
    m_part->m_field0c = 9999;
    int x, y;
    g_mainView->GetPointerPosition(&x, &y);
    Slot78(x, y);
}

// Pick up (message 4). The hand may take a hand-pickable object (flag 2) when it holds nothing else; a
// creature may take a carriable one (flag 1), or gets stimulus 0 if it is not; another object (a
// vehicle) may take a carriable one. A creature or vehicle first takes it from the hand and drops what it
// already held. The pickup script (event 4) then runs.
// 0x0043bed0
void SimpleObject::Handle20(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL)
        return;

    DWORD handle;
    Object* other;
    POSITION pos = g_objects.GetStartPosition();

    if (from == g_pointer && (m_flags & 2) != 0) {
        // picked up by the hand, unless it already holds another live object
        while (pos != NULL) {
            g_objects.GetNextAssoc(pos, handle, other);
            if (other == NULL)
                continue;
            if (other->m_killed)
                continue;
            if (other->m_value14 == 1 && other != g_pointer)
                return;
        }
        m_velocity.y = 0;
        AttachToPointer();
        PostObjectMessage(this, g_pointer, 5, 0, 0, 0);
        SendEvent(4, from, FALSE, m[3], m[4]);
        g_object4805b8 = this;
        return;
    }

    BYTE family = HIBYTE(from->m_classifier.m_ids);
    if (family == 4) {
        // picked up by a creature (carriable objects only): the hand lets go of it, the creature drops what it carried
        if ((m_flags & 1) == 0) {
            ApplyStimulus(this, from, 0);
            return;
        }
        if (m_value14 == 1)
            PostObjectMessage(this, g_pointer, 4, 0, 0, 0);
        while (pos != NULL) {
            g_objects.GetNextAssoc(pos, handle, other);
            if (other == NULL)
                continue;
            if (other->m_killed)
                continue;
            if (other->m_value14 == 4 && other->m_value2c == from && other != this)
                PostObjectMessage(from, other, 5, 0, 0, 0);
        }
        m_value14 = 4;
        RemoveFromUpdateList();
        m_velocity.y = 0;
        m_value2c = from;
        SendEvent(4, from, FALSE, m[3], m[4]);
        return;
    }

    // LOGIC NOTE: the pointer is family 2 too, so the hand reaches this branch for a carriable object without
    // flag 2 (only if something posts it message 4; its own clicks only target flag-2 objects)
    if (family == 2 && (m_flags & 1) != 0) {
        // picked up by a vehicle: the same, and it moves to the vehicle's plane
        if (m_value14 == 1)
            PostObjectMessage(this, g_pointer, 4, 0, 0, 0);
        while (pos != NULL) {
            g_objects.GetNextAssoc(pos, handle, other);
            if (other == NULL)
                continue;
            if (other->m_killed)
                continue;
            if (other->m_value14 == 4 && other->m_value2c == from && other != this)
                PostObjectMessage(from, other, 5, 0, 0, 0);
        }
        m_value14 = 4;
        RemoveFromUpdateList();
        m_velocity.x = 0;
        m_velocity.y = 0;
        m_value2c = from;
        m_part->m_field0c = from->Slot94();
        SendEvent(4, from, FALSE, m[3], m[4]);
    }
}

// Saves or loads the object: the shared fields, the sprite, plane, the four per-state values, and the point
// tables. A loaded object that was in the hand goes back to the hand.
// 0x00438370
void SimpleObject::Serialize(CArchive& ar)
{
    Object::Serialize(ar);
    if (ar.IsStoring()) {
        ar.WriteObject(m_part);

        // RECONSTRUCTION NOTE: the CArchive << and >> operators are written out inline, as MFC's inline versions
        // compiled in the original
        DWORD plane = m_plane;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = plane;
        ar.m_lpBufCur += 4;

        BYTE b0 = m_bytes220[0];
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.Flush();
        *ar.m_lpBufCur = b0;
        ar.m_lpBufCur += 1;

        BYTE b1 = m_bytes220[1];
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.Flush();
        *ar.m_lpBufCur = b1;
        ar.m_lpBufCur += 1;

        BYTE b2 = m_bytes220[2];
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.Flush();
        *ar.m_lpBufCur = b2;
        ar.m_lpBufCur += 1;

        BYTE b3 = m_bytes220[3];
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.Flush();
        *ar.m_lpBufCur = b3;
        ar.m_lpBufCur += 1;

        m_outlineA.Serialize(ar);
        m_outlineB.Serialize(ar);
        return;
    }

    CArchive& a = operator>>(ar, m_part);

    if (a.m_lpBufMax < a.m_lpBufCur + 4)
        a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 4));
    m_plane = *(DWORD*)a.m_lpBufCur;
    a.m_lpBufCur += 4;

    if (a.m_lpBufMax < a.m_lpBufCur + 1)
        a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 1));
    m_bytes220[0] = *a.m_lpBufCur;
    a.m_lpBufCur += 1;

    if (a.m_lpBufMax < a.m_lpBufCur + 1)
        a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 1));
    m_bytes220[1] = *a.m_lpBufCur;
    a.m_lpBufCur += 1;

    if (a.m_lpBufMax < a.m_lpBufCur + 1)
        a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 1));
    m_bytes220[2] = *a.m_lpBufCur;
    a.m_lpBufCur += 1;

    if (a.m_lpBufMax < a.m_lpBufCur + 1)
        a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 1));
    m_bytes220[3] = *a.m_lpBufCur;
    a.m_lpBufCur += 1;

    // ORIGINAL QUIRK: Object::Serialize refuses every schema but 2, so the BuildOutline branch is never taken
    if (m_value1e0 == 2) {
        m_outlineA.Serialize(ar);
        m_outlineB.Serialize(ar);
    } else {
        BuildOutline(m_gallery->m_size);
    }
    if (m_value14 == 1)
        AttachToPointer();
}

// Creates a new object (for example for the NEW: SIMP script command): a fresh handle, the sprite at (x, y) on the plane,
// the classifier, the flags and the four per-state values (b0 .. b2 the message per state, b3 the permission bits
// for creatures).
// 0x0043b470
SimpleObject::SimpleObject(CGallery* gallery, int x, int y, DWORD plane, BYTE flags, CClassifier classifier, BYTE b0, BYTE b1,
                           BYTE b2, BYTE b3)
    : Object(gallery)
{
    // the next free handle, wrapping from 0x7fffffff back to 1
    DWORD handle = g_nextHandle;
    Object* existing;
    while (g_objects.Lookup(handle, existing)) {
        handle++;
        if (handle == 0x80000000)
            handle = 1;
    }
    g_nextHandle = handle + 1;
    if (g_nextHandle == 0x80000000)
        g_nextHandle = 1;
    m_handle = handle;
    g_objects[handle] = this;
    Init(m_gallery != NULL ? m_gallery->m_size : 0);
    m_classifier.Assign(classifier);
    m_part = new Entity(plane, x, y, m_gallery, 0);
    m_bytes220[0] = b0;
    m_flags = flags;
    m_plane = plane;
    m_bytes220[3] = b3;
    m_bytes220[1] = b1;
    m_bytes220[2] = b2;
}

// Fires the tool event (50 .. 56) for a message the pointer tool sent: the target's script for it, or the
// pointer's own when the target has none.
// 0x0043d570
void SimpleObject::FireToolEvent(Object* target, int message)
{
    UINT event;
    if (message == 0)
        event = 50;
    else if (message == 1)
        event = 51;
    else if (message == 2)
        event = 52;
    else if (message == 4)
        event = 54;
    else if (message == 5)
        event = 53;
    else if (message == 10)
        event = 55;
    else
        event = message == 11 ? 56 : 50;

    // FIXED (was ORIGINAL QUIRK): check target != NULL before calling target->GetClassifier().
    if (target != NULL) {
        CClassifier script = target->GetClassifier();
        script.SetEvent(event);
        if (FireScript(this, this, script, FALSE, 0, 0))
            return;
    }
    CClassifier script = GetClassifier();
    script.SetEvent(event);
    FireScript(this, this, script, FALSE, 0, 0);
}

// The hand's pick-up search: the first live object whose rectangle contains the pointer tip, else the first
// high-handle object (Scenery). Note: the first found, not the topmost.
// 0x0043d6a0
Object* SimpleObject::FindPickable()
{
    // (a pointer tool member: the tip is the part's position plus the ints at +0x250 / +0x254)
    BYTE* tool = reinterpret_cast<BYTE*>(this);
    POINT tip;
    tip.y = m_part->m_field14 + *reinterpret_cast<int*>(tool + 0x254);
    tip.x = m_part->m_field10 + *reinterpret_cast<int*>(tool + 0x250);
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(pos, handle, object);
        if (object == NULL)
            continue;
        if (object->m_killed)
            continue;
        if (object != this) {
            RECT bound;
            object->GetBound(&bound);
            if (PtInWorldRect(&bound, &tip))
                return object;
        }
    }
    // FIXED (was ORIGINAL BUG): skip NULL and killed Scenery objects in g_handleObjects.
    for (int i = 0; i < g_handleObjects.GetSize(); i++) {
        Object* object = static_cast<Object*>(g_handleObjects.GetAt(i));
        if (object == NULL || object->m_killed)
            continue;
        RECT bound;
        object->GetBound(&bound);
        if (PtInWorldRect(&bound, &tip))
            return object;
    }
    return NULL;
}

// The members below are folded with Scenery's (identical code at Scenery's addresses), so they have no hooks of their own.
// They give the object's position, size and plane from its sprite.
// 0x0043aee0 (folded: the same code as Scenery::Slot70, whose row it is in hooks.csv; scenery.cpp)
void SimpleObject::Slot70(int x, int y)
{
    if (m_part != NULL) {
        m_part->SetPosition(x, y);
    }
}

// The sprite's screen rectangle (empty without a sprite).
// 0x0043c3d0 (folded: the same code as Scenery::GetBound, whose row it is in hooks.csv; scenery.cpp)
void SimpleObject::GetBound(RECT* rect)
{
    if (m_part == NULL) {
        SetRectEmpty(rect);
        return;
    }
    m_part->GetBound(rect);
}

// The sprite's drawing plane (depth).
// 0x0043c400 (folded: the same code as Scenery::Slot94, whose row it is in hooks.csv; scenery.cpp)
int SimpleObject::Slot94()
{
    return m_part != NULL ? (m_part->m_field0c & 0xffff) : 0;
}

// The x position.
// 0x0043ad50 (folded: the same code as Scenery::Slota0, whose row it is in hooks.csv; scenery.cpp)
int SimpleObject::Slota0()
{
    return m_part != NULL ? m_part->m_field10 : 0;
}

// The y position.
// 0x0043b410 (folded: the same code as Scenery::Slota4, whose row it is in hooks.csv; scenery.cpp)
int SimpleObject::Slota4()
{
    return m_part != NULL ? m_part->m_field14 : 0;
}

// The current frame's width.
// 0x0043ad60 (folded: the same code as Scenery::Slota8, whose row it is in hooks.csv; scenery.cpp)
int SimpleObject::Slota8()
{
    if (m_part == NULL || m_part->m_owner == NULL || m_part->m_owner->m_size <= 0) {
        return 0;
    }
    CGallery* gallery = m_part->m_owner;
    int frame = m_part->m_flag8 < gallery->m_size ? m_part->m_flag8 : gallery->m_size - 1;
    return gallery->m_images[frame].m_dim10;
}

// The current frame's height.
// 0x0043b420 (folded: the same code as Scenery::Slotac, whose row it is in hooks.csv; scenery.cpp)
int SimpleObject::Slotac()
{
    if (m_part == NULL || m_part->m_owner == NULL || m_part->m_owner->m_size <= 0) {
        return 0;
    }
    CGallery* gallery = m_part->m_owner;
    int frame = m_part->m_flag8 < gallery->m_size ? m_part->m_flag8 : gallery->m_size - 1;
    return gallery->m_images[frame].m_dim12;
}

// Reads a SimpleObject pointer from a saved world.
// 0x004374a0 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, SimpleObject*& pOb)
{
    pOb = (SimpleObject*)ar.ReadObject(RUNTIME_CLASS(SimpleObject));
    return ar;
}
