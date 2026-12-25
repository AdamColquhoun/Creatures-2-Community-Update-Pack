// Hatchery.exe OLE automation object "C2_Hatchery.OLE": the entry point the running game uses to talk to the
// Hatchery (its one method, Communicate, passes the applet id and pause state). Declaration: auto_proxy.h. Expanded
// from IMPLEMENT_DYNCREATE, BEGIN_MESSAGE_MAP, BEGIN_DISPATCH_MAP, BEGIN_INTERFACE_MAP and IMPLEMENT_OLECREATE
// (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004010d0 scalar deleting destructor,
// 0x004011c0 dynamic initializer of `factory`, 0x004011e0 its atexit registration and
// 0x004011f0 the atexit destructor call (guard flag byte 0x0040a5d8).
#include <windows.h>
#include "auto_proxy.h"
#include "hatchery_wnd.h"

// RE_CLASS(CHatcheryAutoProxy)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(_GetBaseClass, 0x00401060)
// RE_HOOK(GetRuntimeClass, 0x00401070)
// RE_HOOK(CHatcheryAutoProxy, 0x00401080)
// RE_HOOK(~CHatcheryAutoProxy, 0x004010f0)
// RE_HOOK(OnFinalRelease, 0x00401140)
// RE_HOOK(_GetBaseMessageMap, 0x00401150)
// RE_HOOK(GetMessageMap, 0x00401160)
// RE_HOOK(_GetBaseDispatchMap, 0x00401170)
// RE_HOOK(GetDispatchMap, 0x00401180)
// RE_HOOK(_GetBaseInterfaceMap, 0x00401190)
// RE_HOOK(GetInterfaceMap, 0x004011a0)
// RE_HOOK(Communicate, 0x00401210)

