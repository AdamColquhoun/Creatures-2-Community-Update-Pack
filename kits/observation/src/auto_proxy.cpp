// ObservationKit.exe OLE automation object "C2_Observation.OLE": the COM entry point through which the running game
// sends messages to the kit (shared kit code, as in the other kits). Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401af0 the EH unwind action of CreateObject
// (operator delete), 0x00407930 scalar deleting destructor, 0x00407a10 / 0x00407a20 the dynamic
// initializer of `factory`, its atexit registration and atexit destructor call (in ChroniclesKit.exe these are 0x00401210, 0x00401220,
// guard flag byte 0x0040f5d8). 0x00401b00 / 0x00401b10 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CObservationKitAutoProxy)
// RE_HOOK(CreateObject, 0x00407860)
// RE_HOOK(_GetBaseClass, 0x004078c0)
// RE_HOOK(GetRuntimeClass, 0x004078d0)
// RE_HOOK(CObservationKitAutoProxy, 0x004078e0)
// RE_HOOK(~CObservationKitAutoProxy, 0x00407950)
// RE_HOOK(OnFinalRelease, 0x004079a0)
// RE_HOOK(_GetBaseMessageMap, 0x004079b0)
// RE_HOOK(GetMessageMap, 0x004079c0)
// RE_HOOK(_GetBaseDispatchMap, 0x004079d0)
// RE_HOOK(GetDispatchMap, 0x004079e0)
// RE_HOOK(_GetBaseInterfaceMap, 0x004079f0)
// RE_HOOK(GetInterfaceMap, 0x00407a00)
// RE_HOOK(Communicate, 0x00407a70)

// {DADE5D23-86BA-11D1-BA2F-0060084C69DB} at 0x0040c488: class id of "C2_Observation.OLE"
static const GUID CLSID_ObservationKitAutoProxy = {0xdade5d23, 0x86ba, 0x11d1, {0xba, 0x2f, 0x00, 0x60, 0x08, 0x4c, 0x69, 0xdb}};
// {DADE5D25-86BA-11D1-BA2F-0060084C69DB} at 0x0040c460: dispatch interface id
static const GUID IID_IObservationKitAutoProxy = {0xdade5d25, 0x86ba, 0x11d1, {0xba, 0x2f, 0x00, 0x60, 0x08, 0x4c, 0x69, 0xdb}};

const CRuntimeClass CObservationKitAutoProxy::classCObservationKitAutoProxy = {
    "CObservationKitAutoProxy", sizeof(CObservationKitAutoProxy), 0xFFFF, &CObservationKitAutoProxy::CreateObject,
    &CObservationKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CObservationKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CObservationKitAutoProxy::messageMap = {&CObservationKitAutoProxy::_GetBaseMessageMap,
                                                   &CObservationKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CObservationKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CObservationKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CObservationKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CObservationKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CObservationKitAutoProxy::dispatchMap = {&CObservationKitAutoProxy::_GetBaseDispatchMap,
                                                     &CObservationKitAutoProxy::_dispatchEntries[0],
                                                     &CObservationKitAutoProxy::_dispatchEntryCount,
                                                     &CObservationKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CObservationKitAutoProxy::_interfaceEntries[] = {
    {&IID_IObservationKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CObservationKitAutoProxy::interfaceMap = {&CObservationKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CObservationKitAutoProxy::_interfaceEntries[0]};

// The OLE class factory (IMPLEMENT_OLECREATE) that lets the game create this object by its ProgID.
COleObjectFactory CObservationKitAutoProxy::factory(CLSID_ObservationKitAutoProxy, (CRuntimeClass*)&CObservationKitAutoProxy::classCObservationKitAutoProxy,
                                              TRUE, "C2_Observation.OLE");

// Creates the automation object for the OLE factory (IMPLEMENT_DYNCREATE).
// 0x00407860
CObject* __stdcall CObservationKitAutoProxy::CreateObject()
{
    return new CObservationKitAutoProxy;
}

// MFC runtime-class plumbing: the base class is CCmdTarget.
// 0x004078c0
CRuntimeClass* __stdcall CObservationKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class plumbing.
// 0x004078d0
CRuntimeClass* CObservationKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CObservationKitAutoProxy::classCObservationKitAutoProxy;
}

// Turns on automation and keeps the application alive while the game holds the object.
// 0x004078e0
CObservationKitAutoProxy::CObservationKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Lets the application close again.
// 0x00407950
CObservationKitAutoProxy::~CObservationKitAutoProxy()
{
    AfxOleUnlockApp();
}

// The game let go of the object. ObservationKit.exe only forwards to CCmdTarget (other kits close their window here).
// 0x004079a0
void CObservationKitAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// MFC message-map plumbing: the base map is CCmdTarget's.
// 0x004079b0
const AFX_MSGMAP* __stdcall CObservationKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map plumbing.
// 0x004079c0
const AFX_MSGMAP* CObservationKitAutoProxy::GetMessageMap() const
{
    return &CObservationKitAutoProxy::messageMap;
}

// MFC dispatch-map plumbing: the base map is CCmdTarget's.
// 0x004079d0
const AFX_DISPMAP* __stdcall CObservationKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map plumbing.
// 0x004079e0
const AFX_DISPMAP* CObservationKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// MFC interface-map plumbing: the base map is CCmdTarget's.
// 0x004079f0
const AFX_INTERFACEMAP* __stdcall CObservationKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map plumbing.
// 0x00407a00
const AFX_INTERFACEMAP* CObservationKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// Automation method "Communicate": passes the game's 4-byte message to the sheet (CBaseSheet::HandleMessage).
// 0x00407a70
BOOL CObservationKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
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
    CObservationKitApp* app = (CObservationKitApp*)AfxGetApp();
    if (app == NULL || app->m_pSheet == NULL)
        return FALSE;
    app->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}
