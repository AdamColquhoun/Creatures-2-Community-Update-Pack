// ChroniclesKit.exe property-sheet base class: the kit window's frame, buttons, saved settings, game
// directories and the game connection, including the decoding of event messages from the game.
// Class declaration: src/base_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CBaseSheet, CPropertySheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401740 scalar deleting destructor, 0x00402e90
// the CButton scalar deleting destructor. GetRuntimeClass (0x004015c0) is shared by identical-code
// folding with CChroniclesSheet::_GetBaseClass (both return &CBaseSheet::classCBaseSheet).
#include <windows.h>
#include <locale.h>
#include <string.h>
#include "base_sheet.h"
#include "kit.h"

// RE_CLASS(CBaseSheet)
// RE_HOOK(_GetBaseClass, 0x004015b0)
// RE_HOOK(GetRuntimeClass, 0x004015c0)
// RE_HOOK(CBaseSheet, 0x004015d0)
// RE_HOOK(OnGameConnected, 0x00401720)
// RE_HOOK(SetAppletId, 0x00401730)
// RE_HOOK(~CBaseSheet, 0x00401770)
// RE_HOOK(_GetBaseMessageMap, 0x00401860)
// RE_HOOK(GetMessageMap, 0x00401870)
// RE_HOOK(OnCreate, 0x00401880)
// RE_HOOK(OnClose, 0x00401ac0)
// RE_HOOK(OnDestroy, 0x00401b80)
// RE_HOOK(SetGameDirectory, 0x00401c00)
// RE_HOOK(GetDirectory, 0x00401d20)
// RE_HOOK(OnGameConnect, 0x00401fd0)
// RE_HOOK(GetButtonRects, 0x00402080)
// RE_HOOK(OnInitDialog, 0x00402110)
// RE_HOOK(ClampToWorkArea, 0x00402310)
// RE_HOOK(SaveSettings, 0x00402390)
// RE_HOOK(RestoreSettings, 0x00402450)
// RE_HOOK(GetCreatureName, 0x00402530)
// RE_HOOK(UpdateOwner, 0x004025a0)
// RE_HOOK(UpdatePaused, 0x00402650)
// RE_HOOK(OnSize, 0x004026f0)
// RE_HOOK(OnCloseButton, 0x004027d0)
// RE_HOOK(OnHideButton, 0x004027f0)
// RE_HOOK(OnOnTopButton, 0x00402800)
// RE_HOOK(SetOnTop, 0x00402830)
// RE_HOOK(GetTitle, 0x00402890)
// RE_HOOK(HandleMessage, 0x00402990)
// RE_HOOK(SetPaused, 0x00402a70)
// RE_HOOK(OnMessage6, 0x00402ae0)
// RE_HOOK(OnMessage7, 0x00402b50)
// RE_HOOK(OnMessage8, 0x00402bc0)
// RE_HOOK(AppletMenusEnabled, 0x00402c40)
// RE_HOOK(OnAppAbout, 0x00402d60)

// String resources (English text in behavior-test/sheet/scenarios.py).
static const UINT IDS_NO_REGISTRY_ENTRY = 0x18cf;   // "Error reading registry"
static const UINT IDS_CHDIR_FAILED = 0x18d2;        // "Error changing to directory "%s""
static const UINT IDS_CLOSE = 0x18d3;               // Close button caption
static const UINT IDS_HIDE = 0x18d4;                // Hide button caption
static const UINT IDS_KEEP_ON_TOP = 0x18d5;         // Keep-on-top check box caption
static const UINT IDS_NO_SUBJECT = 0x18d6;          // title text when the game has no selected creature
static const UINT IDS_PAUSED = 0x18d7;              // " (PAUSED)" title suffix
static const UINT IDS_VERSION = 0x1911;             // "version" in the About box

