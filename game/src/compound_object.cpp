// CompoundObject: a world object built from several sprites (up to 10 parts) that move together, such as a lift,
// a vehicle, a blackboard or a machine with buttons. Part 0 is the main body; the others sit at fixed offsets from
// it. Up to 6 hotspot rectangles on the body can each be tied to an activate message, for creatures and / or for
// the pointer, so clicking a button part sends the right message. Class declaration: src/compound_object.h.
// Derived classes: Vehicle (src/vehicle.cpp), Lift, Blackboard, CompoundBubble. Related: src/object.cpp (the base),
// src/entity.cpp (the sprites), src/simple_object.cpp (the one-sprite equivalent).
//
// Technical notes:
// Expanded from IMPLEMENT_SERIAL(CompoundObject, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0043e780 and the class's AFX_CLASSINIT. Every other member
// is reconstructed.
// The part number `a` the script functions take is the macro's current PART value (src/macro.cpp, m_field210), which
// no one checks against the parts that exist.
#include <windows.h>
#include "compound_object.h"
#include "world_geometry.h"

// RE_CLASS(CompoundObject)
// RE_HOOK(CreateObject, 0x00437750)
// RE_HOOK(GetRuntimeClass, 0x00437a10)
// RE_HOOK(~CompoundObject, 0x0043e960)
// RE_HOOK(Serialize, 0x00438ab0)
// RE_HOOK(Init, 0x0043e590)
// RE_HOOK(Slot6c, 0x0043edc0)
// RE_HOOK(Slot70, 0x0043ee10)
// RE_HOOK(GetBound, 0x0043f340)
// RE_HOOK(Slot94, 0x0043f370)
// RE_HOOK(Slota0, 0x0043e6c0)
// RE_HOOK(Slota4, 0x0043e6e0)
// RE_HOOK(Slota8, 0x0043e700)
// RE_HOOK(Slotac, 0x0043e740)
// RE_HOOK(Slotc0, 0x0043f580)
// RE_HOOK(Slotc4, 0x0043f5c0)
// RE_HOOK(Slotc8, 0x0043f5f0)
// RE_HOOK(Slotcc, 0x0043f620)
// RE_HOOK(Slotd0, 0x0043f640)
// RE_HOOK(Slotd4, 0x0043f680)
// RE_HOOK(UpdateSound, 0x0043f2c0)
// RE_HOOK(Handle14, 0x0043f060)
// RE_HOOK(Handle18, 0x0043f130)
// RE_HOOK(Handle1c, 0x0043f200)
// RE_HOOK(Slot68, 0x0043eb40)
// RE_HOOK(Slot74, 0x0043ee60)
// RE_HOOK(Slot78, 0x0043ef20)
// RE_HOOK(Slot98, 0x0043f390)
// RE_HOOK(Slot9c, 0x0043f440)
// RE_HOOK(SetPart, 0x0043ea90)
// Also here, installed by hand (overloaded constructors; the validation tools cannot name them): CompoundObject() 0x0043e670,
// CompoundObject(CGallery*) 0x0043e7a0

// MFC run-time class plumbing (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall CompoundObject_GetBaseClass()  // 0x004377b0 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass CompoundObject::classCompoundObject = {
    "CompoundObject", sizeof(CompoundObject), 0x80000002, &CompoundObject::CreateObject, &CompoundObject_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CompoundObject(RUNTIME_CLASS(CompoundObject));

// Default constructor (used when loading): no parts, default hotspots and functions.
// 0x0043e670
CompoundObject::CompoundObject()
{
    Init();
}

// Creates a new compound object for a script (NEW: COMP): a fresh handle in g_objects, then the defaults.
// The parts are added afterwards by SetPart.
// 0x0043e7a0
CompoundObject::CompoundObject(CGallery* gallery) : Object(gallery)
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
    Init();
}

// Factory used by MFC when a CompoundObject is read from a saved world.
// 0x00437750
CObject* __stdcall CompoundObject::CreateObject()
{
    return new CompoundObject;
}

// The MFC run-time class of CompoundObject.
// 0x00437a10
CRuntimeClass* CompoundObject::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CompoundObject);
}

