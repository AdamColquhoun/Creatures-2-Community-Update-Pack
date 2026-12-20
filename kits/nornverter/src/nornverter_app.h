// NornVerter.exe's application object, an AppWizard dialog-based MFC application. InitInstance
// allows the splash window (src/splash_wnd.h) when the command line does and runs the converter dialog
// (src/nornverter_dialog.h) modally; the application never enters a message loop of its own. Members are in
// src/nornverter_app.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The program itself: shows the converter dialog and ends when it closes.
class CNornVerterApp : public CWinApp {  // vtable 0x004166a8, 0xc8 bytes, no CRuntimeClass (GetRuntimeClass is CWinApp's)
public:
    enum {
        IDS_APP_TITLE = 0x7a,   // "Nornverter": the dialog's caption and the application name
        APP_TITLE_LENGTH = 30   // the buffer m_pszAppName points into
    };

    CString m_appName;  // +0xc4 the application title (IDS_APP_TITLE); m_pszAppName points into its buffer

    CNornVerterApp();                                         // 0x00408d80
    // the destructor is implicit: 0x00408df0 (m_appName, then ~CWinApp) and the scalar deleting destructor 0x00408dd0
    virtual BOOL InitInstance();                              // 0x00408e80, vtable +0x58 (the first virtual: owns the vtable)

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00408d60
    virtual const AFX_MSGMAP* GetMessageMap() const;          // 0x00408d70, vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00416678
    static const AFX_MSGMAP messageMap;                       // 0x00416670
};
VALIDATE_OFFSET(CNornVerterApp, m_appName, 0xc4);
VALIDATE_SIZE(CNornVerterApp, 0xc8);

extern CNornVerterApp theApp;  // 0x0041f470 (constructed by 0x00408e50, destroyed at exit through 0x00408e70)
