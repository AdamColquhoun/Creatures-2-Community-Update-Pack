// ChroniclesKit.exe OLE automation object "C2_Chronicles.OLE": receives calls from the running game.
// Class declaration: src/auto_proxy.h. Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP,
// BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401060 the EH unwind action of CreateObject
// (operator delete), 0x00401100 scalar deleting destructor, 0x004011e0 / 0x004011f0 the dynamic
// initializer of `factory`, 0x00401210 its atexit registration and 0x00401220 the atexit destructor
// call (guard flag byte 0x0040f5d8). 0x004010e0 / 0x004010f0 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CChroniclesKitAutoProxy)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(_GetBaseClass, 0x00401070)
// RE_HOOK(GetRuntimeClass, 0x00401080)
// RE_HOOK(CChroniclesKitAutoProxy, 0x00401090)
// RE_HOOK(~CChroniclesKitAutoProxy, 0x00401120)
// RE_HOOK(OnFinalRelease, 0x00401170)
// RE_HOOK(_GetBaseMessageMap, 0x00401180)
// RE_HOOK(GetMessageMap, 0x00401190)
// RE_HOOK(_GetBaseDispatchMap, 0x004011a0)
// RE_HOOK(GetDispatchMap, 0x004011b0)
// RE_HOOK(_GetBaseInterfaceMap, 0x004011c0)
// RE_HOOK(GetInterfaceMap, 0x004011d0)
// RE_HOOK(Communicate, 0x00401240)

// {27B77B95-C48D-11D1-9514-0060B07BEC58} at 0x0040b5b8: class id of "C2_Chronicles.OLE"
static const GUID CLSID_ChroniclesKitAutoProxy = {0x27b77b95, 0xc48d, 0x11d1, {0x95, 0x14, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {27B77B97-C48D-11D1-9514-0060B07BEC58} at 0x0040b590: dispatch interface id
static const GUID IID_IChroniclesKitAutoProxy = {0x27b77b97, 0xc48d, 0x11d1, {0x95, 0x14, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};

const CRuntimeClass CChroniclesKitAutoProxy::classCChroniclesKitAutoProxy = {
    "CChroniclesKitAutoProxy", sizeof(CChroniclesKitAutoProxy), 0xFFFF, &CChroniclesKitAutoProxy::CreateObject,
    &CChroniclesKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CChroniclesKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CChroniclesKitAutoProxy::messageMap = {&CChroniclesKitAutoProxy::_GetBaseMessageMap,
                                                   &CChroniclesKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CChroniclesKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CChroniclesKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CChroniclesKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CChroniclesKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CChroniclesKitAutoProxy::dispatchMap = {&CChroniclesKitAutoProxy::_GetBaseDispatchMap,
                                                     &CChroniclesKitAutoProxy::_dispatchEntries[0],
                                                     &CChroniclesKitAutoProxy::_dispatchEntryCount,
                                                     &CChroniclesKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CChroniclesKitAutoProxy::_interfaceEntries[] = {
    {&IID_IChroniclesKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CChroniclesKitAutoProxy::interfaceMap = {&CChroniclesKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CChroniclesKitAutoProxy::_interfaceEntries[0]};

COleObjectFactory CChroniclesKitAutoProxy::factory(CLSID_ChroniclesKitAutoProxy, (CRuntimeClass*)&CChroniclesKitAutoProxy::classCChroniclesKitAutoProxy,
                                              TRUE, "C2_Chronicles.OLE");

// MFC factory: makes a proxy when the game connects.
// 0x00401000
CObject* __stdcall CChroniclesKitAutoProxy::CreateObject()
{
    return new CChroniclesKitAutoProxy;
}

// The base class record (CCmdTarget).
// 0x00401070
CRuntimeClass* __stdcall CChroniclesKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// Returns the class record for MFC run-time type checks.
// 0x00401080
CRuntimeClass* CChroniclesKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CChroniclesKitAutoProxy::classCChroniclesKitAutoProxy;
}

// Turns on automation and keeps the kit running while the game holds this object.
// 0x00401090
CChroniclesKitAutoProxy::CChroniclesKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Releases the hold taken by the constructor.
// 0x00401120
CChroniclesKitAutoProxy::~CChroniclesKitAutoProxy()
{
    AfxOleUnlockApp();
}

// Default final-release handling (deletes the object).
// 0x00401170
void CChroniclesKitAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// The base message map (CCmdTarget's).
// 0x00401180
const AFX_MSGMAP* __stdcall CChroniclesKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// Returns this class's (empty) message map.
// 0x00401190
const AFX_MSGMAP* CChroniclesKitAutoProxy::GetMessageMap() const
{
    return &CChroniclesKitAutoProxy::messageMap;
}

// The base dispatch map (CCmdTarget's).
// 0x004011a0
const AFX_DISPMAP* __stdcall CChroniclesKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// Returns this class's dispatch map (the Communicate method).
// 0x004011b0
const AFX_DISPMAP* CChroniclesKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// The base interface map (CCmdTarget's).
// 0x004011c0
const AFX_INTERFACEMAP* __stdcall CChroniclesKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// Returns this class's interface map (the dispatch interface).
// 0x004011d0
const AFX_INTERFACEMAP* CChroniclesKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// Called by the game: forwards the 4-byte event code in the VARIANT to the Chronicles window (CBaseSheet::HandleMessage).
// FIXED (was ORIGINAL QUIRK): validate VARIANT pointer / type (VT_I4 or VT_I4|VT_BYREF) and sheet pointer before dispatching
// 0x00401240
BOOL CChroniclesKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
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
    CChroniclesKitApp* app = (CChroniclesKitApp*)AfxGetApp();
    if (app == NULL || app->m_pSheet == NULL) {
        return FALSE;
    }
    app->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}
