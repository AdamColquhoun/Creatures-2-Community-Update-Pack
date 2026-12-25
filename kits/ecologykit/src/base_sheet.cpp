// EcologyKit.exe: base class of the kit window, a property sheet with Close / Hide / Keep-on-top buttons, tinted
// wallpaper, settings saved in the registry and the connection to the game; also turns the game's notifications into
// virtual calls. Shared library code, the same as OwnerKit.exe's. Class declaration: src/base_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CBaseSheet, CPropertySheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00402460 scalar deleting destructor, ChroniclesKit.exe 0x00402e90
// the CButton scalar deleting destructor. GetRuntimeClass (0x004022e0) is shared by identical-code
// folding with CChroniclesSheet::_GetBaseClass (both return &CBaseSheet::classCBaseSheet).
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include "base_sheet.h"
#include "kit.h"

// RE_CLASS(CBaseSheet)
// RE_HOOK(_GetBaseClass, 0x004022d0)
// RE_HOOK(GetRuntimeClass, 0x004022e0)
// RE_HOOK(CBaseSheet, 0x004022f0)
// RE_HOOK(OnGameConnected, 0x00402440)
// RE_HOOK(SetAppletId, 0x00402450)
// RE_HOOK(~CBaseSheet, 0x00402490)
// RE_HOOK(_GetBaseMessageMap, 0x00402580)
// (not paired in EcologyKit.exe: GetMessageMap, OwnerKit.exe 0x00401640)
// RE_HOOK(OnCreate, 0x00402590)
// RE_HOOK(OnClose, 0x004027d0)
// RE_HOOK(OnDestroy, 0x00402890)
// RE_HOOK(SetGameDirectory, 0x00402910)
// RE_HOOK(GetDirectory, 0x00402a30)
// RE_HOOK(OnGameConnect, 0x00402ce0)
// RE_HOOK(GetButtonRects, 0x00402d90)
// RE_HOOK(OnInitDialog, 0x00402e20)
// RE_HOOK(ClampToWorkArea, 0x00403020)
// RE_HOOK(SaveSettings, 0x004030a0)
// RE_HOOK(RestoreSettings, 0x00403160)
// RE_HOOK(GetCreatureName, 0x00403240)
// RE_HOOK(UpdateOwner, 0x004032b0)
// RE_HOOK(UpdatePaused, 0x00403360)
// RE_HOOK(OnSize, 0x00403400)
// RE_HOOK(OnCloseButton, 0x004034e0)
// RE_HOOK(OnHideButton, 0x00403500)
// RE_HOOK(OnOnTopButton, 0x00403510)
// RE_HOOK(SetOnTop, 0x00403540)
// RE_HOOK(GetTitle, 0x004035a0)
// RE_HOOK(HandleMessage, 0x004036a0)
// RE_HOOK(SetPaused, 0x00403780)
// RE_HOOK(OnMessage6, 0x004037f0)
// RE_HOOK(OnMessage7, 0x00403860)
// RE_HOOK(OnMessage8, 0x004038d0)
// (not paired in EcologyKit.exe: OnMessage9, OwnerKit.exe 0x00402b50)
// (not paired in EcologyKit.exe: AppletMenusEnabled, OwnerKit.exe 0x00402b70)
// RE_HOOK(OnAppAbout, 0x00403950)
// (not paired in EcologyKit.exe: GetCreatureMoniker, OwnerKit.exe 0x00402370)
// (not paired in EcologyKit.exe: GetSelectedMoniker, OwnerKit.exe 0x00402420)

