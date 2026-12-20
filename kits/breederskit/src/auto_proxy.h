// BreedersKit.exe OLE automation object "C2_BreedersKit.OLE" (shared kit code, ported from ObservationKit.exe, whose
// object is "C2_Observation.OLE"): the CCmdTarget the running game creates to send event messages to the kit
// (Communicate). Members are in src/auto_proxy.cpp. In the original these come from DECLARE_DYNCREATE /
// DECLARE_MESSAGE_MAP / DECLARE_DISPATCH_MAP / DECLARE_INTERFACE_MAP / DECLARE_OLECREATE; they are written out here.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CBreedersKitAutoProxy : public CCmdTarget {
public:
    CBreedersKitAutoProxy();
    virtual ~CBreedersKitAutoProxy();
    virtual void OnFinalRelease();

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    virtual CRuntimeClass* GetRuntimeClass() const;
    static const CRuntimeClass classCBreedersKitAutoProxy;  // 0x00410488

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];     // ObservationKit.exe 0x0040c3f8
    static const AFX_MSGMAP messageMap;                  // 0x004104a0

    static const AFX_DISPMAP* __stdcall _GetBaseDispatchMap();
    virtual const AFX_DISPMAP* GetDispatchMap() const;
    static const AFX_DISPMAP_ENTRY _dispatchEntries[];   // ObservationKit.exe 0x0040c420
    static UINT _dispatchEntryCount;                     // ObservationKit.exe 0x0040f554
    static DWORD _dwStockPropMask;                       // ObservationKit.exe 0x0040f558
    static const AFX_DISPMAP dispatchMap;                // 0x004104c0

    static const AFX_INTERFACEMAP* __stdcall _GetBaseInterfaceMap();
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;
    static const AFX_INTERFACEMAP_ENTRY _interfaceEntries[];  // ObservationKit.exe 0x0040c478
    static const AFX_INTERFACEMAP interfaceMap;               // 0x00410520

    static COleObjectFactory factory;  // 0x00416908 (constructed by 0x00409a70, destroyed at exit by ChroniclesKit.exe 0x00401220)

    BOOL Communicate(VARIANT* message, VARIANT* reply);  // dispatch method "Communicate", DISPID_UNKNOWN, VT_BOOL
};
VALIDATE_SIZE(CBreedersKitAutoProxy, 0x20);
VALIDATE_OFFSET(CBreedersKitAutoProxy, m_xDispatch, 0x10);
