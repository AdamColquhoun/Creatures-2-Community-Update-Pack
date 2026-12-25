// EcologyKit.exe: the application object. It starts the kit when the game launches it as an automation server, opens
// the kit window (CEcologySheet), registers the kit in the game's tool list when run by hand, and shows the help file.
// The code is the same as OwnerKit.exe's (InitInstance, ExitInstance, WinHelp; itself BreedersKit.exe / HealthKit.exe
// code), HealthKit.exe's (constructor, map getters) and BreedersKit.exe's (RegisterTool); InitInstance / RegisterTool
// differ only in the string ids and the sheet (checked against the assembly).
// Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x00405630 scalar deleting destructor, 0x00405650 the implicit
// destructor (jmp CWinApp::~CWinApp), 0x00405660 / 0x00405670 dynamic initializer of theApp, 0x00405680 its atexit
// registration, 0x00405690 the atexit destructor call.
#include <windows.h>
#include "kit_app.h"
#include "ecology_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (EcologyKit.exe resources; InitInstance 0x004056a0 loads 0x64 / 0x66, RegisterTool 0x004057e0 0x66 / 0x67).
enum {
    IDP_OLE_INIT_FAILED = 0x64,  // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0x66,         // "Ecology Kit": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0x67   // "Monitor Albian ecology"
};

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CEcologyKitApp)
// RE_HOOK(InitInstance, 0x004056a0)
// RE_HOOK(WinHelp, 0x00405960)
// RE_HOOK(ExitInstance, 0x004057b0)  // from ChroniclesKit.exe
// RE_HOOK(_GetBaseMessageMap, 0x004055f0)  // from HealthKit.exe
// RE_HOOK(GetMessageMap, 0x00405600)  // from HealthKit.exe
// RE_HOOK(CEcologyKitApp, 0x00405610)  // from HealthKit.exe
// RE_HOOK(RegisterTool, 0x004057e0)  // from BreedersKit.exe

const AFX_MSGMAP_ENTRY CEcologyKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CEcologyKitApp::messageMap = {&CEcologyKitApp::_GetBaseMessageMap, &CEcologyKitApp::_messageEntries[0]};

CEcologyKitApp theApp;

// Message map plumbing (MFC macros written out): base map is CWinApp's.
// 0x004055f0
const AFX_MSGMAP* __stdcall CEcologyKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// Returns the application's message map (Help and Help Finder commands).
// 0x00405600
const AFX_MSGMAP* CEcologyKitApp::GetMessageMap() const
{
    return &CEcologyKitApp::messageMap;
}

// Constructor: no sheet yet.
// 0x00405610
CEcologyKitApp::CEcologyKitApp()
{
    m_pSheet = NULL;
}

// Starts the kit: opens the kit window, or when run by hand only registers it.
// 0x004056a0: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated)
// it registers its OLE class and its tool entry and quits. OwnerKit.exe's 0x00407e60 (BreedersKit's / HealthKit's code) with
// EcologyKit's ids 0x64 (AfxMessageBox at 0x004056c7) / 0x66 (the title, 0x0040572b) and the sheet class CEcologySheet
// (`push 0x4d2c` at 0x0040573e = sizeof(CEcologySheet), VALIDATE_SIZE in src/ecology_sheet.h; its constructor 0x00405c50
// called at 0x00405761 with (title, NULL)); style 0x80ca20c4 (0x0040576c) = SHEET_STYLE.
BOOL CEcologyKitApp::InitInstance()
{
    if (!AfxOleInit()) {
        AfxMessageBox(IDP_OLE_INIT_FAILED, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    if (!RunEmbedded() && !RunAutomated()) {
        COleObjectFactory::UpdateRegistryAll(TRUE);
        RegisterTool();
        return FALSE;
    }

    COleObjectFactory::RegisterAll();

    CString title;
    title.LoadString(IDS_KIT_NAME);

    m_pSheet = new CEcologySheet(title, NULL);
    // FIXED (was ORIGINAL BUG): check allocation result before setting m_pMainWnd and calling Create
    if (m_pSheet == NULL) {
        return FALSE;
    }
    m_pMainWnd = m_pSheet;
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Destroys the kit window on exit.
// 0x004057b0
int CEcologyKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's Tools menu (registry value "Tool11"); FALSE after showing the error if that fails.
// 0x004057e0: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool11" =
// "<OLE class>|<name>|<description>|11|0" (BreedersKit's code; the only differing bytes are the string ids 0x66 / 0x67
// (pushed at 0x00405875 / 0x00405883); data "Tool11" 0x00411578, "%s|%s|%s|11|0" 0x00411580, "C2_Ecology.OLE" 0x00411590). Checked
// against the assembly: the locals are constructed in the order value (ebp-0x20), name (-0x1c), desc (-0x24),
// the catch (CKitException) at 0x00405917 shows the message and returns FALSE.
BOOL CEcologyKitApp::RegisterTool()
{
    RegistryKey key;
    CString keyName;

    try {
        // FIXED (was ORIGINAL QUIRK): assign string literal directly without constructing a temporary CString
        keyName = "Software\\CyberLife Technology\\Creatures 2\\1.0";
        key.Open(HKEY_CURRENT_USER, keyName);

        CString value;
        CString name;
        CString desc;
        name.LoadString(IDS_KIT_NAME);
        desc.LoadString(IDS_KIT_DESCRIPTION);
        value.Format("%s|%s|%s|11|0", "C2_Ecology.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool11", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}


// Opens the kit's page of the localised HTML help file (e.g. HelpENG.chm); errors are ignored.
// 0x00405960
void CEcologyKitApp::WinHelp(DWORD dwData, UINT nCmd)
{
    try {
        CString helpFile;
        if (!FindLocalisedFile(".\\", "Help", ".chm", helpFile)) {
            return;
        }

        HWND hWnd;
        CWinThread* pThread = AfxGetThread();
        if (pThread != NULL) {
            CWnd* pWnd = pThread->GetMainWnd();
            if (pWnd != NULL) {
                hWnd = pWnd->m_hWnd;
                goto showHelp;
            }
        }
        hWnd = NULL;
    showHelp:
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Ecology Kit.html");
    } catch (...) {
    }
}