// Deletes every part sprite and takes the object out of the registry.
// 0x0043e960
CompoundObject::~CompoundObject()
{
    m_partCount = 0;
    for (int i = 0; i < 10; i++) {
        if (m_parts[i].entity != NULL) {
            delete m_parts[i].entity;
        }
        m_parts[i].entity = NULL;
    }
    if (m_handle != 0) {
        g_objects.RemoveKey(m_handle);
        m_handle = 0;
    }
}

// Saves or loads the object: the shared fields, then the parts (sprite and offset), hotspots and functions.
// 0x00438ab0
void CompoundObject::Serialize(CArchive& ar)
{
    Object::Serialize(ar);
    if (ar.IsStoring()) {
        int count = m_partCount;
        if (count < 0) count = 0;
        else if (count > 10) count = 10;
        ar << count;
        for (int i = 0; i < count; i++) {
            ar.WriteObject(m_parts[i].entity);
            ar << m_parts[i].x;
            ar << m_parts[i].y;
        }
        for (int i = 0; i < 6; i++)
            ar.Write(&m_hotspots[i], sizeof(RECT));
        for (int i = 0; i < 6; i++)
            ar << m_functionHotspot[i];
        for (int i = 0; i < 6; i++)
            ar << m_functionMessage[i];
        for (int i = 0; i < 6; i++)
            ar << m_functionFlags[i];
        return;
    }
    // FIXED (was ORIGINAL BUG): bounds-check the saved part count against 10, discarding excess parts without
    // overflowing m_parts while keeping the archive stream aligned.
    int savedCount = 0;
    ar >> savedCount;
    if (savedCount < 0) {
        savedCount = 0;
    }
    m_partCount = savedCount > 10 ? 10 : savedCount;
    for (int i = 0; i < savedCount; i++) {
        Entity* entity = NULL;
        int x = 0;
        int y = 0;
        ar >> entity >> x >> y;
        if (i < 10) {
            m_parts[i].entity = entity;
            m_parts[i].x = x;
            m_parts[i].y = y;
        } else {
            delete entity;
        }
    }
    for (int i = 0; i < 6; i++)
        ar.Read(&m_hotspots[i], sizeof(RECT));
    for (int i = 0; i < 6; i++)
        ar >> m_functionHotspot[i];
    // ORIGINAL QUIRK: Object::Serialize refuses every schema but 2, so this test is always true
    if (m_value1e0 == 2) {
        for (int i = 0; i < 6; i++)
            ar >> m_functionMessage[i];
        for (int i = 0; i < 6; i++)
            ar >> m_functionFlags[i];
    }
}

// Field defaults: family 3 (compound objects), no parts, no hotspots, and the six functions unused but preset
// to messages 0, 1, 2 for creatures (functions 0 .. 2) and 0, 1, 2 for the pointer (functions 3 .. 5).
// 0x0043e590
void CompoundObject::Init()
{
    m_classifier.Assign(CClassifier(3, 0, 0, 0));
    for (int i = 0; i < 10; i++)
        m_parts[i].entity = NULL;
    m_partCount = 0;
    for (int i = 0; i < 6; i++)
        // left -1 marks an unused hotspot
        m_hotspots[i].left = -1;
    for (int i = 0; i < 6; i++)
        m_functionHotspot[i] = -1;
    for (int i = 0; i < 6; i++) {
        m_functionMessage[i] = i % 3;
        m_functionFlags[i] = i < 3 ? 1 : 2;
    }
}

// Moves every part by (dx, dy) (no walls, no redraw).
// 0x0043edc0
void CompoundObject::Slot6c(int dx, int dy)
{
    int count = m_partCount > 10 ? 10 : m_partCount;
    int i = 0;
    if (0 < count) {
        CompoundPart* p = m_parts;
        do {
            Entity* part = p->entity;
            if (part != NULL) {
                part->SetPosition(part->m_field10 + dx, part->m_field14 + dy);
            }
            i++;
            p++;
        } while (i < count);
    }
}

// Places every part at (x, y) plus its offset (no redraw).
// 0x0043ee10
void CompoundObject::Slot70(int x, int y)
{
    int count = m_partCount > 10 ? 10 : m_partCount;
    int i = 0;
    if (0 < count) {
        do {
            if (m_parts[i].entity != NULL) {
                m_parts[i].entity->SetPosition(m_parts[i].x + x, m_parts[i].y + y);
            }
            i++;
        } while (i < count);
    }
}

