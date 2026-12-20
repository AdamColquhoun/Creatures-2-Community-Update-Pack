// SimpleObject: an ordinary object drawn by one Entity sprite (m_part), such as a toy, a ball or a piece of food;
// the pointer (hand) derives from it. It keeps a per-state table of activate messages (m_bytes220) and two
// per-frame point tables: where the object is held (m_outlineA) and where it carries things (m_outlineB).
// Members are in src/simple_object.cpp; the DECLARE_SERIAL members are written out. Related: src/object.h (the
// base), src/entity.h (the sprite), src/compound_object.h (the multi-sprite version).
#pragma once
#include "object.h"
#include "entity.h"
#include "room.h"

// A one-sprite world object that scripts can activate, and that the hand, creatures and vehicles can carry.
class SimpleObject : public Object {  // vtable 0x00464b38, CRuntimeClass 0x004727b0, size 0x24c
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00437420
    static const CRuntimeClass classSimpleObject;     // 0x004727b0 (schema 0x80000002; its _GetBaseClass, 0x004377b0,
                                                      // returns RUNTIME_CLASS(Object))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00437710

    Entity* m_part;           // +0x218  the sprite
    DWORD m_plane;            // +0x21c  the plane (also the part's m_field0c)
    // +0x220 per m_value34 (Slot98: signed): [0 .. 2] the message a pointer-tool click means in that state (0xff: none);
    // [3] the bits that let creatures send each activate message (Handle14 ..). Init: 0xff, 0xff, 0xff, 0
    BYTE m_bytes220[4];
    CPointArray m_outlineA;   // +0x224  per frame + 1: the point the object is held by (entry 0 the default; BuildOutline)
    CPointArray m_outlineB;   // +0x238  per frame + 1: the point where it carries another object (entry 0 the default)

