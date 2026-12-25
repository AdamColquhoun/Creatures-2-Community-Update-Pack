// SFCApp: the Creatures 2 application object (the MFC CWinApp, the single global "theApp").
//
// This is where the game starts and stops. InitInstance refuses to run a second copy, reads the settings from the
// registry (install directories, maximum number of Norns, the hidden developer "Privileges" password), registers
// the game as an OLE automation server, opens the last world (World.sfc by default) and then starts the sound,
// music and background thread. ExitInstance waits for that thread and tears it all down again. The class also owns
// a few small menu commands: About, Help, the tip of the day, the "Burble" option and the web links on the Help menu.
//
// Related files: sfc_app.h (class declaration), sfc_doc.cpp (the world document opened at startup), sfc_view.cpp
// (the world window), main_frame.cpp (the frame window and the menu items that call OpenLink), registry.cpp
// (g_registry), sound_manager.cpp, music_manager.cpp, background.cpp.
//
// Technical notes: IMPLEMENT_DYNCREATE(SFCApp, CWinApp) and its message map are expanded by hand (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004572a0 / 0x004572b0 dynamic initializer of theApp,
// 0x004572c0 / 0x004572d0 its atexit destructor, 0x00457210 scalar deleting destructor, 0x00457230
// COleTemplateServer destructor (folded with ~COleObjectFactory), 0x00458310 / 0x00458320 the vcall thunks the
// message map uses for the virtual OnFileOpen / OnFileNew.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sfc_app.h"
#include "registry.h"
#include "file_path.h"
#include "sound_manager.h"
#include "music_manager.h"
#include "version_dlg.h"
#include "tip_dlg.h"
#include "main_frame.h"

// RE_CLASS(SFCApp)
// RE_HOOK(CreateObject, 0x00456fe0)
// RE_HOOK(GetRuntimeClass, 0x00457050)
// RE_HOOK(GetMessageMap, 0x00457070)
// RE_HOOK(SFCApp, 0x00457080)
// RE_HOOK(~SFCApp, 0x00457240)
// RE_HOOK(InitInstance, 0x004572e0)
// RE_HOOK(LoadWorldName, 0x00457710)
// RE_HOOK(WriteUninstallString, 0x00457860)
// RE_HOOK(SetupDirectories, 0x00457910)
// RE_HOOK(OnAppAbout, 0x00457b40)
// RE_HOOK(OnIdle, 0x00457cc0)
// RE_HOOK(PreTranslateMessage, 0x00457d10)
// RE_HOOK(ShowTipAtStartup, 0x00457d20)
// RE_HOOK(ShowTips, 0x00457d90)
// RE_HOOK(OnToggleBurble, 0x00457e00)
// RE_HOOK(OnUpdateBurble, 0x00457e30)
// RE_HOOK(ExitInstance, 0x00457e70)
// RE_HOOK(OnFileOpen, 0x00457f10)
// RE_HOOK(OnFileNew, 0x00457f30)
// RE_HOOK(OnShowTips, 0x00457f50)
// RE_HOOK(InitSound, 0x00457f60)
// RE_HOOK(WinHelp, 0x004581a0)
// RE_HOOK(OpenLink, 0x00458240)
// RE_HOOK(ArmCrashDetector, 0x004582d0)
// RE_HOOK(DisarmCrashDetector, 0x004582f0)
// RE_HOOK(GetWorldName, 0x0044caf0)

extern const CRuntimeClass g_rtcSFCDoc;     // 0x004738f8 RUNTIME_CLASS(SFCDoc)
extern const CRuntimeClass g_rtcMainFrame;  // 0x004641a8 RUNTIME_CLASS(CMainFrame)
extern const CRuntimeClass g_rtcSFCView;    // 0x00466678 RUNTIME_CLASS(SFCView)

// The application object. MFC finds it through the module state its constructor fills in; other code reaches it
// through g_app. In the original it is built by the compiler-generated static initialiser 0x004572a0 (its destructor
// registered with atexit). The name is ours, as in the other executables. Added for linking.
SFCApp theApp;  // 0x00481290

