// InjectorKit.exe OLE automation object "C2_Injector.OLE": lets the running game send messages to the kit. The code
// matches EcologyKit.exe's (CreateObject as OwnerKit.exe's, OnFinalRelease as HealthKit.exe's), itself shared with
// OwnerKit.exe / BreedersKit.exe / ObservationKit.exe.
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401560 the EH unwind action of CreateObject
// (operator delete), 0x00407880 scalar deleting destructor, 0x00407980 / 0x00407990 the dynamic
// initializer of `factory`, 0x004079b0 its atexit registration and 0x004079c0 the atexit destructor call (guard flag
// byte 0x00410728). 0x004015e0 / 0x00401550 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CInjectorKitAutoProxy)
// RE_HOOK(_GetBaseClass, 0x00407810)
// RE_HOOK(GetRuntimeClass, 0x00407820)
// RE_HOOK(CInjectorKitAutoProxy, 0x00407830)
// RE_HOOK(~CInjectorKitAutoProxy, 0x004078a0)
// RE_HOOK(_GetBaseMessageMap, 0x00407920)
// RE_HOOK(GetMessageMap, 0x00407930)
// RE_HOOK(_GetBaseDispatchMap, 0x00407940)
// RE_HOOK(GetDispatchMap, 0x00407950)
// RE_HOOK(_GetBaseInterfaceMap, 0x00407960)
// RE_HOOK(GetInterfaceMap, 0x00407970)
// RE_HOOK(Communicate, 0x004079e0)
// RE_HOOK(CreateObject, 0x004077b0)  // from OwnerKit.exe
// RE_HOOK(OnFinalRelease, 0x004078f0)  // from HealthKit.exe

// {FB93D142-BF34-11D1-950F-0060B07BEC58} at 0x0040cfb8: class id of "C2_Injector.OLE"
static const GUID CLSID_InjectorKitAutoProxy = {0xfb93d142, 0xbf34, 0x11d1, {0x95, 0x0f, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {FB93D144-BF34-11D1-950F-0060B07BEC58} at 0x0040cf90: dispatch interface id (interface map 0x0040cfa0, entry 0x0040cfa8)
static const GUID IID_IInjectorKitAutoProxy = {0xfb93d144, 0xbf34, 0x11d1, {0x95, 0x0f, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};

const CRuntimeClass CInjectorKitAutoProxy::classCInjectorKitAutoProxy = {
    "CInjectorKitAutoProxy", sizeof(CInjectorKitAutoProxy), 0xFFFF, &CInjectorKitAutoProxy::CreateObject,
    &CInjectorKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CInjectorKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CInjectorKitAutoProxy::messageMap = {&CInjectorKitAutoProxy::_GetBaseMessageMap,
                                                   &CInjectorKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CInjectorKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CInjectorKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CInjectorKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CInjectorKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CInjectorKitAutoProxy::dispatchMap = {&CInjectorKitAutoProxy::_GetBaseDispatchMap,
                                                     &CInjectorKitAutoProxy::_dispatchEntries[0],
                                                     &CInjectorKitAutoProxy::_dispatchEntryCount,
                                                     &CInjectorKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CInjectorKitAutoProxy::_interfaceEntries[] = {
    {&IID_IInjectorKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CInjectorKitAutoProxy::interfaceMap = {&CInjectorKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CInjectorKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance FALSE (dynamic initializer 0x00407990 pushes 0 at 0x00407995, as EcologyKit.exe's /
// HealthKit.exe's / ScienceKit.exe's; OwnerKit.exe / BreedersKit.exe / ObservationKit.exe: TRUE)
COleObjectFactory CInjectorKitAutoProxy::factory(CLSID_InjectorKitAutoProxy, (CRuntimeClass*)&CInjectorKitAutoProxy::classCInjectorKitAutoProxy,
                                              FALSE, "C2_Injector.OLE");

// MFC factory hook: makes a new proxy when the game connects.
// 0x004077b0
CObject* __stdcall CInjectorKitAutoProxy::CreateObject()
{
    return new CInjectorKitAutoProxy;
}

// DECLARE_DYNCREATE plumbing: the base class is CCmdTarget.
// 0x00407810
CRuntimeClass* __stdcall CInjectorKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// Returns this class's runtime-class record.
// 0x00407820
CRuntimeClass* CInjectorKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CInjectorKitAutoProxy::classCInjectorKitAutoProxy;
}

// Turns on automation and keeps the application alive while the game holds the object.
// 0x00407830
CInjectorKitAutoProxy::CInjectorKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Releases the application lock taken by the constructor.
// 0x004078a0
CInjectorKitAutoProxy::~CInjectorKitAutoProxy()
{
    AfxOleUnlockApp();
}

// Closes the kit when the game lets go of it (for example when the game quits).
// 0x004078f0: the game released its last reference to the kit's automation object: the kit closes its window
// (ObservationKit.exe's only forwards to CCmdTarget)
void CInjectorKitAutoProxy::OnFinalRelease()
{
    CWnd* mainWnd = AfxGetApp()->m_pMainWnd;
    if (mainWnd != NULL) {
        ::PostMessage(mainWnd->m_hWnd, WM_CLOSE, 0, 0);
    }
    CCmdTarget::OnFinalRelease();
}

// Message-map plumbing: the base map is CCmdTarget's.
// 0x00407920
const AFX_MSGMAP* __stdcall CInjectorKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// Returns this class's (empty) message map.
// 0x00407930
const AFX_MSGMAP* CInjectorKitAutoProxy::GetMessageMap() const
{
    return &CInjectorKitAutoProxy::messageMap;
}

// Dispatch-map plumbing: the base map is CCmdTarget's.
// 0x00407940
const AFX_DISPMAP* __stdcall CInjectorKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// Returns this class's dispatch map (the single method "Communicate").
// 0x00407950
const AFX_DISPMAP* CInjectorKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// Interface-map plumbing: the base map is CCmdTarget's.
// 0x00407960
const AFX_INTERFACEMAP* __stdcall CInjectorKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// Returns this class's interface map.
// 0x00407970
const AFX_INTERFACEMAP* CInjectorKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// Called by the game: hands the message's 32-bit value to the main sheet as four bytes; always reports success.
// 0x004079e0
BOOL CInjectorKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    if (message == NULL) {
        return FALSE;
    }
    CBaseSheet* pSheet = ((CInjectorKitApp*)AfxGetApp())->m_pSheet;
    if (pSheet == NULL) {
        return FALSE;
    }
    long value = message->lVal;
    pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}
