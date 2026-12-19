// Emergency.exe About box: the AppWizard's CAboutDlg, opened from the main dialog's system menu. It derives from
// the bitmap-background dialog so it shows the game's wallpaper. Declaration: about_dlg.h. Message map expanded by hand
// (MFC 4.2, _AFXDLL).
// Identical-code folding: _GetBaseMessageMap (`return &CBitmapDialog::messageMap`) has the same bytes as
// CBitmapDialog::GetMessageMap; the linker kept one copy, 0x00402220 (that row is CBitmapDialog's, in
// bitmap_dialog.cpp), and the map 0x00404208 points at it. It is written out here without a row.
// Compiler-generated, not reconstructed as source: 0x00402000 scalar deleting destructor, 0x00402020 the implicit
// destructor.
#include <windows.h>
#include "about_dlg.h"
#include "emergency_app.h"

// RE_CLASS(CAboutDlg)
// RE_HOOK(CAboutDlg, 0x00401f60)
// RE_HOOK(DoDataExchange, 0x00402080)
// RE_HOOK(GetMessageMap, 0x00402090)

const AFX_MSGMAP_ENTRY CAboutDlg::_messageEntries[] = {
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CAboutDlg::messageMap = {&CAboutDlg::_GetBaseMessageMap, &CAboutDlg::_messageEntries[0]};

// Sets up the About box with the wallpaper from the game's Applet Data directory.
// The wallpaper path is built in a temporary: CString(Applet Data directory) + "wallpaper.bmp".
// 0x00401f60
CAboutDlg::CAboutDlg()
    : CBitmapDialog(CAboutDlg::IDD, CString(theApp.GetDirectory(DIRECTORY_APPLET_DATA)) + kWallpaperFile)
{
}

// Default data exchange (no controls to bind).
// 0x00402080
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CBitmapDialog::DoDataExchange(pDX);
}

// Folded into 0x00402220 (CBitmapDialog::GetMessageMap's bytes); no row of its own.
const AFX_MSGMAP* __stdcall CAboutDlg::_GetBaseMessageMap()
{
    return &CBitmapDialog::messageMap;
}

// MFC message-map getter; the About box handles no messages of its own.
// 0x00402090
const AFX_MSGMAP* CAboutDlg::GetMessageMap() const
{
    return &CAboutDlg::messageMap;
}
