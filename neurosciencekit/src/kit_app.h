// NeuroscienceKit.exe application object (CWinApp subclass, global theApp at 0x004126c8; the same code as GraveyardKit.exe's /
// OwnerKit.exe's): vtable 0x0040d840 (CWinApp's; overrides GetMessageMap +0x30, InitInstance, ExitInstance, WinHelp), message
// map 0x0040d7f0 (ID_HELP / ID_HELP_FINDER; base CWinApp's through _GetBaseMessageMap 0x00408ec0). Members are in
// src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class CNeuroKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CNeuroScienceSheet), deleted by ExitInstance

    CNeuroKitApp();                                // 0x00408ee0 (deleting destructor 0x00408f00 / destructor 0x00408f20: CG)
    virtual BOOL InitInstance();                      // 0x00408f70
    virtual int ExitInstance();                       // 0x00409080
    BOOL RegisterTool();                              // 0x004090b0 the game's tool list entry
    virtual void WinHelp(DWORD dwData, UINT nCmd);    // 0x00409230
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00408ec0
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00408ed0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040d7f8
    static const AFX_MSGMAP messageMap;               // 0x0040d7f0
};
VALIDATE_SIZE(CNeuroKitApp, 0xc8);
VALIDATE_OFFSET(CNeuroKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CNeuroKitApp, m_pSheet, 0xc4);
extern CNeuroKitApp theApp;  // 0x004126c8
