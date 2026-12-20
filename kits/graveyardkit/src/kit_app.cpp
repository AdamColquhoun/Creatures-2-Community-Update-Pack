// GraveyardKit.exe: the application object. Starts the kit when the game launches it, registers it
// in the game's tool list, and opens the help file. The code matches InjectorKit.exe's, which came from
// EcologyKit.exe / OwnerKit.exe (InitInstance, ExitInstance, WinHelp), HealthKit.exe (constructor: it
// clears m_pSheet, map getters) and BreedersKit.exe (RegisterTool).
// InitInstance / RegisterTool differ from InjectorKit's only in the string ids, the sheet
// (class and size) and the tool entry (both checked against GraveyardKit's assembly).
// Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x004065b0 scalar deleting destructor, 0x004065d0 the implicit
// destructor (jmp CWinApp::~CWinApp), 0x004065e0 / 0x004065f0 dynamic initializer of theApp, 0x00406600 its atexit
// registration, 0x00406610 the atexit destructor call; the catch funclets 0x00406897 (RegisterTool) / 0x00406976 (WinHelp).
#include <windows.h>
#include "kit_app.h"
#include "graveyard_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (GraveyardKit.exe resources; InitInstance 0x00406620 loads 0x64 / 0x69, RegisterTool 0x00406760 0x69 / 0x6a).
enum {
    IDP_OLE_INIT_FAILED = 0x64,  // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0x69,         // "Graveyard": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0x6a   // "Creature Graveyard"
};

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CGraveyardKitApp)
// RE_HOOK(InitInstance, 0x00406620)
// RE_HOOK(WinHelp, 0x004068e0)
// RE_HOOK(ExitInstance, 0x00406730)
// RE_HOOK(_GetBaseMessageMap, 0x00406570)
// RE_HOOK(GetMessageMap, 0x00406580)
// RE_HOOK(CGraveyardKitApp, 0x00406590)
// RE_HOOK(RegisterTool, 0x00406760)

const AFX_MSGMAP_ENTRY CGraveyardKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGraveyardKitApp::messageMap = {&CGraveyardKitApp::_GetBaseMessageMap, &CGraveyardKitApp::_messageEntries[0]};

CGraveyardKitApp theApp;

// MFC message-map boilerplate: base map is CWinApp's.
// 0x00406570
const AFX_MSGMAP* __stdcall CGraveyardKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map boilerplate: returns this class's map (help commands).
// 0x00406580
const AFX_MSGMAP* CGraveyardKitApp::GetMessageMap() const
{
    return &CGraveyardKitApp::messageMap;
}

// Global constructor: no window yet.
// 0x00406590
CGraveyardKitApp::CGraveyardKitApp()
{
    m_pSheet = NULL;
}

// Starts the kit: if launched by hand it just registers itself and quits; if launched by the game it opens the window.
// 0x00406620: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated) it
// registers its OLE class and its tool entry and quits. Checked against GraveyardKit's assembly: the code of
// InjectorKit.exe 0x00407450 with the title id 0x69 (`push 0x69` at 0x004066ab) and the sheet size (`push 0xa54` at 0x004066be =
// sizeof(CGraveyardSheet), VALIDATE_SIZE'd in src/graveyard_sheet.h, class record 0x0040d0d8); AfxMessageBox(0x64, MB_OK, -1)
// at 0x00406649; the title CString is constructed after RegisterAll; the constructor 0x00407290 is called at 0x004066e1
// with (title, NULL); m_pSheet (+0xc4) is stored before m_pMainWnd (+0x20); Create(NULL, 0x80ca20c4 = SHEET_STYLE, 0)'s
// result is returned.
BOOL CGraveyardKitApp::InitInstance()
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

    m_pSheet = new CGraveyardSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Deletes the window object on shutdown.
// 0x00406730
int CGraveyardKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's Tools list (written to the registry).
// 0x00406760: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool3" =
// "<OLE class>|<name>|<description>|9|0". Checked against GraveyardKit's assembly: InjectorKit.exe's 0x00407590
// code with the string ids 0x69 / 0x6a (pushed at 0x004067f5 / 0x00406803) and the data "Tool3" 0x00410348 (pushed
// at 0x0040682f), "%s|%s|%s|9|0" 0x00410350 (0x0040681d), "C2_Graveyard.OLE" 0x00410360 (0x00406815). FuncInfo 0x0040e940:
// the try block (states 2..6) starts with the key name's temporary; the locals are constructed in the order value, name,
// desc; the catch (CKitException) at 0x00406897 shows the message, destroys keyName and the key and returns FALSE.
BOOL CGraveyardKitApp::RegisterTool()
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
        value.Format("%s|%s|%s|9|0", "C2_Graveyard.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool3", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}


// Help: opens the localised HTML help at the Creature Graveyard page.
// 0x004068e0
void CGraveyardKitApp::WinHelp(DWORD dwData, UINT nCmd)
{
    try {
        CString helpFile;
        FindLocalisedFile(".\\", "Help", ".chm", helpFile);  // ORIGINAL QUIRK: result ignored; if no file is found the last tried name is opened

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
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Creature Graveyard.html");
    } catch (...) {
    }
}