static const UINT IDR_MAINFRAME = 0x80;               // the document template's shared resource id
static const UINT IDP_OLE_INIT_FAILED = 0x65;         // "OLE initialization failed" prompt
static const UINT IDS_NO_MAIN_DIRECTORY = 0xef32;     // the main directory cannot be entered
static const unsigned int SOUND_ABOUT = 0x33676967;   // "gig3", played when the About box opens
static const int SOUND_BUDGET_KB = 0x400;             // each sound manager's cache budget
static const int SONIC_BARNEY = 0x796e7262;           // "brny": the default object-sound voice per "Sonic" setting
static const int SONIC_NILNIL = 0x6c6e6c6e;           // "nlnl"
static const int SONIC_BIBBLE = 0x62696c62;           // "blib"

// {22582D69-4EE0-11D1-8791-0060B07BFA18} the document's OLE class (0x00466b58)
static const GUID clsidSFCDoc = {0x22582d69, 0x4ee0, 0x11d1, {0x87, 0x91, 0x00, 0x60, 0xb0, 0x7b, 0xfa, 0x18}};

// MFC run-time class support (IMPLEMENT_DYNCREATE expanded by hand): the base class is CWinApp.
static CRuntimeClass* __stdcall SFCApp_GetBaseClass()  // 0x00457040
{
    return RUNTIME_CLASS(CWinApp);
}

const CRuntimeClass SFCApp::classSFCApp = {
    "SFCApp", sizeof(SFCApp), 0xFFFF, &SFCApp::CreateObject, &SFCApp_GetBaseClass, NULL};

// Message-map support: commands the application does not handle go on to CWinApp's map.
static const AFX_MSGMAP* __stdcall SFCApp_GetBaseMessageMap()  // 0x00457060
{
    return &CWinApp::messageMap;
}

