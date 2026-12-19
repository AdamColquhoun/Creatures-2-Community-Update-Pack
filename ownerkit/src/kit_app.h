// OwnerKit.exe application object (CWinApp subclass, global theApp at 0x004168a8; ported from BreedersKit.exe): vtable
// 0x00410308 (CWinApp's; overrides GetMessageMap +0x30, InitInstance, ExitInstance, WinHelp), message map 0x004102b8
// (ID_HELP / ID_HELP_FINDER; base CWinApp's through _GetBaseMessageMap 0x00407db0). Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class COwnerKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a COwnerSheet), deleted by ExitInstance

    COwnerKitApp();                                // 0x00407dd0 (deleting destructor 0x00407df0 / destructor 0x00407e10: CG)
    virtual BOOL InitInstance();                      // 0x00407e60
    virtual int ExitInstance();                       // 0x00407f70
    BOOL RegisterTool();                              // 0x00407fa0 the game's tool list entry
    virtual void WinHelp(DWORD dwData, UINT nCmd);    // 0x00408190
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00407db0
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00407dc0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x004102c0
    static const AFX_MSGMAP messageMap;               // 0x004102b8
};
VALIDATE_SIZE(COwnerKitApp, 0xc8);
VALIDATE_OFFSET(COwnerKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(COwnerKitApp, m_pSheet, 0xc4);
extern COwnerKitApp theApp;  // 0x004168a8