// The three buttons the sheet adds below its pages.
static const UINT IDC_CLOSE_BUTTON = 0x1de4;
static const UINT IDC_HIDE_BUTTON = 0x1de5;
static const UINT IDC_ON_TOP_BUTTON = 0x1de6;
static const DWORD kPushButtonStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP;            // 0x50010000
static const DWORD kCheckBoxStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX;  // 0x50010003

// Button row layout (client pixels): Close and Hide are 74 wide, Keep-on-top 140; all are 22 high.
static const int kButtonWidth = 74;
static const int kOnTopWidth = 140;
static const int kButtonHeight = 22;
static const int kRightMargin = 7;
static const int kBottomMargin = 6;
static const int kButtonGap = 6;        // between Close and Hide
static const int kOnTopGap = 20;        // between Hide and Keep-on-top
static const int kButtonRowHeight = 32; // OnInitDialog grows the sheet by this much to make room for the row

// Registry: the game's own settings, and the root under which each kit keeps <key>\<version>.
static const char kGameSettingsKey[] = "Software\\CyberLife Technology\\Creatures 2\\1.0";
static const char kKitSettingsRoot[] = "Software\\CyberLife Technology\\Creatures 2\\";

// HandleMessage: the first byte of a game message, and the event codes that follow it.
static const BYTE kAppletMessage = 1;   // followed by an applet sub-code, then an event byte
static const BYTE kGameEvent = 2;       // followed by an event byte
static const BYTE kAppletSubMessage1 = 1;
static const BYTE kAppletSubMessage2 = 2;
static const BYTE kAppletSetId = 3;     // followed by the applet id
static const BYTE kEvent6 = 6;
static const BYTE kEvent7 = 7;
static const BYTE kEvent8 = 8;
static const BYTE kEvent9 = 9;
static const BYTE kEventPause = 10;     // followed by the pause state (non-zero = paused)

const CRuntimeClass CBaseSheet::classCBaseSheet = {"CBaseSheet", sizeof(CBaseSheet), 0xFFFF, NULL, &CBaseSheet::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBaseSheet::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CBaseSheet::OnCreate},
    {WM_CLOSE, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnClose},
    {WM_APP, 0, 0, 0, 10 /* AfxSig_lwl */, (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CBaseSheet::OnGameConnect},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnDestroy},
    {WM_SIZE, 0, 0, 0, 17 /* AfxSig_vwii */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CBaseSheet::OnSize},
    {WM_COMMAND, 0, IDC_CLOSE_BUTTON, IDC_CLOSE_BUTTON, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnCloseButton},
    {WM_COMMAND, 0, IDC_HIDE_BUTTON, IDC_HIDE_BUTTON, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnHideButton},
    {WM_COMMAND, 0, IDC_ON_TOP_BUTTON, IDC_ON_TOP_BUTTON, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnOnTopButton},
    {WM_COMMAND, 0, 0xe140 /* ID_APP_ABOUT */, 0xe140, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnAppAbout},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBaseSheet::messageMap = {&CBaseSheet::_GetBaseMessageMap, &CBaseSheet::_messageEntries[0]};

// Creates one of the button-row controls with its resource caption, in the sheet's dialog font
// (MFC inlines: CWnd::GetFont / CWnd::SetFont, no redraw).
static void CreateRowButton(CBaseSheet* sheet, CButton& button, UINT captionId, DWORD style, const RECT& rect, UINT id)
{
    CString caption;
    caption.LoadString(captionId);
    button.Create(caption, style, rect, sheet, id);
    button.SetFont(sheet->GetFont(), FALSE);
}

// The base class record (CPropertySheet).
// 0x004015b0
CRuntimeClass* __stdcall CBaseSheet::_GetBaseClass()
{
    return RUNTIME_CLASS(CPropertySheet);
}

// Returns the class record for MFC run-time type checks.
// 0x004015c0
CRuntimeClass* CBaseSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBaseSheet);
}

