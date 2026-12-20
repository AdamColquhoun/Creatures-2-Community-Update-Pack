// Launcher.exe World Switcher dialog: lets the player keep several worlds, each optionally password-protected, and
// choose which one the game runs (it copies the world's settings into the game's registry key). No RTTI: the class
// name is ours, after the dialog's string-table caption 57373 "World Switcher". Dialog 0x83 (14 controls: OK,
// Cancel, tab 0x3ea, "Create Game >>" 0x3ec, world combo box 0x3ef, edit boxes 0x3f0 / 0x3f1 / 0x3f2, check box 0x3f8,
// "Remove" 0x3fa, statics 0x3f5..0x3f7 / 0x3f9). The application object embeds it (CLauncherApp::m_switcher, +0xc4).
// vtable 0x004099d0 (CDialog's slots; overrides +0x04 the scalar deleting destructor 0x00403580 (calls the destructor
// body 0x004035a0), +0x30 GetMessageMap 0x00403940, +0x8c DoDataExchange 0x004037c0, +0xc4 OnInitDialog 0x00403950,
// +0xcc OnOK 0x004054c0, +0xd0 OnCancel 0x00406730); message map 0x004098f0 (base getter folded into
// CSplashDlg::_GetBaseMessageMap 0x00402ec0: &CDialog::messageMap). Every member is defined in
// src/world_switcher_dlg.cpp.
//
// Member layout: types and order from the constructor 0x00403270
// (CWnd() + the module's vtable copies: CButton 0x00409c38, CStatic 0x00409828, CEdit 0x00409b78, CComboBox 0x00409aa8;
// CString(), Dib(), the CString[2] vector constructor; the six DDX strings set to "", +0x458 to FALSE) and the destructor
// 0x004035a0 (reverse order); control ids from DoDataExchange 0x004037c0. The PODs and the other members' names from
// the bodies that use them:
//   +0x120 constructed and destroyed only (no DDX_Control, no other use anywhere in the module): m_unusedButton;
//   +0x160 static 0x3f9: OnSelchangeWorld 0x004064e0 sets its text (AfxFormatString1 0xe013, "no password needed for
//          %1") and shows / hides it: m_noPasswordNote;
//   +0x45c..+0x45e CheckPassword 0x00405e40's three results (cleared on entry; +0x45c set when the entered password is
//          wrong, +0x45d when the world has no stored password, +0x45e when the stored one cannot be verified), +0x45d
//          also read by OnSelchangeWorld; +0x45f padding;
//   +0x460 the combo box's window text (OnSelchangeWorld; read by 0x004051c0 and OnRemove 0x00407050): m_worldText;
//   +0x46c the selected world's file name (OnSelchangeWorld's GetLBText; 0x004049a0 defaults it to "World.sfc"):
//          m_selectedWorld;
//   +0x4b8 a scratch string for the buttons' captions (OnInitDialog 0x00403950, ShowPage 0x00404810): m_captionText;
//   +0x4bc / +0x4c0 the page shown (0 "choose a world", 1 "new game") and the one OnCreateGame 0x00404d30 switches to
//          (OnInitDialog: 0 / 1): m_page, m_nextPage;
//   +0x4c4 / +0x58c / +0x654 the registry keys "SOFTWARE\CyberLife Technology\World Switcher" and "...\Creatures 2" and
//          the game's "Main Directory" value, filled by 0x00403cf0: m_switcherKey, m_gameKey, m_mainDirectory.
// Size 0x758: the application object (0x0040c698, 0xc4 + 0x758) ends at the next global, 0x0040ceb4 (g_registryFunctions).
//
// The registry helpers are members (every caller passes the dialog in ecx: thiscall, callee-popped) that never use
// `this`; so is KeyExists 0x00406bd0 (RECONSTRUCTION NOTE: first recorded as RegKey::Exists, src/reg_key.cpp, its
// Creatures2.exe name; its four callers 0x00403c20 / 0x004051c0 / 0x00405500 / 0x00405e40 all pass the dialog).
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "tiled_tab_ctrl.h"
#include "layout_check.h"

// The names of the registry functions (0x0040ceb4, 9 CStrings: "RegCreateKeyEx" .. "RegCloseKey"), built by the static
// initialiser 0x004031b0 and destroyed at exit by 0x00403240; defined in src/world_switcher_dlg.cpp. Only
// IsRegistryFunctionName 0x004061b0 reads them.
enum { REGISTRY_FUNCTION_COUNT = 9 };
extern CString g_registryFunctions[REGISTRY_FUNCTION_COUNT];  // 0x0040ceb4 (the link binds it to the original)

