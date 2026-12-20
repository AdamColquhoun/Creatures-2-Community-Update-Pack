// ObservationKit.exe OLE automation object "C2_Observation.OLE" (shared kit code): AppWizard-style
// CCmdTarget proxy that lets the running game call into the kit. Members are in
// src/auto_proxy.cpp. In the original these come from DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP /
// DECLARE_DISPATCH_MAP / DECLARE_INTERFACE_MAP / DECLARE_OLECREATE; they are written out here.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The object the game creates to talk to the kit; its one method passes game messages to the sheet.
class CObservationKitAutoProxy : public CCmdTarget {
public:
    CObservationKitAutoProxy();
    virtual ~CObservationKitAutoProxy();
    virtual void OnFinalRelease();

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    virtual CRuntimeClass* GetRuntimeClass() const;
    static const CRuntimeClass classCObservationKitAutoProxy;  // 0x0040c3d8

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];     // 0x0040c3f8
    static const AFX_MSGMAP messageMap;                  // 0x0040c3f0

    static const AFX_DISPMAP* __stdcall _GetBaseDispatchMap();
    virtual const AFX_DISPMAP* GetDispatchMap() const;
    static const AFX_DISPMAP_ENTRY _dispatchEntries[];   // 0x0040c420
    static UINT _dispatchEntryCount;                     // 0x0040f554
    static DWORD _dwStockPropMask;                       // 0x0040f558
    static const AFX_DISPMAP dispatchMap;                // 0x0040c410

    static const AFX_INTERFACEMAP* __stdcall _GetBaseInterfaceMap();
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;
    static const AFX_INTERFACEMAP_ENTRY _interfaceEntries[];  // 0x0040c478
    static const AFX_INTERFACEMAP interfaceMap;               // 0x0040c470

    static COleObjectFactory factory;  // 0x00411790 (constructed by 0x00407a20, destroyed at exit by ChroniclesKit.exe 0x00401220)

    BOOL Communicate(VARIANT* message, VARIANT* reply);  // dispatch method "Communicate", DISPID_UNKNOWN, VT_BOOL
};
VALIDATE_SIZE(CObservationKitAutoProxy, 0x20);
VALIDATE_OFFSET(CObservationKitAutoProxy, m_xDispatch, 0x10);
