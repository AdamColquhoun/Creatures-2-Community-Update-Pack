// OwnerKit.exe property-sheet base class (the same library as in the other kits): window creation, the three buttons,
// saved window settings, the game's directories and the game-event dispatch. Class declaration: src/base_sheet.h.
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
// RE_HOOK(GetMessageMap, 0x00401640)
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
// RE_HOOK(UpdateOwner, 0x004024c0)
// RE_HOOK(UpdatePaused, 0x00402570)
// RE_HOOK(OnSize, 0x00402610)
// RE_HOOK(OnCloseButton, 0x004026f0)
// RE_HOOK(OnHideButton, 0x00402710)
// RE_HOOK(OnOnTopButton, 0x00402720)
// RE_HOOK(SetOnTop, 0x00402750)
// RE_HOOK(GetTitle, 0x004027b0)
// RE_HOOK(HandleMessage, 0x004028b0)
// RE_HOOK(SetPaused, 0x00402990)
// RE_HOOK(OnMessage6, 0x00402a00)
// RE_HOOK(OnMessage7, 0x00402a70)
// RE_HOOK(OnMessage8, 0x00402ae0)
// RE_HOOK(OnMessage9, 0x00402b50)
// RE_HOOK(AppletMenusEnabled, 0x00402b70)
// RE_HOOK(OnAppAbout, 0x00402c90)
// RE_HOOK(GetCreatureMoniker, 0x00402370)  // from ScienceKit.exe
// RE_HOOK(GetSelectedMoniker, 0x00402420)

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

// MFC runtime-class plumbing: the base class is CPropertySheet.
// 0x00401380
CRuntimeClass* __stdcall CBaseSheet::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertySheet);
}

// MFC runtime-class plumbing.
// 0x00401390
CRuntimeClass* CBaseSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBaseSheet);
}

// Stores the caption and the registry key name / version; no applet id yet.
// 0x004013a0
CBaseSheet::CBaseSheet(LPCSTR pszCaption, CWnd* pParentWnd, LPCSTR pszKey, LPCSTR pszVersion)
    : CPropertySheet(pszCaption, pParentWnd, 0)
{
    m_title = pszCaption;
    m_key = pszKey;
    m_version = pszVersion;
    m_appletId = -1;
    m_onTop = FALSE;
    m_paused = FALSE;
    m_hasOwner = FALSE;
    m_game.buffer = NULL;
}

// Hook for the derived sheet, called once the game is connected; the base does nothing.
// 0x004014f0
BOOL CBaseSheet::OnGameConnected(GameLink* game)
{
    return FALSE;
}

// Remembers the applet number the game gave this kit (used to tell the game it quits).
// 0x00401500
void CBaseSheet::SetAppletId(int id)
{
    m_appletId = id;
}

// Nothing to do: the members clean themselves up.
// 0x00401540
CBaseSheet::~CBaseSheet()
{
}

// MFC message-map plumbing: the base map is CPropertySheet's.
// 0x00401630
const AFX_MSGMAP* __stdcall CBaseSheet::_GetBaseMessageMap()
{
    return &CPropertySheet::messageMap;
}

// MFC message-map plumbing.
// 0x00401640
const AFX_MSGMAP* CBaseSheet::GetMessageMap() const
{
    return &CBaseSheet::messageMap;
}

// WM_CREATE: opens the settings keys, moves to the game's directory and loads the wallpaper tinted to the dialog colour.
// 0x00401650
int CBaseSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    CString keyName;
    // FIXED (was ORIGINAL QUIRK): removed unused local CString (also in OnDestroy and SetGameDirectory).

    if (Default() == -1) {
        return -1;
    }

    try {
        EnableStackedTabs(FALSE);

        keyName = CString("Software\\CyberLife Technology\\Creatures 2\\") + m_key + "\\" + m_version;

        m_settings.Create(HKEY_CURRENT_USER, keyName, NULL);  // created if missing (first run)
        m_machineKey.Create(HKEY_LOCAL_MACHINE, keyName, NULL);

        if (!SetGameDirectory()) {
            return -1;
        }

        m_background.LoadBmp(GetDirectory(3) + "wallpaper.bmp");

        BITMAPINFO* info = m_background.info;
        m_background.Tint(0, 0,
                          info->bmiHeader.biWidth,
                          abs(info->bmiHeader.biHeight),
                          GetSysColor(COLOR_3DFACE));
    } catch (CKitException e) {
        e.Show();
        return -1;
    }

    return 0;
}

