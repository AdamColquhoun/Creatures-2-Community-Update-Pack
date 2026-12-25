// GraveyardKit.exe: base class of the kit's main window: buttons, wallpaper, saved window
// position and the link to the running game. Shared kit code (this copy came from InjectorKit.exe).
// Class declaration: src/base_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CBaseSheet, CPropertySheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401510 scalar deleting destructor, ChroniclesKit.exe 0x00402e90
// the CButton scalar deleting destructor. GetRuntimeClass (0x00401390) is shared by identical-code
// folding with the derived sheet's _GetBaseClass (both return &CBaseSheet::classCBaseSheet).
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include "base_sheet.h"
#include "kit.h"

// RE_CLASS(CBaseSheet)
// RE_HOOK(_GetBaseClass, 0x00401380)
// RE_HOOK(GetRuntimeClass, 0x00401390)
// RE_HOOK(CBaseSheet, 0x004013a0)
// RE_HOOK(OnGameConnected, 0x004014f0)
// RE_HOOK(SetAppletId, 0x00401500)
// RE_HOOK(~CBaseSheet, 0x00401540)
// RE_HOOK(_GetBaseMessageMap, 0x00401630)
// RE_HOOK(OnCreate, 0x00401650)
// RE_HOOK(OnClose, 0x00401890)
// RE_HOOK(OnDestroy, 0x00401950)
// RE_HOOK(SetGameDirectory, 0x004019d0)
// RE_HOOK(GetDirectory, 0x00401af0)
// RE_HOOK(OnGameConnect, 0x00401da0)
// RE_HOOK(GetButtonRects, 0x00401e50)
// RE_HOOK(OnInitDialog, 0x00401ee0)
// RE_HOOK(ClampToWorkArea, 0x004020e0)
// RE_HOOK(SaveSettings, 0x00402160)
// RE_HOOK(RestoreSettings, 0x00402220)
// RE_HOOK(GetCreatureName, 0x00402300)
// RE_HOOK(UpdateOwner, 0x00402370)
// RE_HOOK(UpdatePaused, 0x00402420)
// RE_HOOK(OnSize, 0x004024c0)
// RE_HOOK(OnCloseButton, 0x004025a0)
// (folded: OnHideButton, body 0x00407770 in the sheet's object (CGraveyardSheet::OnHide's row); copy without a row below)
// RE_HOOK(OnOnTopButton, 0x004025c0)
// RE_HOOK(SetOnTop, 0x004025f0)
// RE_HOOK(GetTitle, 0x00402650)
// RE_HOOK(HandleMessage, 0x00402750)
// RE_HOOK(SetPaused, 0x00402830)
// RE_HOOK(OnMessage6, 0x004028a0)
// RE_HOOK(OnMessage7, 0x00402910)
// RE_HOOK(OnMessage8, 0x00402980)
// RE_HOOK(OnAppAbout, 0x00402b30)
// RE_HOOK(GetMessageMap, 0x00401640)
// RE_HOOK(OnMessage9, 0x004029f0)
// RE_HOOK(AppletMenusEnabled, 0x00402a10)
// (not paired in GraveyardKit.exe: GetCreatureMoniker, OwnerKit.exe 0x00402370)
// (not paired in GraveyardKit.exe: GetSelectedMoniker, OwnerKit.exe 0x00402420)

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

// MFC runtime-class boilerplate: base class is CPropertySheet.
// 0x00401380
CRuntimeClass* __stdcall CBaseSheet::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertySheet);
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x00401390
CRuntimeClass* CBaseSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBaseSheet);
}

// Stores the caption and registry key names; the window itself is made later by Create().
// 0x004013a0
CBaseSheet::CBaseSheet(LPCSTR pszCaption, CWnd* pParentWnd, LPCSTR pszKey, LPCSTR pszVersion)
    : CPropertySheet(pszCaption, pParentWnd, 0)
{
    // FIXED (was ORIGINAL BUG): initialise m_onTop, m_paused and m_hasOwner to FALSE so first-run or failed queries never use uninitialised heap memory.
    m_game.buffer = NULL;
    m_title = pszCaption;
    m_key = pszKey;
    m_version = pszVersion;
    m_appletId = -1;
    m_onTop = FALSE;
    m_paused = FALSE;
    m_hasOwner = FALSE;
}

// Hook for derived sheets once the game is connected; the base does nothing.
// 0x004014f0
BOOL CBaseSheet::OnGameConnected(GameLink* game)
{
    return FALSE;
}

