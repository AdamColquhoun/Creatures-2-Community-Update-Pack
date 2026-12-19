// EcologyKit.exe application object (CWinApp subclass, global theApp at 0x00411870; the same code as OwnerKit.exe / HealthKit.exe):
// vtable 0x0040df40 (CWinApp's; overrides GetMessageMap +0x30, InitInstance, ExitInstance, WinHelp), message map 0x0040def0
// (ID_HELP / ID_HELP_FINDER; base CWinApp's through _GetBaseMessageMap 0x004055f0). Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class CEcologyKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CEcologySheet), deleted by ExitInstance

    CEcologyKitApp();                                // 0x00405610 (deleting destructor 0x00405630 / destructor 0x00405650: CG)
    virtual BOOL InitInstance();                      // 0x004056a0
    virtual int ExitInstance();                       // 0x004057b0
    BOOL RegisterTool();                              // 0x004057e0 the game's tool list entry
    virtual void WinHelp(DWORD dwData, UINT nCmd);    // 0x00405960
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x004055f0
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00405600
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040def8
    static const AFX_MSGMAP messageMap;               // 0x0040def0
};
VALIDATE_SIZE(CEcologyKitApp, 0xc8);
VALIDATE_OFFSET(CEcologyKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CEcologyKitApp, m_pSheet, 0xc4);
extern CEcologyKitApp theApp;  // 0x00411870