// WM_CLOSE: saves the settings, tells the game this applet has quit, and destroys the window.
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

// WM_DESTROY: saves the settings again and lets go of the game.
// 0x00401950
void CBaseSheet::OnDestroy()
{
    // ORIGINAL QUIRK: after OnClose the settings are saved a second time here (same values).
    if (m_hWnd != NULL) {
        SaveSettings();
    }
    if (m_game.m_lpDispatch != NULL) {
        m_game.Disconnect();
    }
    CWnd::OnDestroy();
}

// Makes the game's main directory the current directory; FALSE (after a message box) if it cannot.
// 0x004019d0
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

// Reads one of the game's directories from HKLM ...\Creatures 2\1.0 and returns it with a trailing backslash.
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

// WM_APP, posted by OnInitDialog: connects to the game, then sets the title, lets the derived sheet set up and
// restores the window.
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

// Lays the Close, Hide and Keep-on-top buttons out along the bottom right of the window.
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

// Sets the time locale, makes the window 32 pixels taller and creates the three buttons; connects later via WM_APP.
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

    // dates and times are shown in the user's language
    if (GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SENGLANGUAGE, language, 64)) {
        setlocale(LC_TIME, language);
    }

    ::GetWindowRect(m_hWnd, &rc);
    SetWindowPos(NULL, 0, 0, rc.right - rc.left, (rc.bottom - rc.top) + 32,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

    GetButtonRects(&closeRect, &hideRect, &onTopRect);

    text.LoadString(0x18d3);
    m_closeButton.Create(text, 0x50010000, closeRect, this, 0x1de4);  // WS_CHILD | WS_VISIBLE | WS_TABSTOP push button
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
    m_onTopButton.Create(text, 0x50010003, onTopRect, this, 0x1de6);  // the same, BS_AUTOCHECKBOX
    hFont = (void*)::SendMessage(m_hWnd, WM_GETFONT, 0, 0);
    pFont = CGdiObject::FromHandle(hFont);
    wFont = 0;
    if (pFont != NULL) {
        wFont = (WPARAM)pFont->m_hObject;
    }
    ::SendMessage(m_onTopButton.m_hWnd, WM_SETFONT, wFont, 0);

    ::PostMessage(m_hWnd, WM_APP, 0, 0);  // connect to the game once the window is up (OnGameConnect)
    return result;
}

// Moves a window rectangle so it lies inside the desktop work area.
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

// Saves the window position, the Keep-on-top state and the current page (unless minimised).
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

// Puts the window back where it was last time, on top if it was.
// 0x00402220
void CBaseSheet::RestoreSettings()
{
    RECT rc;
    ::GetWindowRect(m_hWnd, &rc);
    int h = rc.bottom - rc.top;
    int w = rc.right - rc.left;

    POINT pos = { 0, 0 };
    m_settings.QueryBinary8("Location", (BYTE*)&pos);
    // FIXED (was ORIGINAL BUG): m_onTop (along with m_paused and m_hasOwner) is now initialised to FALSE in CBaseSheet::CBaseSheet.
    m_settings.QueryDword("On Top", (DWORD*)&m_onTop);

    rc.left = pos.x;
    rc.right = pos.x + w;  // FIXED (was ORIGINAL QUIRK): use exclusive right/bottom coordinates (pos.x + w, pos.y + h).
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
    if (result != NULL)
        name = result;
    else
        name.Empty();
}

// Asks the game for the selected creature's moniker as four characters.
// 0x00402370: the selected creature's moniker ("dde: getb monk"): the game answers with its four characters packed
// into a hexadecimal number, the first character in the lowest byte. A reply that is not a number leaves the value
// uninitialised (the original builds the moniker from it anyway).
void CBaseSheet::GetCreatureMoniker(CString& moniker)
{
    LPCSTR reply = m_game.SendMacro(CString("dde: getb monk"));
    DWORD packed = 0;
    moniker.Empty();
    // FIXED (was ORIGINAL BUG): initialise `packed` and check reply != NULL and sscanf's return value before unpacking the moniker.
    if (reply == NULL || sscanf(reply, "%lx", &packed) != 1) {
        return;
    }

    for (int i = 0; i < 4; i++) {
        moniker += (char)packed;
        packed >>= 8;
    }
}