// Stores the caption and the registry key name/version; the window itself is made later by Create.
// FIXED (was ORIGINAL BUG): initialise m_onTop, m_paused and m_hasOwner to FALSE so first-run state is deterministic
// 0x004015d0
CBaseSheet::CBaseSheet(LPCSTR pszCaption, CWnd* pParentWnd, LPCSTR pszKey, LPCSTR pszVersion)
    : CPropertySheet(pszCaption, pParentWnd, 0)
{
    m_game.buffer = NULL;
    m_title = pszCaption;
    m_key = pszKey;
    m_version = pszVersion;
    m_appletId = -1;
    m_onTop = FALSE;
    m_paused = FALSE;
    m_hasOwner = FALSE;
}

// Hook for derived sheets once the game is connected; the base sheet has nothing to add.
// 0x00401720
BOOL CBaseSheet::OnGameConnected(GameLink* game)
{
    return FALSE;
}

// Remembers the applet number the game gave this kit (used in the quit macro).
// 0x00401730
void CBaseSheet::SetAppletId(int id)
{
    m_appletId = id;
}

// The members' destructors do all the work.
// 0x00401770
CBaseSheet::~CBaseSheet()
{
}

// The base message map (CPropertySheet's).
// 0x00401860
const AFX_MSGMAP* __stdcall CBaseSheet::_GetBaseMessageMap()
{
    return &CPropertySheet::messageMap;
}

// Returns this class's message map.
// 0x00401870
const AFX_MSGMAP* CBaseSheet::GetMessageMap() const
{
    return &CBaseSheet::messageMap;
}

// WM_CREATE: opens the kit's settings keys, changes to the game directory and loads the wallpaper,
// tinted to the user's dialog colour. Any error is shown and the window is not created.
// 0x00401880
int CBaseSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    CString keyName;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local

    if (Default() == -1) {
        return -1;
    }

    try {
        EnableStackedTabs(FALSE);

        keyName = CString(kKitSettingsRoot) + m_key + "\\" + m_version;
        m_settings.Create(HKEY_CURRENT_USER, keyName, NULL);
        m_machineKey.Create(HKEY_LOCAL_MACHINE, keyName, NULL);

        if (!SetGameDirectory()) {
            return -1;
        }

        m_background.LoadBmp(GetDirectory(3) + "wallpaper.bmp");

        if (m_background.info != NULL) {
            const BITMAPINFOHEADER& header = m_background.info->bmiHeader;
            m_background.Tint(0, 0, header.biWidth, abs(header.biHeight), GetSysColor(COLOR_3DFACE));
        }
    } catch (CKitException e) {
        e.Show();
        return -1;
    }

    return 0;
}

// WM_CLOSE: saves the settings, tells the game the applet is quitting ("app: quit"), closes the window.
// 0x00401ac0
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
            // ORIGINAL QUIRK: a failure to send the quit macro is ignored silently
        }
    }
    if (m_hWnd != NULL) {
        DestroyWindow();
    }
}

// WM_DESTROY: saves the settings and drops the game connection.
// 0x00401b80
void CBaseSheet::OnDestroy()
{
    // FIXED (was ORIGINAL QUIRK): removed unused CString local

    if (m_hWnd != NULL) {
        SaveSettings();
    }
    if (m_game.m_lpDispatch != NULL) {
        m_game.Disconnect();
    }
    CWnd::OnDestroy();
}

// Changes to the game's main directory; FALSE (after showing the error) on failure.
// 0x00401c00
BOOL CBaseSheet::SetGameDirectory()
{
    // FIXED (was ORIGINAL QUIRK): removed unused CString local
    CString dir;

    try {
        dir = GetDirectory(0);
        if (!SetCurrentDirectory(dir)) {
            CKitException error;
            FormatResourceString(error.message, IDS_CHDIR_FAILED, (LPCSTR)dir);
            throw error;
        }
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }
    return TRUE;
}

