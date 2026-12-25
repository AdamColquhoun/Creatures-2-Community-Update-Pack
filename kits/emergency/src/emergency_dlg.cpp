// Emergency.exe main dialog: the program's only real window. An AppWizard dialog (system-menu About box,
// minimised-icon painting) on the bitmap-background base, with three commands: restore the previous world from
// <Main>\Backup\, create a new world from Eden.sfc, and start the Launcher. Declaration: emergency_dlg.h; file
// helpers in file_ops.cpp. Message map expanded by hand (MFC 4.2, _AFXDLL).
// Identical-code folding: _GetBaseMessageMap (`return &CBitmapDialog::messageMap`) has the same bytes as
// CBitmapDialog::GetMessageMap; the linker kept one copy, 0x00402220 (that row is CBitmapDialog's, in
// bitmap_dialog.cpp), and the map 0x00404228 points at it. It is written out here without a row.
// Compiler-generated, not reconstructed as source: 0x004021b0 scalar deleting destructor, 0x00401e50 the implicit
// destructor, 0x00402857 OnNewWorld's catch funclet, 0x00402970 CButton's scalar deleting destructor.
#include <windows.h>
#include "emergency_dlg.h"
#include "about_dlg.h"
#include "emergency_app.h"
#include "mfc_gdi.h"

// RE_CLASS(CEmergencyDlg)
// RE_HOOK(CEmergencyDlg, 0x004020a0)
// RE_HOOK(DoDataExchange, 0x004021d0)
// RE_HOOK(GetMessageMap, 0x00402230)
// RE_HOOK(OnInitDialog, 0x00402240)
// RE_HOOK(OnSysCommand, 0x00402350)
// RE_HOOK(OnPaint, 0x00402410)
// RE_HOOK(OnQueryDragIcon, 0x00402510)
// RE_HOOK(OnRestoreWorld, 0x00402520)
// RE_HOOK(OnNewWorld, 0x004026d0)
// RE_HOOK(OnLaunch, 0x00402870)
// RE_HOOK(OnTimer, 0x00402920)

BOOL __cdecl CopyFiles(LPCSTR sourceDirectory, LPCSTR destinationDirectory, LPCSTR pattern);  // 0x00402990 (file_ops.cpp)
void __cdecl DeleteFiles(LPCSTR directory, LPCSTR pattern);                                  // 0x00402ac0 (file_ops.cpp)

static const int AfxSig_vv = 12;   // afxmsg_.h: void (void)
static const int AfxSig_vw = 13;   // afxmsg_.h: void (UINT)
static const int AfxSig_vwl = 18;  // afxmsg_.h: void (UINT, LPARAM)
static const int AfxSig_hv = 35;   // afxmsg_.h: HANDLE (void) (= AfxSig_wv)

static const UINT kRefreshTimer = 1;           // OnTimer's timer
static const UINT kRefreshInterval = 100;      // ms
static const char kBackupDirectory[] = "Backup\\";  // under the main directory
static const char kGameLogFiles[] = "GameLog";      // in the History directory
static const char kPhotoFiles[] = "Photo_*.*";
static const char kCreatureFiles[] = "CR_*.*";
static const char kCrashDetectorValue[] = "Crash Detector";  // registry value (HKLM, the game's key)
static const char kEggstraKey[] = "SOFTWARE\\CyberLife Technology\\Creatures 2\\Hatchery\\1.0\\Eggstra";  // HKCU
static const char kLauncherFile[] = "Launcher.exe";  // in the main directory
// The world and image file names are pointer variables (0x00405198 / 0x0040519c / 0x004051a0, read through memory)
static const char* g_worldFile = "World.sfc";
static const char* g_edenFile = "Eden.sfc";
static const char* g_imageFiles = "*.S16";

