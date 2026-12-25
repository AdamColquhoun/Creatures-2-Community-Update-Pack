// CSfcOLE: the game's OLE automation server, registered as "SFC2.OLE".
//
// This is the door through which the separate kit programs (Health Kit, Breeder's Kit, ...) and other tools
// reach the running game. A tool creates a CSfcOLE object, asks it for macro holders, loads CAOS scripts into
// them and runs them, and reads the text they produce. Each holder is a CMacroHolder (macro_holder.cpp) owning
// one Macro (macro.cpp). The handle a tool gets back is simply the holder's memory address, so the game trusts
// the tool to pass back only handles it was given.
//
// Two sets of methods do the same job: the "Macro" methods take VARIANTs, the "Command" methods take plain
// numbers and strings. Related files: sfc_ole.h, macro_holder.cpp, macro.cpp, sfc_app.cpp (OLE start-up),
// dde_server.cpp (the older DDE route into the game).
//
// Technical notes: IMPLEMENT_DYNCREATE(CSfcOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CSfcOLE, "SFC2.OLE", ...) expanded (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as
// source: 0x0044b540 / 0x0044b550 dynamic initializer of the class factory (COleObjectFactory constructor), 0x0044b570 /
// 0x0044b580 its atexit destructor, 0x0044b600 scalar deleting destructor, the exception frames.
#include <windows.h>
#include "sfc_ole.h"

// RE_CLASS(CSfcOLE)
// RE_HOOK(CreateObject, 0x0044b470)
// RE_HOOK(GetRuntimeClass, 0x0044b4e0)
// RE_HOOK(GetMessageMap, 0x0044b4f0)
// RE_HOOK(GetDispatchMap, 0x0044b510)
// RE_HOOK(GetInterfaceMap, 0x0044b530)
// RE_HOOK(CSfcOLE, 0x0044b5a0)
// RE_HOOK(~CSfcOLE, 0x0044b620)
// RE_HOOK(OnFinalRelease, 0x0044b6b0)
// RE_HOOK(AddHolder, 0x0044b6c0)
// RE_HOOK(RemoveHolder, 0x0044b6e0)
// RE_HOOK(CreateMacro, 0x0044b720)
// RE_HOOK(DestroyMacro, 0x0044b800)
// RE_HOOK(LoadMacro, 0x0044b810)
// RE_HOOK(RequestMacro, 0x0044b840)
// RE_HOOK(ExecuteMacro, 0x0044b870)
// RE_HOOK(CreateCommand, 0x0044b8a0)
// RE_HOOK(DestroyCommand, 0x0044b950)
// RE_HOOK(LoadCommand, 0x0044b990)
// RE_HOOK(RequestCommand, 0x0044ba30)
// RE_HOOK(FireCommand, 0x0044baf0)

// MFC run-time class support (IMPLEMENT_DYNCREATE expanded by hand): the base class is CCmdTarget.
static CRuntimeClass* __stdcall CSfcOLE_GetBaseClass()  // 0x0044b4d0
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CSfcOLE::classCSfcOLE = {
    "CSfcOLE", sizeof(CSfcOLE), 0xFFFF, &CSfcOLE::CreateObject, &CSfcOLE_GetBaseClass, NULL};

// The message map is empty; everything goes on to CCmdTarget.
static const AFX_MSGMAP* __stdcall CSfcOLE_GetBaseMessageMap()  // folded with 0x00445140
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CSfcOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x00465bc0
const AFX_MSGMAP CSfcOLE::messageMap = {&CSfcOLE_GetBaseMessageMap, CSfcOLE_messageEntries};

static const AFX_DISPMAP* __stdcall CSfcOLE_GetBaseDispatchMap()  // 0x0044b500
{
    return &CCmdTarget::dispatchMap;
}

// One DISP_FUNCTION entry of the dispatch map: the method name external programs call, the member function,
// the return type and the parameter types. The dispatch ids follow the table order (1 = RequestMacro, ...).
#define SFC_DISP_FUNCTION(name, member, vtRet, params) \
    {name, -1, params, vtRet, (AFX_PMSG)(void (CSfcOLE::*)(void))&CSfcOLE::member, (AFX_PMSG)0, 0, afxDispCustom}