const CRuntimeClass CBaseSheet::classCBaseSheet = {"CBaseSheet", sizeof(CBaseSheet), 0xFFFF, NULL, &CBaseSheet::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBaseSheet::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CBaseSheet::OnCreate},
    {WM_CLOSE, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnClose},
    {WM_APP, 0, 0, 0, 10 /* AfxSig_lwl */, (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CBaseSheet::OnGameConnect},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnDestroy},
    {WM_SIZE, 0, 0, 0, 17 /* AfxSig_vwii */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CBaseSheet::OnSize},
    {WM_COMMAND, 0, 0x1de4, 0x1de4, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnCloseButton},
    {WM_COMMAND, 0, 0x1de5, 0x1de5, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnHideButton},
    {WM_COMMAND, 0, 0x1de6, 0x1de6, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnOnTopButton},
    {WM_COMMAND, 0, 0xe140 /* ID_APP_ABOUT */, 0xe140, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnAppAbout},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBaseSheet::messageMap = {&CBaseSheet::_GetBaseMessageMap, &CBaseSheet::_messageEntries[0]};

// Base class for MFC run-time type information: CPropertySheet.
// 0x004022d0
CRuntimeClass* __stdcall CBaseSheet::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertySheet);
}

// Returns the class record (MFC run-time type information).
// 0x004022e0
CRuntimeClass* CBaseSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBaseSheet);
}

// Constructor: records the caption and the registry settings key; no applet number yet.
// 0x004022f0
CBaseSheet::CBaseSheet(LPCSTR pszCaption, CWnd* pParentWnd, LPCSTR pszKey, LPCSTR pszVersion)
    : CPropertySheet(pszCaption, pParentWnd, 0)
{
    m_title = pszCaption;
    m_key = pszKey;
    m_version = pszVersion;
    m_appletId = -1;
    // FIXED (was ORIGINAL BUG): initialise m_onTop, m_paused and m_hasOwner to FALSE
    m_game.buffer = NULL;
    m_onTop = FALSE;
    m_paused = FALSE;
    m_hasOwner = FALSE;
}

// Hook for the kit: set up pages once the game is connected. The base does nothing and returns FALSE.
// 0x00402440
BOOL CBaseSheet::OnGameConnected(GameLink* game)
{
    return FALSE;
}

// Stores the applet number the game assigned to this kit.
// 0x00402450
void CBaseSheet::SetAppletId(int id)
{
    m_appletId = id;
}

// Destructor (members clean up themselves).
// 0x00402490
CBaseSheet::~CBaseSheet()
{
}

// Message map plumbing (MFC macros written out): base map is CPropertySheet's.
// 0x00402580
const AFX_MSGMAP* __stdcall CBaseSheet::_GetBaseMessageMap()
{
    return &CPropertySheet::messageMap;
}

// On creation: opens the settings keys, changes to the game's directory and loads the tinted wallpaper. -1 aborts the window.
// 0x00402590
int CBaseSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    CString keyName;

    if (Default() == -1) {
        return -1;
    }

    try {
        EnableStackedTabs(FALSE);

        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\") + m_key + "\\" + m_version;

        m_settings.Create(HKEY_CURRENT_USER, keyName, NULL);
        m_machineKey.Create(HKEY_LOCAL_MACHINE, keyName, NULL);

        if (!SetGameDirectory()) {
            return -1;
        }

        m_background.LoadBmp(GetDirectory(3) + "wallpaper.bmp");

        BITMAPINFO* info = m_background.info;
        if (info != NULL) {
            m_background.Tint(0, 0,
                              info->bmiHeader.biWidth,
                              abs(info->bmiHeader.biHeight),
                              GetSysColor(COLOR_3DFACE));
        }
    } catch (CKitException e) {
        e.Show();
        return -1;
    }

    return 0;
}

// Close: saves the settings, tells the game this applet has quit, and destroys the window.
// 0x004027d0
void CBaseSheet::OnClose()
{
    CString macro;

    SaveSettings();
    if (m_game.m_lpDispatch != NULL) {
        try {
            if (m_appletId != -1) {
                macro.Format("inst,app: quit %d,endm", m_appletId);
                m_game.SendMacro(macro);
            }
        } catch (CKitException) {
        }
    }
    if (m_hWnd != NULL) {
        DestroyWindow();
    }
}

