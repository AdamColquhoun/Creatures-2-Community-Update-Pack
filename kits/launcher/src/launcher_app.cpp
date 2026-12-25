// Launcher.exe application class: the splash screen at start-up, then (from the first idle moment) the disc check,
// the applet installers and the start of Creatures2.exe. Class declaration: src/launcher_app.h. Expanded from BEGIN_MESSAGE_MAP(CLauncherApp, CWinApp) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004023e0 scalar deleting destructor, the static initializers
// 0x00402640 / 0x00402650 / 0x00402660, InitInstance's atexit thunk 0x00402800 for its static splash dialog
// (compiler_generated.txt). CSplashDlg's implicit destructor 0x00402810 lies in this unit's range (emitted for that
// static) but is CSplashDlg's row (src/splash_dlg.cpp).
#include <windows.h>
#include <string.h>
#include "launcher_app.h"
#include "registry.h"
#include "splash_dlg.h"

// RE_CLASS(CLauncherApp)
// RE_HOOK(_GetBaseMessageMap, 0x00402360)
// RE_HOOK(GetMessageMap, 0x00402370)
// RE_HOOK(CLauncherApp, 0x00402380)
// RE_HOOK(~CLauncherApp, 0x00402400)
// RE_HOOK(InitInstance, 0x00402680)
// RE_HOOK(ExitInstance, 0x00402880)
// RE_HOOK(OnIdle, 0x00402890)
// RE_HOOK(RunApplets, 0x00402a00)
// RE_HOOK(StartGame, 0x00402b90)
// RE_HOOK(RunAndWait, 0x00402c50)
// RE_HOOK(IsGameRunning, 0x00402cf0)

static const UINT ID_HELP = 0xe146;  // afxres.h
static const LPCSTR kGameMutex = "Creatures 2";  // created by Creatures2.exe while it runs
static const DWORD kStartTimeout = 5000;         // ms RunAndWait waits for the started program to end
static const DWORD kIgnoredWindowSize = 255;     // STARTUPINFO dwXSize / dwYSize

// String table (the German build's resources)
static const UINT IDS_GAME_CRASHED = 2;           // "Creatures 2 crashed last time you played. ..."
static const UINT IDP_OLE_INIT_FAILED = 0xe001;   // "Could not initialise OLE. ..."
static const UINT IDS_STARTUP_FAILED = 0xe002;    // "An error was detected during startup. ..."
static const UINT IDS_ALREADY_RUNNING = 0xe003;   // "Creatures 2 appears to be already running. ..."

static const LPCSTR kAppTitle = "Creatures 2";        // the splash dialog's caption
static const LPCSTR kVersionFile = "Version.txt";     // its first line is shown on the splash
static const LPCSTR kCrashDetector = "Crash Detector";  // HKLM DWORD, set by the game while it runs
static const LPCSTR kGameServer = "SFC2.OLE";         // the game's automation server
static const LPCSTR kRegistryCompany = "CyberLife Technology";
static const LPCSTR kRegistryProduct = "Creatures 2";
static const LPCSTR kRegistryVersion = "1.0";

static const char kAppletSeparator = '|';

BOOL __cdecl ConfirmDiscPresent();  // 0x004029d0 (src/disc_prompt.cpp)

// The launcher's file names (.data 0x0040c11c..0x0040c128, pointer variables) and its launch flag
LPCSTR g_appletsFile = "Applets Installed";  // 0x0040c120 (RunApplets)
LPCSTR g_gameFile = "Creatures2.exe";        // 0x0040c124 (StartGame)
LPCSTR g_titleBitmapFile = "Title.bmp";      // 0x0040c128 (CSplashDlg::OnInitDialog)
BOOL g_launchPending = TRUE;                 // 0x0040c12c (OnIdle)

// The application object. MFC finds it through the module state its constructor fills in; no code names it. In the
// original it is built by the compiler-generated static initialiser 0x00402650. The name is ours, as in the kits.
CLauncherApp theApp;  // 0x0040c698