// The OLE automation methods the kits call on the game (dispatch ids 1 .. 10 in this order).
// 0x00465be8
static const AFX_DISPMAP_ENTRY CSfcOLE_dispatchEntries[] = {
    SFC_DISP_FUNCTION("RequestMacro", RequestMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("ExecuteMacro", ExecuteMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("CreateMacro", CreateMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("DestroyMacro", DestroyMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("LoadMacro", LoadMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("CreateCommand", CreateCommand, VT_I4, VTS_I2),
    SFC_DISP_FUNCTION("DestroyCommand", DestroyCommand, VT_BOOL, VTS_I4),
    SFC_DISP_FUNCTION("LoadCommand", LoadCommand, VT_EMPTY, VTS_I4 VTS_BSTR),
    SFC_DISP_FUNCTION("RequestCommand", RequestCommand, VT_BOOL, VTS_I4 VTS_PBSTR),
    SFC_DISP_FUNCTION("FireCommand", FireCommand, VT_BOOL, VTS_I2 VTS_BSTR VTS_PBSTR),
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CSfcOLE_dispatchEntryCount = (UINT)-1;   // 0x00473808
static DWORD CSfcOLE_dwStockPropMask = (DWORD)-1;    // 0x0047380c
const AFX_DISPMAP CSfcOLE::dispatchMap = {&CSfcOLE_GetBaseDispatchMap, CSfcOLE_dispatchEntries,
                                          &CSfcOLE_dispatchEntryCount, &CSfcOLE_dwStockPropMask};

// {22582D66-4EE0-11D1-8791-0060B07BFA18}: the dispatch interface id
const GUID IID_ISfcOLE = {0x22582d66, 0x4ee0, 0x11d1, {0x87, 0x91, 0x00, 0x60, 0xb0, 0x7b, 0xfa, 0x18}};

static const AFX_INTERFACEMAP* __stdcall CSfcOLE_GetBaseInterfaceMap()  // 0x0044b520
{
    return &CCmdTarget::interfaceMap;
}

// The COM interfaces the object answers to: only its dispatch interface.
// 0x00465d60: INTERFACE_PART(CSfcOLE, IID_ISfcOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CSfcOLE_interfaceEntries[] = {
    {&IID_ISfcOLE, offsetof(CSfcOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CSfcOLE::interfaceMap = {&CSfcOLE_GetBaseInterfaceMap, CSfcOLE_interfaceEntries};

// The class factory registered under "SFC2.OLE". External programs create a CSfcOLE through it.
const GUID CSfcOLE::guid = {0x22582d67, 0x4ee0, 0x11d1, {0x87, 0x91, 0x00, 0x60, 0xb0, 0x7b, 0xfa, 0x18}};
COleObjectFactory CSfcOLE::factory(CSfcOLE::guid, RUNTIME_CLASS(CSfcOLE), FALSE, "SFC2.OLE");

// Creates a new server object for MFC's dynamic creation (called by the class factory).
// 0x0044b470
CObject* __stdcall CSfcOLE::CreateObject()
{
    return new CSfcOLE;
}

// Returns the run-time class description of CSfcOLE.
// 0x0044b4e0
CRuntimeClass* CSfcOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSfcOLE::classCSfcOLE;
}

// Returns the (empty) message map.
// 0x0044b4f0
const AFX_MSGMAP* CSfcOLE::GetMessageMap() const
{
    return &CSfcOLE::messageMap;
}

// Returns the table of automation methods.
// 0x0044b510
const AFX_DISPMAP* CSfcOLE::GetDispatchMap() const
{
    return &CSfcOLE::dispatchMap;
}

// Returns the table of COM interfaces (just IID_ISfcOLE, on the dispatch part).
// 0x0044b530
const AFX_INTERFACEMAP* CSfcOLE::GetInterfaceMap() const
{
    return &CSfcOLE::interfaceMap;
}

// Creates a server object for one client connection. Turns on IDispatch support and keeps the game running
// while the client holds the object (AfxOleLockApp).
// 0x0044b5a0
CSfcOLE::CSfcOLE()
    : m_holders(10)
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destroys the server object when the client lets it go: deletes every macro holder the client left behind,
// then lets the game close again if nothing else holds it.
// 0x0044b620
CSfcOLE::~CSfcOLE()
{
    // RECONSTRUCTION NOTE: how the generated code maps onto this source.
    // The vptr store (0x00465d84 -> 0x0044b4e0, CSfcOLE's vtable) is emitted by the compiler.
    // m_holders is the CObList member at +0x20, and its m_pNodeHead is read at +0x24.
    // The walk reads the next node before it deletes the current element,
    // which is what GetNext(pos) does.
    for (POSITION pos = m_holders.GetHeadPosition(); pos != NULL; ) {
        CObject* holder = m_holders.GetNext(pos);
        // MFC's CObject declares GetRuntimeClass first, so the virtual destructor
        // is slot 1 (vtable +4). `delete` through CObject* is therefore the
        // vtable[+4](1) scalar deleting destructor call in the asm.
        if (holder != NULL) {
            delete holder;
        }
    }
    m_holders.RemoveAll();
    AfxOleUnlockApp();
    // Implicit, compiler-generated: ~CObList on m_holders (0x0045e648),
    // then ~CCmdTarget (0x0045e64e), plus the SEH unwind state updates.
}

// Called when the last COM reference goes; the default behaviour deletes the object.
// 0x0044b6b0
void CSfcOLE::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// Records a new macro holder in the list this server owns. Always succeeds.
// 0x0044b6c0
BOOL CSfcOLE::AddHolder(CMacroHolder* holder)
{
    if (holder == NULL) {
        return FALSE;
    }
    m_holders.AddHead(holder);
    return TRUE;
}

// Deletes a macro holder, but only if this server created it. FALSE when the pointer is not in the list.
// 0x0044b6e0
BOOL CSfcOLE::RemoveHolder(CMacroHolder* holder)
{
    POSITION pos = m_holders.Find(holder, NULL);
    if (pos == NULL) {
        return FALSE;
    }
    m_holders.RemoveAt(pos);
    delete holder;
    return TRUE;
}

// The "Command" methods below are a second, simpler interface: the handle is a plain long, and the strings are
// ordinary BSTR parameters that MFC converts to and from ANSI.
static const short COMMAND_TYPE_COUNT = 5;  // the CMacroHolder types
static const int REPLY_SIZE = 0x2000;       // RequestCommand's reply buffer

// Automation method CreateMacro: makes a macro holder of the given type (a short in type) and hands back its
// address in macro->byref. The client uses that address as a handle in the other calls.
// Types: 0 restart, 1 run a script, 2 run and return text, 3 and 4 do nothing (see macro_holder.cpp).
// 0x0044b720
BOOL CSfcOLE::CreateMacro(VARIANT* type, VARIANT* macro)
{
    if (type == NULL || macro == NULL || type->vt != VT_I2) {
        return FALSE;
    }
    // FIXED (was ORIGINAL BUG): range-check type->iVal against 0..COMMAND_TYPE_COUNT-1.
    if (type->iVal < 0 || type->iVal >= COMMAND_TYPE_COUNT) {
        return FALSE;
    }
    CMacroHolder* holder = NULL;
    // FIXED (was ORIGINAL QUIRK): catch CMemoryException* from MFC's operator new instead of relying on NULL return.
    try {
        holder = new CMacroHolder(type->iVal);
    } catch (CMemoryException* e) {
        e->Delete();
        return FALSE;
    }
    if (holder == NULL) {
        return FALSE;
    }
    // FIXED (was ORIGINAL BUG): delete holder on failure paths to prevent memory leaks.
    if (holder->m_macro == NULL || !AddHolder(holder)) {
        delete holder;
        return FALSE;
    }
    // LOGIC NOTE: only byref is filled in; the variant's type tag (vt) is left as the client set it.
    macro->byref = holder;
    return TRUE;
}

// Automation method DestroyMacro: deletes the holder named by macro->byref. Unknown handles are refused.
// 0x0044b800
BOOL CSfcOLE::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    if (macro == NULL) {
        return FALSE;
    }
    return RemoveHolder((CMacroHolder*)macro->byref);
}

// Automation method LoadMacro: puts the CAOS script text from script into the holder's macro.
// 0x0044b810
BOOL CSfcOLE::LoadMacro(VARIANT* macro, VARIANT* script)
{
    if (macro != NULL && script != NULL && script->vt == VT_BSTR && script->bstrVal != NULL) {
        CMacroHolder* holder = (CMacroHolder*)macro->byref;
        // LOGIC NOTE: the BSTR is read as a plain 8-bit string. Inside a VARIANT, MFC does not convert OLE's Unicode
        // strings, so the client must put ANSI text in the BSTR (e.g. with SysAllocStringByteLen). A real Unicode
        // BSTR would be cut off after its first character.
        // FIXED (was ORIGINAL BUG): validate holder against m_holders before dereferencing it.
        if (holder == NULL || m_holders.Find(holder, NULL) == NULL || holder->m_macro == NULL) {
            return FALSE;
        }
        holder->m_macro->SetScript((const char*)script->bstrVal);
        return TRUE;
    }
    return FALSE;
}

// Automation method RequestMacro: passes the message text to the holder's message handler (by type: restart,
// run, or run and write back). Returns the handler's result.
// 0x0044b840
BOOL CSfcOLE::RequestMacro(VARIANT* macro, VARIANT* message)
{
    if (macro != NULL && message != NULL && message->vt == VT_BSTR && message->bstrVal != NULL) {
        CMacroHolder* holder = static_cast<CMacroHolder*>(macro->byref);
        if (holder == NULL || m_holders.Find(holder, NULL) == NULL) {
            return FALSE;
        }
        // LOGIC NOTE: the VARIANT itself is passed as the MacroMessage. It works because the handlers only read
        // MacroMessage::m_text at +8, which is where the VARIANT keeps bstrVal.
        return holder->HandleMessage(reinterpret_cast<const MacroMessage*>(message));
    }
    return FALSE;
}

// Automation method ExecuteMacro: LoadMacro then run it at once, with no message.
// 0x0044b870
BOOL CSfcOLE::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    if (!LoadMacro(macro, script)) {
        return FALSE;
    }
    CMacroHolder* holder = (CMacroHolder*)macro->byref;
    return holder->HandleMessage(NULL);
}

// Automation method CreateCommand: makes a macro holder of type 0..4 and returns its address as the handle,
// or 0 on failure. Out-of-memory is reported to the player in a message box.
// 0x0044b8a0
long CSfcOLE::CreateCommand(short type)
{
    if (type >= 0 && type < COMMAND_TYPE_COUNT) {
        try {
            // FIXED (was ORIGINAL BUG): delete holder if m_macro is NULL or AddHolder fails so it does not leak.
            CMacroHolder* holder = new CMacroHolder(type);
            if (holder != NULL) {
                if (holder->m_macro != NULL && AddHolder(holder)) {
                    return (long)(uintptr_t)holder;
                }
                delete holder;
            }
        } catch (CMemoryException* e) {
            e->ReportError();
            e->Delete();
        }
    }
    return 0;
}

// Automation method DestroyCommand: deletes the holder whose handle is given.
// 0x0044b950
BOOL CSfcOLE::DestroyCommand(long command)
{
    CMacroHolder* holder = (CMacroHolder*)(uintptr_t)command;
    // FIXED (was ORIGINAL BUG): validate non-NULL and membership in m_holders before calling IsKindOf.
    if (holder != NULL && m_holders.Find(holder, NULL) != NULL && holder->IsKindOf(RUNTIME_CLASS(CMacroHolder))) {
        return RemoveHolder(holder);
    }
    return FALSE;
}

// Automation method LoadCommand: gives the holder's macro a new CAOS script.
// 0x0044b990
void CSfcOLE::LoadCommand(long command, LPCSTR script)
{
    CMacroHolder* holder = (CMacroHolder*)(uintptr_t)command;
    if (holder != NULL && m_holders.Find(holder, NULL) != NULL && holder->IsKindOf(RUNTIME_CLASS(CMacroHolder)) &&
        holder->m_macro != NULL) {
        try {
            CString text(script != NULL ? script : "");
            Macro* m = holder->m_macro;
            m->SetScript(text.GetBuffer(text.GetLength()));
            text.ReleaseBuffer();
        } catch (CMemoryException* e) {
            e->ReportError();
            e->Delete();
        }
    }
}

// Automation method RequestCommand: runs the holder's text handler and returns its output in *result.
// 0x0044ba30
BOOL CSfcOLE::RequestCommand(long command, BSTR* result)
{
    BOOL handled = FALSE;
    CMacroHolder* holder = (CMacroHolder*)(uintptr_t)command;
    if (result != NULL && holder != NULL && m_holders.Find(holder, NULL) != NULL &&
        holder->IsKindOf(RUNTIME_CLASS(CMacroHolder))) {
        CString text;
        try {
            // the reply buffer is 8 KB; initialize it empty so non-writing handlers do not expose garbage
            LPSTR buf = text.GetBuffer(REPLY_SIZE);
            buf[0] = '\0';
            handled = holder->HandleText(buf);
            text.ReleaseBuffer();
            // FIXED (was ORIGINAL QUIRK): removed redundant assignment to *result; SetSysString updates *result directly.
            text.SetSysString(result);
        } catch (CMemoryException* e) {
            handled = FALSE;
            e->ReportError();
            e->Delete();
        }
    }
    return handled;
}

// Automation method FireCommand: Create, Load, Request and Destroy in one call, for one-off scripts.
// TRUE only when both the request and the clean-up succeeded.
// 0x0044baf0
BOOL CSfcOLE::FireCommand(short type, LPCSTR script, BSTR* result)
{
    // FIXED (was ORIGINAL BUG): check for a 0 handle from CreateCommand before calling LoadCommand/RequestCommand/DestroyCommand.
    long command = CreateCommand(type);
    if (command == 0) {
        return FALSE;
    }
    LoadCommand(command, script);
    BOOL handled = RequestCommand(command, result) & 1;
    return DestroyCommand(command) & handled;
}
