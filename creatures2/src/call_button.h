// CallButton: the button beside a lift shaft that calls the lift to its floor.
//
// A call button is a single-sprite object (SimpleObject) belonging to one Lift. When it is first placed
// it registers its floor with the lift (Lift::AddFloor). When a creature or the player presses it, it
// lights up (its activate script) and queues a call with the lift (Lift::AddCall); the lift switches it
// off again (Release) when it arrives.
//
// Related files: call_button.cpp (the members), lift.h (the lift), simple_object.h (the base class),
// macro.cpp (NEW: CBTN, CBRG, CBRX).
//
// Technical notes: Creatures2.exe class CallButton. The DECLARE_SERIAL members are written out by hand.
#pragma once
#include "simple_object.h"
#include "lift.h"

// A lift call button (see the file header).
class CallButton : public SimpleObject {  // vtable 0x00464d4c, CRuntimeClass 0x004727e0, size 0x254
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00437550
    static const CRuntimeClass classCallButton;       // 0x004727e0 (schema 0x80000002; its _GetBaseClass, 0x00437710,
                                                      // is folded with SimpleObject::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004375b0

    Lift* m_lift;             // +0x24c  the lift it calls (g_newLift when made)
    BYTE m_floor;             // +0x250  its floor on the lift, 0xff until the lift has added it

    CallButton();                                     // 0x0043d830 SimpleObject(), Init
    // Constructor used by NEW: CBTN: a family 2, genus 2 object attached to the most recently created lift.
    // 0x0043d880 SimpleObject(gallery, x, y, plane, 4, CClassifier(2, 2, 0, 0), 0, 0xff, 0xff, 1), Init, m_lift = g_newLift
    CallButton(CGallery* gallery, int x, int y, DWORD plane);
    virtual ~CallButton();                            // vtable +0x04 (scalar deleting 0x0043d850), body 0x0043d870 (empty)
    // Saves or loads the button with a reference to its lift and its floor number.
    // vtable +0x08, 0x004387a0 SimpleObject::Serialize, then m_lift (WriteObject / operator>>) and m_floor
    virtual void Serialize(CArchive& ar);
    void Init();                                      // 0x0043d820 m_floor = 0xff
    // The button is pressed (activate 1): light up and call the lift, unless it is already lit or the lift is here.
    // 0x0043d960 a pressed button (sender found by the message's handle): already lit (m_value34): ApplyStimulus(this, from,
    // 0); the lift already stopped at its floor: nothing; else SimpleObject::Handle14 and the call goes to the lift (AddCall)
    virtual void Handle14(void* message);
    virtual void Handle18(void* message);             // 0x0043d9d0 Handle14 (virtual): activate 2 acts like activate 1
    // When the button is placed, it registers its floor with the lift.
    // +0x40 0x0043d8e0 SetFloor(Slota0(), Slota4()) (Slota4 is called first), then Object::Drop
    virtual void Drop();
    // Registers the button's floor with its lift, measured at (x, y) (CAOS CBRG / CBRX also call this).
    // 0x0043d910 a negative x / y is taken from Slota0 / Slota4; an unknown floor (0xff) is added to the lift
    // (m_floor = AddFloor(x, y))
    void SetFloor(int x, int y);
    // Called by the lift on arrival: switch the light off.
    void Release();                                   // 0x0043d9e0 the light goes off: m_value34 = 0, SendEvent(0, this, FALSE, 0, 0)
};
VALIDATE_OFFSET(CallButton, m_lift, 0x24c);
VALIDATE_OFFSET(CallButton, m_floor, 0x250);
VALIDATE_SIZE(CallButton, 0x254);
CArchive& __stdcall operator>>(CArchive& ar, CallButton*& pOb);  // 0x004375e0 ReadObject(RUNTIME_CLASS(CallButton)) 