const AFX_MSGMAP_ENTRY CEmergencyDlg::_messageEntries[] = {
    {WM_SYSCOMMAND, 0, 0, 0, AfxSig_vwl, (AFX_PMSG)(void (CCmdTarget::*)(UINT, LPARAM))&CEmergencyDlg::OnSysCommand},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CEmergencyDlg::OnPaint},
    {WM_QUERYDRAGICON, 0, 0, 0, AfxSig_hv, (AFX_PMSG)(HCURSOR (CCmdTarget::*)())&CEmergencyDlg::OnQueryDragIcon},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_RESTORE_WORLD, IDC_RESTORE_WORLD, AfxSig_vv,
     (AFX_PMSG)(void (CCmdTarget::*)())&CEmergencyDlg::OnRestoreWorld},  // ON_BN_CLICKED
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_NEW_WORLD, IDC_NEW_WORLD, AfxSig_vv,
     (AFX_PMSG)(void (CCmdTarget::*)())&CEmergencyDlg::OnNewWorld},  // ON_BN_CLICKED
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_LAUNCH, IDC_LAUNCH, AfxSig_vv,
     (AFX_PMSG)(void (CCmdTarget::*)())&CEmergencyDlg::OnLaunch},  // ON_BN_CLICKED
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CEmergencyDlg::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CEmergencyDlg::messageMap = {&CEmergencyDlg::_GetBaseMessageMap, &CEmergencyDlg::_messageEntries[0]};

// Sets up the dialog with the game's wallpaper and loads the application icon.
// 0x004020a0
CEmergencyDlg::CEmergencyDlg(CWnd* pParent)
    : CBitmapDialog(CEmergencyDlg::IDD, CString(theApp.GetDirectory(DIRECTORY_APPLET_DATA)) + kWallpaperFile, pParent)
{
    CWinApp* app = AfxGetApp();
    m_hIcon = (app != NULL) ? app->LoadIcon(IDR_MAINFRAME) : NULL;
}

// Binds the three command buttons to their controls.
// 0x004021d0
void CEmergencyDlg::DoDataExchange(CDataExchange* pDX)
{
    CBitmapDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_RESTORE_WORLD, m_restoreButton);
    DDX_Control(pDX, IDC_LAUNCH, m_launchButton);
    DDX_Control(pDX, IDC_NEW_WORLD, m_newWorldButton);
}

// Folded into 0x00402220 (CBitmapDialog::GetMessageMap's bytes); no row of its own.
const AFX_MSGMAP* __stdcall CEmergencyDlg::_GetBaseMessageMap()
{
    return &CBitmapDialog::messageMap;
}

// MFC message-map getter.
// 0x00402230
const AFX_MSGMAP* CEmergencyDlg::GetMessageMap() const
{
    return &CEmergencyDlg::messageMap;
}

// Adds the About item to the system menu, sets the icons, starts the button-refresh timer and warns if the game
// is still running.
// 0x00402240
BOOL CEmergencyDlg::OnInitDialog()
{
    CBitmapDialog::OnInitDialog();

    // Add "About..." menu item to system menu.
    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL) {
        CString strAboutMenu;
        strAboutMenu.LoadString(IDS_ABOUTBOX);
        if (!strAboutMenu.IsEmpty()) {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    SetIcon(m_hIcon, TRUE);   // Set big icon
    SetIcon(m_hIcon, FALSE);  // Set small icon

    SetTimer(kRefreshTimer, kRefreshInterval, NULL);
    if (theApp.IsGameRunning())
        AfxMessageBox(IDP_EXIT_GAME);
    return TRUE;
}

// Opens the About box for the system-menu item; other system commands go to the base class.
// 0x00402350
void CEmergencyDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX) {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    } else {
        CBitmapDialog::OnSysCommand(nID, lParam);
    }
}

// Draws the icon when the dialog is minimised (the AppWizard code).
// 0x00402410
void CEmergencyDlg::OnPaint()
{
    if (IsIconic()) {
        CPaintDC dc(this);  // device context for painting

        SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);

        // Center icon in client rectangle
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        dc.DrawIcon(x, y, m_hIcon);
    } else {
        CBitmapDialog::OnPaint();
    }
}

// Gives Windows the icon to show while the minimised dialog is dragged (AppWizard code).
// 0x00402510
HCURSOR CEmergencyDlg::OnQueryDragIcon()
{
    return (HCURSOR)m_hIcon;
}

