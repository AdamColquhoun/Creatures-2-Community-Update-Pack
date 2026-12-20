// GraveyardKit.exe: base class of the kit's main window (shared with the other kits), a modeless
// property sheet with Close / Hide / Keep-on-top buttons, a tinted wallpaper, settings saved
// under HKCU\Software\CyberLife Technology\Creatures 2\<key>\<version> and the connection to
// the game. Members are in src/base_sheet.cpp; DECLARE_DYNAMIC / DECLARE_MESSAGE_MAP written out.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "game_link.h"
#include "layout_check.h"
#include "registry_key.h"

// The kit window: owns the game connection and routes game events to the virtual handlers below.
class CBaseSheet : public CPropertySheet {  // vtable 0x0040c7a0, CRuntimeClass 0x0040c690; 0x19c bytes
public:
    RegistryKey m_settings;     // +0x8c HKCU ...\Creatures 2\<m_key>\<m_version> ("Location", "On Top", "Page")
    RegistryKey m_machineKey;   // +0x90 HKLM counterpart
    GameLink m_game;            // +0x94 connection to the running game
    int m_appletId;             // +0xa0 applet number the game assigned (message 1/3), -1 = none
    BOOL m_onTop;               // +0xa4 "Keep on top" state
    BOOL m_paused;              // +0xa8 game paused ("dde: putv paus" reply, message 10)
    BOOL m_hasOwner;            // +0xac "dde: putv ownr" reply is neither "0" nor empty
    CString m_key;              // +0xb0 settings key name (set by the derived sheet)
    CString m_version;          // +0xb4 settings key version (e.g. "1.0")
    CString m_title;            // +0xb8 caption; the window text is m_title + " - " + creature name
    CButton m_closeButton;      // +0xbc id 0x1de4 "Close"
    CButton m_hideButton;       // +0xfc id 0x1de5 "Hide"
    CButton m_onTopButton;      // +0x13c id 0x1de6 "Keep on top" (auto check box)
    Dib m_background;           // +0x17c wallpaper.bmp tinted with the dialog colour

    // 0x004013a0: pszKey / pszVersion name the kit's registry settings key
    CBaseSheet(LPCSTR pszCaption, CWnd* pParentWnd, LPCSTR pszKey, LPCSTR pszVersion);
    virtual ~CBaseSheet();  // 0x00401540 (scalar deleting destructor 0x00401510)

    virtual BOOL OnInitDialog();               // vtable +0xc8
    virtual BOOL OnGameConnected(GameLink* game);  // vtable +0xcc: called once the game is connected
    virtual void SetAppletId(int id);          // vtable +0xd0 game message 1/3
    virtual void SetPaused(BOOL paused);       // vtable +0xd4 game message 10
    virtual void OnMessage6();                 // vtable +0xd8 game message 6
    virtual void OnMessage7();                 // vtable +0xdc game message 7
    virtual void OnMessage9();                 // vtable +0xe0 game message 9 (0x004029f0, empty)
    virtual void OnMessage8();                 // vtable +0xe4 game message 8
    virtual void OnAppletMessage1();           // vtable +0xe8 game message 1/1 (empty, folded into 0x004029f0)
    virtual void OnAppletMessage2();           // vtable +0xec game message 1/2 (empty, folded into 0x004029f0)

    int OnCreate(LPCREATESTRUCT lpCreateStruct);          // WM_CREATE
    void OnClose();                                       // WM_CLOSE
    LRESULT OnGameConnect(WPARAM wParam, LPARAM lParam);  // WM_APP (0x8000), posted by OnInitDialog
    void OnDestroy();                                     // WM_DESTROY
    void OnSize(UINT nType, int cx, int cy);              // WM_SIZE
    void OnCloseButton();                                 // command 0x1de4
    void OnHideButton();                                  // command 0x1de5
    void OnOnTopButton();                                 // command 0x1de6
    void OnAppAbout();                                    // command ID_APP_ABOUT (0xe140)

    BOOL SetGameDirectory();                   // changes to the game's main directory; throws CKitException
    CString GetDirectory(int which);           // 0 Main 1 Genetics 2 Objects 3 Applet Data 4 Images 5 Sounds 6 History 7 Eggs
    void GetButtonRects(RECT* close, RECT* hide, RECT* onTop);
    void ClampToWorkArea(RECT* rect);          // moves rect inside SPI_GETWORKAREA
    void SaveSettings();
    void RestoreSettings();
    void GetCreatureName(CString& name);       // "dde: getb cnam"
    void GetCreatureMoniker(CString& moniker); // ScienceKit.exe 0x00402370 "dde: getb monk"
    DWORD GetSelectedMoniker();                // OwnerKit.exe 0x00402420 "dde: getb monk" as a number, 0 = no creature selected
    void UpdateOwner();                        // "dde: putv ownr" -> m_hasOwner
    void UpdatePaused();                       // "dde: putv paus" -> m_paused
    void SetOnTop(BOOL onTop);
    void GetTitle(CString& title);
    // 0x00402750: dispatches a message from the game (the bytes of the VARIANT's lVal, sent through
    // CGraveyardKitAutoProxy::Communicate) to the virtual handlers above.
    void HandleMessage(BYTE* message);
    BOOL AppletMenusEnabled();                 // FALSE when HKCU ...\1.0 has a "NoAppletMenus" value

    static CRuntimeClass* __stdcall _GetBaseClass();
    static const CRuntimeClass classCBaseSheet;       // 0x0040c690
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 (0x00401390)
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // ObservationKit.exe 0x0040bc48
    static const AFX_MSGMAP messageMap;               // 0x0040c6a8
};
VALIDATE_SIZE(CBaseSheet, 0x19c);
VALIDATE_OFFSET(CBaseSheet, m_settings, 0x8c);
VALIDATE_OFFSET(CBaseSheet, m_machineKey, 0x90);
VALIDATE_OFFSET(CBaseSheet, m_game, 0x94);
VALIDATE_OFFSET(CBaseSheet, m_appletId, 0xa0);
VALIDATE_OFFSET(CBaseSheet, m_onTop, 0xa4);
VALIDATE_OFFSET(CBaseSheet, m_paused, 0xa8);
VALIDATE_OFFSET(CBaseSheet, m_hasOwner, 0xac);
VALIDATE_OFFSET(CBaseSheet, m_key, 0xb0);
VALIDATE_OFFSET(CBaseSheet, m_version, 0xb4);
VALIDATE_OFFSET(CBaseSheet, m_title, 0xb8);
VALIDATE_OFFSET(CBaseSheet, m_closeButton, 0xbc);
VALIDATE_OFFSET(CBaseSheet, m_hideButton, 0xfc);
VALIDATE_OFFSET(CBaseSheet, m_onTopButton, 0x13c);
VALIDATE_OFFSET(CBaseSheet, m_background, 0x17c);