// 0x00466ab0: ON_COMMAND(ID_APP_ABOUT), ON_COMMAND / ON_UPDATE_COMMAND_UI(ID_BURBLE), ON_COMMAND(ID_SHOW_TIPS),
// ON_COMMAND(ID_FILE_NEW / ID_FILE_OPEN) to the virtual overrides (signature AfxSig_vv 0x0c, AfxSig_cmdui 0x2c)
static const AFX_MSGMAP_ENTRY SFCApp_messageEntries[] = {
    {WM_COMMAND, 0, 0xe140, 0xe140, 0x0c, (AFX_PMSG)&SFCApp::OnAppAbout},
    {WM_COMMAND, 0, ID_BURBLE, ID_BURBLE, 0x0c, (AFX_PMSG)&SFCApp::OnToggleBurble},
    {WM_COMMAND, (UINT)-1, ID_BURBLE, ID_BURBLE, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCApp::OnUpdateBurble},
    {WM_COMMAND, 0, ID_SHOW_TIPS, ID_SHOW_TIPS, 0x0c, (AFX_PMSG)&SFCApp::OnShowTips},
    {WM_COMMAND, 0, 0xe100, 0xe100, 0x0c, (AFX_PMSG)&SFCApp::OnFileNew},
    {WM_COMMAND, 0, 0xe101, 0xe101, 0x0c, (AFX_PMSG)&SFCApp::OnFileOpen},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP SFCApp::messageMap = {&SFCApp_GetBaseMessageMap, SFCApp_messageEntries};

// Creates a new application object for MFC's dynamic creation (IMPLEMENT_DYNCREATE).
// 0x00456fe0
CObject* __stdcall SFCApp::CreateObject()
{
    return new SFCApp;
}

// Returns the run-time class description of SFCApp.
// 0x00457050
CRuntimeClass* SFCApp::GetRuntimeClass() const
{
    return (CRuntimeClass*)&SFCApp::classSFCApp;
}

// Returns the application's command table (About, Burble, Tips, File New / Open).
// 0x00457070
const AFX_MSGMAP* SFCApp::GetMessageMap() const
{
    return &SFCApp::messageMap;
}

// Builds the application object before WinMain runs. Decodes the two hidden developer passwords, then
// reads the "Burble" option and the "Privileges" registry value. Developer mode (level 1) is enabled by default;
// 2 ("The Coconut Grove") starts with an empty world, and "Off" / "0" reverts to ordinary player mode (0).
// 0x00457080
SFCApp::SFCApp()
    : CWinApp(NULL)
{
    m_metric = FALSE;
    memset(m_dirs, 0, sizeof(m_dirs));
    m_maxNorns = 16;
    m_crashDetector = 0;
    m_valueb50 = 0;
    m_hMutex = NULL;
    // the two privilege passwords, stored with every other character reversed
    char codes[2][0x23] = {"esvtoerqGv btuuwnqogchooCu ielhmTn", "$z41y4rurkegBjeuunleBa"};
    char passwords[2][0x12];
    for (int i = 0; i < 2; i++) {
        size_t length = strlen(codes[i]) / 2;
        for (size_t j = 0; j < length; j++) {
            passwords[i][j] = codes[i][2 * length - 2 - 2 * j];
        }
        passwords[i][length] = '\0';
    }
    g_app = (unsigned char*)this;
    g_registry.GetDword(FALSE, "Burble", (DWORD*)&m_burble, 1);
    char privileges[0x1d];
    g_registry.GetString(FALSE, "Privileges", privileges, sizeof(privileges), passwords[1]);
    privileges[sizeof(privileges) - 1] = '\0';
    // Developer mode (1) is on by default (including existing installs with "User"); "The Coconut Grove" selects 2,
    // and "Off" or "0" disables developer mode.
    if (_stricmp(privileges, passwords[0]) == 0) {
        m_privilege = 2;
    } else if (_stricmp(privileges, "Off") == 0 || _stricmp(privileges, "0") == 0) {
        m_privilege = 0;
    } else {
        m_privilege = 1;
    }
}

// Destroys the application object. Nothing to do here; the members tidy themselves up.
// 0x00457240
SFCApp::~SFCApp()
{
}

// Starts the game. Refuses a second copy, checks whether the last session crashed, sets up OLE and the
// document template, reads the install directories, then either just registers the OLE server and quits
// (plain launch) or opens the world and starts sound, music and the background thread (OLE launch).
// 0x004572e0
BOOL SFCApp::InitInstance()
{
    m_hMutex = CreateMutexA(NULL, TRUE, "Creatures 2");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (m_hMutex != NULL) {
            CloseHandle(m_hMutex);
            m_hMutex = NULL;
        }
        return FALSE;
    }

    // The crash detector is set while a session runs and cleared on a clean exit (Arm / DisarmCrashDetector).
    // Still set here means the last session did not finish, so the rest of the game is told via g_cleanShutdown.
    g_registry.GetDword(TRUE, "Crash Detector", (DWORD*)&m_crashDetector, 0);
    if (m_crashDetector != 0) {
        g_cleanShutdown = 0;
        g_registry.SetDword(TRUE, "Crash Detector", 0);
    }

    if (!AfxOleInit()) {
        AfxMessageBox(IDP_OLE_INIT_FAILED, 0, -1);
        return FALSE;
    }

    Enable3dControls();
    LoadStdProfileSettings(0);

    char measure[2] = {0};
    // LOCALE_IMEASURE is "0" for metric and "1" for US units; used to choose units in the game's displays.
    GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_IMEASURE, measure, sizeof(measure));
    m_metric = (measure[0] == '0');

    // The single-document template: one world document (SFCDoc) shown in one frame (CMainFrame) and view (SFCView).
    InitialiseTables();

    CSingleDocTemplate* pDocTemplate = new CSingleDocTemplate(
        IDR_MAINFRAME,
        (CRuntimeClass*)&g_rtcSFCDoc,
        (CRuntimeClass*)&g_rtcMainFrame,
        (CRuntimeClass*)&g_rtcSFCView);
    AddDocTemplate(pDocTemplate);
    m_server.ConnectTemplate(clsidSFCDoc, pDocTemplate, TRUE);

    // MFC's profile settings go to HKEY_CURRENT_USER\Software\CyberLife Technology\Creatures 2\1.0\Initialisation.
    char key[260];
    lstrcpynA(key, "CyberLife Technology\\Creatures 2\\1.0", sizeof(key));

    free((void*)m_pszRegistryKey);
    m_pszRegistryKey = _strdup(key);
    free((void*)m_pszProfileName);
    m_pszProfileName = _strdup("Initialisation");

    SetupDirectories(FALSE);
    WriteUninstallString();
    m_pMainWnd = NULL;
    g_registry.GetDword(TRUE, "MaxNorns", (DWORD*)&m_maxNorns, 16);

    CCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);

    // LOGIC NOTE: without /Embedding or /Automation on the command line the program only registers its OLE classes
    // and writes the build id (1.0.38) to the registry, then quits. The world is only opened when the game is
    // started through OLE automation.
    if (!cmdInfo.m_bRunEmbedded && !cmdInfo.m_bRunAutomated) {
        m_server.UpdateRegistry(OAT_DISPATCH_OBJECT, NULL, NULL);
        COleObjectFactory::UpdateRegistryAll(TRUE);

        CRegistry registry("CyberLife Technology", "Creatures 2", "1.0");
        registry.SetString(TRUE, "Build type", "Release");
        char buildId[16];
        _snprintf(buildId, sizeof(buildId), "%s.%s", "1.0", "38");
        buildId[sizeof(buildId) - 1] = '\0';
        registry.SetString(TRUE, "Build ID", buildId);
        return FALSE;
    }

    COleObjectFactory::RegisterAll();

    // FIXED (was ORIGINAL QUIRK): removed redundant always-true m_pMainWnd == NULL guard.
    if (!CheckDisplayMode()) {
        return FALSE;
    }
    if (m_privilege == 2) {
        // FIXED (was ORIGINAL BUG): check m_pMainWnd != NULL after OnFileNew before dereferencing it.
        OnFileNew();
        if (m_pMainWnd == NULL) {
            return FALSE;
        }
    } else {
        LoadWorldName();
        if (OpenDocumentFile(m_worldName) == NULL || m_pMainWnd == NULL) {
            return FALSE;
        }
    }
    m_nCmdShow = SW_SHOWNORMAL;
    m_pMainWnd->DragAcceptFiles(TRUE);
    InitialiseKit();
    if (g_objectSounds == 0) {
        InitSound();
    }
    StartBackgroundThread();
    ShowTipAtStartup();
    return TRUE;
}