    SimpleObject();                                   // 0x0043b340 Object(), Init(0), UpdateLimits
    // 0x0043b470 Object(gallery), a fresh handle in g_objects (g_nextHandle onwards, skipping used ones, wrapping 0x80000000
    // to 1), Init(the gallery's m_size), the classifier, m_part = new Entity(plane, x, y, m_gallery, 0), the flags (a byte),
    // m_plane and the four bytes of m_bytes220
    SimpleObject(CGallery* gallery, int x, int y, DWORD plane, BYTE flags, CClassifier classifier, BYTE b0, BYTE b1, BYTE b2,
                 BYTE b3);
    // vtable +0x04 (scalar deleting 0x0043b450), body 0x0043b670: deletes m_part, takes the handle out of g_objects (RemoveKey,
    // then m_handle = 0); the outline arrays free their data, then ~Object
    virtual ~SimpleObject();
    // vtable +0x08, 0x00438370 Object::Serialize, then m_part (WriteObject / operator>>), m_plane and the four m_bytes220;
    // storing writes both outline arrays; loading reads them only for schema 2 (m_value1e0), else BuildOutline(the gallery's
    // m_size), and a pointer-carried object (m_value14 1) is attached to the pointer again
    virtual void Serialize(CArchive& ar);
    void Init(int outline);                           // 0x0043afd0 no part, family 2, the plane table, BuildOutline(outline)
    // 0x0043b060 both outline arrays emptied (RemoveAll, B first); a non-zero count then adds one g_invalidPoint to each and
    // one more per 0 .. count - 1 (Add, B before A)
    void BuildOutline(int count);
    virtual void Drop();                              // +0x40 0x0043b7a0 m_value14 = 0 when the int at g_app +0xc8 is 0, then Object::Drop
    virtual void Forget(Object* object);              // +0x58 0x0043b3e0 Object::Forget
    virtual int Slot98(int a, int b);                 // 0x0043c3a0 (signed) m_bytes220[m_value34]; 0x7fffffff while m_value214 counts down
    virtual BOOL Slotc4(int a);                       // 0x0043cf90 m_part->IsAnimationDone()
    virtual BOOL Slotcc(int a);                       // 0x0043d020 the part's frame minus its base
    virtual const char* Slotd0(const char* text, int a);  // 0x0043d040 m_part->LoadFrames(text)
    virtual void Slotd4(int a, int b);                // 0x0043d060 m_part->SetFrameBase(a)
    virtual void SetPlane(DWORD plane);               // +0xf4 0x0043b3f0 m_plane and the part's plane
    // Folded with Scenery's (the same code: both keep their sprite in m_part at +0x218), so their addresses are Scenery's:
    // +0x70 0x0043aee0, +0x90 0x0043c3d0, +0x94 0x0043c400, +0xa0 0x0043ad50, +0xa4 0x0043b410, +0xa8 0x0043ad60, +0xac 0x0043b420
    virtual void Slot70(int x, int y);                // m_part->SetPosition
    virtual void GetBound(RECT* rect);                // the part's bound (empty without a part)
    virtual int Slot94();                             // the part's plane (low word)
    virtual int Slota0();                             // the part's x
    virtual int Slota4();                             // the part's y
    virtual int Slota8();                             // the frame's width
    virtual int Slotac();                             // the frame's height
    // The activate handlers: a sender found by the handle at the message's start sets m_value34 to the state and fires
    // the event (SendEvent(event, from, FALSE, message[3], message[4])) unless it is already in that state or is a
    // creature (family 4) without the permission bit in m_bytes220[3]; otherwise the sender gets ApplyStimulus(this, from, 0)
    virtual void Handle14(void* message);             // 0x0043bd20 state 1, bit 0x01, event 1
    virtual void Handle18(void* message);             // 0x0043bd90 state 2, bit 0x02, event 2
    virtual void Handle1c(void* message);             // 0x0043be00 state 0, bit 0x04, event 0
    virtual void Handle28(void* message);             // 0x0043be60 state 3, bit 0x08, event 3
    virtual void Handle3c(void* message);             // 0x0043c340 state 4, bit 0x40, event 12
    // 0x0043c250 a carried object (m_value14 1) dropped where there is a room: no room type (m_value568 0): m_value214 = 5,
    // g_object480030 = this, the pointer's 'lcxe' sound; else m_value214 = 0, Slot5c(from), g_object4805b8 = NULL,
    // PostObjectMessage(this, g_pointer, 4, 0, 0, 0). Held (m_value14 4) by the sender in such a room: Slot5c(from)
    virtual void Handle24(void* message);
    // 0x0043bed0 the pickup: a sender found by the handle at the message's start takes the object. The pointer (with m_flags
    // bit 2) only when no live object other than the pointer is carried by the pointer (m_value14 1): m_velocity.y = 0,
    // AttachToPointer, PostObjectMessage(this, g_pointer, 5, 0, 0, 0), event 4, g_object4805b8 = this. Otherwise a creature
    // (family 4; without m_flags bit 1 it gets ApplyStimulus(this, from, 0)) or a vehicle (family 2, m_flags bit 1): a
    // pointer-carried object first posts g_pointer message 4, every live object held (m_value14 4) by the sender other than
    // this one is posted message 5 by the sender, then m_value14 = 4, RemoveFromUpdateList, the velocity's y (a vehicle: both)
    // is zeroed, m_value2c = the sender (a vehicle: the part takes its Slot94 plane) and event 4
    // (SendEvent(4, from, FALSE, message[3], message[4]))
    virtual void Handle20(void* message);
    virtual void Slot5c(Object* object);              // 0x0043c640 (not reconstructed yet)
    // 0x0043cf20 m_part->SetAnimation(text) (two unused CClassifier temporaries, (2, 1, 1, 0) and (2, 1, 2, 0), come first)
    virtual const char* Slotc0(const char* text, int a);
    virtual BOOL Slotc8(int a, int b);                // 0x0043cfa0 the same temporaries, m_part->SetFrameAndDirty((char)a), TRUE
    // 0x0043ba70 / 0x0043bb90: Slot70 / Slot68 (move to / by), then the old and new bound are redrawn: their
    // UnionWorldRect(new, old) when they overlap (WorldRectsOverlap(old, new)), else each one
    virtual void Slot78(int x, int y);
    virtual void Slot74(int dx, int dy);
    // +0x68 0x0043b7c0 the move with bounce: TestMoveX / TestMoveY (flags 3) from GetPosition, the part moves by the allowed
    // delta; an axis that crossed the room edge freely calls UpdateLimits (an x crossing also AddToUpdateList); a cut
    // delta (stopped by a wall) bounces that axis: event 6 with
    // m_value20c = 0 / 1 (x, by the velocity's sign) or 2 / 3 (y), the velocity reflected and reduced by m_value204 percent
    // (at least 1); a y bounce also slows x by m_value204 / 5 percent and, falling (m_flags 0x80) to rest (|vy| within
    // m_value1f8 less m_value204 percent, side 3), leaves the update list with no velocity
    virtual void Slot68(int dx, int dy);
    virtual void Slot9c(int* x, int* y, int c);       // 0x0043c9b0 the middle of the frame (x wrapped by WrapX)
    // +0xd8 0x0043bc90 the tick: Object::UpdateSound, follow the carrier (m_value14 1: the pointer; 4: a creature (family 4)
    // or a vehicle (family 2) in m_value2c), m_part->StepAnimationAndDirty, then the script timer: when m_value1d8 > 0,
    // m_value1dc counts down and at 0 fires event 9 (SendEvent(9, this, FALSE, 0, 0)) and restarts from m_value1d8
    virtual void UpdateSound();
    // 0x0043c410 carried by the pointer: ActivateUnderPointer when g_mainView->m_valuef0 is set, the part's bound (unused), the
    // pointer position, StepAnimation; the pointer itself moves there (Slot70), anything else moves the pointer, then FollowVehicle
    void FollowPointer();
    // 0x0043ca40 carried by a creature: the part goes to its GetCarryPoint minus the frame's hold point (m_outlineA[frame + 1],
    // else [0], else the bound's middle top + 2; g_invalidPoint marks a missing one), takes its plane, is kept inside the
    // creature's compound object when the creature is on one (m_value14 3), then the old and new bound are redrawn
    void FollowCreature();
    // 0x0043cc90 carried by a vehicle (a SimpleObject): the same with the vehicle's m_outlineB point (else the middle of its
    // bound); when the vehicle is on a compound object the clamp reads a RECT the original never fills (stack garbage)
    void FollowVehicle();
    // 0x0043c4a0 by g_mainView->m_valuef0, which it clears: bit 4 (the pointer) picks up FindPickable (g_object4805b0, UpdateLimits);
    // bit 2: anything but the pointer posts itself message 5, the pointer posts message 4 to FindObjectUnder(2, 2); bit 1 (the
    // pointer tool, classifier 2 1 1): the object under the tip (FindObjectUnder(4, 4)) gives the message for the tip point
    // (Slot98; -1: none), which is posted to it and fired as a tool event (g_pointer's FireToolEvent)
    void ActivateUnderPointer();
    // 0x0043c5f0 RemoveFromUpdateList, m_value14 = 1, m_value2c = g_pointer, the part's plane 9999, then Slot78 to the
    // pointer position (g_mainView->GetPointerPosition)
    void AttachToPointer();
    // 0x0043d6a0 (a pointer tool member: the tip is the part's position plus the ints at +0x250 / +0x254) the first live
    // object of g_objects other than this one, then the first of g_handleObjects, whose GetBound contains the tip
    // (PtInWorldRect); NULL when none
    Object* FindPickable();
    // 0x0043d570 (a pointer tool member) the tool event for the message (0 / 1 / 2 / 4 / 5 / 10 / 11: events 50 / 51 / 52 /
    // 54 / 53 / 55 / 56, else 50): the target's script for it (FireScript(this, this, target's classifier with the event));
    // when that one does not run, this object's own
    void FireToolEvent(Object* target, int message);
};
VALIDATE_OFFSET(SimpleObject, m_part, 0x218);
VALIDATE_OFFSET(SimpleObject, m_outlineA, 0x224);
VALIDATE_OFFSET(SimpleObject, m_outlineB, 0x238);
VALIDATE_SIZE(SimpleObject, 0x24c);
CArchive& __stdcall operator>>(CArchive& ar, SimpleObject*& pOb);  // 0x004374a0 ReadObject(RUNTIME_CLASS(SimpleObject)) 
