// ChroniclesKit.exe application object: start-up, registration with the game, shut-down and help.
// Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x00405030 scalar deleting destructor,
// 0x00405060 / 0x00405070 dynamic initializer of theApp, 0x00405080 its atexit registration,
// 0x00405090 the atexit destructor call.
#include <windows.h>
#include "kit_app.h"
#include "chronicles_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (ChroniclesKit.exe resources; InitInstance loads 0x64 / 0x7b, RegisterTool 0x7b / 0x7c).
enum {
    IDP_OLE_INIT_FAILED = 0x64,  // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0x7b,         // "Chronicles": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0x7c   // "Albian Chronicles"
};

#ifndef DS_MODALFRAME
#define DS_MODALFRAME 0x80L
#endif
#ifndef DS_3DLOOK
#define DS_3DLOOK 0x4L
#endif
#ifndef DS_SETFONT
#define DS_SETFONT 0x40L
#endif
#ifndef DS_CONTEXTHELP
#define DS_CONTEXTHELP 0x2000L
#endif
#ifndef MB_OK
#define MB_OK 0x0L
#endif

// The sheet window (0x80ca20c4): a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CChroniclesKitApp)
// RE_HOOK(_GetBaseMessageMap, 0x00404ff0)
// RE_HOOK(GetMessageMap, 0x00405000)
// RE_HOOK(CChroniclesKitApp, 0x00405010)
// RE_HOOK(InitInstance, 0x004050a0)
// RE_HOOK(ExitInstance, 0x004051c0)
// RE_HOOK(RegisterTool, 0x004051f0)
// RE_HOOK(WinHelp, 0x00405370)

const AFX_MSGMAP_ENTRY CChroniclesKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CChroniclesKitApp::messageMap = {&CChroniclesKitApp::_GetBaseMessageMap, &CChroniclesKitApp::_messageEntries[0]};

CChroniclesKitApp theApp;

// The base message map (CWinApp's).
// 0x00404ff0
const AFX_MSGMAP* __stdcall CChroniclesKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// Returns this class's message map (Help and Help Finder commands).
// 0x00405000
const AFX_MSGMAP* CChroniclesKitApp::GetMessageMap() const
{
    return &CChroniclesKitApp::messageMap;
}

// The application object before start-up: no sheet yet.
// 0x00405010
CChroniclesKitApp::CChroniclesKitApp()
{
    m_pSheet = NULL;
}

// Starts the kit. Run by hand it only registers itself and quits; started by the game (as an OLE
// server) it creates the Chronicles window.
// 0x004050a0
BOOL CChroniclesKitApp::InitInstance()
{
    if (!AfxOleInit()) {
        AfxMessageBox(IDP_OLE_INIT_FAILED, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    // run standalone: only (re)register the automation server and the tool, then quit
    if (!RunEmbedded() && !RunAutomated()) {
        COleObjectFactory::UpdateRegistryAll(TRUE);
        RegisterTool();
        return FALSE;
    }

    COleObjectFactory::RegisterAll();
    AfxInitRichEdit();

    CString title;
    title.LoadString(IDS_KIT_NAME);

    m_pSheet = new CChroniclesSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Deletes the Chronicles window and finishes MFC shut-down.
// 0x004051c0
int CChroniclesKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's Kits menu by writing its registry entry.
// 0x004051f0: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool9" =
// "<OLE class>|<name>|<description>|8|0". A CKitException from the registry is shown and the result is FALSE.
BOOL CChroniclesKitApp::RegisterTool()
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
        value.Format("%s|%s|%s|8|0", "C2_Chronicles.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool9", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}

// Opens the kit's page of the HTML help.
// 0x00405370: shows the localised help file's Chronicles page over the main window (dwData / nCmd are ignored); any
// exception (FindLocalisedFile throws CKitException) is swallowed.
void CChroniclesKitApp::WinHelp(DWORD dwData, UINT nCmd)
{
    try {
        CString helpFile;
        FindLocalisedFile(".\\", "Help", ".chm", helpFile);

        CWinThread* pThread = AfxGetThread();
        CWnd* pMainWnd = pThread != NULL ? pThread->GetMainWnd() : NULL;
        HWND hWnd = pMainWnd != NULL ? pMainWnd->m_hWnd : NULL;
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Chronicles.html");
    } catch (...) {
    }
}
