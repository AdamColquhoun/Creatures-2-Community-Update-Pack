// Hatchery.exe OLE automation object "C2_Hatchery.OLE": an AppWizard-style CCmdTarget proxy that lets the running
// game call into the Hatchery. Members are in auto_proxy.cpp. In the original these come from DECLARE_DYNCREATE /
// DECLARE_MESSAGE_MAP / DECLARE_DISPATCH_MAP / DECLARE_INTERFACE_MAP / DECLARE_OLECREATE; they are written out here.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The automation object the game creates to send the Hatchery its applet id and pause state.
class CHatcheryAutoProxy : public CCmdTarget {
public:
    CHatcheryAutoProxy();
    virtual ~CHatcheryAutoProxy();
    virtual void OnFinalRelease();

    static CObject* __stdcall CreateObject();
    static CRuntimeClass* __stdcall _GetBaseClass();
    virtual CRuntimeClass* GetRuntimeClass() const;
    static const CRuntimeClass classCHatcheryAutoProxy;  // 0x00408398

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];     // 0x004083b8
    static const AFX_MSGMAP messageMap;                  // 0x004083b0

    static const AFX_DISPMAP* __stdcall _GetBaseDispatchMap();
    virtual const AFX_DISPMAP* GetDispatchMap() const;
    static const AFX_DISPMAP_ENTRY _dispatchEntries[];   // 0x004083e0
    static UINT _dispatchEntryCount;                     // 0x0040a020
    static DWORD _dwStockPropMask;                       // 0x0040a024
    static const AFX_DISPMAP dispatchMap;                // 0x004083d0

    static const AFX_INTERFACEMAP* __stdcall _GetBaseInterfaceMap();
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;
    static const AFX_INTERFACEMAP_ENTRY _interfaceEntries[];  // 0x00408438
    static const AFX_INTERFACEMAP interfaceMap;               // 0x00408430

    static COleObjectFactory factory;  // 0x0040a5e0 (constructed by 0x004011c0, destroyed at exit by 0x004011f0)

    BOOL Communicate(VARIANT* message, VARIANT* reply);  // dispatch method "Communicate", DISPID_UNKNOWN, VT_BOOL
};
VALIDATE_SIZE(CHatcheryAutoProxy, 0x20);
VALIDATE_OFFSET(CHatcheryAutoProxy, m_xDispatch, 0x10);