// The object's rectangle: part 0's (empty without parts).
// 0x0043f340
void CompoundObject::GetBound(RECT* rect)
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) {
        SetRectEmpty(rect);
        return;
    }
    m_parts[0].entity->GetBound(rect);
}

// Drawing plane: part 0's. Without parts 0x80000000, a negative value that ranks below everything.
// 0x0043f370
int CompoundObject::Slot94()
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) {
        return 0x80000000;
    }
    return m_parts[0].entity->m_field0c & 0xffff;
}

// The object's x: part 0's left edge (0 without parts).
// 0x0043e6c0
int CompoundObject::Slota0()
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) {
        return 0;
    }
    return m_parts[0].entity->m_field10;
}

// The object's y: part 0's top edge (0 without parts).
// 0x0043e6e0
int CompoundObject::Slota4()
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) {
        return 0;
    }
    return m_parts[0].entity->m_field14;
}

// Width of part 0's current frame (0 without parts).
// 0x0043e700
int CompoundObject::Slota8()
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) {
        return 0;
    }
    Entity* part = m_parts[0].entity;
    CGallery* gallery = part->m_owner;
    if (gallery == NULL || gallery->m_size <= 0) {
        return 0;
    }
    int frame = part->m_flag8 < gallery->m_size ? part->m_flag8 : gallery->m_size - 1;
    return gallery->m_images[frame].m_dim10;
}

// Height of part 0's current frame (0 without parts).
// 0x0043e740
int CompoundObject::Slotac()
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) {
        return 0;
    }
    Entity* part = m_parts[0].entity;
    CGallery* gallery = part->m_owner;
    if (gallery == NULL || gallery->m_size <= 0) {
        return 0;
    }
    int frame = part->m_flag8 < gallery->m_size ? part->m_flag8 : gallery->m_size - 1;
    return gallery->m_images[frame].m_dim12;
}

// Starts an animation on part `a` (the ANIM command); without parts just skips the "[...] " text.
// 0x0043f580
const char* CompoundObject::Slotc0(const char* text, int a)
{
    if (text == NULL) {
        return NULL;
    }
    // FIXED (was ORIGINAL BUG): range-check `a` against 0..9 and verify m_parts[a].entity != NULL
    // in Slotc0 .. Slotd4.
    if (a >= 0 && a < 10 && m_parts[a].entity != NULL) {
        return m_parts[a].entity->SetAnimation(text);
    }
    if (text[0] == '\0') {
        return text;
    }
    while (text[1] != '\0' && text[1] != ']') {
        text++;
    }
    if (text[1] == ']') {
        return text[2] != '\0' ? text + 3 : text + 2;
    }
    return text + 1;
}

// Whether part `a`'s animation has finished (FALSE without parts).
// 0x0043f5c0
BOOL CompoundObject::Slotc4(int a)
{
    if (a < 0 || a >= 10 || m_parts[a].entity == NULL) {
        return FALSE;
    }
    return m_parts[a].entity->IsAnimationDone();
}

// Shows a fixed frame on part `a` (the POSE command) and redraws.
// 0x0043f5f0
BOOL CompoundObject::Slotc8(int frame, int a)
{
    if (a >= 0 && a < 10 && m_parts[a].entity != NULL) {
        m_parts[a].entity->SetFrameAndDirty((char)frame);
    }
    return TRUE;
}

// The pose part `a` shows (frame minus base).
// 0x0043f620
BOOL CompoundObject::Slotcc(int a)
{
    // FIXED (was ORIGINAL BUG): check `a` range and m_parts[a].entity != NULL before dereferencing.
    if (a < 0 || a >= 10 || m_parts[a].entity == NULL) {
        return 0;
    }
    Entity* part = m_parts[a].entity;
    return (int)part->m_flag8 - (int)part->m_flag9;
}