// Records the applet number the game gave this kit (game message 1/3).
// 0x00401500
void CBaseSheet::SetAppletId(int id)
{
    m_appletId = id;
}

// Nothing to do: members clean themselves up.
// 0x00401540
CBaseSheet::~CBaseSheet()
{
}

// MFC message-map boilerplate: base map is CPropertySheet's.
// 0x00401630
const AFX_MSGMAP* __stdcall CBaseSheet::_GetBaseMessageMap()
{
    return &CPropertySheet::messageMap;
}

// MFC message-map boilerplate: returns this class's map.
// 0x00401640
const AFX_MSGMAP* CBaseSheet::GetMessageMap() const
{
    return &CBaseSheet::messageMap;
}

// WM_CREATE: opens the settings keys, moves to the game directory and loads the tinted wallpaper.
// Returning -1 cancels window creation (the kit then quits).
// 0x00401650
int CBaseSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    CString keyName;
    // FIXED (was ORIGINAL QUIRK): removed unused local CString.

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

        // "Applet Data Directory"\wallpaper.bmp, tinted towards the dialog colour (see Dib::Tint:
        // only works correctly for a 24-bit wallpaper).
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

// WM_CLOSE: saves settings, tells the game this applet has quit, then destroys the window.
// 0x00401890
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

// WM_DESTROY: saves settings again and drops the game connection.
// 0x00401950
void CBaseSheet::OnDestroy()
{
    // FIXED (was ORIGINAL QUIRK): removed unused local CString.

    // ORIGINAL QUIRK: after OnClose the settings are saved a second time here.
    if (m_hWnd != NULL) {
        SaveSettings();
    }
    if (m_game.m_lpDispatch != NULL) {
        m_game.Disconnect();
    }
    CWnd::OnDestroy();
}

// Makes the game's main directory current, so relative paths work; shows an error and returns FALSE if not.
// 0x004019d0
BOOL CBaseSheet::SetGameDirectory()
{
    // FIXED (was ORIGINAL QUIRK): removed unused local CString.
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

// Returns one of the game's directories (from HKLM ...\Creatures 2\1.0), always ending in a backslash.
// Throws CKitException if the value is missing.
// 0x00401af0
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
        // FIXED (was ORIGINAL QUIRK): throw CKitException for an unknown `which` instead of querying the key's unnamed default value.
    default: {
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

// WM_APP, posted by OnInitDialog: connects to the game, sets the title and restores saved settings.
// 0x00401da0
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

// Lays out the three buttons along the bottom-right of the window (pixel offsets from the right edge).
// 0x00401e50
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

// Makes the window 32 pixels taller and adds the Close / Hide / Keep-on-top buttons in the new strip.
// 0x00401ee0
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

    // Date formatting follows the user's language.
    if (GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SENGLANGUAGE, language, 64)) {
        setlocale(LC_TIME, language);
    }

    ::GetWindowRect(m_hWnd, &rc);
    SetWindowPos(NULL, 0, 0, rc.right - rc.left, (rc.bottom - rc.top) + 32,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

    GetButtonRects(&closeRect, &hideRect, &onTopRect);

    text.LoadString(0x18d3);
    m_closeButton.Create(text, 0x50010000, closeRect, this, 0x1de4);  // style WS_CHILD | WS_VISIBLE | WS_TABSTOP (push button)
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
    m_onTopButton.Create(text, 0x50010003, onTopRect, this, 0x1de6);  // same style plus BS_AUTOCHECKBOX
    hFont = (void*)::SendMessage(m_hWnd, WM_GETFONT, 0, 0);
    pFont = CGdiObject::FromHandle(hFont);
    wFont = 0;
    if (pFont != NULL) {
        wFont = (WPARAM)pFont->m_hObject;
    }
    ::SendMessage(m_onTopButton.m_hWnd, WM_SETFONT, wFont, 0);

    // Connect to the game once the window is fully up (OnGameConnect).
    ::PostMessage(m_hWnd, WM_APP, 0, 0);
    return result;
}

// Moves a rectangle so it lies inside the desktop work area (not under the taskbar).
// 0x004020e0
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

// Saves window position, "Keep on top" and the current tab; skipped while minimised.
// 0x00402160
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

// Moves the window to its saved position (kept on screen) and restores "Keep on top".
// 0x00402220
void CBaseSheet::RestoreSettings()
{
    RECT rc;
    ::GetWindowRect(m_hWnd, &rc);
    int h = rc.bottom - rc.top;
    int w = rc.right - rc.left;

    // A missing "Location" leaves the window at the top-left corner.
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

// Asks the game for the selected creature's name.
// 0x00402300
void CBaseSheet::GetCreatureName(CString& name)
{
    LPCSTR result;
    {
        CString tmp("dde: getb cnam");
        result = m_game.SendMacro(tmp);
    }
    name = result;
}

// Asks the game whether a creature is selected ("ownr" non-zero); FALSE on any error.
// 0x00402370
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

// Asks the game whether it is paused; leaves m_paused unchanged on error.
// 0x00402420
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
    }
}

