// HealthKit.exe OLE automation object "C2_Health.OLE" (the same code as in ScienceKit.exe / ObservationKit.exe): the
// game starts the kit through it and sends its messages through Communicate.
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401330 the EH unwind action of CreateObject
// (operator delete), 0x004097f0 scalar deleting destructor, 0x004098f0 / 0x00409900 the dynamic
// initializer of `factory`, ChroniclesKit.exe 0x00401210 its atexit registration and ChroniclesKit.exe 0x00401220 the atexit destructor
// call (guard flag byte ChroniclesKit.exe 0x0040f5d8). 0x00401340 / 0x00401350 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CHealthKitAutoProxy)
// RE_HOOK(CreateObject, 0x00409720)
// RE_HOOK(_GetBaseClass, 0x00409780)
// RE_HOOK(GetRuntimeClass, 0x00409790)
// RE_HOOK(CHealthKitAutoProxy, 0x004097a0)
// RE_HOOK(~CHealthKitAutoProxy, 0x00409810)
// RE_HOOK(OnFinalRelease, 0x00409860)
// RE_HOOK(_GetBaseMessageMap, 0x00409890)
// RE_HOOK(GetMessageMap, 0x004098a0)
// RE_HOOK(_GetBaseDispatchMap, 0x004098b0)
// RE_HOOK(GetDispatchMap, 0x004098c0)
// RE_HOOK(_GetBaseInterfaceMap, 0x004098d0)
// RE_HOOK(GetInterfaceMap, 0x004098e0)
// RE_HOOK(Communicate, 0x00409950)

// {11E467D0-B824-11D1-9507-0060B07BEC58} at 0x00411750: class id of "C2_Health.OLE"
static const GUID CLSID_HealthKitAutoProxy = {0x11e467d0, 0xb824, 0x11d1, {0x95, 0x07, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {11E467D1-B824-11D1-9507-0060B07BEC58} at 0x00411728: dispatch interface id
static const GUID IID_IHealthKitAutoProxy = {0x11e467d1, 0xb824, 0x11d1, {0x95, 0x07, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};

const CRuntimeClass CHealthKitAutoProxy::classCHealthKitAutoProxy = {
    "CHealthKitAutoProxy", sizeof(CHealthKitAutoProxy), 0xFFFF, &CHealthKitAutoProxy::CreateObject,
    &CHealthKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CHealthKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CHealthKitAutoProxy::messageMap = {&CHealthKitAutoProxy::_GetBaseMessageMap,
                                                   &CHealthKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CHealthKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CHealthKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CHealthKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CHealthKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CHealthKitAutoProxy::dispatchMap = {&CHealthKitAutoProxy::_GetBaseDispatchMap,
                                                     &CHealthKitAutoProxy::_dispatchEntries[0],
                                                     &CHealthKitAutoProxy::_dispatchEntryCount,
                                                     &CHealthKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CHealthKitAutoProxy::_interfaceEntries[] = {
    {&IID_IHealthKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CHealthKitAutoProxy::interfaceMap = {&CHealthKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CHealthKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance FALSE (dynamic initializer 0x00409900 pushes 0, as ScienceKit.exe's; ObservationKit.exe: TRUE)
COleObjectFactory CHealthKitAutoProxy::factory(CLSID_HealthKitAutoProxy, (CRuntimeClass*)&CHealthKitAutoProxy::classCHealthKitAutoProxy,
                                              FALSE, "C2_Health.OLE");

// Creates the automation object for the OLE factory (IMPLEMENT_DYNCREATE).
// 0x00409720
CObject* __stdcall CHealthKitAutoProxy::CreateObject()
{
    return new CHealthKitAutoProxy;
}

// MFC runtime-class plumbing: the base class is CCmdTarget.
// 0x00409780
CRuntimeClass* __stdcall CHealthKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class plumbing.
// 0x00409790
CRuntimeClass* CHealthKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CHealthKitAutoProxy::classCHealthKitAutoProxy;
}

// Turns on automation and keeps the application alive while the game holds the object.
// 0x004097a0
CHealthKitAutoProxy::CHealthKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Lets the application close again.
// 0x00409810
CHealthKitAutoProxy::~CHealthKitAutoProxy()
{
    AfxOleUnlockApp();
}

// The game let go of the kit: closes the main window.
// 0x00409860: the game released its last reference to the kit's automation object: the kit closes its window
// (ObservationKit.exe's only forwards to CCmdTarget)
void CHealthKitAutoProxy::OnFinalRelease()
{
    CWnd* mainWnd = AfxGetApp()->m_pMainWnd;
    if (mainWnd != NULL) {
        ::PostMessage(mainWnd->m_hWnd, WM_CLOSE, 0, 0);
    }
    CCmdTarget::OnFinalRelease();
}

// MFC message-map plumbing: the base map is CCmdTarget's.
// 0x00409890
const AFX_MSGMAP* __stdcall CHealthKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map plumbing.
// 0x004098a0
const AFX_MSGMAP* CHealthKitAutoProxy::GetMessageMap() const
{
    return &CHealthKitAutoProxy::messageMap;
}

// MFC dispatch-map plumbing: the base map is CCmdTarget's.
// 0x004098b0
const AFX_DISPMAP* __stdcall CHealthKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map plumbing.
// 0x004098c0
const AFX_DISPMAP* CHealthKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// MFC interface-map plumbing: the base map is CCmdTarget's.
// 0x004098d0
const AFX_INTERFACEMAP* __stdcall CHealthKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map plumbing.
// 0x004098e0
const AFX_INTERFACEMAP* CHealthKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// Automation method "Communicate": passes the game's 4-byte message to the sheet (CBaseSheet::HandleMessage).
// 0x00409950
BOOL CHealthKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    if (message == NULL) {
        return FALSE;
    }
    CBaseSheet* pSheet = ((CHealthKitApp*)AfxGetApp())->m_pSheet;
    if (pSheet == NULL) {
        return FALSE;
    }
    long value = message->lVal;
    pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}

