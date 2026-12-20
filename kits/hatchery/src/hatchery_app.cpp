// Hatchery.exe application object. The Hatchery runs as an OLE automation server launched by the game; started on
// its own it only registers itself (OLE classes and the game's Tool0 entry) and exits. Declaration: hatchery_wnd.h.
// Compiler-generated, not reconstructed as source: 0x00401f20 scalar deleting destructor,
// 0x00401f40 implicit ~CHatcheryApp (jmp ~CWinApp), 0x00401f60 dynamic initializer of theApp,
// 0x00401f70 its atexit registration, 0x00401f80 the atexit destructor call.
#include <windows.h>
#include "hatchery_wnd.h"
#include "kit.h"
#include "registry_key.h"

// RE_CLASS(CHatcheryApp)
// RE_HOOK(_GetBaseMessageMap, 0x00401ee0)
// RE_HOOK(GetMessageMap, 0x00401ef0)
// RE_HOOK(CHatcheryApp, 0x00401f00)
// RE_HOOK(InitInstance, 0x00401f90)
// RE_HOOK(ExitInstance, 0x00402070)
// RE_HOOK(RegisterTool, 0x004020a0)
// RE_HOOK(WinHelp, 0x00402220)

const AFX_MSGMAP_ENTRY CHatcheryApp::_messageEntries[] = {
    {0x0111 /* WM_COMMAND */, 0, 0xE143 /* ID_HELP_FINDER */, 0xE143, 0x0c /* AfxSig_vv */,
     (AFX_PMSG)&CWinApp::OnHelpFinder},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CHatcheryApp::messageMap = {&CHatcheryApp::_GetBaseMessageMap, &CHatcheryApp::_messageEntries[0]};

CHatcheryApp theApp;

// Base-class link for the message map chain: CWinApp's map.
// 0x00401ee0
const AFX_MSGMAP* __stdcall CHatcheryApp::_GetBaseMessageMap()
{
    return &CWinApp::messageMap;
}

// MFC message-map getter (only ID_HELP_FINDER).
// 0x00401ef0
const AFX_MSGMAP* CHatcheryApp::GetMessageMap() const
{
    return &CHatcheryApp::messageMap;
}

// Builds the application object; the window is created later by InitInstance.
// 0x00401f00
CHatcheryApp::CHatcheryApp()
{
    m_pHatcheryWnd = NULL;
}

// Starts OLE; when launched by the game, registers the class factory and creates the main window. Started by
// hand, it registers itself and ends (FALSE).
// 0x00401f90
BOOL CHatcheryApp::InitInstance()
{
    if (!AfxOleInit()) {
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    if (!RunEmbedded()) {
        if (!RunAutomated()) {
            COleObjectFactory::UpdateRegistryAll(TRUE);
            RegisterTool();
            return FALSE;
        }
    }

    COleObjectFactory::RegisterAll();

    CHatcheryWnd* pWnd = new CHatcheryWnd;
    m_pMainWnd = m_pHatcheryWnd = pWnd;
    return pWnd->Create();
}

// Deletes the main window object on exit.
// 0x00402070
int CHatcheryApp::ExitInstance()
{
    if (m_pHatcheryWnd != NULL) {
        delete m_pHatcheryWnd;
        m_pHatcheryWnd = NULL;
    }
    return CWinApp::ExitInstance();
}

// Adds the Hatchery to the game's tool list: value Tool0 = "C2_Hatchery.OLE|name|description|0|0" under HKCU.
// 0x004020a0
BOOL CHatcheryApp::RegisterTool()
{
    RegistryKey key;
    CString keyName;

    try {
        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");
        key.Open(HKEY_CURRENT_USER, keyName);

        CString value;
        CString name;
        CString desc;
        name.LoadString(101);
        desc.LoadString(102);
        value.Format("%s|%s|%s|0|0", "C2_Hatchery.OLE", (LPCSTR)name, (LPCSTR)desc);
        key.SetString("Tool0", value);
        key.Close();
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}


// Opens the localised HTML help (Help<lang>.chm in the main directory) at the "Hatch an Egg" page.
// 0x00402220
void CHatcheryApp::WinHelp(DWORD dwData, UINT nCmd)
{
    try {
        RegistryKey key;
        CString keyName;
        CString helpFile;
        CString dir;
        // ORIGINAL QUIRK: three more CStrings, never used (constructed after dir, destroyed first; ebp-0x34/-0x30/-0x2c)
        CString unused1;
        CString unused2;
        CString unused3;

        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");
        key.Open(HKEY_LOCAL_MACHINE, keyName);
        dir = ".\\";
        key.QueryString("Main Directory", dir);
        key.Close();

        if (strcmp(dir.Right(1), "\\") != 0 && strcmp(dir.Right(1), "/") != 0) {
            dir += '\\';
        }

        // ORIGINAL QUIRK: the result is ignored; with no help file HtmlHelp is called with an empty path and does nothing
        FindLocalisedFile(dir, "Help", ".chm", helpFile);

        HWND hOwner = NULL;
        CWinThread* pThread = AfxGetThread();
        if (pThread != NULL) {
            CWnd* pWnd = pThread->GetMainWnd();
            if (pWnd != NULL) {
                hOwner = pWnd->m_hWnd;
            }
        }
        HtmlHelpA(hOwner, helpFile, HH_DISPLAY_TOPIC, (DWORD_PTR)"HTML PAGES/Hatch an Egg.html");
    } catch (...) {
    }
}
