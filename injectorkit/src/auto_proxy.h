// InjectorKit.exe OLE automation object "C2_Injector.OLE" (the same pattern as in the other kits): an AppWizard-style
// CCmdTarget proxy that lets the running game call into the kit. Members are in
// src/auto_proxy.cpp. In the original these come from DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP /
// DECLARE_DISPATCH_MAP / DECLARE_INTERFACE_MAP / DECLARE_OLECREATE; they are written out here.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CInjectorKitAutoProxy : public CCmdTarget {
public:
    CInjectorKitAutoProxy();
    virtual ~CInjectorKitAutoProxy();
    virtual void OnFinalRelease();

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    virtual CRuntimeClass* GetRuntimeClass() const;
    static const CRuntimeClass classCInjectorKitAutoProxy;  // 0x0040cf08

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];     // ObservationKit.exe 0x0040c3f8
    static const AFX_MSGMAP messageMap;                  // 0x0040cf20

    static const AFX_DISPMAP* __stdcall _GetBaseDispatchMap();
    virtual const AFX_DISPMAP* GetDispatchMap() const;
    static const AFX_DISPMAP_ENTRY _dispatchEntries[];   // ObservationKit.exe 0x0040c420
    static UINT _dispatchEntryCount;                     // ObservationKit.exe 0x0040f554
    static DWORD _dwStockPropMask;                       // ObservationKit.exe 0x0040f558
    static const AFX_DISPMAP dispatchMap;                // 0x0040cf40

    static const AFX_INTERFACEMAP* __stdcall _GetBaseInterfaceMap();
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;
    static const AFX_INTERFACEMAP_ENTRY _interfaceEntries[];  // ObservationKit.exe 0x0040c478
    static const AFX_INTERFACEMAP interfaceMap;               // 0x0040cfa0

    static COleObjectFactory factory;  // 0x00410730 (constructed by 0x00407990, destroyed at exit by 0x004079c0)

    // The one method the game calls: passes a message on to the kit's main window.
    BOOL Communicate(VARIANT* message, VARIANT* reply);  // dispatch method "Communicate", DISPID_UNKNOWN, VT_BOOL
};
// 0x20 bytes: class record 0x0040cf08 size 0x20, CreateObject 0x004077b0 pushes 0x20 (OwnerKit's size; EcologyKit's proxy
// had 4 more unused bytes)
VALIDATE_SIZE(CInjectorKitAutoProxy, 0x20);
VALIDATE_OFFSET(CInjectorKitAutoProxy, m_xDispatch, 0x10);
