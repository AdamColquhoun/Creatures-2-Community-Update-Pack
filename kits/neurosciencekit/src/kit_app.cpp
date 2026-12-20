// NeuroscienceKit.exe application object: starts the kit when the game asks for it, registers the kit in the game's
// Tools menu when run by hand, and opens the help. The code follows GraveyardKit.exe's (InitInstance, ExitInstance,
// RegisterTool, WinHelp; itself from InjectorKit.exe / EcologyKit.exe / OwnerKit.exe / BreedersKit.exe) and OwnerKit.exe's
// (the constructor, which does not clear m_pSheet, and the map getters); InitInstance / RegisterTool differ from
// GraveyardKit's only in the string ids, sheet class / size and tool entry. Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x00408f00 scalar deleting destructor, 0x00408f20 the implicit
// destructor (jmp CWinApp::~CWinApp), 0x00408f30 / 0x00408f40 dynamic initializer of theApp, 0x00408f50 its atexit
// registration; the catch funclets 0x004091ed (RegisterTool) / 0x004092c6 (WinHelp).
#include <windows.h>
#include "kit_app.h"
#include "neuroscience_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// String table ids (NeuroscienceKit.exe resources; InitInstance 0x00408f70 loads 0x1 / 0xdb, RegisterTool 0x004090b0 0xdb / 0xdc).
enum {
    IDP_OLE_INIT_FAILED = 0x1,   // "OLE initialization failed.  Make sure that the OLE libraries are the correct version."
    IDS_KIT_NAME = 0xdb,         // "Neuroscience Kit": the window title and the tool name
    IDS_KIT_DESCRIPTION = 0xdc   // " " (ORIGINAL QUIRK: the tool description is a single space)
};

// The sheet window: a captioned popup property sheet with a system menu and a minimise box.
static const DWORD SHEET_STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | DS_MODALFRAME | DS_3DLOOK | DS_SETFONT |
                                 DS_CONTEXTHELP;

// RE_CLASS(CNeuroKitApp)
// RE_HOOK(InitInstance, 0x00408f70)
// RE_HOOK(WinHelp, 0x00409230)
// RE_HOOK(ExitInstance, 0x00409080)
// RE_HOOK(RegisterTool, 0x004090b0)
// RE_HOOK(_GetBaseMessageMap, 0x00408ec0)  // from OwnerKit.exe
// RE_HOOK(GetMessageMap, 0x00408ed0)  // from OwnerKit.exe
// RE_HOOK(CNeuroKitApp, 0x00408ee0)  // from OwnerKit.exe

const AFX_MSGMAP_ENTRY CNeuroKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNeuroKitApp::messageMap = {&CNeuroKitApp::_GetBaseMessageMap, &CNeuroKitApp::_messageEntries[0]};

CNeuroKitApp theApp;

// MFC message-map plumbing: the base map is CWinApp's.
// 0x00408ec0
const AFX_MSGMAP* __stdcall CNeuroKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map plumbing.
// 0x00408ed0
const AFX_MSGMAP* CNeuroKitApp::GetMessageMap() const
{
    return &CNeuroKitApp::messageMap;
}

// Constructs the global application object.
// 0x00408ee0 (the same body as BreedersKit.exe's): only the base (no application name) and the vtable; unlike
// HealthKit.exe's constructor (HealthKit.exe 0x00409330) m_pSheet is not cleared
CNeuroKitApp::CNeuroKitApp()
{
    // ORIGINAL QUIRK: m_pSheet is not initialised here (theApp is a static object: it is zero before construction)
}

// Starts the kit: as the game's automation server it opens the Neuroscience Kit window.
// 0x00408f70: the kit runs only as the game's automation server. Started by hand (neither embedded nor automated) it
// registers its OLE class and tool entry, then quits. This body follows GraveyardKit.exe's 0x00406620 with the verified
// NeuroscienceKit differences: OLE failure string id 0x1 (`push 0x1` at 0x00408f97), title id 0xdb (`push 0xdb` at
// 0x00408ffb), allocation size 0x95c4 (`push 0x95c4` at 0x00409011 = sizeof(CNeuroScienceSheet), class record 0x40d8e8),
// constructor CNeuroScienceSheet(title, NULL) at 0x00409034 and style 0x80ca20c4 at 0x0040903f. The sheet layout is in
// src/neuroscience_sheet.h and VALIDATE_SIZE checks it against the allocation size.
BOOL CNeuroKitApp::InitInstance()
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

    m_pSheet = new CNeuroScienceSheet(title, NULL);
    m_pMainWnd = m_pSheet;
    // ORIGINAL BUG: the result of `new` is not checked: when it fails, Create is called on NULL
    // (in practice MFC 4.2's operator new throws CMemoryException instead of returning NULL, so this cannot happen).
    return m_pSheet->Create(NULL, SHEET_STYLE, 0);
}

// Deletes the kit window on exit.
// 0x00409080
int CNeuroKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's Tools menu (it shows as "Neuroscience Kit").
// 0x004090b0: registers the kit with the game: HKCU\Software\CyberLife Technology\Creatures 2\1.0 value "Tool6" =
// "C2_NeuroScience.OLE|Neuroscience Kit| |<|156". Relative to GraveyardKit.exe's 0x00406760, the resource IDs are 0xdb / 0xdc
// (pushed at 0x00409145 / 0x00409156); data strings are "Tool6" 0x004104b0 (pushed at 0x00409185),
// "%s|%s|%s|<|156" 0x004104b8 (0x00409173), and "C2_NeuroScience.OLE" 0x0041049c (0x0040916b). The try block starts
// with a temporary key-name CString; locals are constructed value, name, desc. The CKitException handler at 0x004091ed
// shows the message and returns FALSE.
BOOL CNeuroKitApp::RegisterTool()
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
        value.Format("%s|%s|%s|<|156", "C2_NeuroScience.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool6", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}


// Opens the kit's page of the localised HTML help file (Help<lang>.chm, or Help.chm).
// 0x00409230
void CNeuroKitApp::WinHelp(DWORD dwData, UINT nCmd)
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
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/NeuroScience Kit.html");
    } catch (...) {
    }
}