class CWorldSwitcherDlg : public CDialog {  // vtable 0x004099d0; 0x758 bytes
public:
    enum { IDD = 0x83 };
    enum { PAGE_CHOOSE_WORLD = 0, PAGE_NEW_GAME = 1 };  // m_page / m_nextPage
    CButton m_cancelButton;         // +0x060 IDCANCEL
    CButton m_removeButton;         // +0x0a0 0x3fa "Remove"
    CButton m_okButton;             // +0x0e0 IDOK
    CButton m_unusedButton;         // +0x120 constructed and destroyed only: no control id, no use
    CStatic m_noPasswordNote;       // +0x160 0x3f9 ("no password needed for <world>")
    CButton m_usePasswordCheck;     // +0x1a0 0x3f8 check box ("protect this world with a password?")
    CStatic m_passwordLabelCtrl;    // +0x1e0 0x3f7
    CEdit m_passwordEdit;           // +0x220 0x3f2 (ES_PASSWORD)
    CTiledTabCtrl m_tab;            // +0x260 0x3ea
    CButton m_createGameButton;     // +0x2c0 0x3ec "Create Game >>"
    CStatic m_newPasswordLabelCtrl; // +0x300 0x3f6
    CStatic m_worldNameLabelCtrl;   // +0x340 0x3f5
    CEdit m_newPasswordEdit;        // +0x380 0x3f1 (ES_PASSWORD)
    CEdit m_worldNameEdit;          // +0x3c0 0x3f0
    CComboBox m_worldCombo;         // +0x400 0x3ef
    CString m_worldName;            // +0x440 DDX_Text 0x3f0
    CString m_newPassword;          // +0x444 DDX_Text 0x3f1
    CString m_worldNameLabel;       // +0x448 DDX_Text 0x3f5 (string 0xe006)
    CString m_newPasswordLabel;     // +0x44c DDX_Text 0x3f6 (string 0xe007)
    CString m_password;             // +0x450 DDX_Text 0x3f2
    CString m_passwordLabel;        // +0x454 DDX_Text 0x3f7 (string 0xe00b)
    BOOL m_usePassword;             // +0x458 DDX_Check 0x3f8
    bool m_passwordRejected;        // +0x45c CheckPassword: the entered password is wrong
    bool m_noPasswordSet;           // +0x45d CheckPassword: the world has no stored password
    bool m_passwordUnverifiable;    // +0x45e CheckPassword: the stored password cannot be checked
    CString m_worldText;            // +0x460 the world combo box's text
    CString m_chooseWorldTitle;     // +0x464 tab caption (string 0xe004)
    CString m_newGameTitle;         // +0x468 tab caption (string 0xe005)
    CString m_selectedWorld;        // +0x46c the selected world's file name ("World.sfc" by default)
    CString m_noPasswordText;       // +0x470 (string 0xe013)
    TCITEM m_tabItem;               // +0x474 (0x1c bytes)
    Dib m_image;                    // +0x490
    CString m_tabTitles[2];         // +0x4b0
    CString m_captionText;          // +0x4b8 the buttons' captions (scratch)
    int m_page;                     // +0x4bc PAGE_CHOOSE_WORLD / PAGE_NEW_GAME
    int m_nextPage;                 // +0x4c0 the page "Create Game >>" switches to
    char m_switcherKey[200];        // +0x4c4 "SOFTWARE\CyberLife Technology\World Switcher"
    char m_gameKey[200];            // +0x58c "SOFTWARE\CyberLife Technology\Creatures 2"
    char m_mainDirectory[MAX_PATH]; // +0x654 the game's "Main Directory"

    CWorldSwitcherDlg(CWnd* pParent = NULL);                   // 0x00403270
    virtual void DoDataExchange(CDataExchange* pDX);          // vtable +0x8c 0x004037c0 (the key function)
    virtual ~CWorldSwitcherDlg();                             // 0x004035a0 (scalar deleting destructor 0x00403580)
    virtual BOOL OnInitDialog();                              // vtable +0xc4 0x00403950
    virtual void OnOK();                                      // vtable +0xcc 0x004054c0
    virtual void OnCancel();                                  // vtable +0xd0 0x00406730

