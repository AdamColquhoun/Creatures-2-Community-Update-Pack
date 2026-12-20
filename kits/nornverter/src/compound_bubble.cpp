// NornVerter.exe's copy of the Creatures2.exe compound bubble (a multi-part object showing up to ten text fields);
// only construction, destruction and the serialization plumbing are linked. Class declaration: src/compound_bubble.h.
// Expanded from IMPLEMENT_SERIAL(CompoundBubble, CompoundObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x0040bb10, the fields' array
// destructor callback 0x0040bb30 (the implicit ~TextField) and the class's AFX_CLASSINIT.
#include <windows.h>
#include "compound_bubble.h"

// RE_CLASS(CompoundBubble)
// RE_HOOK(CreateObject, 0x0040a710)
// RE_HOOK(GetRuntimeClass, 0x0040a780)
// RE_HOOK(~CompoundBubble, 0x0040bb40)
// Also here, without RE_HOOK lines (constructors, hooked separately): CompoundBubble() 0x0040ba70 and
// TextField::TextField() 0x0040bad0. Serialize is folded into SimpleObject::Serialize 0x0040b070 and Kill into
// PointerTool::Kill 0x0040bba0

DWORD g_compoundBubblePaper;  // never set in NornVerter.exe, so it stays 0

static CRuntimeClass* __stdcall CompoundBubble_GetBaseClass()  // 0x0040a770 (folded with CompoundObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(CompoundObject);
}

const CRuntimeClass CompoundBubble::classCompoundBubble = {
    "CompoundBubble", sizeof(CompoundBubble), 0x80000002, &CompoundBubble::CreateObject, &CompoundBubble_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CompoundBubble(RUNTIME_CLASS(CompoundBubble));

// MFC factory used when a compound bubble is read from an archive.
// 0x0040a710
CObject* __stdcall CompoundBubble::CreateObject()
{
    return new CompoundBubble;
}

// An empty, unused text field inked in the paper colour (so it is invisible until set).
// 0x0040bad0
CompoundBubble::TextField::TextField() : text("")
{
    x = 0;
    y = 0;
    w = 0;
    h = 0;
    used = FALSE;
    colour = (WORD)g_compoundBubblePaper;
    target = (WORD)g_compoundBubblePaper;
}

// Returns the CompoundBubble runtime class.
// 0x0040a780
CRuntimeClass* CompoundBubble::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CompoundBubble::classCompoundBubble;
}

// Nothing beyond the base and the ten fields' constructors.
// 0x0040ba70
CompoundBubble::CompoundBubble()
{
}

// Nothing beyond the fields' and base's destructors.
// 0x0040bb40
CompoundBubble::~CompoundBubble()
{
}

// folded into SimpleObject::Serialize (0x0040b070)
void CompoundBubble::Serialize(CArchive& ar)
{
}

// folded into PointerTool::Kill (0x0040bba0): a jump to Object::Kill
void CompoundBubble::Kill()
{
    CompoundObject::Kill();
}