// Preloads the frames an animation string names, for part `a`.
// 0x0043f640
const char* CompoundObject::Slotd0(const char* text, int a)
{
    if (text == NULL) {
        return NULL;
    }
    if (a >= 0 && a < 10 && m_parts[a].entity != NULL) {
        return m_parts[a].entity->LoadFrames(text);
    }
    if (text[0] == '\0') {
        return text;
    }
    while (text[1] != '\0' && text[1] != ']') {
        text++;
    }
    if (text[1] == ']') {
        return text[2] != '\0' ? text + 3 : text + 2;
    }
    return text + 1;
}

// Sets part `a`'s frame base.
// 0x0043f680
void CompoundObject::Slotd4(int base, int a)
{
    if (a >= 0 && a < 10 && m_parts[a].entity != NULL) {
        m_parts[a].entity->SetFrameBase((BYTE)base);
    }
}

// The per-tick update: sound and movement (Object::UpdateSound), the script timer (event 9 every m_value1d8
// ticks), then the next animation frame of every part.
// 0x0043f2c0
void CompoundObject::UpdateSound()
{
    Object::UpdateSound();
    if (m_value1d8 > 0 && --m_value1dc < 1) {
        SendEvent(9, this, FALSE, 0, 0);
        m_value1dc = m_value1d8;
    }
    int count = m_partCount > 10 ? 10 : m_partCount;
    int i = 0;
    if (0 < count) {
        do {
            if (m_parts[i].entity != NULL) {
                m_parts[i].entity->StepAnimationAndDirty();
            }
            i++;
        } while (i < count);
    }
}

// Activate 1 (message 0). Already in state 1: a creature gets stimulus 0. A creature may only activate it if
// one of the functions for message 0 is open to creatures. Otherwise the object goes to state 1 and runs its
// activate-1 script; if there is no script, the state goes back and the sender gets stimulus 0.
// 0x0043f060
void CompoundObject::Handle14(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) return;
    BYTE state = m_value34;
    if (state == 1) {
        if (HIBYTE(from->m_classifier.m_ids) == 4) ApplyStimulus(this, from, 0);
        return;
    }
    // LOGIC NOTE: only creatures are checked against the functions; the pointer and other objects are always
    // allowed, even without a function open to the pointer (flag 2)
    if (HIBYTE(from->m_classifier.m_ids) == 4) {
        int i;
        for (i = 0; i < 6; i++) {
            if (m_functionHotspot[i] != -1 && m_functionMessage[i] == 0 && (m_functionFlags[i] & 1) != 0) break;
        }
        if (i == 6) {
            ApplyStimulus(this, from, 0);
            return;
        }
    }
    m_value34 = 1;
    if (!SendEvent(1, from, FALSE, m[3], m[4])) {
        m_value34 = state;
        ApplyStimulus(this, from, 0);
    }
}

// Activate 2 (message 1): as Handle14, state 2, event 2.
// 0x0043f130
void CompoundObject::Handle18(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) {
        return;
    }
    BYTE state = m_value34;
    if (state == 2) {
        if (HIBYTE(from->m_classifier.m_ids) == 4) {
            ApplyStimulus(this, from, 0);
        }
        return;
    }
    if (HIBYTE(from->m_classifier.m_ids) == 4) {
        int i;
        for (i = 0; i < 6; i++) {
            if (m_functionHotspot[i] != -1 && m_functionMessage[i] == 1 && (m_functionFlags[i] & 1) != 0) {
                break;
            }
        }
        if (i == 6) {
            ApplyStimulus(this, from, 0);
            return;
        }
    }
    m_value34 = 2;
    if (!SendEvent(2, from, FALSE, m[3], m[4])) {
        m_value34 = state;
        ApplyStimulus(this, from, 0);
    }
}

// Deactivate (message 2): as Handle14, state 0, event 0.
// 0x0043f200
void CompoundObject::Handle1c(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL)
        return;
    BYTE state = m_value34;
    if (state == 0) {
        if (HIBYTE(from->m_classifier.m_ids) == 4)
            ApplyStimulus(this, from, 0);
        return;
    }
    if (HIBYTE(from->m_classifier.m_ids) == 4) {
        int i;
        for (i = 0; i < 6; i++) {
            if (m_functionHotspot[i] != -1 && m_functionMessage[i] == 2 && (m_functionFlags[i] & 1) != 0)
                break;
        }
        if (i == 6) {
            ApplyStimulus(this, from, 0);
            return;
        }
    }
    m_value34 = 0;
    if (!SendEvent(0, from, FALSE, m[3], m[4])) {
        m_value34 = state;
        ApplyStimulus(this, from, 0);
    }
}

