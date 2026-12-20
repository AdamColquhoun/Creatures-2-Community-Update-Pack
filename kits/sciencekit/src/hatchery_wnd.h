// Leftover from Hatchery.exe: its main window and application object as first reconstructed there. No ScienceKit.exe
// source file includes this header and it is not compiled; ScienceKit's real application object is in src/kit_app.h.
// Kept only for reference. CWnd is 0x40 bytes in MFC 4.2, so +0x40 is the first own field.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "game_link.h"
#include "layout_check.h"
#include "registry_key.h"
#include "sprite_file.h"

// One egg position in the window (0x28 bytes; only the fields used so far are named).
struct EggSlot {
    int present;            // +0x00 non-zero when the slot holds an egg
    CString name;           // +0x04 egg file name (also its value name under m_eggKey)
    CString description;    // +0x08 text stored in the egg file
    int x;                  // +0x0c centre x (sprite drawn from x - width / 2)
    int y;                  // +0x10 bottom y (sprite drawn from y - height)
    int obv1;               // +0x14 value given to the hatched egg object ("setv obv1 %d")
    int image;              // +0x18 index into CHatcheryWnd::m_sprites
    int highlight;          // +0x1c set to 10 when the mouse is over the egg
    char mother[4];         // +0x20 mother's genome moniker (gene tokn)
    char father[4];         // +0x24 father's genome moniker; father[0] == 0 when there is none
};
VALIDATE_SIZE(EggSlot, 0x28);

// Members are in src/hatchery_wnd.cpp (vtable Hatchery.exe 0x004086f8, message map Hatchery.exe 0x004085d0).
class CHatcheryWnd : public CWnd {
public:
    CHatcheryWnd();            // Hatchery.exe 0x00402470
    virtual ~CHatcheryWnd();   // 0x0040b950 (scalar deleting destructor 0x0040b9f0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);
    virtual void BeginModalState();  // vtable +0x90
    virtual void EndModalState();    // vtable +0x94
    virtual BOOL Create();     // Hatchery.exe 0x00402930, vtable +0xc0: registers the class and calls CreateEx

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // Hatchery.exe 0x004085d8
    static const AFX_MSGMAP messageMap;               // Hatchery.exe 0x004085d0

    void OnPaint();
    void OnTimer(UINT nIDEvent);
    void OnMouseMove(UINT nFlags, CPoint point);
    void OnAppAbout();
    void OnHelpFinder();
    void OnClose();
    void OnDestroy();
    void OnLButtonDblClk(UINT nFlags, CPoint point);
    LRESULT OnGameConnect(WPARAM wParam, LPARAM lParam);  // WM_APP (0x8000)
    void SetEggPresent(int slot, BOOL present);
    void OnDropFiles(HDROP hDropInfo);
    CString GetDirectory(int which);   // 0 Main 1 Genetics 2 Objects 3 Applet Data 4 Images 5 Sounds 6 History 7 Eggs
    BOOL IsEggFile(LPCSTR path);       // ".egg" extension and "eggf" file signature
    void Animate();            // Hatchery.exe 0x004032f0 (not reconstructed yet)
    void LoadEggs();           // Hatchery.exe 0x00403810 (not reconstructed yet)
    void LoadEgg(int slot, LPCSTR fileName);  // reads one .egg file from the Eggs directory into m_slots[slot]
    void ExportEgg(LPCSTR name);  // Hatchery.exe 0x00403d60 (not reconstructed yet; writes the egg's files)
    void HatchEgg(int slot);   // Hatchery.exe 0x00404130 (not reconstructed yet; sends the hatch macro)

    int m_field40;             // +0x40 set by CScienceKitAutoProxy::Communicate (cmd 1, sub 3); -1 = none
    GameLink m_game;           // +0x44 connection to the running game
    RegistryKey m_settings;    // +0x50 (window position saved as binary "Location")
    RegistryKey m_machineKey;  // +0x54 HKLM counterpart of m_settings
    UINT m_timerId;            // +0x58 animation timer (SetTimer id 0x43, 100 ms)
    int m_tick;                // +0x5c animation frames since the game connected
    RegistryKey m_eggKey;      // +0x60 one value per egg: "Cool and groovy" / "Omelette"
    Dib m_background;          // +0x64 window surface painted by OnPaint
    Dib m_backdrop;            // +0x84 egg-area backdrop, blitted into m_background every frame
    SpriteFile m_sprites;      // +0xa4 egg images
    BOOL m_gamePaused;         // +0xb8 game paused ("dde: putv paus" reply, Communicate cmd 10)
    int m_hover;               // +0xbc slot under the mouse, -1 = none
    RECT m_animRect;           // +0xc0 area redrawn every animation tick
    EggSlot m_slots[16];       // +0xd0
    int m_slotCount;           // +0x350
    int m_order[16];           // +0x354 slot indices, back to front
};
VALIDATE_SIZE(CHatcheryWnd, 0x394);
VALIDATE_OFFSET(CHatcheryWnd, m_field40, 0x40);
VALIDATE_OFFSET(CHatcheryWnd, m_game, 0x44);
VALIDATE_OFFSET(CHatcheryWnd, m_settings, 0x50);
VALIDATE_OFFSET(CHatcheryWnd, m_machineKey, 0x54);
VALIDATE_OFFSET(CHatcheryWnd, m_timerId, 0x58);
VALIDATE_OFFSET(CHatcheryWnd, m_tick, 0x5c);
VALIDATE_OFFSET(CHatcheryWnd, m_eggKey, 0x60);
VALIDATE_OFFSET(CHatcheryWnd, m_background, 0x64);
VALIDATE_OFFSET(CHatcheryWnd, m_backdrop, 0x84);
VALIDATE_OFFSET(CHatcheryWnd, m_sprites, 0xa4);
VALIDATE_OFFSET(CHatcheryWnd, m_gamePaused, 0xb8);
VALIDATE_OFFSET(CHatcheryWnd, m_hover, 0xbc);
VALIDATE_OFFSET(CHatcheryWnd, m_animRect, 0xc0);
VALIDATE_OFFSET(CHatcheryWnd, m_slots, 0xd0);
VALIDATE_OFFSET(CHatcheryWnd, m_slotCount, 0x350);
VALIDATE_OFFSET(CHatcheryWnd, m_order, 0x354);

// Hatchery.exe application object (CWinApp subclass, global theApp at 0x0041dab8; vtable
// 0x00416ea8). Members are in src/hatchery_app.cpp.
class CScienceKitApp : public CWinApp {
public:
    CHatcheryWnd* m_pHatcheryWnd;  // +0xc4 created by InitInstance, deleted by ExitInstance

    CScienceKitApp();
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    BOOL RegisterTool();
    virtual void WinHelp(DWORD dwData, UINT nCmd);  // Hatchery.exe 0x00402220 (not reconstructed yet)
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // Hatchery.exe 0x004084f8
    static const AFX_MSGMAP messageMap;               // 0x00416e58
};
VALIDATE_SIZE(CScienceKitApp, 0xc8);
VALIDATE_OFFSET(CScienceKitApp, m_pMainWnd, 0x20);
VALIDATE_OFFSET(CScienceKitApp, m_pHatcheryWnd, 0xc4);
extern CScienceKitApp theApp;  // 0x0041dab8

// 0x0040b010 (src/hatchery_app.cpp): finds the localised variant of dir + subDir + <lang> + name using the
// user's 3-letter language abbreviation (LOCALE_SABBREVLANGNAME); returns FALSE if none exists.
BOOL __cdecl FindLocalisedFile(LPCSTR dir, LPCSTR subDir, LPCSTR name, CString& path);
