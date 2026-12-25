// BreedersKit.exe OLE automation object "C2_BreedersKit.OLE" (shared kit code, ported from HealthKit.exe /
// ObservationKit.exe): the game calls Communicate on it to pass event messages to the kit's window.
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401680 the EH unwind action of CreateObject
// (operator delete), 0x00409980 scalar deleting destructor, 0x00409a60 / 0x00409a70 the dynamic
// initializer of `factory`, ChroniclesKit.exe 0x00401210 its atexit registration and ChroniclesKit.exe 0x00401220 the atexit destructor
// call (guard flag byte ChroniclesKit.exe 0x0040f5d8). 0x00401690 / 0x00401670 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CBreedersKitAutoProxy)
// RE_HOOK(CreateObject, 0x004098b0)
// RE_HOOK(_GetBaseClass, 0x00409910)
// RE_HOOK(GetRuntimeClass, 0x00409920)
// RE_HOOK(CBreedersKitAutoProxy, 0x00409930)
// RE_HOOK(~CBreedersKitAutoProxy, 0x004099a0)
// RE_HOOK(_GetBaseMessageMap, 0x00409a00)
// RE_HOOK(GetMessageMap, 0x00409a10)
// RE_HOOK(_GetBaseDispatchMap, 0x00409a20)
// RE_HOOK(GetDispatchMap, 0x00409a30)
// RE_HOOK(_GetBaseInterfaceMap, 0x00409a40)
// RE_HOOK(GetInterfaceMap, 0x00409a50)
// RE_HOOK(Communicate, 0x00409ac0)
// RE_HOOK(OnFinalRelease, 0x004099f0)  // from ObservationKit.exe

// {93729F13-C553-11D1-9515-0060B07BEC58} at 0x00410538: class id of "C2_BreedersKit.OLE"
static const GUID CLSID_BreedersKitAutoProxy = {0x93729f13, 0xc553, 0x11d1, {0x95, 0x15, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {93729F15-C553-11D1-9515-0060B07BEC58} at 0x00410510: dispatch interface id (interface map entry 0x00410528)
static const GUID IID_IBreedersKitAutoProxy = {0x93729f15, 0xc553, 0x11d1, {0x95, 0x15, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};

const CRuntimeClass CBreedersKitAutoProxy::classCBreedersKitAutoProxy = {
    "CBreedersKitAutoProxy", sizeof(CBreedersKitAutoProxy), 0xFFFF, &CBreedersKitAutoProxy::CreateObject,
    &CBreedersKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBreedersKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBreedersKitAutoProxy::messageMap = {&CBreedersKitAutoProxy::_GetBaseMessageMap,
                                                   &CBreedersKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CBreedersKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CBreedersKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CBreedersKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CBreedersKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CBreedersKitAutoProxy::dispatchMap = {&CBreedersKitAutoProxy::_GetBaseDispatchMap,
                                                     &CBreedersKitAutoProxy::_dispatchEntries[0],
                                                     &CBreedersKitAutoProxy::_dispatchEntryCount,
                                                     &CBreedersKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CBreedersKitAutoProxy::_interfaceEntries[] = {
    {&IID_IBreedersKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CBreedersKitAutoProxy::interfaceMap = {&CBreedersKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CBreedersKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance TRUE (dynamic initializer 0x00409a70 pushes 1 at 0x00409a75, as ObservationKit.exe's;
// HealthKit.exe / ScienceKit.exe: FALSE)
COleObjectFactory CBreedersKitAutoProxy::factory(CLSID_BreedersKitAutoProxy, (CRuntimeClass*)&CBreedersKitAutoProxy::classCBreedersKitAutoProxy,
                                              TRUE, "C2_BreedersKit.OLE");

// Creates a new automation object when the game asks for one (IMPLEMENT_DYNCREATE).
// 0x004098b0
CObject* __stdcall CBreedersKitAutoProxy::CreateObject()
{
    return new CBreedersKitAutoProxy;
}

// MFC runtime-class plumbing: the base class is CCmdTarget.
// 0x00409910
CRuntimeClass* __stdcall CBreedersKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class plumbing.
// 0x00409920
CRuntimeClass* CBreedersKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBreedersKitAutoProxy::classCBreedersKitAutoProxy;
}

// Enables OLE automation and keeps the application alive while the game holds the object.
// 0x00409930
CBreedersKitAutoProxy::CBreedersKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Releases the application lock taken by the constructor.
// 0x004099a0
CBreedersKitAutoProxy::~CBreedersKitAutoProxy()
{
    AfxOleUnlockApp();
}

// Default final-release handling (deletes the object).
// 0x004099f0
void CBreedersKitAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// MFC message-map plumbing: the base map is CCmdTarget's.
// 0x00409a00
const AFX_MSGMAP* __stdcall CBreedersKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map plumbing.
// 0x00409a10
const AFX_MSGMAP* CBreedersKitAutoProxy::GetMessageMap() const
{
    return &CBreedersKitAutoProxy::messageMap;
}

// MFC dispatch-map plumbing: the base map is CCmdTarget's.
// 0x00409a20
const AFX_DISPMAP* __stdcall CBreedersKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map plumbing.
// 0x00409a30
const AFX_DISPMAP* CBreedersKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// MFC interface-map plumbing: the base map is CCmdTarget's.
// 0x00409a40
const AFX_INTERFACEMAP* __stdcall CBreedersKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map plumbing.
// 0x00409a50
const AFX_INTERFACEMAP* CBreedersKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// Entry point for the game: forwards the message bytes in the VARIANT's lVal to the sheet (CBaseSheet::HandleMessage).
// 0x00409ac0
BOOL CBreedersKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    if (message == NULL) {
        return FALSE;
    }
    long value;
    if (message->vt == VT_I4) {
        value = message->lVal;
    } else if (message->vt == (VT_I4 | VT_BYREF) && message->plVal != NULL) {
        value = *message->plVal;
    } else {
        return FALSE;
    }
    CBreedersKitApp* app = (CBreedersKitApp*)AfxGetApp();
    if (app == NULL || app->m_pSheet == NULL) {
        return FALSE;
    }
    app->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}

