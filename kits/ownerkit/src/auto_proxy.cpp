// OwnerKit.exe OLE automation object "C2_Owner.OLE" (shared kit code, as in BreedersKit.exe / ObservationKit.exe): the
// game calls Communicate on it to pass event messages to the kit's window.
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401340 the EH unwind action of CreateObject
// (operator delete), 0x0040ab20 scalar deleting destructor, 0x0040ac00 / 0x0040ac10 the dynamic
// initializer of `factory`, ChroniclesKit.exe 0x00401210 its atexit registration and ChroniclesKit.exe 0x00401220 the atexit destructor
// call (guard flag byte ChroniclesKit.exe 0x0040f5d8). 0x00401350 / 0x00401330 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(COwnerKitAutoProxy)
// RE_HOOK(CreateObject, 0x0040aa50)
// RE_HOOK(_GetBaseClass, 0x0040aab0)
// RE_HOOK(GetRuntimeClass, 0x0040aac0)
// RE_HOOK(COwnerKitAutoProxy, 0x0040aad0)
// RE_HOOK(~COwnerKitAutoProxy, 0x0040ab40)
// RE_HOOK(_GetBaseMessageMap, 0x0040aba0)
// RE_HOOK(GetMessageMap, 0x0040abb0)
// RE_HOOK(_GetBaseDispatchMap, 0x0040abc0)
// RE_HOOK(GetDispatchMap, 0x0040abd0)
// RE_HOOK(_GetBaseInterfaceMap, 0x0040abe0)
// RE_HOOK(GetInterfaceMap, 0x0040abf0)
// RE_HOOK(Communicate, 0x0040ac60)
// RE_HOOK(OnFinalRelease, 0x0040ab90)  // from ObservationKit.exe

// {EBA87835-C7B6-11D1-9516-0060B07BEC58} at 0x00410b90: class id of "C2_Owner.OLE"
static const GUID CLSID_OwnerKitAutoProxy = {0xeba87835, 0xc7b6, 0x11d1, {0x95, 0x16, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {EBA87837-C7B6-11D1-9516-0060B07BEC58} at 0x00410b68: dispatch interface id (interface map entry 0x00410b80)
static const GUID IID_IOwnerKitAutoProxy = {0xeba87837, 0xc7b6, 0x11d1, {0x95, 0x16, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};

const CRuntimeClass COwnerKitAutoProxy::classCOwnerKitAutoProxy = {
    "COwnerKitAutoProxy", sizeof(COwnerKitAutoProxy), 0xFFFF, &COwnerKitAutoProxy::CreateObject,
    &COwnerKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY COwnerKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP COwnerKitAutoProxy::messageMap = {&COwnerKitAutoProxy::_GetBaseMessageMap,
                                                   &COwnerKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY COwnerKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&COwnerKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT COwnerKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD COwnerKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP COwnerKitAutoProxy::dispatchMap = {&COwnerKitAutoProxy::_GetBaseDispatchMap,
                                                     &COwnerKitAutoProxy::_dispatchEntries[0],
                                                     &COwnerKitAutoProxy::_dispatchEntryCount,
                                                     &COwnerKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY COwnerKitAutoProxy::_interfaceEntries[] = {
    {&IID_IOwnerKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP COwnerKitAutoProxy::interfaceMap = {&COwnerKitAutoProxy::_GetBaseInterfaceMap,
                                                           &COwnerKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance TRUE (dynamic initializer 0x0040ac10 pushes 1 at 0x0040ac15, as BreedersKit.exe's /
// ObservationKit.exe's; HealthKit.exe / ScienceKit.exe: FALSE)
COleObjectFactory COwnerKitAutoProxy::factory(CLSID_OwnerKitAutoProxy, (CRuntimeClass*)&COwnerKitAutoProxy::classCOwnerKitAutoProxy,
                                              TRUE, "C2_Owner.OLE");

// Creates a new automation object when the game asks for one (IMPLEMENT_DYNCREATE).
// 0x0040aa50
CObject* __stdcall COwnerKitAutoProxy::CreateObject()
{
    return new COwnerKitAutoProxy;
}

// MFC runtime-class plumbing: the base class is CCmdTarget.
// 0x0040aab0
CRuntimeClass* __stdcall COwnerKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class plumbing.
// 0x0040aac0
CRuntimeClass* COwnerKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COwnerKitAutoProxy::classCOwnerKitAutoProxy;
}

// Enables OLE automation and keeps the application alive while the game holds the object.
// 0x0040aad0
COwnerKitAutoProxy::COwnerKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Releases the application lock taken by the constructor.
// 0x0040ab40
COwnerKitAutoProxy::~COwnerKitAutoProxy()
{
    AfxOleUnlockApp();
}

// Default final-release handling (deletes the object).
// 0x0040ab90
void COwnerKitAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// MFC message-map plumbing: the base map is CCmdTarget's.
// 0x0040aba0
const AFX_MSGMAP* __stdcall COwnerKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map plumbing.
// 0x0040abb0
const AFX_MSGMAP* COwnerKitAutoProxy::GetMessageMap() const
{
    return &COwnerKitAutoProxy::messageMap;
}

// MFC dispatch-map plumbing: the base map is CCmdTarget's.
// 0x0040abc0
const AFX_DISPMAP* __stdcall COwnerKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map plumbing.
// 0x0040abd0
const AFX_DISPMAP* COwnerKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// MFC interface-map plumbing: the base map is CCmdTarget's.
// 0x0040abe0
const AFX_INTERFACEMAP* __stdcall COwnerKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map plumbing.
// 0x0040abf0
const AFX_INTERFACEMAP* COwnerKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// Entry point for the game: forwards the message bytes in the VARIANT's lVal to the sheet (CBaseSheet::HandleMessage).
// 0x0040ac60
BOOL COwnerKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    if (message == NULL)
        return FALSE;
    long value = message->lVal;
    COwnerKitApp* app = (COwnerKitApp*)AfxGetApp();
    if (app != NULL && app->m_pSheet != NULL)
        app->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}

