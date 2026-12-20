// ChroniclesKit.exe OLE automation object "C2_Chronicles.OLE": the AppWizard-style CCmdTarget proxy
// through which the running game calls into the kit (its one method, Communicate, passes game events to
// the Chronicles window). Shared design with the other kits. Members are in src/auto_proxy.cpp. In the
// original these come from DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP / DECLARE_DISPATCH_MAP /
// DECLARE_INTERFACE_MAP / DECLARE_OLECREATE; they are written out here.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CChroniclesKitAutoProxy : public CCmdTarget {
public:
    CChroniclesKitAutoProxy();
    virtual ~CChroniclesKitAutoProxy();
    virtual void OnFinalRelease();

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    virtual CRuntimeClass* GetRuntimeClass() const;
    static const CRuntimeClass classCChroniclesKitAutoProxy;  // 0x0040b508

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];     // 0x0040b528
    static const AFX_MSGMAP messageMap;                  // 0x0040b520

    static const AFX_DISPMAP* __stdcall _GetBaseDispatchMap();
    virtual const AFX_DISPMAP* GetDispatchMap() const;
    static const AFX_DISPMAP_ENTRY _dispatchEntries[];   // 0x0040b550
    static UINT _dispatchEntryCount;                     // 0x0040f030
    static DWORD _dwStockPropMask;                       // 0x0040f034
    static const AFX_DISPMAP dispatchMap;                // 0x0040b540

    static const AFX_INTERFACEMAP* __stdcall _GetBaseInterfaceMap();
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;
    static const AFX_INTERFACEMAP_ENTRY _interfaceEntries[];  // 0x0040b5a8
    static const AFX_INTERFACEMAP interfaceMap;               // 0x0040b5a0

    static COleObjectFactory factory;  // 0x0040f5e0 (constructed by 0x004011f0, destroyed at exit by 0x00401220)

    BOOL Communicate(VARIANT* message, VARIANT* reply);  // dispatch method "Communicate", DISPID_UNKNOWN, VT_BOOL
};
VALIDATE_SIZE(CChroniclesKitAutoProxy, 0x20);
VALIDATE_OFFSET(CChroniclesKitAutoProxy, m_xDispatch, 0x10);