// Asks the game for the selected creature's moniker as a number; 0 when none is selected.
// 0x00402420: the selected creature's moniker as the packed number the game reports ("dde: getb monk"), 0 when no
// creature is selected (the game answers with an empty string). Called by the certificate page (CCertificatePage::Update).
DWORD CBaseSheet::GetSelectedMoniker()
{
    LPCSTR reply = m_game.SendMacro(CString("dde: getb monk"));
    if (reply == NULL || reply[0] == '\0')
        return 0;

    DWORD moniker = 0;
    // FIXED (was ORIGINAL BUG): initialise `moniker` and return 0 if reply is NULL or sscanf fails to parse a hexadecimal number.
    if (sscanf(reply, "%lx", &moniker) != 1)
        return 0;
    return moniker;
}

// Asks the game whether a creature is selected ("ownr"); errors count as none.
// 0x004024c0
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

// Asks the game whether it is paused; m_paused is left as it was on an error.
// 0x00402570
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

// WM_SIZE: keeps the three buttons in the bottom-right corner.
// 0x00402610
void CBaseSheet::OnSize(UINT nType, int cx, int cy)
{
    RECT closeRect;
    RECT hideRect;
    RECT onTopRect;

    Default();

    if (IsWindowVisible(m_hWnd) && nType == SIZE_RESTORED &&
        m_closeButton.m_hWnd != NULL && m_hideButton.m_hWnd != NULL && m_onTopButton.m_hWnd != NULL) {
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

// "Close" button: closes the kit as if the window's close box was pressed.
// 0x004026f0
void CBaseSheet::OnCloseButton()
{
    ::PostMessageA(m_hWnd, WM_CLOSE, 0, 0);
}

// "Hide" button: minimises the kit.
// 0x00402710
void CBaseSheet::OnHideButton()
{
    ShowWindow(SW_MINIMIZE);
}

// "Keep on top" check box: follows its new state.
// 0x00402720
void CBaseSheet::OnOnTopButton()
{
    SetOnTop(m_onTopButton.GetCheck() != 0);
}

// Makes the window topmost or not, and updates the check box to match.
// 0x00402750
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

// Builds the caption: "<kit> - <creature name or 'no creature' text>", plus the paused text when the game is paused.
// 0x004027b0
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

// Decodes a notification from the game and calls the matching handler.
// 0x004028b0: a message from the game (the bytes of the VARIANT's lVal, sent through COwnerKitAutoProxy::Communicate).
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

    // LOGIC NOTE: after a type-1 message's sub-code the next byte is still dispatched as an event, as for type 2.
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
        if (p - message < 3) {
            SetPaused(p[1] != 0 ? 1 : 0);
        }
        return;
    }
}

// Game message 10: the game was paused or resumed; updates the caption.
// 0x00402990
void CBaseSheet::SetPaused(BOOL paused)
{
    m_paused = paused;

    CString title;
    GetTitle(title);
    SetWindowText(title);
}

// Game message 6 (another creature selected): re-reads the creature and updates the caption.
// 0x00402a00
void CBaseSheet::OnMessage6()
{
    CString title;
    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game message 7: re-reads the selected creature and updates the caption.
// 0x00402a70
void CBaseSheet::OnMessage7()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game message 8: re-reads the selected creature and updates the caption.
// 0x00402ae0
void CBaseSheet::OnMessage8()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game message 9: nothing to do.
// 0x00402b50: game message 9 is ignored. OnAppletMessage1 / OnAppletMessage2 below are identical empty handlers:
// the linker folded all three into this one `ret`.
void CBaseSheet::OnMessage9()
{
}




void CBaseSheet::OnAppletMessage1()  // 0x00402b50 (folded: the one empty `ret` of the three game-message handlers)
{
}

void CBaseSheet::OnAppletMessage2()  // 0x00402b50 (folded: the one empty `ret` of the three game-message handlers)
{
}

// FALSE when the player turned the applet menus off (an HKCU "NoAppletMenus" value exists).
// 0x00402b70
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

// Help > About: shows the kit's name and version in a message box.
// 0x00402c90
void CBaseSheet::OnAppAbout()
{
    CString text;
    CString version;

    version.LoadString(0x1911);
    text = m_title + "  " + version + " " + m_version;
    AfxMessageBox(text, MB_ICONINFORMATION, 0);
}

