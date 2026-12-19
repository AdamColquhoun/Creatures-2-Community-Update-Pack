// Compound object (Creatures2.exe): a world object built from up to 10 sprites (part 0 is the main one, the others sit
// at offsets from it), such as a lift or a vehicle. 6 hotspot rectangles and 6 functions tie a clickable area
// to an activate message (for creatures and / or the hand). Vehicle, Lift, Blackboard and CompoundBubble derive from it.
// Members are in src/compound_object.cpp; the DECLARE_SERIAL members are written out by hand.
#pragma once
#include "object.h"
#include "entity.h"

struct CompoundPart {     // 12 bytes
    Entity* entity;       // +0x00  NULL when unused
    int x;                // +0x04  the offset from part 0 (Slot70 places it there)
    int y;                // +0x08
};

class CompoundObject : public Object {  // vtable 0x00465040, CRuntimeClass 0x00472828, size 0x32c
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00437750
    static const CRuntimeClass classCompoundObject;   // 0x00472828 (schema 0x80000002; its _GetBaseClass, 0x004377b0,
                                                      // is folded with Object::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00437a10

    int m_partCount;                // +0x218
    CompoundPart m_parts[10];       // +0x21c
    RECT m_hotspots[6];             // +0x294  relative to part 0's position (left -1: unused)
    int m_functionHotspot[6];       // +0x2f4  the hotspot of each function (-1: none)
    int m_functionMessage[6];       // +0x30c  the activate message of each function (0, 1, 2, 0, 1, 2 at first)
    BYTE m_functionFlags[6];        // +0x324  1: creatures may use it, 2: the pointer may (1, 1, 1, 2, 2, 2 at first)
    BYTE m_padding32a[2];           // +0x32a  MSVC's tail padding, explicit so derived classes start at 0x32c on every ABI

    CompoundObject();                                 // 0x0043e670 Object(), Init
    // 0x0043e7a0 Object(gallery), a fresh handle in g_objects (as SimpleObject's), Init
    CompoundObject(CGallery* gallery);
    // vtable +0x04 (scalar deleting 0x0043e780), body 0x0043e960: no parts, each part deleted, the handle out of g_objects
    // (RemoveKey, then m_handle = 0), then ~Object
    virtual ~CompoundObject();
    // vtable +0x08, 0x00438ab0 Object::Serialize, then m_partCount, each part (WriteObject / operator>>, x, y), the six
    // hotspots (Write / Read, 16 bytes each), m_functionHotspot, m_functionMessage and m_functionFlags (the last two loaded
    // for schema 2 only)
    virtual void Serialize(CArchive& ar);
    // 0x0043e590 the classifier (3, 0, 0, 0), no parts, hotspots and functions unused, the default messages and flags
    void Init();
    // 0x0043ea90 (the "part" macro command) part `part` gets its offset (x, y) and a new Entity (plane, at the default
    // place, this object's gallery, frame); m_partCount grows to include it (the entity there before is not deleted)
    void SetPart(int part, int x, int y, BYTE frame, DWORD plane);
    // 0x0043f060 / 0x0043f130 / 0x0043f200 the activate handlers (state 1 / 2 / 0, message 0 / 1 / 2, event 1 / 2 / 0): the
    // sender found by the message's handle; already in the state: a creature gets ApplyStimulus(this, from, 0); a creature
    // without a function for the message open to creatures (a hotspot, flag 1): ApplyStimulus; else m_value34 = the state
    // and the event fires (SendEvent(event, from, FALSE, message[3], message[4])); no script ran: the old state comes back
    // and the sender gets ApplyStimulus
    virtual void Handle14(void* message);
    virtual void Handle18(void* message);
    virtual void Handle1c(void* message);
    // +0x68 0x0043eb40 the move with bounce (SimpleObject's, the parts moving by Slot6c): a zero rebound or friction becomes
    // +1 whatever the sign, and coming to rest (|vy| within m_value1f8 less m_value204 percent, falling) sets m_value20c 3
    virtual void Slot68(int dx, int dy);
    virtual void Slot6c(int dx, int dy);              // 0x0043edc0 every part moves by (dx, dy) (SetPosition)
    virtual void Slot70(int x, int y);                // 0x0043ee10 every part to (x, y) plus its offset
    // 0x0043ee60 / 0x0043ef20 Slot68 / Slot70 (move by / to), then part 0's old and new bound are redrawn (InflateWorldRect):
    // by: their union (UnionWorldRect(new, old)); to: each one
    virtual void Slot74(int dx, int dy);
    virtual void Slot78(int x, int y);
    virtual void GetBound(RECT* rect);                // +0x90 0x0043f340 part 0's bound (empty without parts)
    virtual int Slot94();                             // 0x0043f370 part 0's plane (low word); 0x80000000 without parts
    // 0x0043f390 the message of the first function open to the pointer (flag 2) whose hotspot contains (x, y) relative to
    // part 0 (x wrapped); -1 when none (or no parts)
    virtual int Slot98(int x, int y);
    // 0x0043f440 for every function of the message open to creatures: the middle of the hotspot m_functionHotspot[message]
    // (indexed by the message, as the original does; -1: part 0's frame) in world coordinates (x wrapped); (0, 0) when none
    virtual void Slot9c(int* x, int* y, int message);
    virtual int Slota0();                             // 0x0043e6c0 part 0's x (0 without parts)
    virtual int Slota4();                             // 0x0043e6e0 part 0's y
    virtual int Slota8();                             // 0x0043e700 part 0's frame width
    virtual int Slotac();                             // 0x0043e740 part 0's frame height
    // +0xc0 .. +0xd4: the script's animation commands for part a (Object's: SimpleObject has the same on m_part)
    virtual const char* Slotc0(const char* text, int a);  // 0x0043f580 SetAnimation (without parts: the text after ']')
    virtual BOOL Slotc4(int a);                       // 0x0043f5c0 IsAnimationDone (FALSE without parts)
    virtual BOOL Slotc8(int frame, int a);            // 0x0043f5f0 SetFrameAndDirty, TRUE
    virtual BOOL Slotcc(int a);                       // 0x0043f620 the frame minus the base
    virtual const char* Slotd0(const char* text, int a);  // 0x0043f640 LoadFrames (without parts: the text after ']')
    virtual void Slotd4(int base, int a);             // 0x0043f680 SetFrameBase
    // +0xd8 0x0043f2c0 the tick: Object::UpdateSound, the script timer (event 9 every m_value1d8 ticks), every part's
    // StepAnimationAndDirty
    virtual void UpdateSound();
    void Redraw();                                    // 0x0043f000 part 0's bound is redrawn (AddDirtyRect) when there are parts
};
VALIDATE_OFFSET(CompoundObject, m_partCount, 0x218);
VALIDATE_OFFSET(CompoundObject, m_parts, 0x21c);
VALIDATE_OFFSET(CompoundObject, m_hotspots, 0x294);
VALIDATE_OFFSET(CompoundObject, m_functionHotspot, 0x2f4);
VALIDATE_OFFSET(CompoundObject, m_functionMessage, 0x30c);
VALIDATE_OFFSET(CompoundObject, m_functionFlags, 0x324);
VALIDATE_SIZE(CompoundObject, 0x32c);
