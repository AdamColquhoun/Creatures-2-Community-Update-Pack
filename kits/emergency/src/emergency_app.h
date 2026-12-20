// Emergency.exe application class. No RTTI, so the name is ours. One global instance, theApp (0x00405390, constructed
// by the static initializer 0x00401d20 -> 0x00401d30, destroyed through atexit 0x00401d50). It holds the game's
// registry key and checks whether the game is running. Layout: CWinApp (0xc4 bytes), the registry helper at +0xc4 and
// the game mutex handle at +0xcc: 0xd0 bytes (the empty-string literal 0x00405460 follows it). vtable 0x00404160
// overrides +0x30 GetMessageMap 0x00401c40, +0x58 InitInstance 0x00401d60 and +0x70 ExitInstance 0x00401f10; message
// map 0x00404128 (base getter 0x00401c30: &CWinApp::messageMap; ID_HELP -> CWinApp::OnHelp). Scalar deleting
// destructor 0x00401cb0 (compiler-generated).
#pragma once
#include "mfc_app.h"
#include "registry.h"
#include "layout_check.h"

// The game directories GetDirectory reads (registry value names, table 0x00405088)
enum GameDirectory {
    DIRECTORY_MAIN, DIRECTORY_SOUNDS, DIRECTORY_IMAGES, DIRECTORY_GENETICS, DIRECTORY_BODY_DATA, DIRECTORY_OBJECTS,
    DIRECTORY_APPLET_DATA, DIRECTORY_TOOLS, DIRECTORY_HISTORY, DIRECTORY_EGGS, DIRECTORY_COUNT
};

// The application: owns the registry helper and runs the main dialog.
class CEmergencyApp : public CWinApp {  // vtable 0x00404160; 0xd0 bytes
public:
    CRegistry m_registry;  // +0xc4 HKLM / HKCU "Software\CyberLife Technology\Creatures 2\1.0"
    HANDLE m_gameMutex;    // +0xcc written by IsGameRunning only

    CEmergencyApp();                // 0x00401c50
    virtual ~CEmergencyApp();       // 0x00401cd0 (scalar deleting destructor 0x00401cb0)

    virtual BOOL InitInstance();    // vtable +0x58 0x00401d60
    virtual int ExitInstance();     // vtable +0x70 0x00401f10

    const char* GetDirectory(int directory);  // 0x00401ee0: a GameDirectory's path, in a static buffer
    BOOL IsGameRunning();                     // 0x00401f20: the game's "Creatures 2" mutex exists

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00401c30
    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00401c40
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00404130
    static const AFX_MSGMAP messageMap;                       // 0x00404128
};
VALIDATE_SIZE(CEmergencyApp, 0xd0);
VALIDATE_OFFSET(CEmergencyApp, m_registry, 0xc4);
VALIDATE_OFFSET(CEmergencyApp, m_gameMutex, 0xcc);

extern CEmergencyApp theApp;  // 0x00405390
