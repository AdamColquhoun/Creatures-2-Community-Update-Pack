// SFCApp: the Creatures 2 application object, the MFC CWinApp of the game ("theApp", 0x00481290).
// It starts and stops the program: settings from the registry, the install directories, the OLE server
// registration, opening the world, and the sound / music / background-thread start-up and shut-down.
// Members are in src/sfc_app.cpp. Other code usually reaches it through g_app, cast to SFCApp*.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class SoundManager;
class MusicManager;
class MainView;

#include "reg_key.h"

// Helpers in other files that SFCApp calls (not reconstructed as source here).
int __cdecl InitialiseTables();             // 0x0040e770 (src/cpu_info.cpp) the processor signature
BOOL __cdecl CheckDisplayMode();            // 0x00449070 (src/display_mode.cpp) the desktop is usable (asks the player otherwise)
void __cdecl ShutdownDisplay();             // 0x00449060
UINT __cdecl BackgroundThread(LPVOID param);  // 0x0045c2b0 (src/background.cpp) the thread: music / sound ticks, idle wake-ups
BOOL __cdecl StartBackgroundThread();       // 0x0045c390 AfxBeginThread(BackgroundThread)
void __cdecl EnableBackgroundUpdates();     // 0x0045c3b0 g_backgroundUpdates = TRUE
void __cdecl DisableBackgroundUpdates();    // 0x0045c3c0 g_backgroundUpdates = FALSE
bool __cdecl IsBackgroundBusy();            // 0x0045c3e0
void __cdecl InitialiseKit();               // 0x0041f8c0 (an empty function, folded with CFlatToolBar::OnNcPaint)
BOOL __cdecl FindLanguageFile(LPCSTR dir, LPCSTR name, LPCSTR ext, CString* path);  // 0x004209b0 (src/file_path.cpp)
// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" HWND __stdcall HtmlHelpA(HWND hwndCaller, LPCSTR file, UINT command, DWORD data);    // 0x0045dd7c (htmlhelp.lib)

// Global objects SFCApp creates or watches.
extern SoundManager* g_objectSounds;  // 0x00481e24
extern SoundManager* g_soundManager;  // 0x0047fdf8
extern MusicManager* g_musicManager;  // 0x00481e28
extern MainView* g_mainView;          // 0x00481e1c
// g_value481e34 is the "game paused" flag: SFCDoc::OnPause sets it and SFCDoc::OnPlay clears it. While it is set
// most creature and world menu commands are greyed out.
extern int g_value481e34;             // 0x00481e34 non-zero: the Burble menu item is disabled
extern int g_idleAverage;             // 0x00481e3c
extern int g_idleCount;               // 0x00481e40 the last positive OnIdle count
extern int g_cleanShutdown;           // 0x004738f4 1; cleared when the crash detector found an unfinished session
extern char g_links[][0x104];         // 0x0047447c "Free Stuff.url", "Product News.url", "FAQ.url", "Online Support.url"

// menu command ids handled by SFCApp
#define ID_BURBLE 0x8012
#define ID_SHOW_TIPS 0x69

// The application object. One instance, theApp. Holds the settings read at start-up and the install directories.
class SFCApp : public CWinApp {  // vtable 0x00466b6c, CRuntimeClass 0x00466a90, 0xb5c bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x00456fe0
    static const CRuntimeClass classSFCApp;            // 0x00466a90 (schema 0xffff; its _GetBaseClass, 0x00457040,
                                                       // returns RUNTIME_CLASS(CWinApp))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00457050

    int m_burble;            // +0xc4  registry "Burble" (default 1)
    // developer mode chosen by the "Privileges" registry value; defaults to 1 (developer mode on)
    int m_privilege;         // +0xc8  2: "The Coconut Grove", 0: "Off"/"0", else 1 (default / "BlueBerry4$")
    BOOL m_metric;           // +0xcc  the user locale measures in metric (LOCALE_IMEASURE "0")
    // the OLE server that lets other programs create the world document
    COleTemplateServer m_server;  // +0xd0
    char m_dirs[10][0x104];  // +0x120 Main, Sounds, Images, Genetics, Body Data, Objects, Applet Data, Tools, History, Eggs
    int m_maxNorns;          // +0xb48 registry "MaxNorns" (default 16)
    // non-zero at start-up when the previous session did not exit cleanly
    int m_crashDetector;     // +0xb4c registry "Crash Detector"
    int m_valueb50;          // +0xb50
    HANDLE m_hMutex;         // +0xb54 "Creatures 2"
    // file name of the world being played (registry "Current World", default "World.sfc")
    CString m_worldName;     // +0xb58

    SFCApp();                                          // 0x00457080
    virtual ~SFCApp();                                 // 0x00457240 (scalar deleting destructor 0x00457210)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00457070
    virtual BOOL InitInstance();                       // vtable +0x58, 0x004572e0
    virtual BOOL PreTranslateMessage(MSG* pMsg);       // vtable +0x60, 0x00457d10
    virtual BOOL OnIdle(LONG lCount);                  // vtable +0x68, 0x00457cc0
    virtual int ExitInstance();                        // vtable +0x70, 0x00457e70
    virtual void WinHelp(DWORD dwData, UINT nCmd);     // vtable +0xa0, 0x004581a0
    virtual void OnFileOpen();                         // vtable +0xa4, 0x00457f10
    virtual void OnFileNew();                          // vtable +0xa8, 0x00457f30

    // start-up and menu helpers (see sfc_app.cpp for what each does)
    void LoadWorldName();                  // 0x00457710
    CString GetWorldName();                // 0x0044caf0 a copy of m_worldName
    void WriteUninstallString();           // 0x00457860
    void SetupDirectories(BOOL write);     // 0x00457910
    void OnAppAbout();                     // 0x00457b40
    void ShowTipAtStartup();               // 0x00457d20
    void ShowTips();                       // 0x00457d90
    void OnToggleBurble();                 // 0x00457e00
    void OnUpdateBurble(CCmdUI* pCmdUI);   // 0x00457e30
    void OnShowTips();                     // 0x00457f50
    void InitSound();                      // 0x00457f60
    BOOL OpenLink(int index);              // 0x00458240 TRUE when ShellExecute failed
    void ArmCrashDetector();               // 0x004582d0
    void DisarmCrashDetector();            // 0x004582f0

    static const AFX_MSGMAP messageMap;    // 0x00466aa8
};
VALIDATE_SIZE(SFCApp, 0xb5c);
VALIDATE_OFFSET(SFCApp, m_burble, 0xc4);
VALIDATE_OFFSET(SFCApp, m_server, 0xd0);
VALIDATE_OFFSET(SFCApp, m_dirs, 0x120);
VALIDATE_OFFSET(SFCApp, m_maxNorns, 0xb48);
VALIDATE_OFFSET(SFCApp, m_worldName, 0xb58);

extern SFCApp theApp;  // 0x00481290