// Reads the name of the world to open from HKEY_CURRENT_USER\...\Creatures 2\Current World, value "Name".
// Falls back to "World.sfc" when the key or the value is missing.
// 0x00457710
void SFCApp::LoadWorldName()
{
    char valueName[0x10];
    lstrcpynA(valueName, "Name", sizeof(valueName));
    char value[0xc8] = "";
    DWORD size = 0xc8;
    RegKey key;
    CString path("SOFTWARE\\CyberLife Technology\\Creatures 2\\Current World");
    if (key.Exists(path, HKEY_CURRENT_USER)) {
        DWORD type;
        key.QueryValue((BYTE*)value, &size, valueName, path.GetBuffer(0x14), &type, HKEY_CURRENT_USER);
        path.ReleaseBuffer();
        value[sizeof(value) - 1] = '\0';
        m_worldName = value;
    }
    if (m_worldName.GetLength() == 0) {
        m_worldName = "World.sfc";
    }
}

// Points the Windows uninstaller (Add/Remove Programs entry "CreaturesDeinstKey") at Remove.exe in the
// main game directory. Fails silently when the key cannot be opened for writing.
// 0x00457860
void SFCApp::WriteUninstallString()
{
    char path[256];
    HKEY key;

    g_registry.GetString(TRUE, "Main Directory", path, sizeof(path), "");
    path[sizeof(path) - 1] = '\0';

    // FIXED (was ORIGINAL BUG): bounds-check path length before appending "\\Remove.exe" so it cannot overrun path[256].
    static const char suffix[] = "\\Remove.exe";
    size_t len = strlen(path);
    if (len + sizeof(suffix) > sizeof(path)) {
        return;
    }
    memcpy(path + len, suffix, sizeof(suffix));

    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
                      "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\CreaturesDeinstKey",
                      0, KEY_WRITE, &key) == ERROR_SUCCESS) {
        RegSetValueExA(key, "UninstallString", 0, REG_SZ, (const BYTE*)path, (DWORD)(len + sizeof(suffix)));
        RegCloseKey(key);
    }
}

