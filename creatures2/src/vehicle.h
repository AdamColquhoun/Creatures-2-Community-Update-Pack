// Vehicle: an object that moves under its own power and carries other objects with it.
//
// A vehicle is a CompoundObject (an object made of several sprite parts) that a script can set moving
// with a velocity. Anything standing on it, and any creature riding in it, moves along with it. The
// objects it carries are those whose m_value2c points at the vehicle. CAOS scripts create vehicles
// for moving machinery in the world; Lift (lift.h) builds on it to make a lift that stops at floors.
//
// Related files: vehicle.cpp (the members), compound_object.h (the base class), lift.h (the derived
// lift), creature.h (riders), object.h (the message and event numbers).
//
// Technical notes: Creatures2.exe class Vehicle. The velocity is held in 1/256 pixels per tick. The
// DECLARE_SERIAL members are written out by hand.
#pragma once
#include "compound_object.h"

// A self-propelled compound object that carries what is on it (see the file header).
class Vehicle : public CompoundObject {  // vtable 0x00465138, CRuntimeClass 0x00472840, size 0x350
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004377e0
    static const CRuntimeClass classVehicle;          // 0x00472840 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // CompoundObject::GetRuntimeClass, 0x00437a10)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004378c0

    int m_speedX;             // +0x32c  the velocity in 1/256 pixels per tick
    int m_speedY;             // +0x330
    int m_posX;               // +0x334  the position in 1/256 pixels (part 0's x << 8)
    int m_posY;               // +0x338
    RECT m_area;              // +0x33c  the carrying area relative to part 0 (Object::GetCompoundBound)
    int m_bumps;              // +0x34c  the sides last bumped: 1 left, 2 right, 4 top, 8 bottom

    Vehicle();                                        // 0x0043f700 CompoundObject(), Init
    Vehicle(CGallery* gallery);                       // 0x0043f740 CompoundObject(gallery), Init
    virtual ~Vehicle();                               // vtable +0x04 (scalar deleting 0x0043f720), body 0x0043f760 (empty)
    // Saves or loads the vehicle.
    // vtable +0x08, 0x00438dc0 CompoundObject::Serialize, then the speed, the position, m_area (Write / Read, 16 bytes) and
    // m_bumps
    virtual void Serialize(CArchive& ar);
    void Init();                                      // 0x0043f6b0 the fields 0, m_flags bit 8 (a carrier)
    // Activate 1 / activate 2 (messages 0 / 1): start the vehicle, which runs its "activate" script (event 1 / 2).
    // 0x0043fb50 / 0x0043fbe0 start (state 1 / 2, message 0 / 1, event 1 / 2): not yet in the state and either not a creature
    // or a creature allowed by a function for the message (a hotspot, flag 1): the state, SyncPosition and the event
    // (SendEvent(event, from, FALSE, message[3], message[4])); otherwise the sender gets ApplyStimulus(this, from, 0)
    virtual void Handle14(void* message);
    virtual void Handle18(void* message);
    // Deactivate (message 2): stop the vehicle.
    // 0x0043fc70 stop (message 2): not stopped and allowed the same way: Stop; otherwise ApplyStimulus
    virtual void Handle1c(void* message);
    virtual void Drop();                              // +0x40 0x0043f770 SyncPosition, then Object::Drop
    // Moves the vehicle by an offset and takes its passengers with it.
    // 0x0043fd20 CompoundObject::Slot6c, then every live object it carries (m_value2c) moves by the same (Slot6c) and
    // UpdateLimits
    virtual void Slot6c(int dx, int dy);
    // Places the vehicle at a new position and moves its passengers by the same amount.
    // 0x0043fdf0 every live object it carries moves with it (a creature (family 4) from its m_posX / m_posY, else from its
    // Slota0 / Slota4, by the difference to the vehicle's Slota0 / Slota4), then CompoundObject::Slot70
    virtual void Slot70(int x, int y);
    // The per-tick update: runs the timer script, animates the parts and drives the vehicle along.
    // +0xd8 0x0043f940 the tick: Object::UpdateSound, the script timer (event 9), and the parts animate (StepAnimationAndDirty)
    // while it stands; moving: the parts step (StepAnimation), the position advances by the speed (x wrapped); a move
    // within the walls of the limits (m_flags bit 0x40: m_value1c / m_value20 / m_value24 / m_value28 with Slota8 / Slotac)
    // that bumps a new side stops it (speed 0, SyncPosition, event 6); else the parts move by the difference (Slot74)
    virtual void UpdateSound();
    // Resets the fine (1/256 pixel) position from the whole-pixel position of part 0.
    void SyncPosition();                              // 0x0043f790 m_posX / m_posY = Slota0() << 8 / Slota4() << 8
    // Halts the vehicle and, if it was running, fires its "deactivate" script.
    // 0x0043fce0 the speed 0, SyncPosition; a started vehicle (m_value34) stops: m_value34 = 0, event 0, the parts redraw
    // (CompoundObject::Redraw)
    void Stop();
    // Asks every creature standing in the carrying area to climb aboard.
    // 0x0043f870 every creature of g_creatures it does not carry whose GetBound overlaps its GetCompoundBound gets message 4
    // (PostObjectMessage(this, creature, 4, 0, 0, 0))
    void PickUpCreatures();
    // Asks every creature on board to get off.
    // 0x0043f8f0 every creature it carries gets message 5 (PostObjectMessage(this, creature, 5, param, 0, 0))
    void DropCreatures(int param);
};
VALIDATE_OFFSET(Vehicle, m_speedX, 0x32c);
VALIDATE_OFFSET(Vehicle, m_area, 0x33c);
VALIDATE_OFFSET(Vehicle, m_bumps, 0x34c);
VALIDATE_SIZE(Vehicle, 0x350);
