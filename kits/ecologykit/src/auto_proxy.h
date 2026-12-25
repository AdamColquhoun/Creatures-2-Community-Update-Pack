// EcologyKit.exe: OLE automation object "C2_Ecology.OLE" (shared library code, the same as OwnerKit.exe's): AppWizard-style
// CCmdTarget proxy that lets the running game call into the kit. Members are in
// src/auto_proxy.cpp. In the original these come from DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP /
// DECLARE_DISPATCH_MAP / DECLARE_INTERFACE_MAP / DECLARE_OLECREATE; they are written out here.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CEcologyKitAutoProxy : public CCmdTarget {
public:
    CEcologyKitAutoProxy();
    virtual ~CEcologyKitAutoProxy();
    virtual void OnFinalRelease();

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    virtual CRuntimeClass* GetRuntimeClass() const;
    static const CRuntimeClass classCEcologyKitAutoProxy;  // 0x0040dfe8

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];     // ObservationKit.exe 0x0040c3f8
    static const AFX_MSGMAP messageMap;                  // 0x0040e000

    static const AFX_DISPMAP* __stdcall _GetBaseDispatchMap();
    virtual const AFX_DISPMAP* GetDispatchMap() const;
    static const AFX_DISPMAP_ENTRY _dispatchEntries[];   // ObservationKit.exe 0x0040c420
    static UINT _dispatchEntryCount;                     // ObservationKit.exe 0x0040f554
    static DWORD _dwStockPropMask;                       // ObservationKit.exe 0x0040f558
    static const AFX_DISPMAP dispatchMap;                // 0x0040e020

    static const AFX_INTERFACEMAP* __stdcall _GetBaseInterfaceMap();
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;
    static const AFX_INTERFACEMAP_ENTRY _interfaceEntries[];  // ObservationKit.exe 0x0040c478
    static const AFX_INTERFACEMAP interfaceMap;               // 0x0040e080

    static COleObjectFactory factory;  // 0x00411940 (constructed by 0x00405bc0, destroyed at exit by the atexit destructor, ChroniclesKit.exe 0x00401220)

    BOOL Communicate(VARIANT* message, VARIANT* reply);  // dispatch method "Communicate", DISPID_UNKNOWN, VT_BOOL

    // +0x20: EcologyKit's proxy is 0x24 bytes (class record 0x0040dfe8; CreateObject 0x00405a00 allocates 0x24), OwnerKit's
    // 0x20. No member of the class reads or writes it (the constructor 0x00405a80 leaves it uninitialised).
    DWORD m_unused;  // FIXED (was ORIGINAL QUIRK): initialised to 0 in constructor (kept for binary layout)
};
VALIDATE_SIZE(CEcologyKitAutoProxy, 0x24);
VALIDATE_OFFSET(CEcologyKitAutoProxy, m_unused, 0x20);
VALIDATE_OFFSET(CEcologyKitAutoProxy, m_xDispatch, 0x10);