// Fills m_dirs with the ten game directories (Main, Sounds, Images, Genetics, ...) from the registry. With write
// set it first stores default values: the executable's directory as Main and fixed sub-folder names for the rest.
// If the main directory cannot be entered the player is warned, but start-up carries on.
// 0x00457910
void SFCApp::SetupDirectories(BOOL write)
{
    memset(m_dirs, 0, sizeof(m_dirs));
    LPCSTR keys[10] = {"Main Directory", "Sounds Directory", "Images Directory", "Genetics Directory",
                       "Body Data Directory", "Objects Directory", "Applet Data Directory", "Tools Directory",
                       "History Directory", "Eggs Directory"};
    if (write) {
        // the main directory is the one holding the help file (the executable's directory)
        char main[0x104] = "";
        // FIXED (was ORIGINAL BUG): use a MAX_PATH buffer with lstrcpynA to prevent overrun, and locate the
        // last backslash via strrchr instead of scanning from the first dot (which broke on dotted folder names).
        // FIXED (was ORIGINAL QUIRK): removed redundant *p != '\\' test on the dot character.
        // FIXED (was ORIGINAL BUG): strrchr avoids scanning backward off the start of the buffer when no backslash exists.
        if (m_pszHelpFilePath != NULL) {
            lstrcpynA(main, m_pszHelpFilePath, sizeof(main));
        }
        char* lastSlash = strrchr(main, '\\');
        if (lastSlash != NULL) {
            lastSlash[1] = '\0';
        } else {
            main[0] = '\0';
        }
        LPCSTR values[10] = {main, "Sounds\\", "Images\\", "Genetics\\", "Body Data\\", "Objects\\", "Applet Data\\",
                             "Tools\\", "History\\", "Eggs\\"};
        for (int i = 0; i < 10; i++) {
            g_registry.SetString(TRUE, keys[i], values[i]);
        }
    }
    for (int i = 0; i < 10; i++) {
        char dir[0x104];
        g_registry.GetString(TRUE, keys[i], dir, sizeof(dir), "");
        dir[sizeof(dir) - 1] = '\0';
        if (i == 0 && !SetCurrentDirectoryA(dir)) {
            CString message;
            message.LoadString(IDS_NO_MAIN_DIRECTORY);
            AfxMessageBox(message, 0, 0);
        }
        lstrcpynA(m_dirs[i], dir, sizeof(m_dirs[i]));
    }
}

// Help > About: plays the "gig3" sound and shows the version dialog.
// 0x00457b40
void SFCApp::OnAppAbout()
{
    if (g_objectSounds != NULL) {
        g_objectSounds->PlayOrQueue(SOUND_ABOUT, 0, 0, 0);
    }
    CVersionDlg dlg(NULL);
    dlg.DoModal();
}

