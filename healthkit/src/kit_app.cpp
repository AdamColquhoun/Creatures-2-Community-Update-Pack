// HealthKit.exe application object (the same code as ScienceKit.exe / ObservationKit.exe / ChroniclesKit.exe, with
// InitInstance and RegisterTool taken from HealthKit.exe's own code): starts the kit as the game's automation server and
// opens the health sheet. Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x00409350 scalar deleting destructor,
// 0x00409380 / 0x00409390 dynamic initializer of theApp, ChroniclesKit.exe 0x00405080 its atexit registration,
// ChroniclesKit.exe 0x00405090 the atexit destructor call.
#include <windows.h>
#include "kit_app.h"
#include "health_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (HealthKit.exe resources; InitInstance 0x004093c0 loads 8, RegisterTool 0x00409500 loads 8 and 9).
enum {
    IDP_OLE_INIT_FAILED = 1,    // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 8,           // "Health Kit": the window title and the tool name
    IDS_KIT_DESCRIPTION = 9     // "Creature wellbeing"
};

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CHealthKitApp)
// RE_HOOK(_GetBaseMessageMap, 0x00409310)
// RE_HOOK(GetMessageMap, 0x00409320)
// RE_HOOK(CHealthKitApp, 0x00409330)
// RE_HOOK(InitInstance, 0x004093c0)
// RE_HOOK(WinHelp, 0x00409680)
// RE_HOOK(ExitInstance, 0x004094d0)  // from ChroniclesKit.exe
// RE_HOOK(RegisterTool, 0x00409500)

const AFX_MSGMAP_ENTRY CHealthKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CHealthKitApp::messageMap = {&CHealthKitApp::_GetBaseMessageMap, &CHealthKitApp::_messageEntries[0]};

CHealthKitApp theApp;

// MFC message-map plumbing: the base map is CWinApp's.
// 0x00409310
const AFX_MSGMAP* __stdcall CHealthKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map plumbing.
// 0x00409320
const AFX_MSGMAP* CHealthKitApp::GetMessageMap() const
{
    return &CHealthKitApp::messageMap;
}

// No sheet yet.
// 0x00409330
CHealthKitApp::CHealthKitApp()
{
    m_pSheet = NULL;
}

// Starts the kit: registers it and quits when run by hand, otherwise opens the health sheet.
// 0x004093c0: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated)
// it registers its OLE class and its tool entry and quits. (ScienceKit.exe's 0x0040e080 with HealthKit's title id and
// sheet class.)
BOOL CHealthKitApp::InitInstance()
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

    m_pSheet = new CHealthSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Deletes the sheet on exit.
// 0x004094d0
int CHealthKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's list of tools in the registry ("Tool2").
// 0x00409500: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool2" =
// "<OLE class>|<name>|<description>|3|28". The three CStrings of the value live inside the try (as in ObservationKit.exe's
// RegisterTool, 0x00407cb0; ScienceKit.exe declares all four before it).
BOOL CHealthKitApp::RegisterTool()
{
    RegistryKey key;
    CString keyName;
    try {
        // ORIGINAL QUIRK: the key name goes through a temporary CString
        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");
        key.Open(HKEY_CURRENT_USER, keyName);
        CString value;
        CString name;
        CString description;
        name.LoadString(IDS_KIT_NAME);
        description.LoadString(IDS_KIT_DESCRIPTION);
        value.Format("%s|%s|%s|3|28", "C2_Health.OLE", (LPCSTR)name, (LPCSTR)description);
        key.SetString("Tool2", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}

// Opens the kit's HTML help (the localised Help*.chm) at its Health Kit page.
// 0x00409680
void CHealthKitApp::WinHelp(DWORD dwData, UINT nCmd)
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
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Health Kit.html");
    } catch (...) {
    }
}

