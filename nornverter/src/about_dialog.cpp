// NornVerter.exe About box ("NornVerter Version 1.0"), opened from the system menu. Class declaration: src/about_dialog.h. Its message map expanded
// (MFC 4.2, _AFXDLL; no entries). It lives in the dialog unit of the original (between 0x00409220 and the converter
// dialog). Compiler-generated, not reconstructed as source: 0x00409270 scalar deleting destructor (calls the ~CDialog thunk
// 0x0040a080). DoDataExchange compiles to a bare `ret 4` and is folded into the shared copy 0x0040b070 (no row of its own);
// the map's base getter is folded into CNornVerterDlg::_GetBaseMessageMap 0x004095c0.
#include <windows.h>
#include "about_dialog.h"

// RE_CLASS(CAboutDlg)
// RE_HOOK(CAboutDlg, 0x00409250)
// RE_HOOK(GetMessageMap, 0x00409290)

static const AFX_MSGMAP* __stdcall CAboutDlg_GetBaseMessageMap()  // folded into 0x004095c0
{
    return &CDialog::messageMap;
}

const AFX_MSGMAP_ENTRY CAboutDlg::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CAboutDlg::messageMap = {&CAboutDlg_GetBaseMessageMap, &CAboutDlg::_messageEntries[0]};

// Builds the About box from dialog template 100.
// 0x00409250
CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

// No controls exchange data; kept as AppWizard wrote it.
// folded into 0x0040b070 (`ret 4`)
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

// Returns the (empty) message map.
// 0x00409290
const AFX_MSGMAP* CAboutDlg::GetMessageMap() const
{
    return &CAboutDlg::messageMap;
}
