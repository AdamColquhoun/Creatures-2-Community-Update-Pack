// ChroniclesKit.exe application object (CWinApp subclass, global theApp at 0x0040f630; vtable
// 0x0040bb08): starts the program, registers it as a game tool and opens the Chronicles window.
// Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class CChroniclesKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CChroniclesSheet), deleted by ExitInstance

    CChroniclesKitApp();
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    BOOL RegisterTool();
    virtual void WinHelp(DWORD dwData, UINT nCmd);
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040bac0
    static const AFX_MSGMAP messageMap;               // 0x0040bab8
};
VALIDATE_SIZE(CChroniclesKitApp, 0xc8);
VALIDATE_OFFSET(CChroniclesKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CChroniclesKitApp, m_pSheet, 0xc4);
extern CChroniclesKitApp theApp;  // 0x0040f630
