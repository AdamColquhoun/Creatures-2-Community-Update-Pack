// NornVerter.exe's cut-down copy of RainCloud (a cloud with its rain) from Creatures 2. Class declaration:
// src/rain_cloud.h.
// Expanded from IMPLEMENT_SERIAL(RainCloud, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040b6a0 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "rain_cloud.h"

// RE_CLASS(RainCloud)
// RE_HOOK(CreateObject, 0x0040a450)
// RE_HOOK(GetRuntimeClass, 0x0040a4b0)
// RE_HOOK(~RainCloud, 0x0040b6c0)
// RE_HOOK(Kill, 0x0040b6d0)
// RE_HOOK(Serialize, 0x0040b700)
// Also here, installed by hand (constructor): RainCloud() 0x0040b660

// MFC run-time class plumbing: tells MFC that a RainCloud is a kind of SimpleObject.
static CRuntimeClass* __stdcall RainCloud_GetBaseClass()  // 0x0040a250 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass RainCloud::classRainCloud = {
    "RainCloud", sizeof(RainCloud), 0x80000002, &RainCloud::CreateObject, &RainCloud_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_RainCloud(RUNTIME_CLASS(RainCloud));

// MFC factory: makes an empty cloud for the loader to fill in.
// 0x0040a450
CObject* __stdcall RainCloud::CreateObject()
{
    return new RainCloud;
}

// MFC run-time type information.
// 0x0040a4b0
CRuntimeClass* RainCloud::GetRuntimeClass() const
{
    return RUNTIME_CLASS(RainCloud);
}

// An empty cloud for the loader: default rain kind (4) and height (250), no rain yet.
// 0x0040b660
RainCloud::RainCloud()
{
    m_inset = 0;
    m_effect = NULL;
    m_density = 4;
    m_rainHeight = 250;
}

// Nothing here: the rain is deleted by Kill.
// LOGIC NOTE: a cloud deleted without Kill being called first would leave its rain on the global list.
// 0x0040b6c0
RainCloud::~RainCloud()
{
}

// Deletes the rain, then kills the cloud as any other object.
// 0x0040b6d0
void RainCloud::Kill()
{
    if (m_effect != NULL)
        delete m_effect;
    m_effect = NULL;
    Object::Kill();
}

// Saves or loads the cloud's rain (the SimpleObject part saves nothing in NornVerter.exe).
// ORIGINAL BUG: m_inset is not saved (nor the rain kind and height, which never change from their defaults).
// In Creatures 2, after a load m_inset is 0 and is never worked out again, so a moved cloud places its rain a
// tenth of its width too far left. NornVerter.exe never moves a cloud, so the bug has no effect here.
// 0x0040b700
void RainCloud::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (ar.IsStoring())
        ar << m_effect;
    else
        ar >> m_effect;
}
