// Emergency.exe application class. Emergency is a small dialog-based kit for getting a stuck game back into a usable
// state; InitInstance runs the main dialog modally and returns FALSE to end the program. Declaration: emergency_app.h.
// Compiler-generated, not reconstructed as source: 0x00401cb0 scalar deleting destructor, the static initializers
// 0x00401d20 / 0x00401d30 / 0x00401d40 and the atexit destructor call 0x00401d50 for theApp.
// The main dialog's implicit destructor 0x00401e50 lies in this unit's range (emitted for the stack dialog in
// InitInstance, which inlines it) but belongs to emergency_dlg.cpp.
#include <windows.h>
#include "emergency_app.h"
#include "emergency_dlg.h"

// RE_CLASS(CEmergencyApp)
// RE_HOOK(_GetBaseMessageMap, 0x00401c30)
// RE_HOOK(GetMessageMap, 0x00401c40)
// RE_HOOK(CEmergencyApp, 0x00401c50)
// RE_HOOK(~CEmergencyApp, 0x00401cd0)
// RE_HOOK(InitInstance, 0x00401d60)
// RE_HOOK(GetDirectory, 0x00401ee0)
// RE_HOOK(ExitInstance, 0x00401f10)
// RE_HOOK(IsGameRunning, 0x00401f20)

static const UINT ID_HELP = 0xe146;                      // afxres.h
static const int AfxSig_vv = 12;                          // afxmsg_.h: void (void)
static const LPCSTR kRegistryCompany = "CyberLife Technology";
static const LPCSTR kRegistryProduct = "Creatures 2";
static const LPCSTR kRegistryVersion = "1.0";
static const LPCSTR kGameMutex = "Creatures 2";           // created by Creatures2.exe while it runs

// Registry value names (HKLM) of the game's directories, indexed by GameDirectory (0x00405088)
static const LPCSTR kDirectoryNames[DIRECTORY_COUNT] = {
    "Main Directory", "Sounds Directory", "Images Directory", "Genetics Directory", "Body Data Directory",
    "Objects Directory", "Applet Data Directory", "Tools Directory", "History Directory", "Eggs Directory",
};

CEmergencyApp theApp;  // 0x00405390

const AFX_MSGMAP_ENTRY CEmergencyApp::_messageEntries[] = {
    {WM_COMMAND, (WORD)BN_CLICKED, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CWinApp::OnHelp},  // ON_COMMAND
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CEmergencyApp::messageMap = {&CEmergencyApp::_GetBaseMessageMap, &CEmergencyApp::_messageEntries[0]};

// Base-class link for the message map chain: CWinApp's map.
// 0x00401c30
const AFX_MSGMAP* __stdcall CEmergencyApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map getter (only ID_HELP is handled).
// 0x00401c40
const AFX_MSGMAP* CEmergencyApp::GetMessageMap() const
{
    return &CEmergencyApp::messageMap;
}

// Builds the application object and its registry helper for the game's key.
// 0x00401c50
CEmergencyApp::CEmergencyApp()
    : m_registry(kRegistryCompany, kRegistryProduct, kRegistryVersion), m_gameMutex(NULL)
{
    // Place all significant initialization in InitInstance
}

// The members' and base's destructors only. (The original's frameless unwind funclet takes `this` from the slot holding
// its caller's saved ESI: right when called from the scalar deleting destructor, not from the atexit thunk 0x00401d50;
// a compiler artefact, unreachable since CRegistry::~CRegistry never throws.)
// 0x00401cd0
CEmergencyApp::~CEmergencyApp()
{
}

// Runs the main dialog; FALSE ends the application instead of starting its message pump.
// 0x00401d60
BOOL CEmergencyApp::InitInstance()
{
    AfxEnableControlContainer();
    Enable3dControls();  // MFC in a shared DLL

    CEmergencyDlg dlg;
    m_pMainWnd = &dlg;
    // ORIGINAL QUIRK: the dialog's result is ignored (AppWizard's empty IDOK / IDCANCEL branches)
    dlg.DoModal();

    // Since the dialog has been closed, return FALSE so that we exit the application, rather than start the
    // application's message pump.
    return FALSE;
}

// The path of one of the game's directories (GameDirectory), read from HKLM; "" when the value is missing. The result
// is a static buffer, overwritten by the next call.
// 0x00401ee0
const char* CEmergencyApp::GetDirectory(int directory)
{
    static char path[MAX_PATH];
    if (directory < 0 || directory >= DIRECTORY_COUNT) {
        path[0] = '\0';
        return path;
    }
    m_registry.GetString(TRUE, kDirectoryNames[directory], path, sizeof path, "");
    return path;
}

// Nothing of its own to clean up; defers to CWinApp.
// 0x00401f10
int CEmergencyApp::ExitInstance()
{
    return CWinApp::ExitInstance();
}

// Reports whether Creatures 2 is running, by testing for the named mutex the game creates.
// 0x00401f20
BOOL CEmergencyApp::IsGameRunning()
{
    // FIXED (was ORIGINAL QUIRK): clear m_gameMutex after closing so it does not keep a dangling handle
    m_gameMutex = OpenMutex(MUTEX_ALL_ACCESS, TRUE, kGameMutex);
    if (m_gameMutex == NULL)
        return FALSE;
    CloseHandle(m_gameMutex);
    m_gameMutex = NULL;
    return TRUE;
}