    void OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult);     // TCN_SELCHANGE, tab 0x3ea: 0x004047f0
    void OnCreateGame();                                       // BN_CLICKED 0x3ec "Create Game >>": 0x00404d30
    int OnCreate(LPCREATESTRUCT lpCreateStruct);               // WM_CREATE 0x00404e00
    BOOL OnEraseBkgnd(CDC* pDC);                               // WM_ERASEBKGND 0x00404f10
    void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);     // WM_KEYDOWN 0x00405090
    void OnSelchangeWorld();                                   // CBN_SELCHANGE, combo box 0x3ef: 0x004064e0
    void OnPasswordCheck();                                    // BN_CLICKED 0x3f8 (check box): 0x00406740
    void OnRemove();                                           // BN_CLICKED 0x3fa "Remove": 0x00407050

    // ---- set-up and pages
    void ShowPage();                                           // 0x00404810: the controls of m_page
    void CreateDefaultInfo();                                  // 0x00403c20
    void InitRegistryKeys();                                   // 0x00403cf0
    void SaveCurrentWorld();                                   // 0x00404300
    void FillWorldList();                                      // 0x004049a0

    // ---- OK: the chosen world, or the new one
    bool SwitchToChosenWorld();                                // 0x004051c0
    bool CreateNewWorld();                                     // 0x00405500

    // ---- the worlds' keys, passwords and files
    bool KeyExists(CString& path, HKEY root);                                                   // 0x00406bd0
    bool RegisterWorld(LPCSTR worldKey, LPCSTR worldFile, bool fromDefaults);                   // 0x00403eb0
    void StoreWorldPassword(const CString& worldName, const CString& encodedPassword, CString switcherKey);  // 0x00405a20
    bool CheckPassword(CString password, LPCSTR worldKey);                                      // 0x00405e40
    void InitWorldHistory(const CString& worldKey, CString worldFile);                          // 0x004067c0
    void DeleteWorldFiles(const CString& worldKey, CString worldFile);                          // 0x00406c20
    void OnRemoveFailed();  // empty: folded with CSplashDlg::OnOK into 0x00403170 (no row of its own)

    // ---- registry helpers (they never use `this`)
    LONG QueryValue(BYTE* data, DWORD* size, LPCSTR name, LPCSTR path, DWORD* type, HKEY root);  // 0x004050a0
    LONG SetStringValue(LPCSTR path, LPCSTR name, LPCSTR value, HKEY root);                      // 0x004050d0
    void CreateUserKey(LPCSTR path);                                                              // 0x00405140
    HKEY CreateKey(LPCSTR path, HKEY root);                                                       // 0x00405180
    void CopyKey(HKEY from, HKEY to);                                                             // 0x00406220
    void CopyValues(HKEY from, HKEY to, DWORD maxNameLength, DWORD maxDataLength);                // 0x00406390
    void CopyWorldKeys(LPCSTR fromKey, LPCSTR toKey, const CString& worldFile);                   // 0x00404700
    void DeleteWorldSettings(CString gameKey);                                                    // 0x004045b0
    bool IsRegistryFunctionName(const CString& text);                                             // 0x004061b0
    void DeleteKey(const CString& path);                                                          // 0x00406ba0

    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00403940
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x004098f8
    static const AFX_MSGMAP messageMap;                       // 0x004098f0
};
VALIDATE_SIZE(CWorldSwitcherDlg, 0x758);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_cancelButton, 0x60);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_removeButton, 0xa0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_okButton, 0xe0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_unusedButton, 0x120);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_noPasswordNote, 0x160);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_usePasswordCheck, 0x1a0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_passwordLabelCtrl, 0x1e0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_passwordEdit, 0x220);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_tab, 0x260);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_createGameButton, 0x2c0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_newPasswordLabelCtrl, 0x300);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_worldNameLabelCtrl, 0x340);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_newPasswordEdit, 0x380);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_worldNameEdit, 0x3c0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_worldCombo, 0x400);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_worldName, 0x440);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_newPassword, 0x444);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_worldNameLabel, 0x448);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_newPasswordLabel, 0x44c);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_password, 0x450);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_passwordLabel, 0x454);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_usePassword, 0x458);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_passwordRejected, 0x45c);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_noPasswordSet, 0x45d);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_passwordUnverifiable, 0x45e);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_worldText, 0x460);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_chooseWorldTitle, 0x464);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_newGameTitle, 0x468);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_selectedWorld, 0x46c);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_noPasswordText, 0x470);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_tabItem, 0x474);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_image, 0x490);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_tabTitles, 0x4b0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_captionText, 0x4b8);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_page, 0x4bc);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_nextPage, 0x4c0);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_switcherKey, 0x4c4);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_gameKey, 0x58c);
VALIDATE_OFFSET(CWorldSwitcherDlg, m_mainDirectory, 0x654);