// The physics step, as SimpleObject::Slot68 but moving every part (Slot6c).
// 0x0043eb40
void CompoundObject::Slot68(int dx, int dy)
{
    int originalDx = dx;
    int originalDy = dy;
    BOOL wall;
    CPoint position = GetPosition();
    BOOL blockedX = TestMoveX(&dx, position.x, position.y, 3, &wall);
    Slot6c(dx, 0);
    BOOL bounceX = FALSE;
    if (blockedX)
        UpdateLimits();
    else if (dx != originalDx)
        bounceX = TRUE;
    position = GetPosition();
    BOOL blockedY = TestMoveY(&dy, position.x, position.y, 3, &wall);
    Slot6c(0, dy);
    BOOL bounceY = FALSE;
    if (blockedY)
        UpdateLimits();
    else if (dy != originalDy)
        bounceY = TRUE;
    if (blockedX)
        AddToUpdateList();
    if (bounceX) {
        if (m_velocity.x > 0)
            m_value20c = 1;
        else
            m_value20c = 0;
        SendEvent(6, this, FALSE, m_value20c, 0);
        int elasticity = m_value204;
        int vx = m_velocity.x;
        int rebound = elasticity * vx / 100;
        // FIXED (was ORIGINAL BUG): match the sign of vx (using -1 for negative speed, as in SimpleObject).
        if (vx != 0 && rebound == 0) {
            if (elasticity != 0)
                rebound = (vx < 0) ? -1 : 1;
        }
        m_velocity.x = rebound - vx;
    }
    if (bounceY) {
        if (m_velocity.y > 0)
            m_value20c = 3;
        else
            m_value20c = 2;
        SendEvent(6, this, FALSE, m_value20c, 0);
        int elasticity = m_value204;
        int vx = m_velocity.x;
        int friction = elasticity / 5 * vx / 100;
        int rebound = m_velocity.y * elasticity / 100;
        // FIXED (was ORIGINAL BUG): preserve signs of vx and m_velocity.y for minimum friction and vertical rebound.
        if (vx != 0 && friction == 0 && elasticity != 0)
            friction = (vx < 0) ? -1 : 1;
        if (m_velocity.y != 0 && rebound == 0 && elasticity != 0)
            rebound = (m_velocity.y < 0) ? -1 : 1;
        int vy = rebound - m_velocity.y;
        m_velocity.y = vy;
        if (m_flags & 0x80) {
            m_velocity.x = vx - friction;
            int rest = m_value1f8 - m_value1f8 * elasticity / 100;
            // FIXED (was ORIGINAL BUG): only bring the object to rest on a floor hit (m_value20c == 3),
            // matching SimpleObject so ceiling bumps do not leave it stuck on the ceiling.
            if (m_value20c == 3 && vy <= rest) {
                if (-rest <= vy) {
                    RemoveFromUpdateList();
                    m_velocity.x = 0;
                    m_velocity.y = 0;
                }
            }
        }
    }
}

