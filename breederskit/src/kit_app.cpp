// BreedersKit.exe application object: start-up, shutdown, tool registration with the game and HTML help. Code ported
// from HealthKit.exe (InitInstance, WinHelp), ChroniclesKit.exe (ExitInstance) and Hatchery.exe (RegisterTool).
// Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: HealthKit.exe 0x00409350 scalar deleting destructor,
// 0x00404650 / 0x00404660 dynamic initializer of theApp, ChroniclesKit.exe 0x00405080 its atexit registration,
// ChroniclesKit.exe 0x00405090 the atexit destructor call.
#include <windows.h>
#include "kit_app.h"
#include "breeders_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (BreedersKit.exe resources; InitInstance 0x00404690 loads 0x64 / 0x65, RegisterTool 0x004047d0 0x65 / 0x66).
enum {
    IDP_OLE_INIT_FAILED = 0x64,  // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0x65,         // "Breeder's Kit": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0x66   // " " (a single space)
};

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CBreedersKitApp)
// RE_HOOK(_GetBaseMessageMap, 0x004045e0)
// RE_HOOK(GetMessageMap, 0x004045f0)
// RE_HOOK(CBreedersKitApp, 0x00404600)
// RE_HOOK(InitInstance, 0x00404690)
// RE_HOOK(WinHelp, 0x00404950)
// RE_HOOK(ExitInstance, 0x004047a0)  // from ChroniclesKit.exe
// RE_HOOK(RegisterTool, 0x004047d0)  // from Hatchery.exe

const AFX_MSGMAP_ENTRY CBreedersKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBreedersKitApp::messageMap = {&CBreedersKitApp::_GetBaseMessageMap, &CBreedersKitApp::_messageEntries[0]};

CBreedersKitApp theApp;

// MFC message-map plumbing: the base map is CWinApp's.
// 0x004045e0
const AFX_MSGMAP* __stdcall CBreedersKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map plumbing.
// 0x004045f0
const AFX_MSGMAP* CBreedersKitApp::GetMessageMap() const
{
    return &CBreedersKitApp::messageMap;
}

// The application object (the program's global theApp).
// 0x00404600: only the base (no application name) and the vtable; unlike HealthKit.exe's constructor
// (0x00409330) m_pSheet is not cleared
CBreedersKitApp::CBreedersKitApp()
{
    // ORIGINAL QUIRK: m_pSheet is not initialised here (theApp is a static object: it is zero before construction)
}

// Program start: run as the game's tool window, or register with the game and exit.
// 0x00404690: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated)
// it registers its OLE class and its tool entry and quits. The code of
// HealthKit.exe's 0x004093c0 with BreedersKit's ids 0x64 / 0x65 and sheet class CBreedersSheet (`push 0x2168`, its
// constructor at 0x00404a00).
BOOL CBreedersKitApp::InitInstance()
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

    m_pSheet = new CBreedersSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Program end: destroys the sheet window object.
// 0x004047a0
int CBreedersKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's Tools list in the registry.
// 0x004047d0: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool4" =
// "<OLE class>|<name>|<description>|5|28" (Hatchery.exe's code, identical modulo addresses; HealthKit.exe's 0x00409500 is the
// same code with other string ids).
BOOL CBreedersKitApp::RegisterTool()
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
        value.Format("%s|%s|%s|5|28", "C2_BreedersKit.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool4", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}


// Opens the kit's page of the localised HTML help file (F1 / Help menu).
// 0x00404950
void CBreedersKitApp::WinHelp(DWORD dwData, UINT nCmd)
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
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Breeder's Kit.html");
    } catch (...) {
    }
}

