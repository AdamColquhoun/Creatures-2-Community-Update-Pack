// NornVerter.exe's copy of the Creatures2.exe lift; only construction, Init and the serialization plumbing are linked.
// Class declaration: src/lift.h.
// Expanded from IMPLEMENT_SERIAL(Lift, Vehicle, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated, not
// reconstructed as source: the scalar deleting destructor 0x0040b960 with the implicit ~Lift 0x0040b980 (a jump to
// ~Vehicle) and the class's AFX_CLASSINIT.
#include <windows.h>
#include "lift.h"

// RE_CLASS(Lift)
// RE_HOOK(CreateObject, 0x0040a5f0)
// RE_HOOK(GetRuntimeClass, 0x0040a650)
// RE_HOOK(Init, 0x0040b8f0)
// RE_HOOK(Kill, 0x0040b990)
// Also here, without an RE_HOOK line (constructor): Lift() 0x0040b940; Serialize is folded into SimpleObject::Serialize 0x0040b070

Lift* g_newLift;  // the lift constructed last; in Creatures2.exe new call buttons attach to it

static CRuntimeClass* __stdcall Lift_GetBaseClass()  // folded with Vehicle::GetRuntimeClass (0x0040a5c0)
{
    return RUNTIME_CLASS(Vehicle);
}

const CRuntimeClass Lift::classLift = {
    "Lift", sizeof(Lift), 0x80000002, &Lift::CreateObject, &Lift_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Lift(RUNTIME_CLASS(Lift));

// MFC factory used when a lift is read from an archive.
// 0x0040a5f0
CObject* __stdcall Lift::CreateObject()
{
    return new Lift;
}

// Sets the defaults (Init).
// 0x0040b940
Lift::Lift()
{
    Init();
}

// Returns the Lift runtime class.
// 0x0040a650
CRuntimeClass* Lift::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Lift::classLift;
}

// Records this as the newest lift, clears flag bits 0x40 / 0x80, and empties the floor list and call queue.
// 0x0040b8f0
void Lift::Init()
{
    g_newLift = this;
    m_flags &= ~0xc0;
    m_floorCount = 0;
    m_currentFloor = 0;
    m_value378 = 0;
    m_callIndex = -1;
    m_wait = 0;
    for (int i = 0; i < 8; i++) {
        m_calls[i] = NULL;
        m_floorY[i] = -1;
    }
}

// Does nothing: a lift is never removed from the world.
// 0x0040b990
void Lift::Kill()
{
}

// folded into SimpleObject::Serialize (0x0040b070)
void Lift::Serialize(CArchive& ar)
{
}