// {6AF354FD-05BA-11D2-955A-0060B07BEC58} at 0x00408448: class id of "C2_Hatchery.OLE"
static const GUID CLSID_HatcheryAutoProxy = {0x6af354fd, 0x05ba, 0x11d2, {0x95, 0x5a, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};
// {6AF354FF-05BA-11D2-955A-0060B07BEC58} at 0x00408420: dispatch interface id
static const GUID IID_IHatcheryAutoProxy = {0x6af354ff, 0x05ba, 0x11d2, {0x95, 0x5a, 0x00, 0x60, 0xb0, 0x7b, 0xec, 0x58}};

const CRuntimeClass CHatcheryAutoProxy::classCHatcheryAutoProxy = {
    "CHatcheryAutoProxy", sizeof(CHatcheryAutoProxy), 0xFFFF, &CHatcheryAutoProxy::CreateObject,
    &CHatcheryAutoProxy::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CHatcheryAutoProxy::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CHatcheryAutoProxy::messageMap = {&CHatcheryAutoProxy::_GetBaseMessageMap,
                                                   &CHatcheryAutoProxy::_messageEntries[0]};

const AFX_DISPMAP_ENTRY CHatcheryAutoProxy::_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(VARIANT*, VARIANT*))&CHatcheryAutoProxy::Communicate, (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 0x18 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
UINT CHatcheryAutoProxy::_dispatchEntryCount = (UINT)-1;
DWORD CHatcheryAutoProxy::_dwStockPropMask = (DWORD)-1;
const AFX_DISPMAP CHatcheryAutoProxy::dispatchMap = {&CHatcheryAutoProxy::_GetBaseDispatchMap,
                                                     &CHatcheryAutoProxy::_dispatchEntries[0],
                                                     &CHatcheryAutoProxy::_dispatchEntryCount,
                                                     &CHatcheryAutoProxy::_dwStockPropMask};

const AFX_INTERFACEMAP_ENTRY CHatcheryAutoProxy::_interfaceEntries[] = {
    {&IID_IHatcheryAutoProxy, 0x10 /* offsetof(CCmdTarget, m_xDispatch) */}, {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CHatcheryAutoProxy::interfaceMap = {&CHatcheryAutoProxy::_GetBaseInterfaceMap,
                                                           &CHatcheryAutoProxy::_interfaceEntries[0]};

COleObjectFactory CHatcheryAutoProxy::factory(CLSID_HatcheryAutoProxy, (CRuntimeClass*)&CHatcheryAutoProxy::classCHatcheryAutoProxy,
                                              TRUE, "C2_Hatchery.OLE");

// MFC dynamic creation: the class factory calls this when the game connects.
// 0x00401000
CObject* __stdcall CHatcheryAutoProxy::CreateObject()
{
    return new CHatcheryAutoProxy;
}

// Runtime-class link to the base, CCmdTarget.
// 0x00401060
CRuntimeClass* __stdcall CHatcheryAutoProxy::_GetBaseClass()
{
    return RUNTIME_CLASS(CCmdTarget);
}

// MFC runtime-class getter.
// 0x00401070
CRuntimeClass* CHatcheryAutoProxy::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CHatcheryAutoProxy::classCHatcheryAutoProxy;
}

// Enables automation and keeps the application alive while the game holds the object.
// 0x00401080
CHatcheryAutoProxy::CHatcheryAutoProxy()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Releases the application lock taken by the constructor.
// 0x004010f0
CHatcheryAutoProxy::~CHatcheryAutoProxy()
{
    AfxOleUnlockApp();
}

// Called when the last OLE reference goes; default behaviour (deletes the object).
// 0x00401140
void CHatcheryAutoProxy::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// Base-class link for the message map chain.
// 0x00401150
const AFX_MSGMAP* __stdcall CHatcheryAutoProxy::_GetBaseMessageMap()
{
    return &CCmdTarget::messageMap;
}

// MFC message-map getter (no messages handled).
// 0x00401160
const AFX_MSGMAP* CHatcheryAutoProxy::GetMessageMap() const
{
    return &messageMap;
}

// Base-class link for the dispatch map chain.
// 0x00401170
const AFX_DISPMAP* __stdcall CHatcheryAutoProxy::_GetBaseDispatchMap()
{
    return &CCmdTarget::dispatchMap;
}

// MFC dispatch-map getter (the Communicate method).
// 0x00401180
const AFX_DISPMAP* CHatcheryAutoProxy::GetDispatchMap() const
{
    return &dispatchMap;
}

// Base-class link for the interface map chain.
// 0x00401190
const AFX_INTERFACEMAP* __stdcall CHatcheryAutoProxy::_GetBaseInterfaceMap()
{
    return &CCmdTarget::interfaceMap;
}

// MFC interface-map getter.
// 0x004011a0
const AFX_INTERFACEMAP* CHatcheryAutoProxy::GetInterfaceMap() const
{
    return &interfaceMap;
}

// The game's message to the Hatchery, packed into the bytes of a long: byte 0 is the command (1 or 2); command 1
// with sub-command 3 carries this applet's id; a '\n' byte followed by a non-zero byte means the game is paused.
// ORIGINAL QUIRK: reply is never written and the call always returns TRUE.
// 0x00401210
BOOL CHatcheryAutoProxy::Communicate(VARIANT* message, VARIANT* reply)
{
    if (message == NULL) {
        return TRUE;
    }
    long value = message->lVal;
    char* p = (char*)&value + 1;
    char* end = (char*)&value + sizeof(value);
    CHatcheryApp* app = (CHatcheryApp*)AfxGetApp();
    CHatcheryWnd* wnd = (app != NULL) ? app->m_pHatcheryWnd : NULL;
    if (wnd == NULL) {
        return TRUE;
    }

    if ((value & 0xff) == 1) {
        if (*p++ == 3) {
            wnd->m_field40 = (BYTE)*p++;
        }
    } else if ((value & 0xff) != 2) {
        return TRUE;
    }

    // FIXED (was ORIGINAL BUG): ensure p and p[1] both lie within `value` before reading (after command 1 /
    // sub-command 3, p points at the last byte of value).
    if (p + 1 < end && *p == '\n') {
        if (p[1] != 0) {
            wnd->m_gamePaused = TRUE;
            return TRUE;
        }
        wnd->m_gamePaused = FALSE;
    }
    return TRUE;
}
