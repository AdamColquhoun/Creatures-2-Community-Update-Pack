// SFCApp (Creatures2.exe declaration): the CWinApp of the game ("theApp", Creatures2.exe 0x00481290), which starts and
// stops the program. Members are in src/sfc_app.cpp of Creatures 2. NornVerter's own application object is
// CNornVerterApp (src/nornverter_app.h).
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class SoundManager;
class MusicManager;
class MainView;

#include "reg_key.h"

// Helpers in other files that SFCApp calls (not reconstructed as source here).
int __cdecl InitialiseTables();             // Creatures2.exe 0x0040e770 (src/cpu_info.cpp) the processor signature
BOOL __cdecl CheckDisplayMode();            // Creatures2.exe 0x00449070 (src/display_mode.cpp) the desktop is usable (asks the player otherwise)
void __cdecl ShutdownDisplay();             // Creatures2.exe 0x00449060
UINT __cdecl BackgroundThread(LPVOID param);  // Creatures2.exe 0x0045c2b0 (src/background.cpp) the thread: music / sound ticks, idle wake-ups
BOOL __cdecl StartBackgroundThread();       // Creatures2.exe 0x0045c390 AfxBeginThread(BackgroundThread)
void __cdecl EnableBackgroundUpdates();     // Creatures2.exe 0x0045c3b0 g_backgroundUpdates = TRUE
void __cdecl DisableBackgroundUpdates();    // Creatures2.exe 0x0045c3c0 g_backgroundUpdates = FALSE
bool __cdecl IsBackgroundBusy();            // Creatures2.exe 0x0045c3e0
void __cdecl InitialiseKit();               // Creatures2.exe 0x0041f8c0 (an empty function, folded with CFlatToolBar::OnNcPaint)
BOOL __cdecl FindLanguageFile(LPCSTR dir, LPCSTR name, LPCSTR ext, CString* path);  // Creatures2.exe 0x004209b0 (src/file_path.cpp)
// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" HWND __stdcall HtmlHelpA(HWND hwndCaller, LPCSTR file, UINT command, DWORD data);    // Creatures2.exe 0x0045dd7c (htmlhelp.lib)

// Global objects SFCApp creates or watches.
extern SoundManager* g_objectSounds;  // Creatures2.exe 0x00481e24
extern SoundManager* g_soundManager;  // Creatures2.exe 0x0047fdf8
extern MusicManager* g_musicManager;  // Creatures2.exe 0x00481e28
extern MainView* g_mainView;          // Creatures2.exe 0x00481e1c
// g_value481e34 is the "game paused" flag: SFCDoc::OnPause sets it and SFCDoc::OnPlay clears it. While it is set
// most creature and world menu commands are greyed out.
extern int g_value481e34;             // Creatures2.exe 0x00481e34 non-zero: the Burble menu item is disabled
extern int g_idleAverage;             // Creatures2.exe 0x00481e3c
extern int g_idleCount;               // Creatures2.exe 0x00481e40 the last positive OnIdle count
extern int g_cleanShutdown;           // Creatures2.exe 0x004738f4 1; cleared when the crash detector found an unfinished session
extern char g_links[][0x104];         // Creatures2.exe 0x0047447c "Free Stuff.url", "Product News.url", "FAQ.url", "Online Support.url"

// menu command ids handled by SFCApp
#define ID_BURBLE 0x8012
#define ID_SHOW_TIPS 0x69

// The application object. One instance, theApp. Holds the settings read at start-up and the install directories.
class SFCApp : public CWinApp {  // vtable Creatures2.exe 0x00466b6c, CRuntimeClass Creatures2.exe 0x00466a90, 0xb5c bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // Creatures2.exe 0x00456fe0
    static const CRuntimeClass classSFCApp;            // Creatures2.exe 0x00466a90 (schema 0xffff; its _GetBaseClass, Creatures2.exe 0x00457040,
                                                       // returns RUNTIME_CLASS(CWinApp))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, Creatures2.exe 0x00457050

    int m_burble;            // +0xc4  registry "Burble" (default 1)
    // developer mode chosen by the hidden "Privileges" password; 0 for ordinary players
    int m_privilege;         // +0xc8  2: "The Coconut Grove", 1: "BlueBerry4$" (registry "Privileges"), else 0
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

    SFCApp();                                          // Creatures2.exe 0x00457080
    virtual ~SFCApp();                                 // Creatures2.exe 0x00457240 (scalar deleting destructor Creatures2.exe 0x00457210)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, Creatures2.exe 0x00457070
    virtual BOOL InitInstance();                       // vtable +0x58, Creatures2.exe 0x004572e0
    virtual BOOL PreTranslateMessage(MSG* pMsg);       // vtable +0x60, Creatures2.exe 0x00457d10
    virtual BOOL OnIdle(LONG lCount);                  // vtable +0x68, Creatures2.exe 0x00457cc0
    virtual int ExitInstance();                        // vtable +0x70, Creatures2.exe 0x00457e70
    virtual void WinHelp(DWORD dwData, UINT nCmd);     // vtable +0xa0, Creatures2.exe 0x004581a0
    virtual void OnFileOpen();                         // vtable +0xa4, Creatures2.exe 0x00457f10
    virtual void OnFileNew();                          // vtable +0xa8, Creatures2.exe 0x00457f30

    // start-up and menu helpers (see sfc_app.cpp for what each does)
    void LoadWorldName();                  // Creatures2.exe 0x00457710
    CString GetWorldName();                // Creatures2.exe 0x0044caf0 a copy of m_worldName
    void WriteUninstallString();           // Creatures2.exe 0x00457860
    void SetupDirectories(BOOL write);     // Creatures2.exe 0x00457910
    void OnAppAbout();                     // Creatures2.exe 0x00457b40
    void ShowTipAtStartup();               // Creatures2.exe 0x00457d20
    void ShowTips();                       // Creatures2.exe 0x00457d90
    void OnToggleBurble();                 // Creatures2.exe 0x00457e00
    void OnUpdateBurble(CCmdUI* pCmdUI);   // Creatures2.exe 0x00457e30
    void OnShowTips();                     // Creatures2.exe 0x00457f50
    void InitSound();                      // Creatures2.exe 0x00457f60
    BOOL OpenLink(int index);              // Creatures2.exe 0x00458240 TRUE when ShellExecute failed
    void ArmCrashDetector();               // Creatures2.exe 0x004582d0
    void DisarmCrashDetector();            // Creatures2.exe 0x004582f0

    static const AFX_MSGMAP messageMap;    // Creatures2.exe 0x00466aa8
};
VALIDATE_SIZE(SFCApp, 0xb5c);
VALIDATE_OFFSET(SFCApp, m_burble, 0xc4);
VALIDATE_OFFSET(SFCApp, m_server, 0xd0);
VALIDATE_OFFSET(SFCApp, m_dirs, 0x120);
VALIDATE_OFFSET(SFCApp, m_maxNorns, 0xb48);
VALIDATE_OFFSET(SFCApp, m_worldName, 0xb58);

extern SFCApp theApp;  // Creatures2.exe 0x00481290
