// NornVerter.exe's copy of the Creatures2.exe compound object (a multi-sprite object with hotspots); only construction,
// Init and the serialization plumbing are linked. Class declaration: src/compound_object.h.
// Expanded from IMPLEMENT_SERIAL(CompoundObject, Object, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040b870 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "compound_object.h"

// RE_CLASS(CompoundObject)
// RE_HOOK(CreateObject, 0x0040a4e0)
// RE_HOOK(GetRuntimeClass, 0x0040a770)
// RE_HOOK(Init, 0x0040b740)
// RE_HOOK(~CompoundObject, 0x0040b890)
// Also here, without an RE_HOOK line (constructor): CompoundObject() 0x0040b820; Serialize is folded into SimpleObject::Serialize (0x0040b070)

static CRuntimeClass* __stdcall CompoundObject_GetBaseClass()  // 0x0040e890 (folded with Object::GetRuntimeClass)
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass CompoundObject::classCompoundObject = {
    "CompoundObject", sizeof(CompoundObject), 0x80000002, &CompoundObject::CreateObject, &CompoundObject_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CompoundObject(RUNTIME_CLASS(CompoundObject));

// MFC factory used when a compound object is read from an archive.
// 0x0040a4e0
CObject* __stdcall CompoundObject::CreateObject()
{
    return new CompoundObject;
}

// Sets the defaults (Init).
// 0x0040b820
CompoundObject::CompoundObject()
{
    Init();
}

// Returns the CompoundObject runtime class.
// 0x0040a770
CRuntimeClass* CompoundObject::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CompoundObject);
}

// Default set-up: classifier family 3, no parts, every hotspot and function unused; functions 0-2 for creatures
// and 3-5 for the pointer, with activate messages 0, 1, 2 in each half.
// 0x0040b740
void CompoundObject::Init()
{
    m_classifier.Assign(CClassifier(3, 0, 0, 0));
    for (int i = 0; i < 10; i++)
        m_parts[i].entity = NULL;
    m_partCount = 0;
    for (int i = 0; i < 6; i++)
        m_hotspots[i].left = -1;
    for (int i = 0; i < 6; i++)
        m_functionHotspot[i] = -1;
    for (int i = 0; i < 6; i++) {
        m_functionMessage[i] = i % 3;
        m_functionFlags[i] = i < 3 ? 1 : 2;
    }
}

// Empty: the parts' entities are not freed here; ~Object does the rest.
// 0x0040b890
CompoundObject::~CompoundObject()
{
}

// folded into SimpleObject::Serialize (0x0040b070)
void CompoundObject::Serialize(CArchive& ar)
{
}