const AFX_MSGMAP_ENTRY CLauncherApp::_messageEntries[] = {
    {WM_COMMAND, (WORD)BN_CLICKED, ID_HELP, ID_HELP, 12 /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},  // ON_COMMAND
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CLauncherApp::messageMap = {&CLauncherApp::_GetBaseMessageMap, &CLauncherApp::_messageEntries[0]};

// The base class's message map (MFC message-map plumbing).
// 0x00402360
const AFX_MSGMAP* __stdcall CLauncherApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// This class's message map (ID_HELP only).
// 0x00402370
const AFX_MSGMAP* CLauncherApp::GetMessageMap() const
{
    return &CLauncherApp::messageMap;
}

// Constructor: CWinApp and the (unused) World Switcher member only.
// 0x00402380
CLauncherApp::CLauncherApp()
{
    // Place all significant initialization in InitInstance
}

// Destructor: the members and the base only.
// 0x00402400
CLauncherApp::~CLauncherApp()
{
}

// Shows the splash dialog with the Version.txt line; the launch itself runs from the first OnIdle.
// 0x00402680
BOOL CLauncherApp::InitInstance()
{
    Enable3dControls();  // MFC in a shared DLL

    if (!AfxOleInit()) {
        AfxMessageBox(IDP_OLE_INIT_FAILED, MB_ICONSTOP);
        return FALSE;
    }

    static CSplashDlg splash;
    if (!splash.Create(CSplashDlg::IDD))
        return FALSE;
    m_pMainWnd = &splash;
    splash.SetWindowText(kAppTitle);

    try {
        CStdioFile versionFile;
        CFileException error;
        splash.m_version.ShowWindow(SW_HIDE);
        if (versionFile.Open(kVersionFile, CFile::modeRead, &error)) {
            char version[256] = "";
            // FIXED (was ORIGINAL BUG): check ReadString's return value so an empty file does not show uninitialised data
            if (versionFile.ReadString(version, sizeof version) != NULL)
                splash.SetVersionText(version);
        }
    } catch (CFileException* e) {
        // FIXED (was ORIGINAL BUG): delete the caught MFC exception to prevent leaking it
        e->ReportError();
        e->Delete();
    }
    return TRUE;
}

// Nothing of its own: the default clean-up.
// 0x00402880
int CLauncherApp::ExitInstance()
{
    return CWinApp::ExitInstance();
}

// The launch sequence, once: the disc check, the "already running" and "crashed last time" warnings, the applet
// installers and the game. Then the splash closes and the launcher quits.
// 0x00402890
BOOL CLauncherApp::OnIdle(LONG lCount)
{
    if (g_launchPending) {
        g_launchPending = FALSE;
        if (ConfirmDiscPresent()) {
            CRegistry registry(kRegistryCompany, kRegistryProduct, kRegistryVersion);
            if (IsGameRunning()) {
                AfxMessageBox(IDS_ALREADY_RUNNING, MB_ICONEXCLAMATION);
                if (m_pMainWnd != NULL)
                    m_pMainWnd->UpdateWindow();
            } else {
                DWORD crashed = 0;
                registry.GetDword(TRUE, kCrashDetector, &crashed, 0);
                if (crashed) {
                    AfxMessageBox(IDS_GAME_CRASHED, MB_ICONEXCLAMATION);
                    if (m_pMainWnd != NULL)
                        m_pMainWnd->UpdateWindow();
                }
                BeginWaitCursor();
                // FIXED (was ORIGINAL QUIRK): use logical && instead of bitwise & so a failed applet does not start
                // the game and any nonzero BOOL from StartGame succeeds
                BOOL started = RunApplets() && StartGame();
                EndWaitCursor();
                if (!started)
                    AfxMessageBox(IDS_STARTUP_FAILED, MB_ICONEXCLAMATION);
            }
        }
        if (m_pMainWnd != NULL)
            m_pMainWnd->DestroyWindow();
        PostQuitMessage(0);
    }
    return CWinApp::OnIdle(lCount);
}

// Runs every installer named in g_appletsFile ("path|path|...|") that exists; true when each one finished in time.
// 0x00402a00
bool CLauncherApp::RunApplets()
{
    CFile list;
    if (!list.Open(g_appletsFile, CFile::modeRead))
        return false;

    DWORD length = list.GetLength();
    if (length == 0)
        return true;
    if (length > 16UL * 1024UL * 1024UL)
        return false;
    char* text = new char[length + 1];
    if (text == NULL)
        return false;
    bool allFinished = true;
    try {
        CArchive archive(&list, CArchive::load);
        UINT bytesRead = archive.Read(text, length);
        if (bytesRead > length)
            bytesRead = length;
        text[bytesRead] = '\0';

        // FIXED (was ORIGINAL BUG): allocate length + 1 and NUL-terminate text so strchr never runs past the buffer
        // FIXED (was ORIGINAL QUIRK): also handle a trailing entry without a final '|' separator
        char* entry = text;
        while (*entry != '\0') {
            char* separator = strchr(entry, kAppletSeparator);
            if (separator != NULL)
                *separator = '\0';
            if (*entry != '\0') {
                CFileStatus status;
                if (CFile::GetStatus(entry, status)) {
                    if (!RunAndWait(entry))
                        allFinished = false;
                }
            }
            if (separator == NULL)
                break;
            entry = separator + 1;
        }
    } catch (...) {
        delete[] text;
        throw;
    }
    delete[] text;
    return allFinished;
}

// Starts Creatures2.exe and checks that its automation server answers; TRUE when both succeed.
// 0x00402b90
BOOL CLauncherApp::StartGame()
{
    if (!RunAndWait(g_gameFile))
        return FALSE;
    COleDispatchDriver game;
    COleException error;
    // the dispatch is released again at once (the driver goes out of scope): this only checks that the game's
    // automation server answers
    return game.CreateDispatch(kGameServer, &error);
}

// Starts path and waits up to kStartTimeout for it to finish (the applet installers and the game's own launcher stub
// end at once).
// 0x00402c50
BOOL CLauncherApp::RunAndWait(LPCSTR path)
{
    if (path == NULL || path[0] == '\0')
        return FALSE;
    STARTUPINFO startup = {sizeof(STARTUPINFO)};
    // ORIGINAL QUIRK: size and show state are ignored, dwFlags sets neither STARTF_USESIZE nor STARTF_USESHOWWINDOW
    startup.dwXSize = kIgnoredWindowSize;
    startup.dwYSize = kIgnoredWindowSize;
    startup.wShowWindow = SW_SHOW;
    PROCESS_INFORMATION process = {0};
    if (!CreateProcess(path, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &startup, &process))
        return FALSE;
    // FIXED (was ORIGINAL BUG): close both process and thread handles after waiting
    BOOL finished = (WaitForSingleObject(process.hProcess, kStartTimeout) == WAIT_OBJECT_0);
    CloseHandle(process.hProcess);
    CloseHandle(process.hThread);
    return finished;
}

// TRUE when Creatures 2 is already running (its named mutex exists).
// 0x00402cf0
BOOL CLauncherApp::IsGameRunning()
{
    HANDLE mutex = OpenMutex(MUTEX_ALL_ACCESS, TRUE, kGameMutex);
    if (mutex == NULL)
        return FALSE;
    CloseHandle(mutex);
    return TRUE;
}
