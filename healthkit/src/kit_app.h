// HealthKit.exe application object (CWinApp subclass, global theApp at 0x00415750; vtable 0x004115f8). Members are in
// src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class CHealthKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CHealthSheet), deleted by ExitInstance

    CHealthKitApp();
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    BOOL RegisterTool();
    virtual void WinHelp(DWORD dwData, UINT nCmd);
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // ObservationKit.exe 0x0040c4f8
    static const AFX_MSGMAP messageMap;               // 0x004115a8
};
VALIDATE_SIZE(CHealthKitApp, 0xc8);
VALIDATE_OFFSET(CHealthKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CHealthKitApp, m_pSheet, 0xc4);
extern CHealthKitApp theApp;  // 0x00415750
