// Emergency.exe's main dialog (IDD 0x66). No RTTI, so the name follows the AppWizard's C<Project>Dlg pattern. Three
// buttons: restore the previous world from the game's Backup directory (IDC 1001, +0x94), start the Launcher (IDC 133,
// +0xd4) and create a new world from Eden.sfc (IDC 1002, +0x114); a 100 ms timer enables the two world buttons and the
// launch button only while the game is not running. The system menu carries the About box (IDM_ABOUTBOX).
// vtable 0x004043c8 (CDialog's 54 slots): +0x30 GetMessageMap 0x00402230, +0x8c DoDataExchange 0x004021d0, +0xc4
// OnInitDialog 0x00402240; no new virtual functions. Message map 0x00404228 (entries 0x00404230; base getter
// 0x00402220, folded with CBitmapDialog::GetMessageMap): WM_SYSCOMMAND -> OnSysCommand 0x00402350, WM_PAINT -> OnPaint
// 0x00402410, WM_QUERYDRAGICON -> OnQueryDragIcon 0x00402510, BN_CLICKED 1001 -> OnRestoreWorld 0x00402520, BN_CLICKED
// 1002 -> OnNewWorld 0x004026d0, BN_CLICKED 133 -> OnLaunch 0x00402870, WM_TIMER -> OnTimer 0x00402920.
// The buttons are plain MFC CButtons (vtable 0x004044a0 is MFC42's CButton vftable, copied into the image: the inline
// CButton() is CWnd::CWnd plus that vptr store, 0x00402120; its only local function is the scalar deleting destructor
// 0x00402970).
// Compiler-generated: the destructor 0x00401e50 is implicit (the three buttons, then CBitmapDialog's members and
// CDialog, no vptr store; CEmergencyApp::InitInstance inlines it for its stack dialog); 0x004021b0 is its scalar
// deleting destructor.
#pragma once
#include "bitmap_dialog.h"
#include "layout_check.h"

// resource.h
static const UINT IDD_EMERGENCY_DIALOG = 0x66;
static const UINT IDR_MAINFRAME = 128;           // the application icon
static const UINT IDM_ABOUTBOX = 0x0010;         // the system-menu command (AppWizard)
static const UINT IDS_ABOUTBOX = 0x65;           // "&About Emergency..."
static const UINT IDP_NEW_WORLD_FAILED = 0x67;   // "Could not create new world."
static const UINT IDP_CONFIRM_NEW_WORLD = 0x68;  // "This action will destroy your existing Creatures 2 world. ..."
static const UINT IDP_CONFIRM_RESTORE = 0x69;    // "This action will destroy your existing ... Continue restoring ...?"
static const UINT IDP_RESTORE_FAILED = 0x6a;     // "Could not restore previous world."
static const UINT IDP_NEW_WORLD_CREATED = 0x81;  // "New world successfully created."
static const UINT IDP_WORLD_RESTORED = 0x83;     // "Previous world successfully restored."
static const UINT IDP_EXIT_GAME = 0x85;          // "Please exit Creatures 2 to proceed. ..."
static const int IDC_RESTORE_WORLD = 1001;
static const int IDC_NEW_WORLD = 1002;
static const int IDC_LAUNCH = 133;

// The Emergency kit's main window: restore / new-world / launch buttons over the game's wallpaper.
class CEmergencyDlg : public CBitmapDialog {  // vtable 0x004043c8; 0x158 bytes
public:
    enum { IDD = IDD_EMERGENCY_DIALOG };
    CButton m_restoreButton;   // +0x94  IDC_RESTORE_WORLD
    CButton m_launchButton;    // +0xd4  IDC_LAUNCH
    CButton m_newWorldButton;  // +0x114 IDC_NEW_WORLD
    HICON m_hIcon;             // +0x154 IDR_MAINFRAME

    CEmergencyDlg(CWnd* pParent = NULL);  // 0x004020a0

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x004021d0
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x00402240
    void OnSysCommand(UINT nID, LPARAM lParam);       // 0x00402350 (WM_SYSCOMMAND)
    void OnPaint();                                   // 0x00402410 (WM_PAINT)
    HCURSOR OnQueryDragIcon();                        // 0x00402510 (WM_QUERYDRAGICON)
    void OnRestoreWorld();                            // 0x00402520 (BN_CLICKED IDC_RESTORE_WORLD)
    void OnNewWorld();                                // 0x004026d0 (BN_CLICKED IDC_NEW_WORLD)
    void OnLaunch();                                  // 0x00402870 (BN_CLICKED IDC_LAUNCH)
    void OnTimer(UINT nIDEvent);                      // 0x00402920 (WM_TIMER)

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // folded into 0x00402220 (CBitmapDialog::GetMessageMap)
    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00402230
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00404230
    static const AFX_MSGMAP messageMap;                       // 0x00404228
};
VALIDATE_SIZE(CEmergencyDlg, 0x158);
VALIDATE_OFFSET(CEmergencyDlg, m_restoreButton, 0x94);
VALIDATE_OFFSET(CEmergencyDlg, m_launchButton, 0xd4);
VALIDATE_OFFSET(CEmergencyDlg, m_newWorldButton, 0x114);
VALIDATE_OFFSET(CEmergencyDlg, m_hIcon, 0x154);