// Moves the object by (dx, dy) with walls and bounce, and redraws the area part 0 covered before and after
// (grown by 32 pixels so the other parts are probably included).
// 0x0043ee60
void CompoundObject::Slot74(int dx, int dy)
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) return;
    RECT before;
    m_parts[0].entity->GetBound(&before);
    Slot68(dx, dy);
    RECT after;
    m_parts[0].entity->GetBound(&after);
    if (g_mainView != NULL && g_mainView->m_camera != NULL) {
        RECT dirty = UnionWorldRect(&after, &before);
        InflateWorldRect(&dirty);
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// Moves the object to (x, y) and redraws the old and new areas of part 0 (each grown by 32 pixels).
// 0x0043ef20
void CompoundObject::Slot78(int x, int y)
{
    if (m_partCount == 0 || m_parts[0].entity == NULL) {
        return;
    }
    RECT before;
    m_parts[0].entity->GetBound(&before);
    Slot70(x, y);
    RECT after;
    m_parts[0].entity->GetBound(&after);
    if (g_mainView != NULL && g_mainView->m_camera != NULL) {
        InflateWorldRect(&before);
        RECT dirty = before;
        g_mainView->m_camera->AddDirtyRect(&dirty);
        InflateWorldRect(&after);
        dirty = after;
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// Which message a pointer click at world point (x, y) means: the first function open to the pointer whose
// hotspot (relative to part 0) contains the point; -1 when none.
// 0x0043f390
int CompoundObject::Slot98(int x, int y)
{
    if (m_partCount != 0 && m_parts[0].entity != NULL) {
        x -= m_parts[0].entity->m_field10;
        WrapX(&x);
        int dy = y - m_parts[0].entity->m_field14;
        for (int i = 0; i < 6; i++) {
            int hs = m_functionHotspot[i];
            if (hs >= 0 && hs < 6 && (m_functionFlags[i] & 2) != 0) {
                POINT point;
                point.x = x;
                point.y = dy;
                if (PtInWorldRect(&m_hotspots[hs], &point)) {
                    return m_functionMessage[i];
                }
            }
        }
    }
    return -1;
}

// Where a creature should go to send `message`: the middle of the hotspot of a creature function for that
// message (or of part 0's frame when that hotspot is unset), in world coordinates; (0, 0) when none.
// 0x0043f440
void CompoundObject::Slot9c(int* x, int* y, int message)
{
    if (x == NULL || y == NULL) {
        return;
    }
    *x = 0;
    *y = 0;
    if (m_partCount != 0 && m_parts[0].entity != NULL) {
        for (int i = 0; i < 6; i++) {
            if (m_functionMessage[i] == message && (m_functionFlags[i] & 1) != 0) {
                int left, top, right, bottom;
                // FIXED (was ORIGINAL BUG): look up the hotspot by the matching function index `i` (not `message`)
                // and validate its range against 0..5.
                int hs = m_functionHotspot[i];
                if (hs < 0 || hs >= 6) {
                    Entity* part = m_parts[0].entity;
                    left = 0;
                    top = 0;
                    if (part->m_owner != NULL && part->m_owner->m_size > 0) {
                        int frame = part->m_flag8;
                        if (part->m_owner->m_size <= frame) {
                            frame = part->m_owner->m_size - 1;
                        }
                        right = part->m_owner->m_images[frame].m_dim10;
                        bottom = part->m_owner->m_images[frame].m_dim12;
                    } else {
                        right = 0;
                        bottom = 0;
                    }
                } else {
                    RECT* hotspot = &m_hotspots[hs];
                    left = hotspot->left;
                    top = hotspot->top;
                    right = hotspot->right;
                    bottom = hotspot->bottom;
                }
                *x = (right - left) / 2 + m_parts[0].entity->m_field10 + left;
                WrapX(x);
                *y = (bottom - top) / 2 + m_parts[0].entity->m_field14 + top;
            }
        }
    }
}

// Queues part 0's rectangle for redrawing.
// 0x0043f000 (installed by hand): part 0's bound is redrawn (with parts)
void CompoundObject::Redraw()
{
    if (m_partCount != 0 && m_parts[0].entity != NULL && g_mainView != NULL && g_mainView->m_camera != NULL) {
        RECT bound;
        m_parts[0].entity->GetBound(&bound);
        RECT dirty = bound;
        g_mainView->m_camera->AddDirtyRect(&dirty);
    }
}

// The PART script command: creates sprite `part` at offset (x, y) from part 0, on the given plane and frame.
// 0x0043ea90
void CompoundObject::SetPart(int part, int x, int y, BYTE frame, DWORD plane)
{
    // FIXED (was ORIGINAL BUG): range-check `part` against 0..9 and delete any existing sprite in that slot
    // so it is unregistered from g_entities and not leaked.
    if (part < 0 || part >= 10) {
        return;
    }
    if (m_parts[part].entity != NULL) {
        delete m_parts[part].entity;
        m_parts[part].entity = NULL;
    }
    m_parts[part].x = x;
    m_parts[part].y = y;
    // the sprite starts at the world-size corner (off the world) until the object is placed
    m_parts[part].entity = new Entity(plane, g_defaultEntityField10, g_defaultEntityField14, m_gallery, frame);
    if (m_partCount < part + 1) {
        m_partCount = part + 1;
    }
}
