// InjectorKit.exe application object (CWinApp subclass, global theApp at 0x00410660; the same code as EcologyKit.exe's):
// starts the kit when the game asks for it, registers the kit in the game's tool list, and opens the help file.
// vtable 0x0040ce60 (CWinApp's; overrides GetMessageMap +0x30, InitInstance, ExitInstance, WinHelp), message map 0x0040ce10
// (ID_HELP / ID_HELP_FINDER; base CWinApp's through _GetBaseMessageMap 0x004073a0). Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class CInjectorKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CInjectorSheet), deleted by ExitInstance

    CInjectorKitApp();                                // 0x004073c0 (deleting destructor 0x004073e0 / destructor 0x00407400: CG)
    virtual BOOL InitInstance();                      // 0x00407450
    virtual int ExitInstance();                       // 0x00407560
    BOOL RegisterTool();                              // 0x00407590 the game's tool list entry
    virtual void WinHelp(DWORD dwData, UINT nCmd);    // 0x00407710
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x004073a0
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x004073b0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040ce18
    static const AFX_MSGMAP messageMap;               // 0x0040ce10
};
VALIDATE_SIZE(CInjectorKitApp, 0xc8);
VALIDATE_OFFSET(CInjectorKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CInjectorKitApp, m_pSheet, 0xc4);
extern CInjectorKitApp theApp;  // 0x00410660
