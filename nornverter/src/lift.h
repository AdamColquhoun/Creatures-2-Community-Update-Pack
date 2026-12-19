// NornVerter.exe's copy of the Creatures2.exe lift: a Vehicle that runs between floors and serves the calls of its call buttons.
// Members are in src/lift.cpp; the DECLARE_SERIAL members are written out. Its fields lie 8 bytes later than in
// Creatures2.exe (0x3a4 bytes there); NornVerter.exe has only the constructor, Init and an empty Kill of it.
#pragma once
#include "vehicle.h"

class CallButton;
class Lift : public Vehicle {  // vtable 0x00416bb0, CRuntimeClass 0x0041aa08, size 0x3ac
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a5f0 new Lift
    static const CRuntimeClass classLift;             // 0x0041aa08 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // Vehicle::GetRuntimeClass, 0x0040a5c0)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a650

    int m_floorY[8];            // +0x358  the y of each floor; -1 at first
    int m_floorCount;           // +0x378  the floors added
    int m_currentFloor;         // +0x37c  the floor the lift is at (or goes to)
    int m_value378;             // +0x380  (Creatures2.exe +0x378)
    CallButton* m_calls[8];     // +0x384  the queued calls
    int m_callIndex;            // +0x3a4  the call being served, -1 none
    BYTE m_wait;                // +0x3a8  ticks to wait at a floor

    Lift();                                           // 0x0040b940 Vehicle(), Init
    // the destructor is implicit (0x0040b980: a jump to ~Vehicle; scalar deleting 0x0040b960)
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded)
    virtual void Kill();                              // vtable +0x14, 0x0040b990 empty: a lift is never killed
    // 0x0040b8f0 g_newLift = this, m_flags bits 0x40 / 0x80 cleared, the fields 0, m_callIndex -1, no calls, floors -1
    void Init();
};
VALIDATE_OFFSET(Lift, m_floorY, 0x358);
VALIDATE_OFFSET(Lift, m_floorCount, 0x378);
VALIDATE_OFFSET(Lift, m_value378, 0x380);
VALIDATE_OFFSET(Lift, m_calls, 0x384);
VALIDATE_OFFSET(Lift, m_callIndex, 0x3a4);
VALIDATE_OFFSET(Lift, m_wait, 0x3a8);
VALIDATE_SIZE(Lift, 0x3ac);
extern Lift* g_newLift;  // 0x0041f598 the lift initialised last (Lift::Init)
