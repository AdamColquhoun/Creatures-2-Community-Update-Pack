// ScienceKit.exe OLE automation object "C2_Science.OLE" (the same code as in the other kits): the game starts the kit
// through it and sends its messages through Communicate. Class declaration: src/auto_proxy.h.
// Expanded from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP, BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE
// (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401060 the EH unwind action of CreateObject
// (operator delete), 0x0040e4d0 scalar deleting destructor, 0x0040e5d0 / 0x0040e5e0 the dynamic
// initializer of `factory`, its atexit registration and atexit destructor call (identified in ChroniclesKit.exe at
// 0x00401210 / 0x00401220, guard flag byte 0x0040f5d8). 0x004010c0 / 0x004010d0 are folded empty CObject virtuals.
#include <windows.h>
#include "auto_proxy.h"
#include "kit_app.h"

// RE_CLASS(CScienceKitAutoProxy)
// RE_HOOK(CreateObject, 0x0040e400)
// RE_HOOK(_GetBaseClass, 0x0040e460)
// RE_HOOK(GetRuntimeClass, 0x0040e470)
// RE_HOOK(CScienceKitAutoProxy, 0x0040e480)
// RE_HOOK(~CScienceKitAutoProxy, 0x0040e4f0)
// RE_HOOK(OnFinalRelease, 0x0040e540)
// RE_HOOK(_GetBaseMessageMap, 0x0040e570)
// RE_HOOK(GetMessageMap, 0x0040e580)
// RE_HOOK(_GetBaseDispatchMap, 0x0040e590)
// RE_HOOK(GetDispatchMap, 0x0040e5a0)
// RE_HOOK(_GetBaseInterfaceMap, 0x0040e5b0)
// RE_HOOK(GetInterfaceMap, 0x0040e5c0)
// RE_HOOK(Communicate, 0x0040e630)

// {DADE5D33-86BA-11D1-BA2F-0060084C69DB} at 0x00417000: class id of "C2_Science.OLE"
static const GUID CLSID_ScienceKitAutoProxy = {0xdade5d33, 0x86ba, 0x11d1, {0xba, 0x2f, 0x00, 0x60, 0x08, 0x4c, 0x69, 0xdb}};
// {DADE5D35-86BA-11D1-BA2F-0060084C69DB} at 0x00416fd8: dispatch interface id
static const GUID IID_IScienceKitAutoProxy = {0xdade5d35, 0x86ba, 0x11d1, {0xba, 0x2f, 0x00, 0x60, 0x08, 0x4c, 0x69, 0xdb}};

const CRuntimeClass CScienceKitAutoProxy::classCScienceKitAutoProxy = {
    "CScienceKitAutoProxy", sizeof(CScienceKitAutoProxy), 0xFFFF, &CScienceKitAutoProxy::CreateObject,
    &CScienceKitAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CScienceKitAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CScienceKitAutoProxy::messageMap = {&CScienceKitAutoProxy::_GetBaseMessageMap,
                                                   &CScienceKitAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CScienceKitAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CScienceKitAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CScienceKitAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CScienceKitAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CScienceKitAutoProxy::dispatchMap = {&CScienceKitAutoProxy::_GetBaseDispatchMap,
                                                     &CScienceKitAutoProxy::_dispatchEntries[0],
                                                     &CScienceKitAutoProxy::_dispatchEntryCount,
                                                     &CScienceKitAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CScienceKitAutoProxy::_interfaceEntries[] = {
    {&IID_IScienceKitAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CScienceKitAutoProxy::interfaceMap = {&CScienceKitAutoProxy::_GetBaseInterfaceMap,
                                                           &CScienceKitAutoProxy::_interfaceEntries[0]};

// IMPLEMENT_OLECREATE with bMultiInstance FALSE (dynamic initializer 0x0040e5e0 pushes 0; ObservationKit.exe: TRUE)
COleObjectFactory CScienceKitAutoProxy::factory(CLSID_ScienceKitAutoProxy, (CRuntimeClass*)&CScienceKitAutoProxy::classCScienceKitAutoProxy,
                                              FALSE, "C2_Science.OLE");

// Creates the automation object when the game asks for "C2_Science.OLE" (IMPLEMENT_DYNCREATE).
// 0x0040e400
CObject* __stdcall CScienceKitAutoProxy::CreateObject()
{
    return new CScienceKitAutoProxy;
}

// MFC runtime-class plumbing: the base class is CCmdTarget.
// 0x0040e460
CRuntimeClass* __stdcall CScienceKitAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class plumbing.
// 0x0040e470
CRuntimeClass* CScienceKitAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CScienceKitAutoProxy::classCScienceKitAutoProxy;
}

// Turns on IDispatch support and keeps the kit running while the game holds the object.
// 0x0040e480
CScienceKitAutoProxy::CScienceKitAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Lets the kit exit once the object is gone.
// 0x0040e4f0
CScienceKitAutoProxy::~CScienceKitAutoProxy()
{
    AfxOleUnlockApp();
}

// 0x0040e540: the game released its last reference to the kit's automation object: the kit closes its window
// (ObservationKit.exe's only forwards to CCmdTarget)
void CScienceKitAutoProxy::OnFinalRelease()
{
    CWnd* mainWnd = AfxGetApp()->m_pMainWnd;
    if (mainWnd != NULL) {
        ::PostMessage(mainWnd->m_hWnd, WM_CLOSE, 0, 0);
    }
    CCmdTarget::OnFinalRelease();
}

// MFC message-map plumbing: no messages of its own.
// 0x0040e570
const AFX_MSGMAP* __stdcall CScienceKitAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map plumbing.
// 0x0040e580
const AFX_MSGMAP* CScienceKitAutoProxy::GetMessageMap() const
{
    return &CScienceKitAutoProxy::messageMap;
}

// MFC dispatch-map plumbing.
// 0x0040e590
const AFX_DISPMAP* __stdcall CScienceKitAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map plumbing.
// 0x0040e5a0
const AFX_DISPMAP* CScienceKitAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// MFC interface-map plumbing.
// 0x0040e5b0
const AFX_INTERFACEMAP* __stdcall CScienceKitAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map plumbing.
// 0x0040e5c0
const AFX_INTERFACEMAP* CScienceKitAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// The game's only call into the kit: hands the 4 message bytes to the property sheet. Always succeeds.
// 0x0040e630
BOOL CScienceKitAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    long value = message->lVal;
    ((CScienceKitApp*)AfxGetApp())->m_pSheet->HandleMessage((BYTE*)&value);
    return TRUE;
}

