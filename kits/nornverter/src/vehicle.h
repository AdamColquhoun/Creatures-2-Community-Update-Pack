// NornVerter.exe's cut-down copy of Vehicle from Creatures 2: a compound object that drives on its own and carries
// what rests on it; Lift derives from it. Members are in src/vehicle.cpp; the DECLARE_SERIAL members are written out.
// Its fields lie 8 bytes later than in Creatures2.exe (0x350 bytes there); NornVerter.exe has only the default
// constructor and the destructor of it.
#pragma once
#include "compound_object.h"

// A self-propelled compound object that carries what is on it (see the file header).
class Vehicle : public CompoundObject {  // vtable 0x00416b98, CRuntimeClass 0x0041a9f0, size 0x358
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a560 new Vehicle
    static const CRuntimeClass classVehicle;          // 0x0041a9f0 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // CompoundObject::GetRuntimeClass, 0x0040a770)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a5c0

    int m_speedX;             // +0x334  the velocity in 1/256 pixels per tick
    int m_speedY;             // +0x338
    int m_posX;               // +0x33c  the position in 1/256 pixels
    int m_posY;               // +0x340
    RECT m_area;              // +0x344  the carrying area relative to part 0
    int m_bumps;              // +0x354  the sides last bumped: 1 left, 2 right, 4 top, 8 bottom

    Vehicle();                                        // 0x0040b8a0 CompoundObject() only
    virtual ~Vehicle();                               // vtable +0x04 (scalar deleting 0x0040b8c0), 0x0040b8e0 empty
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded)
};
VALIDATE_OFFSET(Vehicle, m_speedX, 0x334);
VALIDATE_OFFSET(Vehicle, m_area, 0x344);
VALIDATE_OFFSET(Vehicle, m_bumps, 0x354);
VALIDATE_SIZE(Vehicle, 0x358);
