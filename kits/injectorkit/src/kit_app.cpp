// InjectorKit.exe application object: starts the kit's window when the game launches it through OLE, otherwise
// registers the kit with the game. The code matches EcologyKit.exe's, which in turn matches OwnerKit.exe
// (InitInstance, ExitInstance, WinHelp), HealthKit.exe (constructor: it clears m_pSheet, map getters) and BreedersKit.exe
// (RegisterTool)). InitInstance / RegisterTool differ from EcologyKit's only in the string ids, the sheet (class and size)
// and the tool entry (checked against the assembly).
// Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x004073e0 scalar deleting destructor, 0x00407400 the implicit
// destructor (jmp CWinApp::~CWinApp), 0x00407410 / 0x00407420 dynamic initializer of theApp, 0x00407430 its atexit
// registration, 0x00407440 the atexit destructor call; the catch funclets 0x004076c7 (RegisterTool) / 0x004077a6 (WinHelp).
#include <windows.h>
#include "kit_app.h"
#include "injector_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (InjectorKit.exe resources; InitInstance 0x00407450 loads 0x64 / 0x7e, RegisterTool 0x00407590 0x7e / 0x7f).
enum {
    IDP_OLE_INIT_FAILED = 0x64,  // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0x7e,         // "Injector Kit": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0x7f   // "Injector Kit description here."
};

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CInjectorKitApp)
// RE_HOOK(InitInstance, 0x00407450)
// RE_HOOK(WinHelp, 0x00407710)
// RE_HOOK(ExitInstance, 0x00407560)  // from ChroniclesKit.exe
// RE_HOOK(_GetBaseMessageMap, 0x004073a0)  // from HealthKit.exe
// RE_HOOK(GetMessageMap, 0x004073b0)  // from HealthKit.exe
// RE_HOOK(CInjectorKitApp, 0x004073c0)  // from HealthKit.exe
// RE_HOOK(RegisterTool, 0x00407590)  // from BreedersKit.exe

const AFX_MSGMAP_ENTRY CInjectorKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CInjectorKitApp::messageMap = {&CInjectorKitApp::_GetBaseMessageMap, &CInjectorKitApp::_messageEntries[0]};

CInjectorKitApp theApp;

// Message-map plumbing: the base map is CWinApp's.
// 0x004073a0
const AFX_MSGMAP* __stdcall CInjectorKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// Returns the kit's message map (Help and Help Topics).
// 0x004073b0
const AFX_MSGMAP* CInjectorKitApp::GetMessageMap() const
{
    return &CInjectorKitApp::messageMap;
}

// No sheet until InitInstance makes one.
// 0x004073c0
CInjectorKitApp::CInjectorKitApp()
{
    m_pSheet = NULL;
}

// Starts the kit: opens the Injector Kit window when the game launches it, or registers the kit and exits when run by hand.
// 0x00407450: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated) it
// registers its OLE class and its tool entry and quits. Checked against the assembly: AfxMessageBox(0x64, MB_OK,
// -1) at 0x00407479 when AfxOleInit fails; UpdateRegistryAll(TRUE) + RegisterTool (result ignored) -> FALSE; RegisterAll,
// the title string 0x7e (`push 0x7e` at 0x004074db), `new` of sizeof(CInjectorSheet) = 0xd74 (`push 0xd74` at 0x004074ee,
// = the class record 0x0040d2a0; VALIDATE_SIZE in src/injector_sheet.h), the constructor 0x00408770 called at 0x00407511
// with (title, NULL), m_pSheet stored before m_pMainWnd (0x0040752a / 0x00407530), Create(NULL, 0x80ca20c4 = SHEET_STYLE,
// 0) (0x0040751c) on the sheet, its result returned. EcologyKit.exe's 0x004056a0 differs only in these data bytes.
BOOL CInjectorKitApp::InitInstance()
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

    m_pSheet = new CInjectorSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    // LOGIC NOTE: the kit returns Create's result, so a sheet that fails to open ends the program at once.
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Destroys the sheet window object on shutdown.
// 0x00407560
int CInjectorKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the Injector Kit to the game's list of kits by writing its registry entry.
// 0x00407590: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool8" =
// "<OLE class>|<name>|<description>|7|4". Checked against the assembly: the try block (state 2..6) starts with
// the key name's temporary; the locals are constructed in the order value, name, desc; the string ids 0x7e / 0x7f (pushed
// at 0x00407625 / 0x00407633), "%s|%s|%s|7|4" 0x004103b4 (0x0040764d) with "C2_Injector.OLE" 0x004103c4 (0x00407645), name,
// desc; SetString("Tool8" 0x004103ac (0x0040765f), value), Close, TRUE; the catch (CKitException) at 0x004076c7 shows
// the message and returns FALSE. EcologyKit.exe's 0x004057e0 (BreedersKit's code) differs only in these data bytes.
BOOL CInjectorKitApp::RegisterTool()
{
    RegistryKey key;
    CString keyName;

    try {
        // ORIGINAL QUIRK: the key name goes through a temporary CString
        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");
        key.Open(HKEY_CURRENT_USER, keyName);

        CString value;
        CString name;
        CString desc;
        name.LoadString(IDS_KIT_NAME);
        desc.LoadString(IDS_KIT_DESCRIPTION);
        value.Format("%s|%s|%s|7|4", "C2_Injector.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool8", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}


// Opens the kit's page in the localised HTML help file ("Help<lang>.chm"); any error is silently ignored.
// 0x00407710
void CInjectorKitApp::WinHelp(DWORD dwData, UINT nCmd)
{
    try {
        CString helpFile;
        FindLocalisedFile(".\\", "Help", ".chm", helpFile);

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
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Agent Injector.html");
    } catch (...) {
    }
}