// Returns one of the game's directories from HKLM\...\Creatures 2\1.0, always ending in a separator;
// throws CKitException when the value is missing.
// 0x00401d20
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
        // FIXED (was ORIGINAL QUIRK): reject unknown directory indices instead of querying the key's default value
        CKitException error;
        FormatResourceString(error.message, IDS_NO_REGISTRY_ENTRY);
        throw error;
    }
    }

    keyName = CString(kGameSettingsKey);
    key.Open(HKEY_LOCAL_MACHINE, keyName);
    if (!key.QueryString(valueName, dir)) {
        CKitException error;
        FormatResourceString(error.message, IDS_NO_REGISTRY_ENTRY);
        throw error;
    }

    if (strcmp(dir.Right(1), "\\") != 0 && strcmp(dir.Right(1), "/") != 0) {
        dir += '\\';
    }
    return CString(dir);  // MSVC 5 has no NRVO: a copy (#535), then ~CString of dir (#800)
}

// WM_APP, posted by OnInitDialog: connects to the game, updates the title and restores the saved position.
// 0x00401fd0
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

// Works out the button row, right-aligned along the bottom of the client area.
// 0x00402080
void CBaseSheet::GetButtonRects(RECT* close, RECT* hide, RECT* onTop)
{
    RECT client;
    GetClientRect(&client);
    int width = client.right - client.left;
    int height = client.bottom - client.top;

    close->left = width - (kRightMargin + kButtonWidth);
    close->right = width - kRightMargin;
    close->top = height - (kBottomMargin + kButtonHeight);
    close->bottom = height - kBottomMargin;

    hide->left = width - (kRightMargin + kButtonWidth + kButtonGap + kButtonWidth);
    hide->right = close->left - kButtonGap;
    hide->top = close->top;
    hide->bottom = close->bottom;

    onTop->left = width - (kRightMargin + kButtonWidth + kButtonGap + kButtonWidth + kOnTopGap + kOnTopWidth);
    onTop->right = hide->left - kOnTopGap;
    onTop->top = close->top;
    onTop->bottom = close->bottom;
}

// Sets the C runtime's time locale to the user's language, grows the sheet for the button
// row, creates the buttons and posts WM_APP to connect to the game once the window is up.
// 0x00402110
BOOL CBaseSheet::OnInitDialog()
{
    BOOL result = CPropertySheet::OnInitDialog();
    char language[64];

    if (GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SENGLANGUAGE, language, sizeof(language))) {
        setlocale(LC_TIME, language);
    }

    RECT window;
    ::GetWindowRect(m_hWnd, &window);
    SetWindowPos(NULL, 0, 0, window.right - window.left, (window.bottom - window.top) + kButtonRowHeight,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

    RECT closeRect;
    RECT hideRect;
    RECT onTopRect;
    GetButtonRects(&closeRect, &hideRect, &onTopRect);

    CreateRowButton(this, m_closeButton, IDS_CLOSE, kPushButtonStyle, closeRect, IDC_CLOSE_BUTTON);
    CreateRowButton(this, m_hideButton, IDS_HIDE, kPushButtonStyle, hideRect, IDC_HIDE_BUTTON);
    CreateRowButton(this, m_onTopButton, IDS_KEEP_ON_TOP, kCheckBoxStyle, onTopRect, IDC_ON_TOP_BUTTON);

    ::PostMessage(m_hWnd, WM_APP, 0, 0);
    return result;
}

