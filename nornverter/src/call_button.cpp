// NornVerter.exe's copy of the Creatures2.exe lift call button; only construction, destruction and the serialization
// plumbing are linked. Class declaration: src/call_button.h.
// Expanded from IMPLEMENT_SERIAL(CallButton, SimpleObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040b5b0 and the class's AFX_CLASSINIT.
#include <windows.h>
#include "call_button.h"

// RE_CLASS(CallButton)
// RE_HOOK(CreateObject, 0x0040a330)
// RE_HOOK(GetRuntimeClass, 0x0040a390)
// RE_HOOK(~CallButton, 0x0040b5d0)
// Also here, without an RE_HOOK line (constructor): CallButton() 0x0040b590; Serialize is folded into SimpleObject::Serialize 0x0040b070

static CRuntimeClass* __stdcall CallButton_GetBaseClass()  // 0x0040a250 (folded with SimpleObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass CallButton::classCallButton = {
    "CallButton", sizeof(CallButton), 0x80000002, &CallButton::CreateObject, &CallButton_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CallButton(RUNTIME_CLASS(CallButton));

// MFC factory used when a call button is read from an archive.
// 0x0040a330
CObject* __stdcall CallButton::CreateObject()
{
    return new CallButton;
}

// Returns the CallButton runtime class.
// 0x0040a390
CRuntimeClass* CallButton::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CallButton);
}

// Nothing beyond SimpleObject's constructor.
// 0x0040b590
CallButton::CallButton()
{
}

// Empty; ~SimpleObject does the rest.
// 0x0040b5d0
CallButton::~CallButton()
{
}

// folded into SimpleObject::Serialize (0x0040b070)
void CallButton::Serialize(CArchive& ar)
{
}
