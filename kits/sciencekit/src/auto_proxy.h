// ScienceKit.exe OLE automation object "C2_Science.OLE": an AppWizard-style CCmdTarget proxy that lets the running game
// call into the kit (the same pattern as in the other kits). Members are in src/auto_proxy.cpp. In the original these
// come from DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP / DECLARE_DISPATCH_MAP / DECLARE_INTERFACE_MAP / DECLARE_OLECREATE;
// they are written out here. Trailing "ObservationKit.exe 0x..." addresses are that program's copies (not yet located
// here).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CScienceKitAutoProxy : public CCmdTarget {
public:
    CScienceKitAutoProxy();
    virtual ~CScienceKitAutoProxy();
    virtual void OnFinalRelease();

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    virtual CRuntimeClass* GetRuntimeClass() const;
    static const CRuntimeClass classCScienceKitAutoProxy;  // 0x00416f50

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];     // ObservationKit.exe 0x0040c3f8
    static const AFX_MSGMAP messageMap;                  // 0x00416f68

    static const AFX_DISPMAP* __stdcall _GetBaseDispatchMap();
    virtual const AFX_DISPMAP* GetDispatchMap() const;
    static const AFX_DISPMAP_ENTRY _dispatchEntries[];   // ObservationKit.exe 0x0040c420
    static UINT _dispatchEntryCount;                     // ObservationKit.exe 0x0040f554
    static DWORD _dwStockPropMask;                       // ObservationKit.exe 0x0040f558
    static const AFX_DISPMAP dispatchMap;                // 0x00416f88

    static const AFX_INTERFACEMAP* __stdcall _GetBaseInterfaceMap();
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;
    static const AFX_INTERFACEMAP_ENTRY _interfaceEntries[];  // ObservationKit.exe 0x0040c478
    static const AFX_INTERFACEMAP interfaceMap;               // 0x00416fe8

    static COleObjectFactory factory;  // 0x0041db88 (constructed by 0x0040e5e0, destroyed at exit by ChroniclesKit.exe 0x00401220)

    // The one method the game calls: passes a message on to the kit's main window.
    BOOL Communicate(VARIANT* message, VARIANT* reply);  // dispatch method "Communicate", DISPID_UNKNOWN, VT_BOOL
};
VALIDATE_SIZE(CScienceKitAutoProxy, 0x20);
VALIDATE_OFFSET(CScienceKitAutoProxy, m_xDispatch, 0x10);
