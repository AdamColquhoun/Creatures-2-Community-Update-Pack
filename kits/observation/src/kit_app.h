// ObservationKit.exe application object (CWinApp subclass, the same shape in every kit; global theApp at 0x004117e0; vtable
// 0x0040c540). Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

// The kit's application: owns the property sheet that is its main window.
class CObservationKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CObservationSheet), deleted by ExitInstance

    CObservationKitApp();
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    BOOL RegisterTool();
    virtual void WinHelp(DWORD dwData, UINT nCmd);
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040c4f8
    static const AFX_MSGMAP messageMap;               // 0x0040c4f0
};
VALIDATE_SIZE(CObservationKitApp, 0xc8);
VALIDATE_OFFSET(CObservationKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CObservationKitApp, m_pSheet, 0xc4);
extern CObservationKitApp theApp;  // 0x004117e0