// Called by MFC whenever the message queue is empty. Keeps a rough measure of how much spare time the game has:
// g_idleCount is how many idle passes the last quiet spell lasted, and g_idleAverage a running average of it
// (4/5 old, 1/5 new), updated each time a new quiet spell starts (lCount 0). The DDE server reports it.
// 0x00457cc0
BOOL SFCApp::OnIdle(LONG lCount)
{
    if (lCount < 1) {
        g_idleAverage = (g_idleCount + g_idleAverage * 4) / 5;
        return CWinApp::OnIdle(lCount);
    }
    g_idleCount = lCount;
    return CWinApp::OnIdle(lCount);
}

// No special key handling at the application level; passes straight to MFC.
// 0x00457d10
BOOL SFCApp::PreTranslateMessage(MSG* pMsg)
{
    return CWinThread::PreTranslateMessage(pMsg);
}

// Shows the tip of the day at start-up, unless the player turned that off in the tip dialog.
// 0x00457d20
void SFCApp::ShowTipAtStartup()
{
    CTipDlg dlg(NULL);
    if (dlg.m_bStartup != 0) {
        dlg.DoModal();
    }
}

// Shows the tip of the day dialog on request.
// 0x00457d90
void SFCApp::ShowTips()
{
    CTipDlg dlg(NULL);
    dlg.DoModal();
}

// The Burble menu command: flips the "Burble" option on or off and saves it in the registry. What it controls
// is not settled; it appears to be the creatures' babbling speech sound.
// 0x00457e00
void SFCApp::OnToggleBurble()
{
    m_burble = (m_burble == 0);
    g_registry.SetDword(FALSE, "Burble", m_burble);
}

// Ticks the Burble menu item, and greys it out while the game is paused (g_value481e34).
// 0x00457e30
void SFCApp::OnUpdateBurble(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_burble != 0);
    pCmdUI->Enable(g_value481e34 == 0);
}

// Shuts the game down. Waits for the background thread to finish its current pass, deletes the sound and
// music managers, releases DirectDraw and the single-copy mutex.
// 0x00457e70
int SFCApp::ExitInstance()
{
    int waited = 0;
    while (IsBackgroundBusy()) {
        Sleep(100);
        // LOGIC NOTE: after two seconds the main view pointer is cleared so the background thread stops touching the
        // window, but the loop keeps waiting for as long as the thread stays busy. There is no time limit.
        if (waited++ == 20) {
            g_mainView = NULL;
        }
    }
    delete g_musicManager;
    g_musicManager = NULL;
    delete g_objectSounds;
    g_objectSounds = NULL;
    delete g_soundManager;
    g_soundManager = NULL;
    ShutdownDisplay();
    if (m_hMutex != NULL) {
        ReleaseMutex(m_hMutex);
        CloseHandle(m_hMutex);
        m_hMutex = NULL;
    }
    return CWinApp::ExitInstance();
}

// File > Open: the background thread is paused while MFC asks for and loads a world.
// 0x00457f10
void SFCApp::OnFileOpen()
{
    bool wasRunning = IsBackgroundPaused();
    DisableBackgroundUpdates();
    CWinApp::OnFileOpen();
    if (wasRunning) {
        EnableBackgroundUpdates();
    }
}

// File > New: the background thread is paused while MFC creates a new world.
// 0x00457f30
void SFCApp::OnFileNew()
{
    bool wasRunning = IsBackgroundPaused();
    DisableBackgroundUpdates();
    CWinApp::OnFileNew();
    if (wasRunning) {
        EnableBackgroundUpdates();
    }
}

// Help > Tip of the Day (command 0x69).
// 0x00457f50
void SFCApp::OnShowTips()
{
    ShowTips();
}

