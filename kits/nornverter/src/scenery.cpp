// NornVerter.exe's cut-down copy of Scenery (a one-sprite decoration object) from Creatures 2. Class declaration:
// src/scenery.h. Expanded from IMPLEMENT_SERIAL(Scenery, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL); the class
// record keeps its Ghidra name g_classScenery (Object::Serialize tests it). Compiler-generated, not reconstructed as
// source: the scalar deleting destructor 0x0040b240 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "scenery.h"

// RE_CLASS(Scenery)
// RE_HOOK(CreateObject, 0x0040a160)
// RE_HOOK(GetRuntimeClass, 0x0040a1c0)
// RE_HOOK(~Scenery, 0x0040b260)
// Also here, installed by hand (constructor): Scenery() 0x0040b220; Serialize is folded into SimpleObject::Serialize 0x0040b070

// MFC run-time class plumbing: tells MFC that Scenery is a kind of Object.
static CRuntimeClass* __stdcall Scenery_GetBaseClass()  // 0x0040e890 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass g_classScenery = {
    "Scenery", sizeof(Scenery), 0x80000002, &Scenery::CreateObject, &Scenery_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Scenery((CRuntimeClass*)&g_classScenery);

// MFC factory: makes an empty scenery object for the loader to fill in.
// 0x0040a160
CObject* __stdcall Scenery::CreateObject()
{
    return new Scenery;
}

// MFC run-time type information.
// 0x0040a1c0
CRuntimeClass* Scenery::GetRuntimeClass() const
{
    return (CRuntimeClass*)&g_classScenery;
}

// An empty scenery object for the loader; the base constructor does all the work.
// 0x0040b220
Scenery::Scenery()
{
}

// Deletes the sprite.
// 0x0040b260
Scenery::~Scenery()
{
    if (m_part != NULL)
        delete m_part;
    m_part = NULL;
}

// Does nothing in NornVerter.exe (Creatures2.exe saves the object and its sprite here).
// folded into SimpleObject::Serialize (0x0040b070)
void Scenery::Serialize(CArchive& ar)
{
}
