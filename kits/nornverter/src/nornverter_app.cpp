// NornVerter.exe's application object: start-up and the one modal dialog. Class declaration: src/nornverter_app.h. Its message map
// expanded (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x00408d40 static initializer of the unit,
// 0x00408dd0 scalar deleting destructor, 0x00408df0 implicit destructor, 0x00408e40 / 0x00408e50 / 0x00408e60 the dynamic
// initializer of theApp and its atexit registration, 0x004090a0 the dialog's implicit destructor and 0x004091d0 C1Word's
// (COMDAT copies placed in this unit: InitInstance inlines the first, its unwind code calls them).
#include <windows.h>
#include "nornverter_app.h"
#include "nornverter_dialog.h"
#include "splash_wnd.h"

// RE_CLASS(CNornVerterApp)
// RE_HOOK(_GetBaseMessageMap, 0x00408d60)
// RE_HOOK(GetMessageMap, 0x00408d70)
// RE_HOOK(CNornVerterApp, 0x00408d80)
// RE_HOOK(InitInstance, 0x00408e80)

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h
#endif

const AFX_MSGMAP_ENTRY CNornVerterApp::_messageEntries[] = {
    {WM_COMMAND, 0, ID_HELP, ID_HELP, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNornVerterApp::messageMap = {&CNornVerterApp::_GetBaseMessageMap, &CNornVerterApp::_messageEntries[0]};

// The one application object; MFC's WinMain finds it and calls InitInstance.
CNornVerterApp theApp;

// MFC message map plumbing: the base map is CWinApp's.
// 0x00408d60
const AFX_MSGMAP* __stdcall CNornVerterApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message map lookup: this class's map (Help only).
// 0x00408d70
const AFX_MSGMAP* CNornVerterApp::GetMessageMap() const
{
    return &CNornVerterApp::messageMap;
}

// Nothing to set up; everything happens in InitInstance.
// 0x00408d80
CNornVerterApp::CNornVerterApp()
{
}

// Start-up: decides whether the splash window may show, sets the application name, and runs the converter dialog.
// 0x00408e80
// the converter dialog is the whole application: FALSE ends it when the dialog closes
BOOL CNornVerterApp::InitInstance()
{
    AfxEnableControlContainer();
    Enable3dControls();

    // the component gallery's splash screen block: the command line only decides whether the splash window shows
    {
        CCommandLineInfo cmdInfo;
        ParseCommandLine(cmdInfo);
        CSplashWnd::EnableSplashScreen(cmdInfo.m_bShowSplash);
    }

    m_appName.LoadString(IDS_APP_TITLE);
    // ORIGINAL BUG: m_pszAppName now points into m_appName's buffer. MFC's own copy of the name is leaked, and at exit
    // ~CWinApp passes this pointer to free(), although it never came from malloc and m_appName is already destroyed.
    theApp.m_pszAppName = m_appName.GetBuffer(APP_TITLE_LENGTH);

    CNornVerterDlg dlg;
    m_pMainWnd = &dlg;
    dlg.DoModal();
    m_appName.ReleaseBuffer();
    return FALSE;
}
