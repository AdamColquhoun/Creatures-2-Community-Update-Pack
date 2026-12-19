// BreedersKit.exe application object: the CWinApp subclass (global theApp at 0x00414730, ported from HealthKit.exe) that
// starts the kit as the game's automation server and owns the main property sheet. Vtable 0x0040fc30 (CWinApp's;
// overrides GetMessageMap +0x30, InitInstance, ExitInstance, WinHelp), message map 0x0040fbe0 (ID_HELP / ID_HELP_FINDER;
// base CWinApp's through _GetBaseMessageMap 0x004045e0). Members are in src/kit_app.cpp.
#pragma once
#include "mfc_app.h"
#include "base_sheet.h"

class CBreedersKitApp : public CWinApp {
public:
    CBaseSheet* m_pSheet;  // +0xc4 created by InitInstance (a CBreedersSheet), deleted by ExitInstance

    CBreedersKitApp();                                // 0x00404600 (deleting destructor 0x00404620 / destructor 0x00404640: CG)
    virtual BOOL InitInstance();                      // 0x00404690
    virtual int ExitInstance();                       // 0x004047a0
    BOOL RegisterTool();                              // 0x004047d0
    virtual void WinHelp(DWORD dwData, UINT nCmd);    // 0x00404950
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x004045e0
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x004045f0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040fbe8
    static const AFX_MSGMAP messageMap;               // 0x0040fbe0
};
VALIDATE_SIZE(CBreedersKitApp, 0xc8);
VALIDATE_OFFSET(CBreedersKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CBreedersKitApp, m_pSheet, 0xc4);
extern CBreedersKitApp theApp;  // 0x00414730