// Copies the backed-up world (World.sfc), the creature, photo and game-log files and the images back from
// <Main>\Backup\ to where the game keeps them, after asking.
// 0x00402520
void CEmergencyDlg::OnRestoreWorld()
{
    if (AfxMessageBox(IDP_CONFIRM_RESTORE, MB_YESNO) != IDYES)
        return;
    CString mainDirectory(theApp.GetDirectory(DIRECTORY_MAIN));
    CString imagesDirectory(theApp.GetDirectory(DIRECTORY_IMAGES));
    CString historyDirectory(theApp.GetDirectory(DIRECTORY_HISTORY));
    CString backupDirectory = mainDirectory + kBackupDirectory;

    BOOL success = TRUE;
    if (mainDirectory.IsEmpty() || imagesDirectory.IsEmpty() || historyDirectory.IsEmpty()) {
        success = FALSE;
    } else {
        if (!CopyFiles(backupDirectory, mainDirectory, g_worldFile))
            success = FALSE;
        if (!CopyFiles(backupDirectory, historyDirectory, kCreatureFiles))
            success = FALSE;
        if (!CopyFiles(backupDirectory, historyDirectory, kPhotoFiles))
            success = FALSE;
        if (!CopyFiles(backupDirectory, historyDirectory, kGameLogFiles))
            success = FALSE;
        if (!CopyFiles(backupDirectory, imagesDirectory, g_imageFiles))
            success = FALSE;
    }
    if (success) {
        AfxMessageBox(IDP_WORLD_RESTORED);
        theApp.m_registry.SetDword(TRUE, kCrashDetectorValue, 0);
    } else {
        AfxMessageBox(IDP_RESTORE_FAILED, MB_OK);  // FIXED (was ORIGINAL QUIRK): error message uses MB_OK instead of MB_OKCANCEL
    }

    // ORIGINAL QUIRK: disabled only until the next OnTimer (100 ms), which enables it again while the game is not running
    m_restoreButton.EnableWindow(FALSE);
}

// Replaces the world with the empty Eden.sfc, deletes the history (game log, photos, creatures), clears the crash
// detector and the Hatchery's Eggstra key, after asking.
// 0x004026d0
void CEmergencyDlg::OnNewWorld()
{
    if (AfxMessageBox(IDP_CONFIRM_NEW_WORLD, MB_YESNO) != IDYES)
        return;
    CString mainDirectory(theApp.GetDirectory(DIRECTORY_MAIN));
    CString historyDirectory(theApp.GetDirectory(DIRECTORY_HISTORY));
    CString edenFile = mainDirectory + g_edenFile;
    CString worldFile = mainDirectory + g_worldFile;
    try {
        // FIXED (was ORIGINAL BUG): check CopyFile's result before deleting history or reporting success
        if (mainDirectory.IsEmpty() || !CopyFile(edenFile, worldFile, FALSE)) {
            AfxMessageBox(IDP_NEW_WORLD_FAILED);
        } else {
            if (!historyDirectory.IsEmpty()) {
                DeleteFiles(historyDirectory, kGameLogFiles);
                DeleteFiles(historyDirectory, kPhotoFiles);
                DeleteFiles(historyDirectory, kCreatureFiles);
            }
            theApp.m_registry.SetDword(TRUE, kCrashDetectorValue, 0);
            CString eggstraKey(kEggstraKey);
            RegDeleteKey(HKEY_CURRENT_USER, eggstraKey);
            AfxMessageBox(IDP_NEW_WORLD_CREATED);
        }
    } catch (CFileException* e) {
        // FIXED (was ORIGINAL QUIRK): delete the caught exception if one ever reaches this handler
        e->Delete();
        AfxMessageBox(IDP_NEW_WORLD_FAILED);
    }
    // ORIGINAL QUIRK: disabled only until the next OnTimer (100 ms), which enables it again while the game is not running
    m_newWorldButton.EnableWindow(FALSE);
}

// Starts the Launcher from the main directory and closes the dialog.
// 0x00402870
void CEmergencyDlg::OnLaunch()
{
    CString mainDirectory(theApp.GetDirectory(DIRECTORY_MAIN));
    CString launcher = mainDirectory + kLauncherFile;
    // FIXED (was ORIGINAL QUIRK): only close the dialog when ShellExecute succeeds (> 32)
    if ((int)(INT_PTR)ShellExecute(GetSafeHwnd(), NULL, launcher, NULL, mainDirectory, SW_SHOWNORMAL) > 32)
        OnOK();  // virtual in MFC (vtable +0xcc); mfc_app.h models CDialog::OnOK as a direct call
}

// Enables the buttons only while the game is not running.
// 0x00402920
void CEmergencyDlg::OnTimer(UINT nIDEvent)
{
    BOOL enable = !theApp.IsGameRunning();
    m_restoreButton.EnableWindow(enable);
    m_newWorldButton.EnableWindow(enable);
    m_launchButton.EnableWindow(enable);
    CBitmapDialog::OnTimer(nIDEvent);
}