// On destruction: saves the settings again and drops the game connection.
// 0x00402890
void CBaseSheet::OnDestroy()
{
    if (m_hWnd != NULL) {
        SaveSettings();  // ORIGINAL QUIRK: after the Close button the settings were already saved by OnClose
    }
    if (m_game.m_lpDispatch != NULL) {
        m_game.Disconnect();
    }
    CWnd::OnDestroy();
}

// Changes the current directory to the game's main directory; FALSE (after showing the error) if that fails.
// 0x00402910
BOOL CBaseSheet::SetGameDirectory()
{
    CString dir;

    try {
        dir = GetDirectory(0);
        if (!SetCurrentDirectory(dir)) {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18d2, (LPCSTR)dir));
        }
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}

// Returns one of the game's directories from HKLM (with a trailing backslash); throws if it is not set.
// 0x00402a30
CString CBaseSheet::GetDirectory(int which)
{
    RegistryKey key;
    CString keyName;
    CString valueName;
    CString dir;

    switch (which) {
    case 0:
        valueName = "Main Directory";
        break;
    case 1:
        valueName = "Genetics Directory";
        break;
    case 2:
        valueName = "Objects Directory";
        break;
    case 3:
        valueName = "Applet Data Directory";
        break;
    case 4:
        valueName = "Images Directory";
        break;
    case 5:
        valueName = "Sounds Directory";
        break;
    case 6:
        valueName = "History Directory";
        break;
    case 7:
        valueName = "Eggs Directory";
        break;
    default: {
        // FIXED (was ORIGINAL QUIRK): reject unknown directory index instead of querying the key's unnamed default value
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18cf));
    }
    }

    keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");
    key.Open(HKEY_LOCAL_MACHINE, keyName);
    if (!key.QueryString(valueName, dir)) {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18cf));
    }

    if (strcmp(dir.Right(1), "\\") != 0 && strcmp(dir.Right(1), "/") != 0) {
        dir += '\\';
    }
    return CString(dir);  // MSVC 5 has no NRVO: a copy (#535), then ~CString of dir (#800)
}

// Posted from OnInitDialog: connects to the game, sets the title, lets the kit add its pages and restores the window position.
// 0x00402ce0
LRESULT CBaseSheet::OnGameConnect(WPARAM wParam, LPARAM lParam)
{
    try {
        if (m_game.Connect()) {
            UpdateOwner();
            UpdatePaused();
            CString title;
            GetTitle(title);
            SetWindowText(title);
            OnGameConnected(&m_game);
            RestoreSettings();
        }
    } catch (CKitException e) {
        e.Show();
    }
    return 0;
}

// Works out where the three bottom-right buttons go for the current client size.
// 0x00402d90
void CBaseSheet::GetButtonRects(RECT* close, RECT* hide, RECT* onTop)
{
    RECT rc;
    GetClientRect(&rc);
    int width = rc.right - rc.left;
    close->left = width - 0x51;
    close->right = width - 7;
    close->top = (rc.bottom - rc.top) - 0x1c;
    close->bottom = (rc.bottom - rc.top) - 6;
    hide->left = width - 0xa1;
    hide->right = close->left - 6;
    hide->top = close->top;
    hide->bottom = close->bottom;
    onTop->left = width - 0x141;
    onTop->right = hide->left - 0x14;
    onTop->top = close->top;
    onTop->bottom = close->bottom;
}

