// GraveyardKit.exe: OLE automation object "C2_Graveyard.OLE", through which the running game
// sends messages to the kit. Shared kit code: the unit came from InjectorKit.exe (its EcologyKit.exe
// unit, CreateObject from OwnerKit.exe; OnFinalRelease from EcologyKit.exe; the code matches
// OwnerKit.exe / BreedersKit.exe / ObservationKit.exe).
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401330 the EH unwind action of CreateObject
// (operator delete), 0x00408150 scalar deleting destructor, 0x00408230 / 0x00408240 the dynamic
// initializer of `factory`, 0x00408260 its atexit registration and 0x00408270 the atexit destructor call (guard flag
// byte 0x004127a0). 0x00401340 / 0x00401350 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CGraveyardKitAutoProxy)
// RE_HOOK(_GetBaseClass, 0x004080e0)
// RE_HOOK(GetRuntimeClass, 0x004080f0)
// RE_HOOK(CGraveyardKitAutoProxy, 0x00408100)
// RE_HOOK(~CGraveyardKitAutoProxy, 0x00408170)
// RE_HOOK(_GetBaseMessageMap, 0x004081d0)
// RE_HOOK(GetMessageMap, 0x004081e0)
// RE_HOOK(_GetBaseDispatchMap, 0x004081f0)
// RE_HOOK(GetDispatchMap, 0x00408200)
// RE_HOOK(_GetBaseInterfaceMap, 0x00408210)
// RE_HOOK(GetInterfaceMap, 0x00408220)
// RE_HOOK(Communicate, 0x00408290)
// RE_HOOK(CreateObject, 0x00408080)
// RE_HOOK(OnFinalRelease, 0x004081c0)  // from EcologyKit.exe

// {044A7293-CA0F-11D1-951A-0060B07BEC58} at 0x0040d490: class id of "C2_Graveyard.OLE"
static const GUID CLSID_GraveyardKitAutoProxy = {0x044a7293, 0xca0f, 0x11d1, {0x95, 0x1a, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {044A7295-CA0F-11D1-951A-0060B07BEC58} at 0x0040d468: dispatch interface id (interface map 0x0040d478, entry 0x0040d480)
static const GUID IID_IGraveyardKitAutoProxy = {0x044a7295, 0xca0f, 0x11d1, {0x95, 0x1a, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};

const CRuntimeClass CGraveyardKitAutoProxy::classCGraveyardKitAutoProxy = {
    "CGraveyardKitAutoProxy", sizeof(CGraveyardKitAutoProxy), 0xFFFF, &CGraveyardKitAutoProxy::CreateObject,
    &CGraveyardKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CGraveyardKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGraveyardKitAutoProxy::messageMap = {&CGraveyardKitAutoProxy::_GetBaseMessageMap,
                                                   &CGraveyardKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CGraveyardKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CGraveyardKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CGraveyardKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CGraveyardKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CGraveyardKitAutoProxy::dispatchMap = {&CGraveyardKitAutoProxy::_GetBaseDispatchMap,
                                                     &CGraveyardKitAutoProxy::_dispatchEntries[0],
                                                     &CGraveyardKitAutoProxy::_dispatchEntryCount,
                                                     &CGraveyardKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CGraveyardKitAutoProxy::_interfaceEntries[] = {
    {&IID_IGraveyardKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CGraveyardKitAutoProxy::interfaceMap = {&CGraveyardKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CGraveyardKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance TRUE (dynamic initializer 0x00408240 pushes 1 at 0x00408245, as OwnerKit.exe's /
// BreedersKit.exe's / ObservationKit.exe's; InjectorKit.exe / EcologyKit.exe / HealthKit.exe / ScienceKit.exe: FALSE)
COleObjectFactory CGraveyardKitAutoProxy::factory(CLSID_GraveyardKitAutoProxy, (CRuntimeClass*)&CGraveyardKitAutoProxy::classCGraveyardKitAutoProxy,
                                              TRUE, "C2_Graveyard.OLE");

// MFC factory hook: makes a new proxy when the game connects.
// 0x00408080
CObject* __stdcall CGraveyardKitAutoProxy::CreateObject()
{
    return new CGraveyardKitAutoProxy;
}

// MFC runtime-class boilerplate (from IMPLEMENT_DYNCREATE): base class is CCmdTarget.
// 0x004080e0
CRuntimeClass* __stdcall CGraveyardKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x004080f0
CRuntimeClass* CGraveyardKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGraveyardKitAutoProxy::classCGraveyardKitAutoProxy;
}

// Turns on automation and keeps the kit running while the game holds a reference.
// 0x00408100
CGraveyardKitAutoProxy::CGraveyardKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Releases the application lock taken by the constructor.
// 0x00408170
CGraveyardKitAutoProxy::~CGraveyardKitAutoProxy()
{
    AfxOleUnlockApp();
}

// Called when the last reference goes; default MFC behaviour (deletes the object).
// 0x004081c0
void CGraveyardKitAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// MFC message-map boilerplate: base map is CCmdTarget's.
// 0x004081d0
const AFX_MSGMAP* __stdcall CGraveyardKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map boilerplate: returns this class's (empty) map.
// 0x004081e0
const AFX_MSGMAP* CGraveyardKitAutoProxy::GetMessageMap() const
{
    return &CGraveyardKitAutoProxy::messageMap;
}

// MFC dispatch-map boilerplate: base map is CCmdTarget's.
// 0x004081f0
const AFX_DISPMAP* __stdcall CGraveyardKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map boilerplate: returns this class's map (just "Communicate").
// 0x00408200
const AFX_DISPMAP* CGraveyardKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// MFC interface-map boilerplate: base map is CCmdTarget's.
// 0x00408210
const AFX_INTERFACEMAP* __stdcall CGraveyardKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map boilerplate: returns this class's map.
// 0x00408220
const AFX_INTERFACEMAP* CGraveyardKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// The game's entry point into the kit: passes the 4-byte message in `message` to the main window.
// 0x00408290
BOOL CGraveyardKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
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
    CGraveyardKitApp* app = (CGraveyardKitApp*)AfxGetApp();
    if (app == NULL || app->m_pSheet == NULL)
        return FALSE;
    app->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}
