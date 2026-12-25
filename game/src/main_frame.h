// Creatures2.exe main frame window: the game's top-level window, around the world view. It owns the menu bar, the
// four toolbars (standard, pointer, speech and kits), the status bar along the bottom (date, weather, events and the
// selected creature's health), and the list of kits that can be opened from the kits toolbar. It also drives the
// world's clock: each WM_TIMER ticks the document.
// It is the CFrameWnd of the game (g_mainFrame, 0x00481e08) with its kit slots (the OLE automation applets on the
// kits toolbar), the event status bar, the four toolbars and the menu. Members are in src/main_frame.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "event_status_bar.h"
#include "flat_tool_bar.h"
#include "better_tool_bar.h"
#include "kit_dispatch.h"

// One kit (an OLE automation applet: Owner's Kit, Health Kit, ...) as the kits toolbar shows it. Filled by the kit
// module (0x0045b8c0); open while m_driver holds its IDispatch.
struct KitSlot {  // 0xb8 bytes, 20 of them in CMainFrame
    char m_name[0x20];         // +0x00 matched by CMainFrame::SetKitFlag
    char m_text20[0x20];       // +0x20
    char m_description[0x64];  // +0x40 the status bar prompt (CMainFrame::GetMessageString)
    BYTE m_valuea4;            // +0xa4
    char m_requirements[8];    // +0xa5 decimal flags (atoi): CMainFrame::CanOpenKit
    BYTE m_flag;               // +0xad CMainFrame::SetKitFlag
    BYTE m_padae[2];
    CKitDispatch m_driver;     // +0xb0 m_lpDispatch non-NULL: the kit is open
    KitSlot();                 // 0x0045b550 (src/kit_slot.cpp) the texts empty, m_requirements 8 x '\b', m_driver.m_bAutoRelease TRUE
                               // (destructor compiler generated, 0x0042d9e0: m_driver.ReleaseDispatch)
    // Compiler generated in the original, inlined (LoadKits 0x0045ba3a): member by member, the arrays byte by byte,
    // m_driver through COleDispatchDriver::operator=; the padding at +0xae is not copied. An implicit copy here is one
    // memcpy that copies it too, and LoadKits' uninitialised local passed its junk on (session 92, C2_STACKFILL=cc).
    KitSlot& operator=(const KitSlot& other)
    {
        memcpy(m_name, other.m_name, sizeof m_name);
        memcpy(m_text20, other.m_text20, sizeof m_text20);
        memcpy(m_description, other.m_description, sizeof m_description);
        m_valuea4 = other.m_valuea4;
        memcpy(m_requirements, other.m_requirements, sizeof m_requirements);
        m_flag = other.m_flag;
        m_driver = other.m_driver;
        return *this;
    }
};

// the kit module (src/kits.cpp in part)
void __cdecl LoadKits();             // 0x0045b8c0 reads the kit list, fills m_kits and the kits toolbar's buttons
BOOL __cdecl CloseKit(int kit);      // 0x0045c230 the kit's IDispatch released (m_openKits - 1): TRUE
bool __cdecl IsBackgroundPaused();   // 0x0045c3d0 g_backgroundUpdates (0x004750b4): background updates are on (src/background.cpp)

class CMainFrame;
extern CFlatToolBar* g_mainToolBar;  // 0x00481e0c toolbar 0xe3
extern CFlatToolBar* g_kitToolBar;   // 0x00481e14 toolbar 0xe6 (the kits)
extern CFlatToolBar* g_pointerToolBar;  // 0x00481e18 toolbar 0xe4 (the pointer toolbar)
extern int g_firstActivation;        // 0x00471e5c 1: ActivateFrame restores the saved placement (once)
extern int g_restoreShowCmd;         // 0x00471e60 3 (SW_SHOWMAXIMIZED) at first: OnFullScreen's ActivateFrame argument

#define ID_KIT_FIRST 0x806f
#define ID_KIT_LAST 0x8082
#define ID_FIRST_CREATURE 0x80a6

// The game's main window.
class CMainFrame : public CFrameWnd {  // vtable 0x00464544, CRuntimeClass 0x004641a8, 0x1358 bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x0042d830
    static const CRuntimeClass classCMainFrame;        // 0x004641a8 (schema 0xffff; its _GetBaseClass, 0x0042d890,
                                                       // returns RUNTIME_CLASS(CFrameWnd))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0042d8a0

    int m_kitCount;                // +0xc0 the kits m_kits holds
    KitSlot m_kits[20];            // +0xc4
    int m_openKits;                // +0xf24 the kits open now
    int m_inMenu;                  // +0xf28 between WM_ENTERMENULOOP and WM_EXITMENULOOP
    CEventStatusBar m_statusBar;   // +0xf2c
    CFlatToolBar m_mainBar;        // +0xfec toolbar 0xe3, the standard toolbar (0x80a1 shows / hides it)
    CBetterToolBar m_speechBar;    // +0x10b4 toolbar 0xe5, the favourites / speech toolbar (0x80a3)
    CFlatToolBar m_kitBar;         // +0x11b8 toolbar 0xe6 (0x80a5)
    CFlatToolBar m_pointerBar;        // +0x1280 toolbar 0xe4, the pointer toolbar (0x80a2)
    BOOL m_fullScreen;             // +0x1348
    CMenu m_menu;                  // +0x134c menu 0x80
    BYTE m_idle;                   // +0x1354 cleared by Wake (the world is ticked again by the next WM_TIMER)

