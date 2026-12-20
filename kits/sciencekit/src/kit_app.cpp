// ScienceKit.exe application object (the same code as ObservationKit.exe / ChroniclesKit.exe, with its own resource
// ids and tool slot): starts the kit as the game's automation server and opens the science sheet.
// Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x0040e010 scalar deleting destructor,
// 0x0040e040 / 0x0040e050 dynamic initializer of theApp, and its atexit registration and atexit destructor call
// (identified in ChroniclesKit.exe at 0x00405080 / 0x00405090).
#include <windows.h>
#include "kit_app.h"
#include "science_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (ScienceKit.exe resources).
enum {
    IDP_OLE_INIT_FAILED = 1,    // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0x39,        // "Science Kit": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0x3a  // "Science kit description here."
};

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CScienceKitApp)
// RE_HOOK(_GetBaseMessageMap, 0x0040dfd0)
// RE_HOOK(GetMessageMap, 0x0040dfe0)
// RE_HOOK(CScienceKitApp, 0x0040dff0)
// RE_HOOK(InitInstance, 0x0040e080)
// RE_HOOK(RegisterTool, 0x0040e1c0)
// RE_HOOK(WinHelp, 0x0040e360)
// RE_HOOK(ExitInstance, 0x0040e190)  // from ChroniclesKit.exe

const AFX_MSGMAP_ENTRY CScienceKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CScienceKitApp::messageMap = {&CScienceKitApp::_GetBaseMessageMap, &CScienceKitApp::_messageEntries[0]};

CScienceKitApp theApp;

// MFC message-map plumbing: the base map is CWinApp's.
// 0x0040dfd0
const AFX_MSGMAP* __stdcall CScienceKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map plumbing.
// 0x0040dfe0
const AFX_MSGMAP* CScienceKitApp::GetMessageMap() const
{
    return &CScienceKitApp::messageMap;
}

// No sheet until InitInstance.
// 0x0040dff0
CScienceKitApp::CScienceKitApp()
{
    m_pSheet = NULL;
}

// 0x0040e080: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated)
// it registers its OLE class and its tool entry and quits.
BOOL CScienceKitApp::InitInstance()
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

    m_pSheet = new CScienceSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Deletes the sheet on the way out.
// 0x0040e190
int CScienceKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's Applets menu.
// 0x0040e1c0: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool5" =
// "<OLE class>|<name>|<description>|4|156"
BOOL CScienceKitApp::RegisterTool()
{
    RegistryKey key;
    CString keyName;
    CString name;
    CString description;
    CString value;
    try {
        // ORIGINAL QUIRK: the key name goes through a temporary CString
        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");
        key.Open(HKEY_CURRENT_USER, keyName);
        name.LoadString(IDS_KIT_NAME);
        description.LoadString(IDS_KIT_DESCRIPTION);
        value.Format("%s|%s|%s|4|156", "C2_Science.OLE", (LPCSTR)name, (LPCSTR)description);
        key.SetString("Tool5", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}

// F1 / Help: opens the localised Help*.chm at the Science Kit page. Errors are swallowed.
// 0x0040e360
void CScienceKitApp::WinHelp(DWORD dwData, UINT nCmd)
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
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Science Kit.html");
    } catch (...) {
    }
}

