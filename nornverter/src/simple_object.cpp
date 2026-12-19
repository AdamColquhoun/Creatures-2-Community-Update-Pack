// NornVerter.exe's cut-down copy of SimpleObject (a one-sprite world object) from Creatures 2. Class declaration:
// src/simple_object.h.
// Expanded from IMPLEMENT_SERIAL(SimpleObject, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040b3e0, the class's AFX_CLASSINIT and the out-of-line
// CArray<CPoint, CPoint&> destructor 0x0040bbb0 (afxtempl.h).
#include <windows.h>
#include "simple_object.h"

// RE_CLASS(SimpleObject)
// RE_HOOK(CreateObject, 0x0040a1f0)
// RE_HOOK(GetRuntimeClass, 0x0040a250)
// RE_HOOK(Serialize, 0x0040b070)
// RE_HOOK(Init, 0x0040b2d0)
// RE_HOOK(~SimpleObject, 0x0040b400)
// Also here, installed by hand (constructor): SimpleObject() 0x0040b350. operator>>(CArchive&, SimpleObject*&) 0x0040a280 is
// a free function (no RE_HOOK; address_map names it)

// MFC run-time class plumbing (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall SimpleObject_GetBaseClass()  // 0x0040e890 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass SimpleObject::classSimpleObject = {
    "SimpleObject", sizeof(SimpleObject), 0x80000002, &SimpleObject::CreateObject, &SimpleObject_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_SimpleObject(RUNTIME_CLASS(SimpleObject));

// Factory used by MFC when a SimpleObject is read from a saved world.
// 0x0040a1f0
CObject* __stdcall SimpleObject::CreateObject()
{
    return new SimpleObject;
}

// The MFC run-time class of SimpleObject.
// 0x0040a250
CRuntimeClass* SimpleObject::GetRuntimeClass() const
{
    return RUNTIME_CLASS(SimpleObject);
}

// Reads a SimpleObject pointer from a saved world.
// 0x0040a280 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, SimpleObject*& pOb)
{
    pOb = (SimpleObject*)ar.ReadObject(RUNTIME_CLASS(SimpleObject));
    return ar;
}

// Saves nothing. This one empty body serves every empty Serialize of the object family.
// 0x0040b070
// (the linker folded every empty Serialize of the Object family, and CBacterium's, into this one)
void SimpleObject::Serialize(CArchive& ar)
{
}

// Sets the defaults: no sprite, family 2 (simple objects), plane 0, the per-state table 0xff, 0xff, 0xff, 0.
// LOGIC NOTE: outline is not used here (Creatures2.exe passes it to BuildOutline, which NornVerter.exe lacks).
// 0x0040b2d0
void SimpleObject::Init(int outline)
{
    m_part = NULL;
    m_classifier.Assign(CClassifier(2, 0, 0, 0));
    m_plane = 0;
    m_bytes220[0] = 0xff;
    m_bytes220[1] = 0xff;
    m_bytes220[2] = 0xff;
    m_bytes220[3] = 0;
}

// An empty object with the defaults of Init.
// 0x0040b350
SimpleObject::SimpleObject()
{
    Init(0);
}

// Deletes the sprite; the outline arrays and the Object part are destroyed after this.
// 0x0040b400
SimpleObject::~SimpleObject()
{
    if (m_part != NULL)
        delete m_part;
    m_part = NULL;
}
