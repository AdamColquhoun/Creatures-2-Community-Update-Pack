// Launcher.exe application class: the small program run from the Creatures 2 shortcut. It shows a splash screen,
// checks for the CD-ROM, runs any pending applet installers, then starts Creatures2.exe and quits. No RTTI: the class
// name is ours. One global instance (0x0040c698, constructed by the static initializer 0x00402650). CWinApp (0xc4 bytes)
// followed by the World Switcher dialog it owns (+0xc4, 0x758 bytes): 0x81c bytes (the next global is 0x0040ceb4).
// Constructor 0x00402380 (CWinApp(NULL), CWorldSwitcherDlg(NULL) at +0xc4), destructor 0x00402400 (scalar deleting
// 0x004023e0; m_switcher's implicit destructor is inlined into it); vtable 0x00409620 overrides +0x30 GetMessageMap
// 0x00402370, +0x58 InitInstance 0x00402680 (OLE, the splash, Version.txt), +0x68 OnIdle 0x00402890 (the launch
// sequence: ConfirmDiscPresent, the "Crash Detector" check, the applets and the game, then quit) and +0x70 ExitInstance
// 0x00402880; message map 0x004095e8 (base getter 0x00402360: &CWinApp::messageMap; ID_HELP -> CWinApp::OnHelp).
#pragma once
#include "mfc_app.h"
#include "world_switcher_dlg.h"
#include "layout_check.h"

// The launcher's file names and its one-shot launch flag (.data 0x0040c11c..0x0040c12c), defined in
// src/launcher_app.cpp
extern LPCSTR g_appletsFile;  // 0x0040c120 "Applets Installed": the '|'-separated list of applet installers
extern LPCSTR g_gameFile;     // 0x0040c124 "Creatures2.exe"
extern BOOL g_launchPending;  // 0x0040c12c TRUE until the first OnIdle runs the launch sequence

class CLauncherApp : public CWinApp {  // vtable 0x00409620; 0x81c bytes
public:
    // ORIGINAL QUIRK: constructed and destroyed, but nothing in Launcher.exe ever shows this dialog
    CWorldSwitcherDlg m_switcher;  // +0xc4

    CLauncherApp();                // 0x00402380
    virtual ~CLauncherApp();       // 0x00402400 (scalar deleting destructor 0x004023e0)

    virtual BOOL InitInstance();       // vtable +0x58 0x00402680
    virtual BOOL OnIdle(LONG lCount);  // vtable +0x68 0x00402890
    virtual int ExitInstance();        // vtable +0x70 0x00402880

    bool RunApplets();             // 0x00402a00: runs the installers listed in g_appletsFile, true when all finished
    BOOL StartGame();              // 0x00402b90: starts the game and connects to its "SFC2.OLE" automation server
    BOOL RunAndWait(LPCSTR path);  // 0x00402c50: starts a program, TRUE when it ends within 5 seconds
    BOOL IsGameRunning();          // 0x00402cf0: the game's "Creatures 2" mutex exists

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00402360
    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00402370
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x004095f0
    static const AFX_MSGMAP messageMap;                       // 0x004095e8
};
VALIDATE_SIZE(CLauncherApp, 0x81c);
VALIDATE_OFFSET(CLauncherApp, m_switcher, 0xc4);