// Sets up the window: sets the C locale's time format to the user's language, makes room for and creates the three buttons, then posts WM_APP to connect to the game.
// 0x00402e20
BOOL CBaseSheet::OnInitDialog()
{
    BOOL result = CPropertySheet::OnInitDialog();
    CString text;
    char language[64];
    RECT rc;
    RECT closeRect;
    RECT hideRect;
    RECT onTopRect;
    void* hFont;
    CGdiObject* pFont;
    WPARAM wFont;

    if (GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SENGLANGUAGE, language, 64)) {
        setlocale(LC_TIME, language);
    }

    ::GetWindowRect(m_hWnd, &rc);
    SetWindowPos(NULL, 0, 0, rc.right - rc.left, (rc.bottom - rc.top) + 32,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

    GetButtonRects(&closeRect, &hideRect, &onTopRect);

    text.LoadString(0x18d3);
    m_closeButton.Create(text, 0x50010000, closeRect, this, 0x1de4);
    hFont = (void*)::SendMessage(m_hWnd, WM_GETFONT, 0, 0);
    pFont = CGdiObject::FromHandle(hFont);
    wFont = 0;
    if (pFont != NULL) {
        wFont = (WPARAM)pFont->m_hObject;
    }
    ::SendMessage(m_closeButton.m_hWnd, WM_SETFONT, wFont, 0);

    text.LoadString(0x18d4);
    m_hideButton.Create(text, 0x50010000, hideRect, this, 0x1de5);
    hFont = (void*)::SendMessage(m_hWnd, WM_GETFONT, 0, 0);
    pFont = CGdiObject::FromHandle(hFont);
    wFont = 0;
    if (pFont != NULL) {
        wFont = (WPARAM)pFont->m_hObject;
    }
    ::SendMessage(m_hideButton.m_hWnd, WM_SETFONT, wFont, 0);

    text.LoadString(0x18d5);
    m_onTopButton.Create(text, 0x50010003, onTopRect, this, 0x1de6);
    hFont = (void*)::SendMessage(m_hWnd, WM_GETFONT, 0, 0);
    pFont = CGdiObject::FromHandle(hFont);
    wFont = 0;
    if (pFont != NULL) {
        wFont = (WPARAM)pFont->m_hObject;
    }
    ::SendMessage(m_onTopButton.m_hWnd, WM_SETFONT, wFont, 0);

    ::PostMessage(m_hWnd, WM_APP, 0, 0);
    return result;
}

// Moves a rectangle so it lies inside the desktop work area (not under the taskbar).
// 0x00403020
void CBaseSheet::ClampToWorkArea(RECT* rect)
{
    RECT workArea;

    if (SystemParametersInfoA(SPI_GETWORKAREA, 0, &workArea, 0)) {
        if (workArea.right < rect->right) {
            OffsetRect(rect, workArea.right - rect->right, 0);
        }
        if (workArea.bottom < rect->bottom) {
            OffsetRect(rect, 0, workArea.bottom - rect->bottom);
        }
        if (rect->left < workArea.left) {
            OffsetRect(rect, workArea.left - rect->left, 0);
        }
        if (rect->top < workArea.top) {
            OffsetRect(rect, 0, workArea.top - rect->top);
        }
    }
}

// Saves the window position, the Keep-on-top state and the current tab (not while minimised).
// 0x004030a0
void CBaseSheet::SaveSettings()
{
    try {
        if (m_hWnd != NULL) {
            if (!IsIconic(m_hWnd)) {
                RECT rc;
                ::GetWindowRect(m_hWnd, &rc);
                POINT pos;
                pos.x = rc.left;
                pos.y = rc.top;
                m_settings.SetBinary8("Location", (BYTE*)&pos);
                m_settings.SetDword("On Top", m_onTop);
                m_settings.SetDword("Page", GetActiveIndex());
            }
        }
    } catch (CKitException e) {
        e.Show();
    }
}

// Restores the saved window position and Keep-on-top state, kept on screen, and shows the window.
// 0x00403160
void CBaseSheet::RestoreSettings()
{
    RECT rc;
    ::GetWindowRect(m_hWnd, &rc);
    int h = rc.bottom - rc.top;
    int w = rc.right - rc.left;

    POINT pos = { 0, 0 };
    m_settings.QueryBinary8("Location", (BYTE*)&pos);
    m_settings.QueryDword("On Top", (DWORD*)&m_onTop);

    rc.left = pos.x;
    rc.right = pos.x + w;
    rc.top = pos.y;
    rc.bottom = pos.y + h;
    ClampToWorkArea(&rc);

    m_onTopButton.SetCheck(m_onTop != 0);

    SetWindowPos(m_onTop ? &CWnd::wndTopMost : &CWnd::wndNoTopMost,
                 rc.left, rc.top, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);
}