// Moves rect (without resizing it) inside the desktop work area, so the window stays on screen.
// 0x00402310
void CBaseSheet::ClampToWorkArea(RECT* rect)
{
    RECT workArea;

    if (SystemParametersInfoA(SPI_GETWORKAREA, 0, &workArea, 0)) {
        if (rect->right > workArea.right) {
            OffsetRect(rect, workArea.right - rect->right, 0);
        }
        if (rect->bottom > workArea.bottom) {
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

// Saves "Location" (top-left corner), "On Top" and "Page" under the kit's HKCU key; nothing
// while the window is missing or minimised.
// 0x00402390
void CBaseSheet::SaveSettings()
{
    try {
        if (m_hWnd != NULL && !IsIconic(m_hWnd)) {
            RECT window;
            ::GetWindowRect(m_hWnd, &window);
            POINT topLeft;
            topLeft.x = window.left;
            topLeft.y = window.top;
            m_settings.SetBinary8("Location", (BYTE*)&topLeft);
            m_settings.SetDword("On Top", m_onTop);
            m_settings.SetDword("Page", GetActiveIndex());
        }
    } catch (CKitException e) {
        e.Show();
    }
}

// Moves the window to its saved location (kept inside the work area) and restores "On Top".
// 0x00402450
void CBaseSheet::RestoreSettings()
{
    RECT rect;
    ::GetWindowRect(m_hWnd, &rect);
    int height = rect.bottom - rect.top;
    int width = rect.right - rect.left;

    POINT topLeft = {0, 0};
    m_settings.QueryBinary8("Location", (BYTE*)&topLeft);
    m_settings.QueryDword("On Top", (DWORD*)&m_onTop);

    // FIXED (was ORIGINAL QUIRK): right / bottom are exclusive, so use topLeft + width/height without - 1
    rect.left = topLeft.x;
    rect.right = topLeft.x + width;
    rect.top = topLeft.y;
    rect.bottom = topLeft.y + height;
    ClampToWorkArea(&rect);

    m_onTopButton.SetCheck(m_onTop != 0);

    SetWindowPos(m_onTop ? &CWnd::wndTopMost : &CWnd::wndNoTopMost,
                 rect.left, rect.top, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);
}

// Asks the game for the selected creature's name ("dde: getb cnam").
// 0x00402530
void CBaseSheet::GetCreatureName(CString& name)
{
    LPCSTR reply = m_game.SendMacro(CString("dde: getb cnam"));
    name = reply;
}

// Asks whether the game has a selected creature: yes unless "dde: putv ownr" answers "0" or nothing (or fails).
// 0x004025a0
void CBaseSheet::UpdateOwner()
{
    try {
        LPCSTR reply = m_game.SendMacro(CString("dde: putv ownr"));
        m_hasOwner = (reply != NULL && reply[0] != '0' && reply[0] != '\0') ? TRUE : FALSE;
    } catch (...) {
        m_hasOwner = FALSE;
    }
}

// Asks whether the game is paused: yes when "dde: putv paus" answers "1..."; a failure keeps the old state.
// 0x00402650
void CBaseSheet::UpdatePaused()
{
    try {
        LPCSTR reply = m_game.SendMacro(CString("dde: putv paus"));
        m_paused = (reply != NULL && reply[0] == '1') ? TRUE : FALSE;
    } catch (...) {
    }
}

// WM_SIZE: keeps the button row in the bottom-right corner.
// 0x004026f0
void CBaseSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();

    if (IsWindowVisible(m_hWnd) && nType == SIZE_RESTORED &&
        m_closeButton.m_hWnd != NULL && m_hideButton.m_hWnd != NULL &&
        m_onTopButton.m_hWnd != NULL) {
        RECT closeRect;
        RECT hideRect;
        RECT onTopRect;
        GetButtonRects(&closeRect, &hideRect, &onTopRect);

        m_closeButton.SetWindowPos(NULL, closeRect.left, closeRect.top,
                                   closeRect.right - closeRect.left, closeRect.bottom - closeRect.top,
                                   SWP_NOZORDER | SWP_NOACTIVATE);
        m_hideButton.SetWindowPos(NULL, hideRect.left, hideRect.top,
                                  hideRect.right - hideRect.left, hideRect.bottom - hideRect.top,
                                  SWP_NOZORDER | SWP_NOACTIVATE);
        m_onTopButton.SetWindowPos(NULL, onTopRect.left, onTopRect.top,
                                   onTopRect.right - onTopRect.left, onTopRect.bottom - onTopRect.top,
                                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// Close button: closes the window the same way as the title-bar close box.
// 0x004027d0
void CBaseSheet::OnCloseButton()
{
    ::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
}

// Hide button: minimises the window.
// 0x004027f0
void CBaseSheet::OnHideButton()
{
    ShowWindow(SW_MINIMIZE);
}

// Keep-on-top check box: applies its new state.
// 0x00402800
void CBaseSheet::OnOnTopButton()
{
    SetOnTop(m_onTopButton.GetCheck() != 0);
}

// Makes the window topmost or not and shows it.
// 0x00402830
void CBaseSheet::SetOnTop(BOOL onTop)
{
    m_onTop = onTop;
    m_onTopButton.SetCheck(onTop != 0);
    SetWindowPos(m_onTop ? &CWnd::wndTopMost : &CWnd::wndNoTopMost, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
}

// Builds the window title: "<caption> - <creature name or No Subject>[ (PAUSED)]".
// 0x00402890
void CBaseSheet::GetTitle(CString& title)
{
    try {
        CString text;
        text.Empty();
        if (m_hasOwner) {
            GetCreatureName(text);
        } else {
            text.LoadString(IDS_NO_SUBJECT);
        }
        title = m_title + " - " + text;
        if (m_paused) {
            text.LoadString(IDS_PAUSED);
            title += text;
        }
    } catch (...) {
    }
}

// Dispatches a message from the game (see base_sheet.h) to the virtual handlers.
// 0x00402990
void CBaseSheet::HandleMessage(BYTE* message)
{
    if (message == NULL) {
        return;
    }
    BYTE* p = message;

    switch (*p++) {
    case kAppletMessage:
        switch (*p++) {
        case kAppletSubMessage1:
            OnAppletMessage1();
            break;
        case kAppletSubMessage2:
            OnAppletMessage2();
            break;
        case kAppletSetId:
            SetAppletId(*p++);
            break;
        }
        // an applet message carries an event byte too
        // fall through
    case kGameEvent:
        switch (*p) {
        case kEvent6:
            OnMessage6();
            break;
        case kEvent7:
            OnMessage7();
            break;
        case kEvent8:
            OnMessage8();
            break;
        case kEvent9:
            OnMessage9();
            break;
        case kEventPause:
            // Guard against reading past the 4-byte message buffer when preceded by kAppletSetId
            if (p + 1 < message + 4) {
                SetPaused(p[1] != 0);
            }
            break;
        }
        break;
    }
}

// Game paused or resumed: updates the title.
// 0x00402a70
void CBaseSheet::SetPaused(BOOL paused)
{
    m_paused = paused;

    CString title;
    GetTitle(title);
    SetWindowText(title);
}

// Game event 6 (meaning not identified): re-checks the selected creature and updates the title.
// 0x00402ae0
void CBaseSheet::OnMessage6()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game event 7 (meaning not identified): as event 6.
// 0x00402b50
void CBaseSheet::OnMessage7()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// Game event 8 (meaning not identified): as event 6.
// 0x00402bc0
void CBaseSheet::OnMessage8()
{
    CString title;

    UpdateOwner();
    GetTitle(title);
    SetWindowText(title);
}

// TRUE unless HKCU\...\Creatures 2\1.0 has a "NoAppletMenus" value (the applet menus are on by default).
// 0x00402c40
BOOL CBaseSheet::AppletMenusEnabled()
{
    CString keyName;
    RegistryKey key;
    CString value;

    try {
        keyName = CString(kGameSettingsKey);
        key.Open(HKEY_CURRENT_USER, keyName);
        // ORIGINAL QUIRK: any "NoAppletMenus" value turns the menus off, even "0" or an empty string
        if (key.QueryString("NoAppletMenus", value)) {
            return FALSE;
        }
    } catch (...) {
    }
    return TRUE;
}

// About command: shows "<caption>  version <version>" in a message box.
// 0x00402d60
void CBaseSheet::OnAppAbout()
{
    CString text;
    CString version;

    version.LoadString(IDS_VERSION);
    text = m_title + "  " + version + " " + m_version;
    AfxMessageBox(text, MB_ICONINFORMATION, 0);
}
