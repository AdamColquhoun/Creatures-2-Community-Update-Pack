// OwnerKit.exe application object: start-up, shutdown, tool registration with the game and HTML help. The code is the
// same as BreedersKit.exe's (InitInstance, WinHelp; HealthKit.exe's code) and ChroniclesKit.exe's (ExitInstance);
// RegisterTool 0x00407fa0 is OwnerKit's own (three unused CStrings, unlike the relatives').
// Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: HealthKit.exe 0x00409350 scalar deleting destructor,
// 0x00407e20 / 0x00407e30 dynamic initializer of theApp, ChroniclesKit.exe 0x00405080 its atexit registration,
// ChroniclesKit.exe 0x00405090 the atexit destructor call.
#include <windows.h>
#include "kit_app.h"
#include "owner_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (OwnerKit.exe resources; InitInstance 0x00407e60 loads 0x64 / 0x7a, RegisterTool 0x00407fa0 0x7a / 0x7b).
enum {
    IDP_OLE_INIT_FAILED = 0x64,  // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0x7a,         // "Owner's Kit": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0x7b   // " " (a single space)
};

// The game's tool list (RegisterTool): the value "Tool1" names the kit's OLE class, its name and description, then the
// tool's position and icon numbers.
static const char kToolsKey[] = "Software\\CyberLife Technology\\Creatures 2\\1.0";
static const char kToolValueName[] = "Tool1";
static const char kToolFormat[] = "%s|%s|%s|2|28";
static const char kOleName[] = "C2_Owner.OLE";

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(COwnerKitApp)
// RE_HOOK(_GetBaseMessageMap, 0x00407db0)
// RE_HOOK(GetMessageMap, 0x00407dc0)
// RE_HOOK(COwnerKitApp, 0x00407dd0)
// RE_HOOK(InitInstance, 0x00407e60)
// RE_HOOK(WinHelp, 0x00408190)
// RE_HOOK(ExitInstance, 0x00407f70)  // from ChroniclesKit.exe
// RE_HOOK(RegisterTool, 0x00407fa0)

const AFX_MSGMAP_ENTRY COwnerKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP COwnerKitApp::messageMap = {&COwnerKitApp::_GetBaseMessageMap, &COwnerKitApp::_messageEntries[0]};

COwnerKitApp theApp;

// MFC message-map plumbing: the base map is CWinApp's.
// 0x00407db0
const AFX_MSGMAP* __stdcall COwnerKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map plumbing.
// 0x00407dc0
const AFX_MSGMAP* COwnerKitApp::GetMessageMap() const
{
    return &COwnerKitApp::messageMap;
}

// The application object (the program's global theApp).
// 0x00407dd0 (BreedersKit.exe's body, identical): only the base (no application name) and the vtable; unlike
// HealthKit.exe's constructor (HealthKit.exe 0x00409330) m_pSheet is not cleared
COwnerKitApp::COwnerKitApp()
{
    // ORIGINAL QUIRK: m_pSheet is not initialised here (theApp is a static object: it is zero before construction)
}

// Program start: run as the game's tool window, or register with the game and exit.
// 0x00407e60: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated)
// it registers its OLE class and its tool entry and quits. Checked against the assembly: the code of
// BreedersKit.exe's 0x00404690 (HealthKit.exe's) with OwnerKit's ids 0x64 / 0x7a and sheet class COwnerSheet
// (`push 0xfa8` at 0x00407efe = sizeof(COwnerSheet), VALIDATE_SIZE-checked; the constructor 0x00408d80 is called at
// address 0x00407f21).
BOOL COwnerKitApp::InitInstance()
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

    m_pSheet = new COwnerSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Program end: destroys the sheet window object.
// 0x00407f70
int COwnerKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's Tools list in the registry.
// 0x00407fa0: the game's tool list entry "Tool1" in HKCU ...\Creatures 2\1.0: "<OLE name>|<kit name>|<description>|2|28";
// a CKitException (the key cannot be opened or written) is shown and FALSE returned
BOOL COwnerKitApp::RegisterTool()
{
    RegistryKey key;
    CString keyName;
    // ORIGINAL QUIRK: three more CStrings are constructed and never used
    CString unused1;
    CString unused2;
    CString unused3;

    try {
        // ORIGINAL QUIRK: the key name goes through a temporary CString
        keyName = CString(kToolsKey);
        key.Open(HKEY_CURRENT_USER, keyName);

        CString value;
        CString name;
        CString desc;
        name.LoadString(IDS_KIT_NAME);
        desc.LoadString(IDS_KIT_DESCRIPTION);
        value.Format(kToolFormat, kOleName, (LPCSTR)name, (LPCSTR)desc);
        key.SetString(kToolValueName, value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}

// Opens the kit's page of the localised HTML help file (F1 / Help menu).
// 0x00408190
void COwnerKitApp::WinHelp(DWORD dwData, UINT nCmd)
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
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Teach a few basics.html#OSCAR");
    } catch (...) {
    }
}

