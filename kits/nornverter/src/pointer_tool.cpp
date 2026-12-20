// NornVerter.exe's copy of the player's hand (PointerTool) from Creatures 2. Class declaration: src/pointer_tool.h.
// Expanded from IMPLEMENT_SERIAL(PointerTool, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040b500 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "pointer_tool.h"

// RE_CLASS(PointerTool)
// RE_HOOK(CreateObject, 0x0040a2a0)
// RE_HOOK(GetRuntimeClass, 0x0040a300)
// RE_HOOK(~PointerTool, 0x0040b520)
// RE_HOOK(Kill, 0x0040bba0)
// Also here, installed by hand (constructor): PointerTool() 0x0040b4c0; Serialize is folded into SimpleObject::Serialize 0x0040b070

// MFC run-time class plumbing: tells MFC that a PointerTool is a kind of SimpleObject.
static CRuntimeClass* __stdcall PointerTool_GetBaseClass()  // 0x0040a250 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass PointerTool::classPointerTool = {
    "PointerTool", sizeof(PointerTool), 0x80000002, &PointerTool::CreateObject, &PointerTool_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_PointerTool(RUNTIME_CLASS(PointerTool));

// MFC factory: makes an empty hand for the loader to fill in.
// 0x0040a2a0
CObject* __stdcall PointerTool::CreateObject()
{
    return new PointerTool;
}

// MFC run-time type information.
// 0x0040a300
CRuntimeClass* PointerTool::GetRuntimeClass() const
{
    return RUNTIME_CLASS(PointerTool);
}

// An empty hand: fingertip offset (2, 2), no speech bubble.
// LOGIC NOTE: m_text is left uninitialised here.
// 0x0040b4c0
PointerTool::PointerTool()
{
    m_tipX = 2;
    m_tipY = 2;
    m_value24c = 0;
    m_bubble = NULL;
}

// Deletes the sprite.
// 0x0040b520
PointerTool::~PointerTool()
{
    if (m_part != NULL)
        delete m_part;
    m_part = NULL;
}

// Does nothing in NornVerter.exe (Creatures2.exe saves the hand here).
// folded into SimpleObject::Serialize (0x0040b070)
void PointerTool::Serialize(CArchive& ar)
{
}

// Kills the hand as any other object.
// 0x0040bba0 (folded with CompoundBubble::Kill: both are a jump to Object::Kill)
void PointerTool::Kill()
{
    SimpleObject::Kill();
}