    CMainFrame();                                      // 0x0042d8d0 g_mainFrame = this
    virtual ~CMainFrame();                             // 0x0042d9f0 (scalar deleting destructor 0x0042d9c0)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0042d8c0
    virtual void GetMessageString(UINT nID, CString& rMessage) const;  // vtable +0xcc, 0x0042e210
    virtual void ActivateFrame(int nCmdShow = -1);     // vtable +0xd4, 0x0042e6b0

    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0042dad0 WM_CREATE
    void SetKitFlag(const char* name, BYTE flag);      // 0x0042e250 m_flag of the kit called name
    void OnKit(UINT nID);                              // 0x0042e2d0 ON_COMMAND_RANGE(ID_KIT_FIRST, ID_KIT_LAST)
    void CloseAllKits();                               // 0x0042e330
    void OnUpdateKit(CCmdUI* pCmdUI);                  // 0x0042e350 ON_UPDATE_COMMAND_UI_RANGE
    BOOL CanOpenKit(int kit);                          // 0x0042e3a0
    BOOL OnQueryNewPalette();                          // 0x0042e500
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0042e510
    void OnClose();                                    // 0x0042e540
    void OnTimer(UINT nIDEvent);                       // 0x0042e630
    void OnTick();                                     // 0x0042e660 WM_USER: the doc ticked
    void Wake();                                       // 0x0042e680 m_idle cleared, a WM_TIMER posted
    void OnTeachWords();                         // 0x0042e6a0 0x8009 "Instantly teach your pet words": the macro target learns every word
    // ON_UPDATE_COMMAND_UI(0x8009): folded with SFCDoc's handler at 0x0044fa60 (enabled with a macro target and
    // g_value481e34 0)
    void OnUpdateTeachWords(CCmdUI* pCmdUI);
    BOOL UpdateCreatureMenu();                         // 0x0042e870 the Norns menu rebuilt (works on AfxGetApp()->m_pMainWnd)
    void UpdateTitle();                                // 0x0042eef0 "Creatures 2 - <the macro target's name>"
    void LocaliseMenus();                              // 0x0042efb0 the _IDS_..._MENU_ placeholders replaced
    void DockControlBarLeftOf(CToolBar* bar, CToolBar* leftOf);  // 0x0042f190
    void OnViewMainBar();                              // 0x0042f230 0x80a1
    void OnUpdateViewMainBar(CCmdUI* pCmdUI);          // 0x0042f260
    void OnViewPointerBar();                              // 0x0042f290 0x80a2
    void OnUpdateViewPointerBar(CCmdUI* pCmdUI);          // 0x0042f2c0
    void OnViewSpeechBar();                            // 0x0042f2f0 0x80a3
    void OnUpdateViewSpeechBar(CCmdUI* pCmdUI);        // 0x0042f320
    void OnViewKitBar();                               // 0x0042f350 0x80a5
    void OnUpdateViewKitBar(CCmdUI* pCmdUI);           // 0x0042f380
    void OnToolbarLabels();                            // 0x0042f3b0 0x80c0
    void OnUpdateToolbarLabels(CCmdUI* pCmdUI);        // 0x0042f460
    void OnFullScreen();                               // 0x0042f4b0 0x80dc (0x0042f480 is a jump to it)
    void OnUpdateFullScreen(CCmdUI* pCmdUI);           // 0x0042f490
    BOOL OnToolTipText(UINT id, NMHDR* pNMHDR, LRESULT* pResult);  // 0x0042f5f0 TTN_NEEDTEXT over the view: its tip
    void OnSize(UINT nType, int cx, int cy);           // 0x0042f670 minimised: the sound managers paused
    void OnLinkFaq();                                  // 0x0042f6d0 0x80f3 OpenLink(2)
    void OnLinkFreeStuff();                            // 0x0042f6e0 0x80f1 OpenLink(0)
    void OnLinkHomePage();                              // 0x0042f6f0 0x8109 / 0x8040 OpenLink(4)
    void OnLinkOnlineSupport();                        // 0x0042f700 0x80f4 OpenLink(3)
    void OnLinkProductNews();                          // 0x0042f710 0x80f2 OpenLink(1)
    void OnLinkLifeKit1Help();                         // official 1.0.38: 0x811a OpenLink(5)
    void OnUpdateLinkLifeKit1Help(CCmdUI* pCmdUI);     // official 1.0.38: 0x811a enabled when Current World key exists
    void OnEnterMenuLoop(BOOL bIsTrackPopupMenu);      // 0x0042f720
    void OnExitMenuLoop(BOOL bIsTrackPopupMenu);       // 0x0042f730

    static const AFX_MSGMAP messageMap;                // 0x004641c0
};
VALIDATE_SIZE(KitSlot, 0xb8);
VALIDATE_OFFSET(KitSlot, m_description, 0x40);
VALIDATE_OFFSET(KitSlot, m_requirements, 0xa5);
VALIDATE_OFFSET(KitSlot, m_flag, 0xad);
VALIDATE_OFFSET(KitSlot, m_driver, 0xb0);
VALIDATE_SIZE(CMainFrame, 0x1358);
VALIDATE_OFFSET(CMainFrame, m_kitCount, 0xc0);
VALIDATE_OFFSET(CMainFrame, m_openKits, 0xf24);
VALIDATE_OFFSET(CMainFrame, m_statusBar, 0xf2c);
VALIDATE_OFFSET(CMainFrame, m_mainBar, 0xfec);
VALIDATE_OFFSET(CMainFrame, m_speechBar, 0x10b4);
VALIDATE_OFFSET(CMainFrame, m_kitBar, 0x11b8);
VALIDATE_OFFSET(CMainFrame, m_pointerBar, 0x1280);
VALIDATE_OFFSET(CMainFrame, m_fullScreen, 0x1348);
VALIDATE_OFFSET(CMainFrame, m_menu, 0x134c);
VALIDATE_OFFSET(CMainFrame, m_idle, 0x1354);
