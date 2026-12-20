// ScienceKit.exe application object (CWinApp subclass, global theApp at 0x0041dab8; vtable
// 0x00416ea8). Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class CScienceKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CScienceSheet), deleted by ExitInstance

    CScienceKitApp();
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    BOOL RegisterTool();
    virtual void WinHelp(DWORD dwData, UINT nCmd);
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // ObservationKit.exe 0x0040c4f8
    static const AFX_MSGMAP messageMap;               // 0x00416e58
};
VALIDATE_SIZE(CScienceKitApp, 0xc8);
VALIDATE_OFFSET(CScienceKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CScienceKitApp, m_pSheet, 0xc4);
extern CScienceKitApp theApp;  // 0x0041dab8
