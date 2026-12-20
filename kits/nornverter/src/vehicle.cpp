// NornVerter.exe's cut-down copy of Vehicle (a self-propelled compound object) from Creatures 2. Class declaration:
// src/vehicle.h.
// Expanded from IMPLEMENT_SERIAL(Vehicle, CompoundObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040b8c0 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "vehicle.h"

// RE_CLASS(Vehicle)
// RE_HOOK(CreateObject, 0x0040a560)
// RE_HOOK(GetRuntimeClass, 0x0040a5c0)
// RE_HOOK(~Vehicle, 0x0040b8e0)
// Also here, installed by hand (constructor): Vehicle() 0x0040b8a0; Serialize is folded into SimpleObject::Serialize 0x0040b070

// MFC run-time class plumbing: tells MFC that a Vehicle is a kind of CompoundObject.
static CRuntimeClass* __stdcall Vehicle_GetBaseClass()  // 0x0040a770 (folded with CompoundObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(CompoundObject);
}

const CRuntimeClass Vehicle::classVehicle = {
    "Vehicle", sizeof(Vehicle), 0x80000002, &Vehicle::CreateObject, &Vehicle_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Vehicle(RUNTIME_CLASS(Vehicle));

// MFC factory: makes an empty vehicle for the loader to fill in.
// 0x0040a560
CObject* __stdcall Vehicle::CreateObject()
{
    return new Vehicle;
}

// MFC run-time type information.
// 0x0040a5c0
CRuntimeClass* Vehicle::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Vehicle::classVehicle;
}

// An empty vehicle; the base constructors do all the work.
// 0x0040b8a0
Vehicle::Vehicle()
{
}

// Nothing to free: the base classes clean up the parts.
// 0x0040b8e0
Vehicle::~Vehicle()
{
}

// Does nothing in NornVerter.exe (Creatures2.exe saves the vehicle's motion and carrying area here).
// folded into SimpleObject::Serialize (0x0040b070)
void Vehicle::Serialize(CArchive& ar)
{
}
