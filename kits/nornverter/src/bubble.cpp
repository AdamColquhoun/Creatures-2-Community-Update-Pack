// NornVerter.exe's copy of the Creatures2.exe speech bubble; only construction, destruction and the serialization
// plumbing are linked. Class declaration: src/bubble.h.
// Expanded from IMPLEMENT_SERIAL(Bubble, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040b630 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "bubble.h"

// RE_CLASS(Bubble)
// RE_HOOK(CreateObject, 0x0040a3c0)
// RE_HOOK(GetRuntimeClass, 0x0040a420)
// RE_HOOK(Init, 0x0040b5e0)
// RE_HOOK(~Bubble, 0x0040b650)
// Also here, without an RE_HOOK line (constructor): Bubble() 0x0040b610; Serialize is folded into SimpleObject::Serialize 0x0040b070

static CRuntimeClass* __stdcall Bubble_GetBaseClass()  // 0x0040a250 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass Bubble::classBubble = {
    "Bubble", sizeof(Bubble), 0x80000002, &Bubble::CreateObject, &Bubble_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Bubble(RUNTIME_CLASS(Bubble));

// MFC factory used when a bubble is read from an archive.
// 0x0040a3c0
CObject* __stdcall Bubble::CreateObject()
{
    return new Bubble;
}

// Returns the Bubble runtime class.
// 0x0040a420
CRuntimeClass* Bubble::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Bubble::classBubble;
}

// No speaker, no time left, right-hand side, size 0, not centred. The text and typing flag are left alone.
// 0x0040b5e0
void Bubble::Init()
{
    m_speaker = 0;
    m_duration = 0;
    m_left = 0;
    m_size = 0;
    m_centred = 0;
}

// Sets the defaults (Init).
// 0x0040b610
Bubble::Bubble()
{
    Init();
}

// Empty; ~SimpleObject does the rest.
// 0x0040b650
Bubble::~Bubble()
{
}

// folded into SimpleObject::Serialize (0x0040b070)
void Bubble::Serialize(CArchive& ar)
{
}
