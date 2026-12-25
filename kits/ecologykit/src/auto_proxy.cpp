// EcologyKit.exe: the OLE automation object "C2_Ecology.OLE" through which the running game talks to the kit (shared
// library code, the same as OwnerKit.exe's, which came from BreedersKit.exe / ObservationKit.exe). The game calls
// Communicate, which forwards the message to the kit's sheet window.
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004022c0 the EH unwind action of CreateObject
// (operator delete), 0x00405ad0 scalar deleting destructor, 0x00405bb0 / 0x00405bc0 the dynamic
// initializer of `factory`, ChroniclesKit.exe 0x00401210 its atexit registration and ChroniclesKit.exe 0x00401220 the atexit destructor
// call (guard flag byte ChroniclesKit.exe 0x0040f5d8). 0x004015a0 / 0x00401590 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CEcologyKitAutoProxy)
// RE_HOOK(CreateObject, 0x00405a00)
// RE_HOOK(_GetBaseClass, 0x00405a60)
// RE_HOOK(GetRuntimeClass, 0x00405a70)
// RE_HOOK(CEcologyKitAutoProxy, 0x00405a80)
// RE_HOOK(~CEcologyKitAutoProxy, 0x00405af0)
// RE_HOOK(_GetBaseMessageMap, 0x00405b50)
// RE_HOOK(GetMessageMap, 0x00405b60)
// RE_HOOK(_GetBaseDispatchMap, 0x00405b70)
// RE_HOOK(GetDispatchMap, 0x00405b80)
// RE_HOOK(_GetBaseInterfaceMap, 0x00405b90)
// RE_HOOK(GetInterfaceMap, 0x00405ba0)
// RE_HOOK(Communicate, 0x00405c10)
// RE_HOOK(OnFinalRelease, 0x00405b40)  // from ObservationKit.exe

// {776DF2A3-CD5A-11D1-99C8-0060080C374F} at 0x0040e098: class id of "C2_Ecology.OLE"
static const GUID CLSID_EcologyKitAutoProxy = {0x776df2a3, 0xcd5a, 0x11d1, {0x99, 0xc8, 0x00, 0x60, 0x08, 0x0c, 0x37, 0x4f}};
// {776DF2A5-CD5A-11D1-99C8-0060080C374F} at 0x0040e070: dispatch interface id (interface map entry 0x0040e088)
static const GUID IID_IEcologyKitAutoProxy = {0x776df2a5, 0xcd5a, 0x11d1, {0x99, 0xc8, 0x00, 0x60, 0x08, 0x0c, 0x37, 0x4f}};

const CRuntimeClass CEcologyKitAutoProxy::classCEcologyKitAutoProxy = {
    "CEcologyKitAutoProxy", sizeof(CEcologyKitAutoProxy), 0xFFFF, &CEcologyKitAutoProxy::CreateObject,
    &CEcologyKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CEcologyKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CEcologyKitAutoProxy::messageMap = {&CEcologyKitAutoProxy::_GetBaseMessageMap,
                                                   &CEcologyKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CEcologyKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CEcologyKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CEcologyKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CEcologyKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CEcologyKitAutoProxy::dispatchMap = {&CEcologyKitAutoProxy::_GetBaseDispatchMap,
                                                     &CEcologyKitAutoProxy::_dispatchEntries[0],
                                                     &CEcologyKitAutoProxy::_dispatchEntryCount,
                                                     &CEcologyKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CEcologyKitAutoProxy::_interfaceEntries[] = {
    {&IID_IEcologyKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CEcologyKitAutoProxy::interfaceMap = {&CEcologyKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CEcologyKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance FALSE (dynamic initializer 0x00405bc0 pushes 0 at 0x00405bc5, as HealthKit.exe's /
// ScienceKit.exe's; OwnerKit.exe / BreedersKit.exe / ObservationKit.exe: TRUE)
COleObjectFactory CEcologyKitAutoProxy::factory(CLSID_EcologyKitAutoProxy, (CRuntimeClass*)&CEcologyKitAutoProxy::classCEcologyKitAutoProxy,
                                              FALSE, "C2_Ecology.OLE");

// Creates a new proxy object when the game connects (MFC class factory callback).
// 0x00405a00 (checked against the assembly): operator new(0x24) (`push 0x24` at 0x00405a16; OwnerKit.exe's
// CreateObject 0x0040aa50 pushes 0x20: EcologyKit's proxy has the unused +0x20 member), the constructor 0x00405a80 unless NULL; the EH
// frame only guards the constructor (unwind action 0x004022c0: operator delete).
CObject* __stdcall CEcologyKitAutoProxy::CreateObject()
{
    return new CEcologyKitAutoProxy;
}

// Base class for MFC run-time type information: CCmdTarget.
// 0x00405a60
CRuntimeClass* __stdcall CEcologyKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// Returns the class record (MFC run-time type information).
// 0x00405a70
CRuntimeClass* CEcologyKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CEcologyKitAutoProxy::classCEcologyKitAutoProxy;
}

// Turns on automation and keeps the application alive while the game holds the object.
// 0x00405a80
CEcologyKitAutoProxy::CEcologyKitAutoProxy()
    : m_unused(0)
{
    EnableAutomation();
    AfxOleLockApp();
}

// Lets the application close once the game has released the object.
// 0x00405af0
CEcologyKitAutoProxy::~CEcologyKitAutoProxy()
{
    AfxOleUnlockApp();
}

// Called when the last reference is released; the default deletes the object.
// 0x00405b40
void CEcologyKitAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// Message map plumbing (MFC macros written out): base map is CCmdTarget's.
// 0x00405b50
const AFX_MSGMAP* __stdcall CEcologyKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// Returns this class's (empty) message map.
// 0x00405b60
const AFX_MSGMAP* CEcologyKitAutoProxy::GetMessageMap() const
{
    return &CEcologyKitAutoProxy::messageMap;
}

// Dispatch map plumbing: base map is CCmdTarget's.
// 0x00405b70
const AFX_DISPMAP* __stdcall CEcologyKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// Returns the dispatch map that exposes Communicate.
// 0x00405b80
const AFX_DISPMAP* CEcologyKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// Interface map plumbing: base map is CCmdTarget's.
// 0x00405b90
const AFX_INTERFACEMAP* __stdcall CEcologyKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// Returns the interface map (the kit's dispatch interface).
// 0x00405ba0
const AFX_INTERFACEMAP* CEcologyKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// The game's entry point: passes the message (a long, used as a byte array) to the sheet window. Always TRUE.
// 0x00405c10
BOOL CEcologyKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    if (message == NULL)
        return FALSE;
    long value;
    if (message->vt == VT_I4) {
        value = message->lVal;
    } else if (message->vt == (VT_I4 | VT_BYREF) && message->plVal != NULL) {
        value = *message->plVal;
    } else {
        return FALSE;
    }
    CEcologyKitApp* app = (CEcologyKitApp*)AfxGetApp();
    if (app == NULL || app->m_pSheet == NULL)
        return FALSE;
    app->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}

