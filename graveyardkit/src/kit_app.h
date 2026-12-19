// GraveyardKit.exe: the application object (CWinApp subclass, global theApp at 0x004105d0; same
// pattern as InjectorKit.exe). Starts the kit when the game asks for it and owns the main window.
// vtable 0x0040cdf0 (CWinApp's; overrides GetMessageMap +0x30, InitInstance, ExitInstance, WinHelp), message map 0x0040cda0
// (ID_HELP / ID_HELP_FINDER; base CWinApp's through _GetBaseMessageMap 0x00406570). Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

// The Graveyard kit application: creates the graveyard window and handles help.
class CGraveyardKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CGraveyardSheet), deleted by ExitInstance

    CGraveyardKitApp();                                // 0x00406590 (deleting destructor 0x004065b0 / destructor 0x004065d0: CG)
    virtual BOOL InitInstance();                      // 0x00406620
    virtual int ExitInstance();                       // 0x00406730
    BOOL RegisterTool();                              // 0x00406760 the game's tool list entry
    virtual void WinHelp(DWORD dwData, UINT nCmd);    // 0x004068e0
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00406570
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00406580
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040cda8
    static const AFX_MSGMAP messageMap;               // 0x0040cda0
};
VALIDATE_SIZE(CGraveyardKitApp, 0xc8);
VALIDATE_OFFSET(CGraveyardKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CGraveyardKitApp, m_pSheet, 0xc4);
extern CGraveyardKitApp theApp;  // 0x004105d0