// WM_SIZE: keeps the buttons in the bottom-right corner when the window is restored.
// 0x004024c0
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

// Close button: closes the window the normal way.
// 0x004025a0
void CBaseSheet::OnCloseButton()
{
    ::PostMessageA(m_hWnd, WM_CLOSE, 0, 0);
}

// Keep-on-top check box clicked.
// 0x004025c0
void CBaseSheet::OnOnTopButton()
{
    SetOnTop(m_onTopButton.GetCheck() != 0);
}

// Sets or clears always-on-top, updating the check box to match.
// 0x004025f0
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

// Builds the caption: "<kit> - <creature name or 'no creature'>", plus a paused marker.
// 0x00402650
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

// Routes a message from the game to the matching handler.
// 0x00402750: a message from the game (the bytes of the VARIANT's lVal, sent through CGraveyardKitAutoProxy::Communicate).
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
        // FIXED (was ORIGINAL BUG): bounds-check `p - message < 3` so a 1/3 message never reads byte 4 past the 4-byte buffer.
        if (p - message < 3) {
            SetPaused(p[1] != 0 ? 1 : 0);
        }
        return;
    }
}

// Game message 10: records the pause state and refreshes the caption.
// 0x00402830
void CBaseSheet::SetPaused(BOOL paused)
{
    m_paused = paused;

    CString title;
    GetTitle(title);
    SetWindowText(title);
}

// Game message 6 (creature event): rechecks the selected creature and refreshes the caption.
// 0x004028a0
void CBaseSheet::OnMessage6()
{
    CString title;
    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game message 7 (creature event): same as message 6.
// 0x00402910
void CBaseSheet::OnMessage7()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game message 8 (creature event): same as message 6.
// 0x00402980
void CBaseSheet::OnMessage8()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// 0x004029f0: game message 9 is ignored. OnAppletMessage1 / OnAppletMessage2 below are identical empty handlers:
// the linker folded all three into this one `ret`.
void CBaseSheet::OnMessage9()
{
}






void CBaseSheet::OnAppletMessage1()  // 0x004029f0 (folded: the one empty `ret` of the three game-message handlers)
{
}

void CBaseSheet::OnAppletMessage2()  // 0x004029f0 (folded: the one empty `ret` of the three game-message handlers)
{
}

// FALSE when the user has turned off applet menus (HKCU ...\1.0 has a "NoAppletMenus" value).
// 0x00402a10
BOOL CBaseSheet::AppletMenusEnabled()
{
    CString keyName;
    RegistryKey key;
    CString value;

    try {
        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\1.0");
        key.Open(HKEY_CURRENT_USER, keyName);
        if (key.QueryString("NoAppletMenus", value)) {
            return FALSE;
        }
    } catch (...) {
    }
    return TRUE;
}

// Help > About: shows the kit name and version in a message box.
// 0x00402b30
void CBaseSheet::OnAppAbout()
{
    CString text;
    CString version;

    version.LoadString(0x1911);
    text = m_title + "  " + version + " " + m_version;
    AfxMessageBox(text, MB_ICONINFORMATION, 0);
}

// Hide button: minimises the window.
// folded copy (no row here): GraveyardKit.exe's body is 0x00407770, in the sheet's object file (CGraveyardSheet's
// range, 0x00407280..0x00407840; CBaseSheet's map 0x0040c6a8 sends command 0x1de5 there: identical-code folding kept the
// sheet's copy; its row is CGraveyardSheet::OnHide, src/graveyard_sheet.cpp); the relative's code (InjectorKit.exe 0x004038d0)
void CBaseSheet::OnHideButton()
{
    ShowWindow(SW_MINIMIZE);
}
