// NeuroscienceKit.exe OLE automation object "C2_NeuroScience.OLE": the game calls its Communicate method to tell the
// kit about events (creature selected, game paused, applet id). The same AppWizard-style code as in the other kits
// (this unit follows GraveyardKit.exe / InjectorKit.exe / EcologyKit.exe; CreateObject as OwnerKit.exe's,
// OnFinalRelease as EcologyKit.exe's).
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00408d50 scalar deleting destructor, 0x00408e30 / 0x00408e40 the
// dynamic initializer of `factory`, 0x00408e60 its atexit registration and 0x00408e70 the atexit destructor call (guard
// flag byte 0x00412670). 0x004010c0 / 0x004010d0 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CNeuroKitAutoProxy)
// RE_HOOK(_GetBaseClass, 0x00408ce0)
// RE_HOOK(GetRuntimeClass, 0x00408cf0)
// RE_HOOK(CNeuroKitAutoProxy, 0x00408d00)
// RE_HOOK(~CNeuroKitAutoProxy, 0x00408d70)
// RE_HOOK(_GetBaseMessageMap, 0x00408dd0)
// RE_HOOK(GetMessageMap, 0x00408de0)
// RE_HOOK(_GetBaseDispatchMap, 0x00408df0)
// RE_HOOK(GetDispatchMap, 0x00408e00)
// RE_HOOK(_GetBaseInterfaceMap, 0x00408e10)
// RE_HOOK(GetInterfaceMap, 0x00408e20)
// RE_HOOK(Communicate, 0x00408e90)
// RE_HOOK(CreateObject, 0x00408c80)
// RE_HOOK(OnFinalRelease, 0x00408dc0)

// {3C001780-A161-11D1-94E6-0060B07BEC58} at 0x0040d788: class id of "C2_NeuroScience.OLE" (pushed at 0x00408e4c)
static const GUID CLSID_NeuroKitAutoProxy = {0x3c001780, 0xa161, 0x11d1, {0x94, 0xe6, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {DADE5D25-86BA-11D1-BA2F-0060084C69DB} at 0x0040d760: dispatch interface id (interface map 0x0040d770, entry 0x0040d778)
// ORIGINAL QUIRK: the dispatch IID is not of the kits' {...-0060B07BEC58} family (another machine's GUID)
static const GUID IID_INeuroKitAutoProxy = {0xdade5d25, 0x86ba, 0x11d1, {0xba, 0x2f, 0x00, 0x60, 0x08, 0x4c, 0x69, 0xdb}};

const CRuntimeClass CNeuroKitAutoProxy::classCNeuroKitAutoProxy = {
    "CNeuroKitAutoProxy", sizeof(CNeuroKitAutoProxy), 0xFFFF, &CNeuroKitAutoProxy::CreateObject,
    &CNeuroKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CNeuroKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNeuroKitAutoProxy::messageMap = {&CNeuroKitAutoProxy::_GetBaseMessageMap,
                                                   &CNeuroKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CNeuroKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CNeuroKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CNeuroKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CNeuroKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CNeuroKitAutoProxy::dispatchMap = {&CNeuroKitAutoProxy::_GetBaseDispatchMap,
                                                     &CNeuroKitAutoProxy::_dispatchEntries[0],
                                                     &CNeuroKitAutoProxy::_dispatchEntryCount,
                                                     &CNeuroKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CNeuroKitAutoProxy::_interfaceEntries[] = {
    {&IID_INeuroKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CNeuroKitAutoProxy::interfaceMap = {&CNeuroKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CNeuroKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance FALSE (dynamic initializer 0x00408e40 pushes 0 at 0x00408e45, as InjectorKit.exe's /
// EcologyKit.exe's / HealthKit.exe's / ScienceKit.exe's; GraveyardKit.exe / OwnerKit.exe / BreedersKit.exe / ObservationKit.exe: TRUE)
COleObjectFactory CNeuroKitAutoProxy::factory(CLSID_NeuroKitAutoProxy, (CRuntimeClass*)&CNeuroKitAutoProxy::classCNeuroKitAutoProxy,
                                              FALSE, "C2_NeuroScience.OLE");

// Creates a proxy object when the game connects to "C2_NeuroScience.OLE" (IMPLEMENT_DYNCREATE / OLECREATE).
// 0x00408c80
CObject* __stdcall CNeuroKitAutoProxy::CreateObject()
{
    return new CNeuroKitAutoProxy;
}

// MFC runtime-class plumbing: the base class is CCmdTarget.
// 0x00408ce0
CRuntimeClass* __stdcall CNeuroKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class plumbing.
// 0x00408cf0
CRuntimeClass* CNeuroKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CNeuroKitAutoProxy::classCNeuroKitAutoProxy;
}

// Turns on automation and keeps the program alive while the game holds the object.
// 0x00408d00
CNeuroKitAutoProxy::CNeuroKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Releases the hold on the program taken by the constructor.
// 0x00408d70
CNeuroKitAutoProxy::~CNeuroKitAutoProxy()
{
    AfxOleUnlockApp();
}

// Called when the game releases its last reference; the default deletes the object.
// 0x00408dc0
void CNeuroKitAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// MFC message-map plumbing: the base map is CCmdTarget's.
// 0x00408dd0
const AFX_MSGMAP* __stdcall CNeuroKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map plumbing.
// 0x00408de0
const AFX_MSGMAP* CNeuroKitAutoProxy::GetMessageMap() const
{
    return &CNeuroKitAutoProxy::messageMap;
}

// MFC dispatch-map plumbing: the base map is CCmdTarget's.
// 0x00408df0
const AFX_DISPMAP* __stdcall CNeuroKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map plumbing.
// 0x00408e00
const AFX_DISPMAP* CNeuroKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// MFC interface-map plumbing: the base map is CCmdTarget's.
// 0x00408e10
const AFX_INTERFACEMAP* __stdcall CNeuroKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map plumbing.
// 0x00408e20
const AFX_INTERFACEMAP* CNeuroKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// The game's one automation call: passes the 4-byte message in the VARIANT to the sheet's HandleMessage.
// ORIGINAL QUIRK: `reply` is never written, and TRUE is returned whatever the message.
// 0x00408e90
BOOL CNeuroKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    long value = message->lVal;
    ((CNeuroKitApp*)AfxGetApp())->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}
