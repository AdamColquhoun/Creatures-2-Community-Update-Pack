// ObservationKit.exe application object: starts the kit. Run by hand it only registers itself with the game; started
// by the game (through OLE) it opens the Observation sheet. Class declaration: src/kit_app.h.
// Compiler-generated, not reconstructed as source: 0x00407ae0 scalar deleting destructor,
// 0x00407b10 / 0x00407b20 dynamic initializer of theApp, its atexit registration and the atexit
// destructor call (0x00405080 / 0x00405090 in ChroniclesKit.exe).
#include <windows.h>
#include "kit_app.h"
#include "observation_sheet.h"
#include "kit.h"
#include "locale_file.h"
#include "registry_key.h"

// RE_CLASS(CObservationKitApp)
// RE_HOOK(_GetBaseMessageMap, 0x00407aa0)
// RE_HOOK(GetMessageMap, 0x00407ab0)
// RE_HOOK(CObservationKitApp, 0x00407ac0)
// RE_HOOK(InitInstance, 0x00407b50)
// RE_HOOK(ExitInstance, 0x00407c90)
// RE_HOOK(RegisterTool, 0x00407cb0)
// RE_HOOK(WinHelp, 0x00407e30)

const AFX_MSGMAP_ENTRY CObservationKitApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE146 /* ID_HELP */, 0xE146, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelp},
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CObservationKitApp::messageMap = {&CObservationKitApp::_GetBaseMessageMap, &CObservationKitApp::_messageEntries[0]};

CObservationKitApp theApp;

// MFC message-map plumbing: the base map is CWinApp's.
// 0x00407aa0
const AFX_MSGMAP* __stdcall CObservationKitApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map plumbing.
// 0x00407ab0
const AFX_MSGMAP* CObservationKitApp::GetMessageMap() const
{
    return &CObservationKitApp::messageMap;
}

// No sheet yet.
// 0x00407ac0
CObservationKitApp::CObservationKitApp()
{
    m_pSheet = NULL;
}

// Starts the kit: registers it and quits when run by hand, otherwise opens the Observation sheet.
// 0x00407b50
BOOL CObservationKitApp::InitInstance()
{
    if (!AfxOleInit()) {
        AfxMessageBox(0x64, 0, (UINT)-1);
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
    title.LoadString(0x7a);  // the kit's name

    m_pSheet = new CObservationSheet(title, NULL);
    if (m_pSheet == NULL) {
        return FALSE;
    }
    m_pMainWnd = m_pSheet;
    return m_pSheet->Create(NULL, 0x80ca20c4, 0);  // modeless: WS_POPUP, WS_CAPTION, WS_SYSMENU, WS_MINIMIZEBOX plus DS_ dialog styles
}

// Deletes the sheet on exit.
// 0x00407c90
int CObservationKitApp::ExitInstance()
{
    if (m_pSheet != NULL) {
        delete m_pSheet;
        m_pSheet = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the kit to the game's list of tools in the registry: value "Tool7" = "<OLE class>|<name>|<description>|6|0".
// RECONSTRUCTION NOTE: the three CStrings of the value are declared inside the try to match the original's frame
// layout (ScienceKit.exe declares all four before it).
// 0x00407cb0
BOOL CObservationKitApp::RegisterTool()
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
        name.LoadString(0x7a);
        desc.LoadString(0x7b);
        value.Format("%s|%s|%s|6|0", "C2_Observation.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool7", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}

// Opens the kit's HTML help (the localised Help*.chm) at its Observation Kit page.
// 0x00407e30
void CObservationKitApp::WinHelp(DWORD dwData, UINT nCmd)
{
    try {
        CString helpFile;
        if (!FindLocalisedFile(".\\", "Help", ".chm", helpFile)) {
            return;
        }

        CWinThread* pThread = AfxGetThread();
        CWnd* pMainWnd = pThread != NULL ? pThread->GetMainWnd() : NULL;
        HWND hWnd = pMainWnd != NULL ? pMainWnd->m_hWnd : NULL;
        HtmlHelpA(hWnd, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Observation Kit.html");
    } catch (...) {
    }
}