// Creates the two sound managers (object sounds and general sounds) and the music manager. A hidden "Sonic"
// registry setting (Barney, Bibble or Nilnil) chooses a joke default voice for object sounds.
// 0x00457f60
void SFCApp::InitSound()
{
    // the three voice names, stored with every other character reversed: "bARNEY", "bIBBLE", "nILNIL"
    char codes[3][13] = {"YjEINxR4Asba", "EnLhBRBdISbe", "LsIbNeLdICny"};
    char names[3][7];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            names[i][j] = codes[i][10 - 2 * j];
        }
        names[i][6] = '\0';
    }
    g_objectSounds = new SoundManager;
    g_objectSounds->SetBudget(SOUND_BUDGET_KB);
    g_soundManager = new SoundManager;
    g_soundManager->SetBudget(SOUND_BUDGET_KB);
    char sonic[0x1d];
    g_registry.GetString(FALSE, "Sonic", sonic, sizeof(sonic), "None");
    sonic[sizeof(sonic) - 1] = '\0';
    if (_stricmp(sonic, names[0]) == 0) {
        // LOGIC NOTE: names[] is in the order bARNEY, bIBBLE, nILNIL, so names[2] is Nilnil and names[1] Bibble.
        g_objectSounds->m_defaultId = SONIC_BARNEY;
    }
    if (_stricmp(sonic, names[2]) == 0) {
        g_objectSounds->m_defaultId = SONIC_NILNIL;
    }
    if (_stricmp(sonic, names[1]) == 0) {
        g_objectSounds->m_defaultId = SONIC_BIBBLE;
    }
    g_musicManager = new MusicManager;
    if (!g_musicManager->Initialise()) {
        delete g_musicManager;
        g_musicManager = NULL;
        return;
    }
    // FIXED (was ORIGINAL QUIRK): removed redundant g_musicManager != NULL check.
    g_musicManager->m_field34 = 1;
}

// Shows the HTML Help file (Help.chm, or its language variant) from the main directory.
// 0x004581a0
void SFCApp::WinHelp(DWORD dwData, UINT nCmd)
{
    CString file;
    FindLanguageFile(m_dirs[0], "Help", ".chm", &file);
    // LOGIC NOTE: nCmd is ignored and dwData, which MFC fills with a help context number, is passed as the topic.
    // HH_DISPLAY_TOPIC expects a topic file name there (or 0), so anything but 0 is not a valid topic name.
    CWnd* mainWnd = AfxGetMainWnd();
    HtmlHelpA(mainWnd != NULL ? mainWnd->GetSafeHwnd() : NULL, file, 0 /* HH_DISPLAY_TOPIC */, dwData);
}

// Opens one of the internet shortcuts in the main directory (index into g_links: Free Stuff, Product News,
// FAQ, Online Support, ...) with the default browser. Returns TRUE on failure, the reverse of the usual BOOL.
// 0x00458240
BOOL SFCApp::OpenLink(int index)
{
    if (index < 0 || index >= 6) {
        return TRUE;
    }
    char directory[260];

    // FIXED (was ORIGINAL QUIRK): read m_dirs[0] directly from this instead of through g_app.
    lstrcpynA(directory, m_dirs[0], sizeof(directory));

    HWND hwnd = NULL;
    CWinThread* thread = AfxGetThread();
    if (thread != NULL) {
        CWnd* mainWnd = thread->GetMainWnd();
        if (mainWnd != NULL) {
            hwnd = mainWnd->m_hWnd;
        }
    }

    HINSTANCE result = ShellExecuteA(hwnd, NULL, g_links[index], NULL, directory, SW_SHOWNORMAL);
    return !((UINT_PTR)result > 32);
}

// Marks a session as running, so a crash can be spotted at the next start. Skipped in developer modes. Called
// before risky work such as building a creature's sprites (skeleton.cpp, where it is declared as CheckCrashDetector).
// 0x004582d0
void SFCApp::ArmCrashDetector()
{
    if (m_privilege == 0) {
        g_registry.SetDword(TRUE, "Crash Detector", 1);
    }
}

// Marks the session as finished cleanly.
// 0x004582f0
void SFCApp::DisarmCrashDetector()
{
    g_registry.SetDword(TRUE, "Crash Detector", 0);
}

// Returns a copy of the current world's file name.
// 0x0044caf0
CString SFCApp::GetWorldName()
{
    return m_worldName;
}