// Asks the game for the selected creature's name; throws if the game does not answer.
// 0x00403240
void CBaseSheet::GetCreatureName(CString& name)
{
    LPCSTR result;
    {
        CString tmp("dde: getb cnam");
        result = m_game.SendMacro(tmp);
    }
    name = result;
}

// Asks the game whether a creature is selected ("ownr"); FALSE on any failure.
// 0x004032b0
void CBaseSheet::UpdateOwner()
{
    try {
        LPCSTR reply = m_game.SendMacro(CString("dde: putv ownr"));
        if (reply != NULL && reply[0] != '0' && reply[0] != '\0') {
            m_hasOwner = TRUE;
            return;
        }
        m_hasOwner = FALSE;
        return;
    } catch (...) {
        m_hasOwner = FALSE;
        return;
    }
}

// Asks the game whether it is paused.
// 0x00403360
void CBaseSheet::UpdatePaused()
{
    try {
        LPCSTR reply = m_game.SendMacro(CString("dde: putv paus"));
        if (reply != NULL && *reply == '1') {
            m_paused = 1;
            return;
        }
        m_paused = 0;
        return;
    }
    catch (...) {
        // LOGIC NOTE: on failure m_paused keeps its old value
    }
}

// Keeps the three buttons in the bottom-right corner when the window is resized.
// 0x00403400
void CBaseSheet::OnSize(UINT nType, int cx, int cy)
{
    RECT closeRect;
    RECT hideRect;
    RECT onTopRect;

    Default();

    if (IsWindowVisible(m_hWnd) && nType == SIZE_RESTORED &&
        m_closeButton.m_hWnd != NULL && m_hideButton.m_hWnd != NULL &&
        m_onTopButton.m_hWnd != NULL) {
        GetButtonRects(&closeRect, &hideRect, &onTopRect);

        m_closeButton.SetWindowPos(NULL, closeRect.left, closeRect.top,
                                   closeRect.right - closeRect.left,
                                   closeRect.bottom - closeRect.top,
                                   SWP_NOZORDER | SWP_NOACTIVATE);
        m_hideButton.SetWindowPos(NULL, hideRect.left, hideRect.top,
                                  hideRect.right - hideRect.left,
                                  hideRect.bottom - hideRect.top,
                                  SWP_NOZORDER | SWP_NOACTIVATE);
        m_onTopButton.SetWindowPos(NULL, onTopRect.left, onTopRect.top,
                                   onTopRect.right - onTopRect.left,
                                   onTopRect.bottom - onTopRect.top,
                                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// Close button: closes the window as if from the title bar.
// 0x004034e0
void CBaseSheet::OnCloseButton()
{
    ::PostMessageA(m_hWnd, WM_CLOSE, 0, 0);
}

// Hide button: minimises the window.
// 0x00403500
void CBaseSheet::OnHideButton()
{
    ShowWindow(SW_MINIMIZE);
}

// Keep-on-top check box clicked.
// 0x00403510
void CBaseSheet::OnOnTopButton()
{
    SetOnTop(m_onTopButton.GetCheck() != 0);
}

// Sets or clears "Keep on top", updating the check box and the window's z-order.
// 0x00403540
void CBaseSheet::SetOnTop(BOOL onTop)
{
    m_onTop = onTop;
    ::SendMessageA(m_onTopButton.m_hWnd, BM_SETCHECK, (UINT)(onTop != 0), 0);
    const CWnd* pWndInsertAfter = &wndTopMost;
    if (m_onTop == 0) {
        pWndInsertAfter = &wndNoTopMost;
    }
    SetWindowPos(pWndInsertAfter, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
}

// Builds the caption: "<kit> - <creature name or 'no creature' text>", plus the paused suffix.
// 0x004035a0
void CBaseSheet::GetTitle(CString& title)
{
    try {
        CString name;
        name.Empty();
        if (m_hasOwner) {
            GetCreatureName(name);
        } else {
            name.LoadString(0x18d6);
        }
        title = m_title + " - " + name;
        if (m_paused) {
            name.LoadString(0x18d7);
            title += name;
        }
    } catch (...) {
    }
}

// Decodes a notification from the game and calls the matching virtual handler.
// 0x004036a0: a message from the game (the bytes of the VARIANT's lVal, sent through CEcologyKitAutoProxy::Communicate).
// 1 = applet message (sub-code 1 / 2, or 3 followed by the applet id) followed by an event byte, 2 = an event byte:
// 6 / 7 / 8 / 9 creature events, 10 pause state (next byte non-zero = paused).
void CBaseSheet::HandleMessage(BYTE* message)
{
    if (message == NULL) {
        return;
    }
    BYTE* p = message + 1;

    if (*message == 1) {
        BYTE sub = *p;
        p = message + 2;
        if (sub == 1) {
            OnAppletMessage1();
        } else if (sub == 2) {
            OnAppletMessage2();
        } else if (sub == 3) {
            sub = *p;
            p = message + 3;
            SetAppletId(sub);
        }
    } else if (*message != 2) {
        return;
    }

    switch (*p) {
    case 6:
        OnMessage6();
        return;
    case 7:
        OnMessage7();
        return;
    case 8:
        OnMessage8();
        return;
    case 9:
        OnMessage9();
        return;
    case 10:
        if (p + 1 < message + 4) {
            if (p[1] != 0) {
                SetPaused(1);
                return;
            }
            SetPaused(0);
        }
    }
}

// The game was paused or resumed: updates the caption.
// 0x00403780
void CBaseSheet::SetPaused(BOOL paused)
{
    m_paused = paused;

    CString title;
    GetTitle(title);
    SetWindowText(title);
}

// Game event 6 (appears to be a change of selected creature): refreshes the owner flag and caption.
// 0x004037f0
void CBaseSheet::OnMessage6()
{
    CString title;
    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game event 7: refreshes the owner flag and caption.
// 0x00403860
void CBaseSheet::OnMessage7()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game event 8: refreshes the owner flag and caption.
// 0x004038d0
void CBaseSheet::OnMessage8()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Shows the About box: kit name, version text and settings version.
// 0x00403950
void CBaseSheet::OnAppAbout()
{
    CString text;
    CString version;

    version.LoadString(0x1911);
    text = m_title + "  " + version + " " + m_version;
    AfxMessageBox(text, MB_ICONINFORMATION, 0);
}

// folded copy (no row here): EcologyKit.exe's body is 0x00405e60, in CEcologySheet's object (link order): CEcologySheet::_GetBaseMessageMap's row;
// the other kits' code. Returns the sheet's message map.
const AFX_MSGMAP* CBaseSheet::GetMessageMap() const
{
    return &CBaseSheet::messageMap;
}

// folded copy (no row here): EcologyKit.exe's body is 0x00409150, in CLocationPage's object (link order):
// CLocationPage::OnAdvanced's row; game message 9 is ignored. OnAppletMessage1 / OnAppletMessage2 below are
// identical empty handlers: the linker folded all three into that one `ret`.
void CBaseSheet::OnMessage9()  // 0x00409150 (folded copy: see above)
{
}

void CBaseSheet::OnAppletMessage1()  // 0x00409150 (folded: the one empty `ret` of the three game-message handlers)
{
}

void CBaseSheet::OnAppletMessage2()  // 0x00409150 (folded: the one empty `ret` of the three game-message handlers)
{
}
