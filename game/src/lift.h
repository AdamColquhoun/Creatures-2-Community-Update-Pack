// Lift: a vehicle that travels between fixed floors and answers call buttons.
//
// A lift is a Vehicle (vehicle.h) that only moves vertically between up to eight floors. Each floor
// is registered by a CallButton (call_button.h) placed beside the lift shaft: the button's room
// floor becomes one of the lift's stops. Pressing a button queues a call; the lift serves the nearest
// queued call when it is idle, and switches the button's light off when it arrives. Creatures and the
// player can also send the lift up or down one floor directly.
//
// Related files: lift.cpp (the members), vehicle.h (the base class), call_button.h (the buttons),
// room.h and map_data.h (finding floors), macro.cpp (the CAOS command NEW: LIFT).
//
// Technical notes: Creatures2.exe class Lift. The DECLARE_SERIAL members are written out by hand.
#pragma once
#include "vehicle.h"

class CallButton;
// A lift between up to eight floors (see the file header).
class Lift : public Vehicle {  // vtable 0x00465230, CRuntimeClass 0x00472858, size 0x3a4
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00437860
    static const CRuntimeClass classLift;             // 0x00472858 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // Vehicle::GetRuntimeClass, 0x004378c0)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004378d0

    // Floors are numbered in the order their call buttons registered them, not by height.
    int m_floorY[8];            // +0x350  the y of each floor (the floor under its call button, less 1); -1 at first
    int m_floorCount;           // +0x370  the floors AddFloor has added
    int m_currentFloor;         // +0x374  the floor the lift is at (or goes to)
    int m_value378;             // +0x378  set: the floors are measured at the carrying area (m_area) instead of the bound
    CallButton* m_calls[8];     // +0x37c  the queued calls (AddCall)
    int m_callIndex;            // +0x39c  the call being served, -1 none
    BYTE m_wait;                // +0x3a0  ticks to wait at a floor before serving the next call

    Lift();                                           // 0x0043ff60 Vehicle(), Init
    Lift(CGallery* gallery);                          // 0x0043ffb0 Vehicle(gallery), Init
    // Saves or loads the lift's floors and call queue.
    // vtable +0x08, 0x00438fb0 Vehicle::Serialize, then m_floorCount, m_currentFloor, m_callIndex, m_wait (a byte), the 8
    // floors (each m_floorY, then the call: WriteObject / operator>>(CallButton*&)), and m_value378 (loaded for schema 2)
    virtual void Serialize(CArchive& ar);
    // Resets the lift and makes it the lift that new call buttons will belong to.
    // 0x0043ff10 g_newLift = this, m_flags bits 0x40 / 0x80 cleared, the fields 0, m_callIndex -1, no calls, floors -1
    void Init();
    // Activate 1 / activate 2: go up / down one floor (by floor number).
    // 0x004402f0 / 0x00440370 up / down a floor: stopped (m_value34 0), m_vars[0] 0 and a floor above / below: state 1,
    // m_currentFloor + 1 / - 1, SyncPosition and the event (SendEvent(1 / 2, from, FALSE, message[3], message[4]));
    // otherwise the sender gets ApplyStimulus(this, from, 0)
    virtual void Handle14(void* message);
    virtual void Handle18(void* message);
    // Deactivate: a lift cannot be stopped by a message; a creature that tries gets stimulus 0.
    // 0x004403e0 a creature sender (family 4) gets ApplyStimulus(this, from, 0)
    virtual void Handle1c(void* message);
    // Settles the lift on the floor of the room it is dropped in.
    // +0x40 0x00440090 put on the floor of the room at the centre of its bound (Slot78(left, room bottom - height)), then
    // Object::Drop
    virtual void Drop();
    // Removes the lift from the world, first unhooking its call buttons.
    // +0x4c 0x0043ffd0 every live call button (classifier 2 2) of this lift forgets it (m_lift 0), then Object::Kill
    virtual void Kill();
    // Drops any queued call referencing a killed CallButton (overrides Object::Forget at vtable +0x58).
    virtual void Forget(Object* object);
    // The per-tick update: detects arrival at the target floor, then does the ordinary vehicle movement.
    // +0xd8 0x004401c0 moving: arrived at the floor of m_currentFloor (the y in steps of the speed): placed on it (Slot78),
    // Stop, the call served is released (CallButton::Release) and dropped, a tick's wait; then Vehicle::UpdateSound
    virtual void UpdateSound();
    // A second per-tick hook: after a short pause at a floor, an idle lift serves the next queued call.
    // +0xdc 0x004402c0 waits (m_wait counts down), else stopped and m_vars[0] 0: ServeCalls
    virtual void Slotdc();
    // Registers a new floor for a call button at (x, y).
    // 0x00440110 a floor at the room bottom under (x, y) (GetFloorY - 1); the current floor when the lift is in that room;
    // returns its index
    int AddFloor(int x, int y);
    BOOL IsAtFloor(int floor);           // 0x00440550 stopped (m_value34 not 1 / 2) at that floor
    void AddCall(CallButton* button);    // 0x00440410 queues the call (8 slots; a full queue releases it)
    // Picks the nearest queued call and sets off towards its floor.
    // 0x00440440 the nearest call of the first 4 becomes m_callIndex and its floor m_currentFloor; the lift starts up
    // (Vehicle::Handle14) or down (Vehicle::Handle18) with a message from itself
    void ServeCalls();
};
VALIDATE_OFFSET(Lift, m_floorY, 0x350);
VALIDATE_OFFSET(Lift, m_value378, 0x378);
VALIDATE_OFFSET(Lift, m_calls, 0x37c);
VALIDATE_OFFSET(Lift, m_wait, 0x3a0);
extern Lift* g_newLift;  // 0x0047ff88 the lift initialised last (Lift::Init): new call buttons belong to it
CArchive& __stdcall operator>>(CArchive& ar, Lift*& pOb);  // 0x00437900 ReadObject(RUNTIME_CLASS(Lift))
