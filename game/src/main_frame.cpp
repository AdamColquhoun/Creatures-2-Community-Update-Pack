// Creatures2.exe main frame window: builds the menu, toolbars and status bar, saves and restores the window's
// placement, rebuilds the creature menu, opens and closes kits, switches full screen and forwards palette, timer
// and tooltip messages to the world view and document. Class declaration: src/main_frame.h.
// IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd) and its message map expanded (MFC 4.2, _AFXDLL). Compiler-generated, not
// reconstructed as source: 0x0042d9c0 scalar deleting destructor, 0x0042d9e0 KitSlot's destructor, 0x0042f740 /
// 0x0042f760 the inline CMenu destructor's out-of-line copies, 0x0042f480 a jump to OnFullScreen.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <commctrl.h>
#include "main_frame.h"
#include "sfc_app.h"
#include "creature.h"
#include "object.h"
#include "macro.h"
#include "registry.h"
#include "reg_key.h"
#include "file_path.h"
#include "pointer_tool.h"
#include "sound_manager.h"
#include "status_pane.h"
#include "word_list.h"

// RE_CLASS(CMainFrame)
// RE_HOOK(CreateObject, 0x0042d830)
// RE_HOOK(GetRuntimeClass, 0x0042d8a0)
// RE_HOOK(GetMessageMap, 0x0042d8c0)
// RE_HOOK(CMainFrame, 0x0042d8d0)
// RE_HOOK(~CMainFrame, 0x0042d9f0)
// RE_HOOK(OnCreate, 0x0042dad0)
// RE_HOOK(GetMessageString, 0x0042e210)
// RE_HOOK(SetKitFlag, 0x0042e250)
// RE_HOOK(OnKit, 0x0042e2d0)
// RE_HOOK(CloseAllKits, 0x0042e330)
// RE_HOOK(OnUpdateKit, 0x0042e350)
// RE_HOOK(CanOpenKit, 0x0042e3a0)
// RE_HOOK(OnQueryNewPalette, 0x0042e500)
// RE_HOOK(OnPaletteChanged, 0x0042e510)
// RE_HOOK(OnClose, 0x0042e540)
// RE_HOOK(OnTimer, 0x0042e630)
// RE_HOOK(OnTick, 0x0042e660)
// RE_HOOK(Wake, 0x0042e680)
// RE_HOOK(OnTeachWords, 0x0042e6a0)
// RE_HOOK(ActivateFrame, 0x0042e6b0)
// RE_HOOK(UpdateCreatureMenu, 0x0042e870)
// RE_HOOK(UpdateTitle, 0x0042eef0)
// RE_HOOK(LocaliseMenus, 0x0042efb0)
// RE_HOOK(DockControlBarLeftOf, 0x0042f190)
// RE_HOOK(OnViewMainBar, 0x0042f230)
// RE_HOOK(OnUpdateViewMainBar, 0x0042f260)
// RE_HOOK(OnViewPointerBar, 0x0042f290)
// RE_HOOK(OnUpdateViewPointerBar, 0x0042f2c0)
// RE_HOOK(OnViewSpeechBar, 0x0042f2f0)
// RE_HOOK(OnUpdateViewSpeechBar, 0x0042f320)
// RE_HOOK(OnViewKitBar, 0x0042f350)
// RE_HOOK(OnUpdateViewKitBar, 0x0042f380)
// RE_HOOK(OnToolbarLabels, 0x0042f3b0)
// RE_HOOK(OnUpdateToolbarLabels, 0x0042f460)
// RE_HOOK(OnFullScreen, 0x0042f4b0)
// RE_HOOK(OnUpdateFullScreen, 0x0042f490)
// RE_HOOK(OnToolTipText, 0x0042f5f0)
// RE_HOOK(OnSize, 0x0042f670)
// RE_HOOK(OnLinkFaq, 0x0042f6d0)
// RE_HOOK(OnLinkFreeStuff, 0x0042f6e0)
// RE_HOOK(OnLinkHomePage, 0x0042f6f0)
// RE_HOOK(OnLinkOnlineSupport, 0x0042f700)
// RE_HOOK(OnLinkProductNews, 0x0042f710)
// RE_HOOK(OnEnterMenuLoop, 0x0042f720)
// RE_HOOK(OnExitMenuLoop, 0x0042f730)

static CRuntimeClass* __stdcall CMainFrame_GetBaseClass()  // 0x0042d890
{
    return RUNTIME_CLASS(CFrameWnd);
}

const CRuntimeClass CMainFrame::classCMainFrame = {
    "CMainFrame", sizeof(CMainFrame), 0xFFFF, &CMainFrame::CreateObject, &CMainFrame_GetBaseClass, NULL};

static const AFX_MSGMAP* __stdcall CMainFrame_GetBaseMessageMap()  // 0x0042d8b0
{
    return &CFrameWnd::messageMap;
}

// The message map: which window message or menu command calls which member.
// 0x004641c8
static const AFX_MSGMAP_ENTRY CMainFrame_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 0x09, (AFX_PMSG)(int (CWnd::*)(LPCREATESTRUCT))(int (CMainFrame::*)(LPCREATESTRUCT))&CMainFrame::OnCreate},
    {WM_QUERYNEWPALETTE, 0, 0, 0, 0x23, (AFX_PMSG)(BOOL (CWnd::*)())(BOOL (CMainFrame::*)())&CMainFrame::OnQueryNewPalette},
    {WM_PALETTECHANGED, 0, 0, 0, 0x17, (AFX_PMSG)(void (CWnd::*)(CWnd*))(void (CMainFrame::*)(CWnd*))&CMainFrame::OnPaletteChanged},
    {WM_CLOSE, 0, 0, 0, 0x0c, (AFX_PMSG)(void (CWnd::*)())(void (CMainFrame::*)())&CMainFrame::OnClose},
    {WM_COMMAND, 0, 0x8009, 0x8009, 0x0c, (AFX_PMSG)&CMainFrame::OnTeachWords},
    {WM_COMMAND, 0, 0x80a1, 0x80a1, 0x0c, (AFX_PMSG)&CMainFrame::OnViewMainBar},
    {WM_COMMAND, 0, 0x80a2, 0x80a2, 0x0c, (AFX_PMSG)&CMainFrame::OnViewPointerBar},
    {WM_COMMAND, 0, 0x80a3, 0x80a3, 0x0c, (AFX_PMSG)&CMainFrame::OnViewSpeechBar},
    {WM_COMMAND, 0, 0x80a5, 0x80a5, 0x0c, (AFX_PMSG)&CMainFrame::OnViewKitBar},
    {WM_COMMAND, (UINT)-1, 0x80a1, 0x80a1, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateViewMainBar},
    {WM_COMMAND, (UINT)-1, 0x80a2, 0x80a2, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateViewPointerBar},
    {WM_COMMAND, (UINT)-1, 0x80a3, 0x80a3, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateViewSpeechBar},
    {WM_COMMAND, (UINT)-1, 0x80a5, 0x80a5, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateViewKitBar},
    {WM_COMMAND, 0, 0x80c0, 0x80c0, 0x0c, (AFX_PMSG)&CMainFrame::OnToolbarLabels},
    {WM_COMMAND, (UINT)-1, 0x80c0, 0x80c0, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateToolbarLabels},
    {WM_COMMAND, 0, 0x80dc, 0x80dc, 0x0c, (AFX_PMSG)&CMainFrame::OnFullScreen},
    {WM_COMMAND, (UINT)-1, 0x80dc, 0x80dc, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateFullScreen},
    {WM_SIZE, 0, 0, 0, 0x11, (AFX_PMSG)(void (CWnd::*)(UINT, int, int))(void (CMainFrame::*)(UINT, int, int))&CMainFrame::OnSize},
    {WM_COMMAND, (UINT)-1, 0x8009, 0x8009, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateTeachWords},
    {WM_COMMAND, 0, 0x80f3, 0x80f3, 0x0c, (AFX_PMSG)&CMainFrame::OnLinkFaq},
    {WM_COMMAND, 0, 0x80f1, 0x80f1, 0x0c, (AFX_PMSG)&CMainFrame::OnLinkFreeStuff},
    {WM_COMMAND, 0, 0x8109, 0x8109, 0x0c, (AFX_PMSG)&CMainFrame::OnLinkHomePage},
    {WM_COMMAND, 0, 0x80f4, 0x80f4, 0x0c, (AFX_PMSG)&CMainFrame::OnLinkOnlineSupport},
    {WM_COMMAND, 0, 0x80f2, 0x80f2, 0x0c, (AFX_PMSG)&CMainFrame::OnLinkProductNews},
    {WM_COMMAND, 0, 0x8040, 0x8040, 0x0c, (AFX_PMSG)&CMainFrame::OnLinkHomePage},
    {WM_COMMAND, 0, 0x811a, 0x811a, 0x0c, (AFX_PMSG)&CMainFrame::OnLinkLifeKit1Help},
    {WM_COMMAND, (UINT)-1, 0x811a, 0x811a, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateLinkLifeKit1Help},
    {WM_COMMAND, 0, 0xe143, 0xe143, 0x0c, (AFX_PMSG)&CWnd::OnHelpFinder},  // ID_HELP_FINDER .. ID_DEFAULT_HELP: CWnd::OnHelpFinder
    {WM_COMMAND, 0, 0xe146, 0xe146, 0x0c, (AFX_PMSG)&CWnd::OnHelpFinder},
    {WM_COMMAND, 0, 0xe145, 0xe145, 0x0c, (AFX_PMSG)&CWnd::OnHelpFinder},
    {WM_COMMAND, 0, 0xe147, 0xe147, 0x0c, (AFX_PMSG)&CWnd::OnHelpFinder},
    {WM_COMMAND, 0, ID_KIT_FIRST, ID_KIT_LAST, 0x0d, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CMainFrame::OnKit},
    {WM_COMMAND, (UINT)-1, ID_KIT_FIRST, ID_KIT_LAST, 0x2c, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateKit},
    {WM_NOTIFY, 0xfdf8 /* TTN_NEEDTEXT */, 0, 0xffff, 0x29,
     (AFX_PMSG)(BOOL (CCmdTarget::*)(UINT, NMHDR*, LRESULT*))&CMainFrame::OnToolTipText},
    {WM_TIMER, 0, 0, 0, 0x0d, (AFX_PMSG)(void (CWnd::*)(UINT))(void (CMainFrame::*)(UINT))&CMainFrame::OnTimer},
    {WM_USER, 0, 0, 0, 0x0a, (AFX_PMSG)(void (CWnd::*)())(void (CMainFrame::*)())&CMainFrame::OnTick},
    {WM_ENTERMENULOOP, 0, 0, 0, 0x0d, (AFX_PMSG)(void (CWnd::*)(BOOL))(void (CMainFrame::*)(BOOL))&CMainFrame::OnEnterMenuLoop},
    {WM_EXITMENULOOP, 0, 0, 0, 0x0d, (AFX_PMSG)(void (CWnd::*)(BOOL))(void (CMainFrame::*)(BOOL))&CMainFrame::OnExitMenuLoop},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CMainFrame::messageMap = {&CMainFrame_GetBaseMessageMap, CMainFrame_messageEntries};

static const UINT IDR_MAINFRAME = 0x80;                    // the menu
static const UINT IDR_MAINBAR = 0xe3, IDR_POINTERBAR = 0xe4, IDR_SPEECHBAR = 0xe5, IDR_KITBAR = 0xe6;  // bars and bitmaps
static const UINT IDS_MAINBAR_TEXTS = 0x7b, IDS_POINTERBAR_TEXTS = 0x7c, IDS_SPEECHBAR_TEXTS = 0x7e;  // button labels
static const DWORD TOOLBAR_STYLE = WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
static const UINT AFX_IDW_STATUS_BAR = 0xe801;            // MFC's status bar child id
static const DWORD STATUSBAR_STYLE = WS_CHILD | WS_VISIBLE | CBRS_ALIGN_BOTTOM | 0x0200 /* CBRS_BORDER_TOP */;
static const UINT ID_INDICATOR_DATE = 0x80cc, ID_INDICATOR_WEATHER = 0x80cf, ID_INDICATOR_HEALTH = 0xef1a;  // status panes
static const UINT IDS_NORNS_MENU = 0xef29, IDS_CAMERA_MENU = 0xef27, IDS_TOOLS_MENU = 0xef28;  // menu titles
static const UINT IDS_NO_CREATURES = 0x80d3, ID_NO_CREATURES = 0x8023;  // the Creatures menu's placeholder item
static const UINT IDS_MALE = 0x8090, IDS_FEMALE = 0x8091, IDS_DEAD = 0x8092;  // creature menu suffixes
static const UINT IDS_GENUS_NAMES = 0xef07;                // word list of the genus names
static const UINT LAST_CREATURE_ITEM = 0x80bb;             // creature menu ids end here

// CanOpenKit: the decimal requirement flags of a kit (KitSlot::m_requirements)
static const UINT KIT_REQ_ROOM_FOR_A_THIRD = 0x01;   // at most two thirds of MaxNorns creatures
static const UINT KIT_REQ_NOT_OVER_MAX = 0x02;       // at most MaxNorns creatures
static const UINT KIT_REQ_NO_481E34 = 0x04;          // g_value481e34 clear
static const UINT KIT_REQ_TARGET = 0x08;             // a creature selected
static const UINT KIT_REQ_TARGET_44E4_CLEAR = 0x10;  // the selected creature's m_value44e4 clear
static const UINT KIT_REQ_ANY_CREATURE = 0x20;       // at least one creature
static const UINT KIT_REQ_CREATURE_44E4_CLEAR = 0x40;  // some creature's m_value44e4 clear
static const UINT KIT_REQ_TOOL_STATE = 0x80;         // the document's tool state for the kit

// Creates the frame for MFC's document template (part of DECLARE_DYNCREATE).
// 0x0042d830
CObject* __stdcall CMainFrame::CreateObject()
{
    return new CMainFrame;
}

// Returns the class record.
// 0x0042d8a0
CRuntimeClass* CMainFrame::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CMainFrame::classCMainFrame;
}

// Returns the message map above.
// 0x0042d8c0
const AFX_MSGMAP* CMainFrame::GetMessageMap() const
{
    return &CMainFrame::messageMap;
}

// Makes this the game's one main frame (g_mainFrame); no kits loaded or open, not full screen.
// 0x0042d8d0
CMainFrame::CMainFrame()
{
    g_mainFrame = (MainFrame*)this;
    m_kitCount = 0;
    m_openKits = 0;
    m_fullScreen = FALSE;
    m_inMenu = 0;
    m_idle = 1;
}

// Nothing to do by hand; the members' destructors run.
// 0x0042d9f0
CMainFrame::~CMainFrame()
{
}

// WM_CREATE: loads and translates the menu, creates and docks the four toolbars (loading the kit list for the kits
// toolbar), creates the status bar with its date, weather and health panes, removes the developer menus for
// ordinary players and restores the toolbars' saved layout. Returns -1 (window creation fails) if a bar cannot be
// made.
// 0x0042dad0
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CFrameWnd::OnCreate(lpCreateStruct) == -1) {
        return -1;
    }
    EnableDocking(CBRS_ALIGN_ANY);
    m_menu.LoadMenu(IDR_MAINFRAME);
    ::SetMenu(m_hWnd, m_menu.GetSafeHmenu());
    LocaliseMenus();

    SIZE imageSize;
    imageSize.cx = 22;  // the toolbar pictures are 22 x 21 pixels
    imageSize.cy = 21;
    if (!m_mainBar.Create(this, TOOLBAR_STYLE, IDR_MAINBAR) ||
        !m_mainBar.LoadToolBar(IDR_MAINBAR, IDS_MAINBAR_TEXTS, imageSize)) {
        return -1;
    }
    g_mainToolBar = &m_mainBar;
    m_mainBar.EnableDocking(CBRS_ALIGN_ANY);
    DockControlBar(&m_mainBar, 0, NULL);

    if (!m_pointerBar.Create(this, TOOLBAR_STYLE, IDR_POINTERBAR) ||
        !m_pointerBar.LoadToolBar(IDR_POINTERBAR, IDS_POINTERBAR_TEXTS, imageSize)) {
        return -1;
    }
    g_pointerToolBar = &m_pointerBar;
    m_pointerBar.EnableDocking(CBRS_ALIGN_ANY);
    DockControlBarLeftOf(&m_pointerBar, &m_mainBar);

    if (!m_speechBar.Create(this, IDR_SPEECHBAR, TOOLBAR_STYLE, IDR_SPEECHBAR) ||
        !m_speechBar.LoadBitmap(MAKEINTRESOURCE(IDR_SPEECHBAR))) {
        return -1;
    }
    g_speechBar = (unsigned char*)&m_speechBar;
    // the speech toolbar: a label and a drop-down list, a button, a gap, then a second label and list and a button
    m_speechBar.SetButtonInfo(0, 0x77, TBBS_LABEL, 0x77);
    m_speechBar.SetButtonInfo(1, 0xe803, TBBS_COMBOBOX, 0x96);
    m_speechBar.SetButtonInfo(2, 0xe802, TBBS_BUTTON, 0);
    m_speechBar.SetButtonInfo(3, 0, TBBS_SEPARATOR, 8);
    m_speechBar.SetButtonInfo(4, 0x78, TBBS_LABEL, 0x78);
    m_speechBar.SetButtonInfo(5, 0x76, TBBS_COMBOBOX, 0x96);
    m_speechBar.SetButtonInfo(6, 0x809f, TBBS_BUTTON, 1);
    m_speechBar.LoadButtonText(IDS_SPEECHBAR_TEXTS);
    m_speechBar.m_imageSize = imageSize;
    // FIXED (was ORIGINAL QUIRK): removed redundant second CalcSizes() call.
    m_speechBar.CalcSizes();
    m_speechBar.EnableDocking(CBRS_ORIENT_HORZ);
    DockControlBar(&m_speechBar, 0, NULL);

    if (!m_kitBar.Create(this, TOOLBAR_STYLE, IDR_KITBAR) || !m_kitBar.LoadBitmap(MAKEINTRESOURCE(IDR_KITBAR))) {
        return -1;
    }
    g_kitToolBar = &m_kitBar;
    LoadKits();
    m_kitBar.m_imageSize = imageSize;
    // FIXED (was ORIGINAL QUIRK): removed redundant second CalcSizes() call.
    m_kitBar.CalcSizes();
    m_kitBar.EnableDocking(CBRS_ALIGN_ANY);
    DockControlBarLeftOf(&m_kitBar, &m_pointerBar);

    if (!m_statusBar.Create(this, STATUSBAR_STYLE, AFX_IDW_STATUS_BAR)) {
        return -1;
    }
    m_statusBar.SetEventPanes(8, 3, 6);  // the event panes; see src/event_status_bar.h for the arguments
    g_list481e2c = (ObjectList*)&m_statusBar;

    // pane 0: the date. The sample texts ("WWWWWW", "8888") appear to size the items for their widest content.
    CPane datePane(4);
    datePane.SetItemText(datePane.AddItem(), "WWWWWW");
    datePane.SetItemFrames(datePane.AddItem(), 4, FALSE, FALSE, TRUE, 0, 0x98, 0x99, 0x9a, 0x9b);
    datePane.SetItemText(datePane.AddItem(), (UINT)0x8011);
    datePane.SetItemText(datePane.AddItem(), "8888");
    m_statusBar.SetPane(0, ID_INDICATOR_DATE, 0, 0, datePane);

    // pane 1: the weather and the temperature
    CPane weatherPane(0);
    weatherPane.SetItemFrames(weatherPane.AddItem(), 5, FALSE, FALSE, TRUE, 0, 0xa3, 0xc2, 0xc4, 0xc3, 0xc5);
    weatherPane.SetItemFrames(weatherPane.AddItem(), 5, FALSE, FALSE, TRUE, 0, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8);
    weatherPane.SetItemText(1, ((SFCApp*)g_app)->m_metric ? "22\xb0" "C" : "72\xb0" "F");  // placeholder temperature, in the player's units
    m_statusBar.SetPane(1, ID_INDICATOR_WEATHER, 0, 0, weatherPane);
    m_statusBar.SetPaneInfo(2, 0, 0x8001100, 0);

    // pane 7: the macro target's health, in colours from the button face
    COLORREF face = GetSysColor(COLOR_BTNFACE);
    int red = 0xbb - GetRValue(face);
    int green = 0 - GetGValue(face);
    int blue = 0x11 - GetBValue(face);
    // The intended bar colour is RGB(0xbb, 0, 0x11), a deep red, built as face + (target - face) per channel.
    // FIXED (was ORIGINAL BUG): use GetGValue(face) instead of GetRValue(face) for the green channel.
    COLORREF full = RGB(GetRValue(face) + red, GetGValue(face) + green, GetBValue(face) + blue);
    COLORREF half = RGB(GetRValue(face) + red / 2, GetGValue(face) + green / 2, GetBValue(face) + blue / 2);
    CPane healthPane(4, 4, FALSE, 4, 0, face, full, full, half);
    healthPane.SetItemText(healthPane.AddItem(), ID_INDICATOR_HEALTH);
    healthPane.SetItemFrames(healthPane.AddItem(), 6, TRUE, FALSE, 2, 1, 0xe8, 0xc7, 0xac, 0xad, 0xab, 0xaa);
    healthPane.SetItemFrames(healthPane.AddItem(), 6, TRUE, FALSE, 4, 2, 0xe9, 0xe7, 0xb0, 0xaf, 0xae, 0xaf);
    healthPane.SetItemFrames(healthPane.AddItem(), 0x12, TRUE, FALSE, TRUE, 0, 0xc6, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
                             0xb7, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xcb, 0xce, 0xcf, 0xd0);
    m_statusBar.SetPane(7, ID_INDICATOR_HEALTH, 0, 0, healthPane);

    if (((SFCApp*)g_app)->m_privilege == 0) {
        // an ordinary player: remove the three developer menus (always at position 1, so the same call three times)
        CMenu* menu = CMenu::FromHandle(::GetMenu(m_hWnd));
        if (menu != NULL) {
            ::RemoveMenu(menu->m_hMenu, 1, MF_BYPOSITION);
            ::RemoveMenu(menu->m_hMenu, 1, MF_BYPOSITION);
            ::RemoveMenu(menu->m_hMenu, 1, MF_BYPOSITION);
        }
    }
    LoadBarState("Control");  // the toolbars' positions saved by OnClose
    RecalcLayout(TRUE);
    return 0;
}

// The status bar prompt for a menu command or toolbar button: for a kit button it is the kit's description,
// otherwise MFC's usual text from the string table.
// 0x0042e210
void CMainFrame::GetMessageString(UINT nID, CString& rMessage) const
{
    // kit command ids ID_KIT_FIRST (0x806f) .. ID_KIT_LAST (0x8082), inclusive
    if (nID < ID_KIT_FIRST || nID > ID_KIT_LAST) {
        CFrameWnd::GetMessageString(nID, rMessage);   // 0x0045e552
        return;
    }
    // this + 0xc4 (m_kits) + (nID - ID_KIT_FIRST) * 0xb8 (sizeof(KitSlot)) + 0x40 (m_description)
    // == this + nID * 0xb8 - 0x5c4ec4; m_description is a char array, so this is
    // CString::operator=(LPCSTR) at 0x0045e0de
    rMessage = (LPCSTR)m_kits[nID - ID_KIT_FIRST].m_description;
}

// Sets the connected flag of the kit called `name` (the DDE server calls this when a kit connects or leaves).
// Unknown names are ignored.
// 0x0042e250
void CMainFrame::SetKitFlag(const char* name, BYTE flag)
{
    if (name == NULL) {
        return;
    }
    int limit = m_kitCount < 20 ? m_kitCount : 20;
    for (int index = 0; index < limit; index++) {
        if (strcmp(m_kits[index].m_name, name) == 0) {
            m_kits[index].m_flag = flag;
            return;
        }
    }
}

// A kit button or menu item: opens the kit if it is closed, otherwise closes it. Opening kit 3 also sends the
// document's kit events (SFCDoc::SendKitEvents) so that the new kit starts up to date.
// 0x0042e2d0
void CMainFrame::OnKit(UINT nID)
{
    int kit = (int)(nID - ID_KIT_FIRST);
    if (kit < 0 || kit >= 20) {
        return;
    }
    if (m_kits[kit].m_driver.m_lpDispatch == NULL) {
        OpenKit(NULL, 0, kit);
        if (kit == 3 && g_doc != NULL) {
            reinterpret_cast<SFCDoc*>(g_doc)->SendKitEvents();
        }
    } else {
        CloseKit(kit);
    }
    if (g_kitToolBar != NULL) {
        InvalidateRect(g_kitToolBar->m_hWnd, NULL, FALSE);
    }
}

// Closes every kit slot, all 20 whether used or not (CloseKit ignores closed ones).
// 0x0042e330
void CMainFrame::CloseAllKits()
{
    int i = 0;
    do {
        CloseKit(i);
        i = i + 1;
    } while (i < 20);
}

// Keeps a kit button up to date: pressed while the kit is open, enabled while it may be opened (CanOpenKit).
// 0x0042e350
void CMainFrame::OnUpdateKit(CCmdUI* pCmdUI)
{
    // ID_KIT_FIRST == 0x806f (src/main_frame.h); the original subtracts 0x806f from CCmdUI::m_nID (at +4).
    int index = (int)(pCmdUI->m_nID - ID_KIT_FIRST);
    if (index < 0 || index >= 20) {
        pCmdUI->Enable(FALSE);
        return;
    }

    // m_kits starts at this+0xc4 with a 0xb8-byte KitSlot stride; the load at
    // this + 0x174 + index * 0xb8 is m_kits[index] + 0xb0, i.e. the driver's
    // m_lpDispatch (0xc4 + 0xb0 == 0x174).
    LPDISPATCH driver = m_kits[index].m_driver.m_lpDispatch;

    // 0x0042e3a0: CMainFrame::CanOpenKit(int). The original calls it after reading the driver.
    UINT canOpen = CanOpenKit(index);

    // CCmdUI virtuals: slot 0 (+0) = Enable, slot 1 (+4) = SetCheck.
    // The binary calls SetCheck first, then Enable.
    pCmdUI->SetCheck(driver != NULL);
    pCmdUI->Enable(canOpen);
}

// Whether kit `kit` may be opened now. An open kit always passes the first test; otherwise no more than "MaxKits"
// (default 3) kits may be open at once. The kit's own requirement flags (KIT_REQ_..., above) then each have to
// hold, for example a creature must be selected.
// 0x0042e3a0
BOOL CMainFrame::CanOpenKit(int kit)
{
    if (kit < 0 || kit >= 20) {
        return FALSE;
    }
    BOOL open = m_kits[kit].m_driver.m_lpDispatch != NULL;
    DWORD maxKits = 3;
    g_registry.GetDword(TRUE, "MaxKits", &maxKits, 3);
    if (m_openKits >= (int)maxKits && !open) {
        return FALSE;
    }
    UINT requirements = atoi(m_kits[kit].m_requirements);
    int creatures = g_creatureList.GetSize();
    SFCApp* app = (SFCApp*)g_app;
    BOOL ok = TRUE;
    if (requirements & KIT_REQ_ROOM_FOR_A_THIRD) {
        ok = creatures <= (app->m_maxNorns * 2) / 3;  // plain assignment: it is the first test
    }
    if (requirements & KIT_REQ_NOT_OVER_MAX) {
        ok &= creatures <= app->m_maxNorns;
    }
    if (requirements & KIT_REQ_NO_481E34) {
        ok &= g_value481e34 == 0;
    }
    Creature* target = (Creature*)g_macroTarget;
    if (requirements & KIT_REQ_TARGET) {
        ok &= target != NULL;
    }
    if (requirements & KIT_REQ_TARGET_44E4_CLEAR) {
        if (target == NULL) {
            ok = FALSE;
        } else {
            ok &= target->m_value44e4 == 0;
        }
    }
    if (requirements & KIT_REQ_ANY_CREATURE) {
        ok &= creatures != 0;
    }
    if (requirements & KIT_REQ_CREATURE_44E4_CLEAR) {
        // FIXED (was ORIGINAL BUG): track whether any living creature (m_value44e4 == 0) was found and AND ok with it
        // so the requirement actually fails when no living creature exists.
        BOOL hasLiving = FALSE;
        for (int i = 0; i < creatures; i++) {
            Creature* c = (Creature*)g_creatureList[i];
            if (c != NULL && c->m_value44e4 == 0) {
                hasLiving = TRUE;
                break;
            }
        }
        ok &= hasLiving;
    }
    if (requirements & KIT_REQ_TOOL_STATE) {
        return g_doc != NULL ? (ok & ((SFCDoc*)g_doc)->m_tools[kit].m_value04) : FALSE;
    }
    return ok;
}

// The window is becoming active: lets the world view realise its colour palette (256-colour displays).
// 0x0042e500
BOOL CMainFrame::OnQueryNewPalette()
{
    return g_mainView != NULL ? g_mainView->OnQueryNewPalette() : FALSE;
}

// Another window changed the system palette: the world view adapts its colours, unless the change was our own.
// 0x0042e510
void CMainFrame::OnPaletteChanged(CWnd* pFocusWnd)
{
    CFrameWnd::OnPaletteChanged(pFocusWnd);
    if (pFocusWnd != this && g_mainView != NULL) {
        g_mainView->OnPaletteChanged(pFocusWnd);
    }
}

// The player closes the game window: closes all kits, then saves the creature limit, the window's position and
// state, the toolbar label setting and the toolbar layout before MFC closes the window.
// 0x0042e540
void CMainFrame::OnClose()
{
    CloseAllKits();
    g_registry.SetDword(TRUE, "MaxNorns", ((SFCApp*)g_app)->m_maxNorns);
    WINDOWPLACEMENT wp;
    wp.length = sizeof(WINDOWPLACEMENT);
    if (GetWindowPlacement(&wp)) {
        BOOL minimized = FALSE;
        BOOL maximized = FALSE;
        switch (wp.showCmd) {
        case SW_SHOWMINIMIZED:
            minimized = TRUE;
            if (wp.flags & WPF_RESTORETOMAXIMIZED) {
                maximized = TRUE;
            }
            break;
        case SW_SHOWMAXIMIZED:
            maximized = TRUE;
            break;
        }
        g_registry.SetDword(FALSE, "Wnd: Minimized", minimized);
        g_registry.SetDword(FALSE, "Wnd: Maximized", maximized);
        RECT normal;
        CopyRect(&normal, &wp.rcNormalPosition);
        g_registry.SetRect(FALSE, "Wnd: NormalPosition", normal);
    }
    g_registry.SetDword(FALSE, "Wnd: ToolbarLabels", m_mainBar.m_showText);
    SaveBarState("Control");
    if (g_mainView != NULL && g_mainView->m_camera != NULL) {
        g_mainView->m_camera->m_ready = FALSE;  // appears to stop the view drawing while the game shuts down
    }
    CFrameWnd::OnClose();
}

// WM_TIMER: advances the world by one tick when background updates are on, then marks the frame idle again.
// RECONSTRUCTION NOTE: despite its name, IsBackgroundPaused returns TRUE when background updates are ON
// (see src/main_frame.h); the name is a guess that turned out to be inverted.
// 0x0042e630
void CMainFrame::OnTimer(UINT nIDEvent)
{
    if (g_doc != NULL) {
        if (IsBackgroundPaused()) {
            reinterpret_cast<SFCDoc*>(g_doc)->Tick();
        }
    }
    m_idle = 1;
}

// WM_USER: advances the world by one tick, whatever the background setting.
// 0x0042e660 (registered with the LRESULT (WPARAM, LPARAM) signature but takes no arguments and returns nothing)
void CMainFrame::OnTick()
{
    if (g_doc != NULL) {
        ((SFCDoc*)g_doc)->Tick();
    }
    m_idle = 1;
}

// Asks for the next tick at once: clears m_idle and posts a WM_TIMER rather than waiting for the timer.
// 0x0042e680
void CMainFrame::Wake()
{
    *(reinterpret_cast<BYTE*>(this) + 0x1354) = 0;  // m_idle
    PostMessageA(m_hWnd, WM_TIMER, 0, 0);
}

// Menu command "Instantly teach your pet words": the selected creature learns the whole vocabulary.
// LOGIC NOTE: no NULL check; the command is only enabled while a creature is selected (OnUpdateTeachWords).
// 0x0042e6a0
void CMainFrame::OnTeachWords()
{
    if (g_macroTarget != NULL) {
        reinterpret_cast<Creature*>(g_macroTarget)->LearnAllWords();
    }
}

// Enables "teach words" only while a creature is selected and g_value481e34 is clear.
// folded at 0x0044fa60 with SFCDoc's handler of the same command (sfc_doc.cpp has the row)
void CMainFrame::OnUpdateTeachWords(CCmdUI* pCmdUI)
{
    if (g_macroTarget == NULL || g_value481e34 != 0) {
        pCmdUI->Enable(FALSE);
        return;
    }
    pCmdUI->Enable(TRUE);
}

// Shows the window. The first time, it restores the placement saved by OnClose (minimised, maximised or normal,
// default 640 x 480) and the toolbar label setting. Every time, it rebuilds the creature menu and resets the speech
// toolbar.
// RECONSTRUCTION NOTE: the goto reproduces the original's shared code path for the two "restore to maximised"
// cases.
// 0x0042e6b0
void CMainFrame::ActivateFrame(int nCmdShow)
{
    if (g_firstActivation != 0) {
        g_firstActivation = 0;

        DWORD minimized = 0;
        DWORD maximized = 0;
        RECT normal = {0, 0, 0, 0};
        DWORD labels = 0;

        g_registry.GetDword(FALSE, "Wnd: Minimized", &minimized, 0);
        g_registry.GetDword(FALSE, "Wnd: Maximized", &maximized, 0);
        RECT defaultRect = {0, 0, 0x280, 0x1e0};
        g_registry.GetRect(FALSE, "Wnd: NormalPosition", &normal, defaultRect);

        WINDOWPLACEMENT placement;
        placement.flags = 0;
        nCmdShow = SW_SHOWNORMAL;
        if (minimized == 0) {
            if (maximized != 0) {
                nCmdShow = SW_SHOWMAXIMIZED;
                goto restoreMaximized;
            }
        } else {
            nCmdShow = SW_SHOWMINNOACTIVE;
            if (maximized != 0) {
restoreMaximized:
                placement.flags = WPF_RESTORETOMAXIMIZED;
            }
        }
        placement.length = sizeof(WINDOWPLACEMENT);
        placement.ptMinPosition.x = 0;
        placement.ptMinPosition.y = 0;
        placement.showCmd = nCmdShow;
        int borderY = GetSystemMetrics(SM_CYBORDER);
        placement.ptMaxPosition.x = -GetSystemMetrics(SM_CXBORDER);  // maximised: the border just off screen
        placement.rcNormalPosition = normal;
        placement.ptMaxPosition.y = -borderY;
        SetWindowPlacement(&placement);

        g_registry.GetDword(FALSE, "Wnd: ToolbarLabels", &labels, 0);
        m_mainBar.ShowText(labels);     // +0xfec
        m_speechBar.ShowText(labels);   // +0x10b4
        m_kitBar.ShowText(labels);      // +0x11b8
        m_pointerBar.ShowText(labels);  // +0x1280
    }

    UpdateCreatureMenu();
    if (g_doc != NULL) {
        reinterpret_cast<SFCDoc*>(g_doc)->ResetSpeechBar();
    }
    CFrameWnd::ActivateFrame(nCmdShow);
}

// Rebuilds the Norns menu: one item per creature that is a norn and has bit 0 of m_value1f5 set, as "name\t(sex
// genus)" or "name\t(dead)". With none, a single disabled-looking placeholder item. Each creature remembers its
// menu command id. FALSE if the menu cannot be found or changed.
// 0x0042e870
BOOL CMainFrame::UpdateCreatureMenu()
{
    CWnd* frame = AfxGetApp()->m_pMainWnd;
    if (frame == NULL) {
        return FALSE;
    }

    g_creatureList.SetSize(0, -1);
    for (int n = 0; n < g_creatures.GetSize(); n++) {
        Creature* creature = reinterpret_cast<Creature*>(g_creatures.GetAt(n));
        if (creature != NULL && creature->IsNorn() && (creature->m_value1f5 & 1) != 0) {
            g_creatureList.SetAtGrow(g_creatureList.GetSize(), creature);
        }
    }

    CMenu* menu = CMenu::FromHandle(::GetMenu(frame->m_hWnd));
    int item = 0;
    if (menu == NULL) {
        return FALSE;
    }

    CString title;
    title.LoadString(IDS_NORNS_MENU);

    int rootCount = GetMenuItemCount(menu->m_hMenu);
    if (rootCount <= 0) {
        return FALSE;
    }
    // find the Norns menu on the menu bar by its (translated) title
    for (;;) {
        char text[64];
        text[0] = '\0';
        GetMenuStringA(menu->m_hMenu, (UINT)item, text, sizeof(text), MF_BYPOSITION);
        if (strcmp(text, (LPCSTR)title) == 0) {
            menu = CMenu::FromHandle(GetSubMenu(menu->m_hMenu, item));
            if (menu == NULL) {
                return FALSE;
            }
            break;
        }
        item++;
        if (item >= rootCount) {
            return FALSE;
        }
    }

    int count = GetMenuItemCount(menu->m_hMenu);
    // empty it down to its first item, which is then reused for the first creature (or the placeholder)
    while (count >= 2) {
        if (!DeleteMenu(menu->m_hMenu, 1, MF_BYPOSITION)) {
            return FALSE;
        }
        count = GetMenuItemCount(menu->m_hMenu);
    }

    if (g_mainToolBar != NULL) {
        InvalidateRect(g_mainToolBar->m_hWnd, NULL, FALSE);
    }
    if (g_kitToolBar != NULL) {
        InvalidateRect(g_kitToolBar->m_hWnd, NULL, FALSE);
    }

    if (g_creatureList.GetSize() == 0) {
        CString empty;
        empty.LoadString(IDS_NO_CREATURES);
        if (!ModifyMenuA(menu->m_hMenu, 0, MF_BYPOSITION, ID_NO_CREATURES, empty)) {
            return FALSE;
        }
    } else {
        for (int i = 0; i < g_creatureList.GetSize(); i++) {
            Creature* creature = reinterpret_cast<Creature*>(g_creatureList.GetAt(i));
            int& menuId = *reinterpret_cast<int*>(creature->m_bytes1a98);
            menuId = i + ID_FIRST_CREATURE;
            // ORIGINAL QUIRK: only 21 command ids (0x80a6 .. 0x80ba) exist, so creatures past the 21st are left out
            // of the menu, although they are still given an id.
            if ((UINT)(i + ID_FIRST_CREATURE) < LAST_CREATURE_ITEM) {
                CString name((LPCSTR)creature->m_register.m_name);
                CString label;
                if (creature->m_value44e4 == 0) {
                    char locale[4] = {0};
                    BOOL isSpanish = FALSE;
                    if (GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, locale, sizeof(locale)) != 0) {
                        isSpanish = (tolower((unsigned char)locale[0]) == 'e' && tolower((unsigned char)locale[1]) == 's');
                    }
                    // FIXED (was ORIGINAL QUIRK): fall back to default sex+genus order when GetLocaleInfoA fails
                    // instead of leaving `label` empty.
                    // Spanish ("es...") puts the genus first ("Norn Hembra"); other languages put the sex first
                    if (isSpanish) {
                        CString genusName;
                        WordList list(IDS_GENUS_NAMES, 0);
                        list.GetItem((BYTE)creature->GetClassifier().m_ids - 1, genusName);
                        CString sexName;
                        sexName.LoadString(creature->m_value44d9 == 1 ? IDS_FEMALE : IDS_MALE);
                        CString spaced = genusName + " ";
                        CString joined = spaced + sexName;
                        label = joined;
                    } else {
                        label.LoadString(creature->m_value44d9 == 1 ? IDS_FEMALE : IDS_MALE);
                        CString genusName;
                        WordList list(IDS_GENUS_NAMES, 0);
                        list.GetItem((BYTE)creature->GetClassifier().m_ids - 1, genusName);
                        CString spaced = " " + genusName;
                        label += spaced;
                    }
                } else {
                    label.LoadString(IDS_DEAD);
                }
                CString open = "(" + label;
                CString wrapped = open + ")";
                label = wrapped;
                name += "\t";
                name += label;

                BOOL ok;
                if (i == 0) {
                    ok = ModifyMenuA(menu->m_hMenu, 0, MF_BYPOSITION, menuId, name);
                } else {
                    ok = AppendMenuA(menu->m_hMenu, 0, menuId, name);
                }
                if (!ok) {
                    return FALSE;
                }
            }
        }
    }

    DrawMenuBar(frame->m_hWnd);
    return TRUE;
}

// Sets the window title to "Creatures 2", followed by " - <name>" when a creature is selected.
// 0x0042eef0
void CMainFrame::UpdateTitle()
{
    CString title("Creatures 2");
    if (g_macroTarget != NULL) {
        char name[256];
        lstrcpynA(name, (LPCSTR)reinterpret_cast<Creature*>(g_macroTarget)->m_register.m_name, sizeof(name));
        title += " - ";
        title += name;
    }
    SetWindowText(title);
}

// Replaces the placeholder titles "_IDS_CAMERA_MENU_", "_IDS_NORNS_MENU_" and "_IDS_TOOLS_MENU_" on the menu bar with
// the translated titles from the string table, and removes the first item of the Tools menu. Without a menu bar it
// exits the game; if any title is missing it warns the player but carries on.
// 0x0042efb0
void CMainFrame::LocaliseMenus()
{
    HMENU hMenu = ::GetMenu(m_hWnd);
    CMenu* pMenu = CMenu::FromHandle(hMenu);
    UINT position = 0;
    if (pMenu == NULL) {
        AfxMessageBox("Creatures could not find root menu.\n", MB_ICONEXCLAMATION, 0);
        exit(1);
    }

    CString label;
    int localised = 0;
    CString text;

    int menuItemCount = ::GetMenuItemCount(pMenu->m_hMenu);
    if (menuItemCount > 0) {
        do {
            char* buffer = label.GetBuffer(0x100);
            buffer[0] = '\0';
            ::GetMenuStringA(pMenu->m_hMenu, position, buffer, 0x100, MF_BYPOSITION);
            label.ReleaseBuffer(-1);

            if (_mbscmp((const unsigned char*)(LPCSTR)label, (const unsigned char*)"_IDS_CAMERA_MENU_") == 0) {
                text.LoadString(IDS_CAMERA_MENU);
                ::ModifyMenuA(pMenu->m_hMenu, position, MF_BYPOSITION, 0, text);
                localised++;
            }
            if (_mbscmp((const unsigned char*)(LPCSTR)label, (const unsigned char*)"_IDS_NORNS_MENU_") == 0) {
                text.LoadString(IDS_NORNS_MENU);
                ::ModifyMenuA(pMenu->m_hMenu, position, MF_BYPOSITION, 0, text);
                localised++;
            }
            if (_mbscmp((const unsigned char*)(LPCSTR)label, (const unsigned char*)"_IDS_TOOLS_MENU_") == 0) {
                text.LoadString(IDS_TOOLS_MENU);
                ::ModifyMenuA(pMenu->m_hMenu, position, MF_BYPOSITION, 0, text);
                HMENU hSub = ::GetSubMenu(pMenu->m_hMenu, position);
                CMenu* pSub = CMenu::FromHandle(hSub);
                if (pSub != NULL) {
                    ::RemoveMenu(pSub->m_hMenu, 0, MF_BYPOSITION);
                }
                localised++;
            }
            if (localised == 3) {
                break;
            }
            position++;
        } while ((int)position < menuItemCount);

        if (localised > 2) {
            return;
        }
    }

    AfxMessageBox("Creatures failed to localise all menu items.\nThis version does not support your Window's language.\nContact CyberLife Technology Limited for information on supported languages.", MB_ICONEXCLAMATION, 0);
}

// Docks `bar` on the same side as `leftOf`, just to its right (one pixel past its left edge), instead of on a row
// of its own. The code is the well-known routine from MFC's DOCKTOOL sample.
// 0x0042f190 (MFC's DOCKTOOL sample)
void CMainFrame::DockControlBarLeftOf(CToolBar* bar, CToolBar* leftOf)
{
    RecalcLayout(TRUE);
    RECT rect;
    ::GetWindowRect(leftOf->m_hWnd, &rect);
    OffsetRect(&rect, 1, 0);
    DWORD style = leftOf->m_dwStyle;
    UINT dockBar = 0;
    if (style & CBRS_ALIGN_TOP) {
        dockBar = AFX_IDW_DOCKBAR_TOP;
    }
    if ((style & CBRS_ALIGN_BOTTOM) && dockBar == 0) {
        dockBar = AFX_IDW_DOCKBAR_BOTTOM;
    }
    if ((style & CBRS_ALIGN_LEFT) && dockBar == 0) {
        dockBar = AFX_IDW_DOCKBAR_LEFT;
    }
    if ((style & CBRS_ALIGN_RIGHT) && dockBar == 0) {
        dockBar = AFX_IDW_DOCKBAR_RIGHT;
    }
    DockControlBar(bar, dockBar, &rect);
}

// View menu: shows or hides the standard toolbar. In this and the three similar handlers, (~style >> 28) & 1 is 1
// when WS_VISIBLE (bit 28) is clear, so the bar's visibility is flipped.
// 0x0042f230
void CMainFrame::OnViewMainBar()
{
    ShowControlBar(&m_mainBar, ~m_mainBar.GetStyle() >> 0x1c & 1, FALSE);
}

// Ticks the View menu item while the toolbar is visible (the same in the three similar handlers below).
// 0x0042f260
void CMainFrame::OnUpdateViewMainBar(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_mainBar.GetStyle() & WS_VISIBLE);
}

// View menu: shows or hides the pointer toolbar.
// 0x0042f290
void CMainFrame::OnViewPointerBar()
{
    DWORD style = m_pointerBar.GetStyle();
    ShowControlBar(&m_pointerBar, (~style >> 0x1c) & 1, FALSE);
}

// Ticks the View menu item while the pointer toolbar is visible.
// 0x0042f2c0
void CMainFrame::OnUpdateViewPointerBar(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_pointerBar.GetStyle() & WS_VISIBLE);
}

// View menu: shows or hides the speech toolbar.
// 0x0042f2f0
void CMainFrame::OnViewSpeechBar()
{
    int delay = 0;
    DWORD style = m_speechBar.GetStyle();
    ShowControlBar(&m_speechBar, ~style >> 0x1c & 1, delay);
}

// Ticks the View menu item while the speech toolbar is visible.
// 0x0042f320
void CMainFrame::OnUpdateViewSpeechBar(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_speechBar.GetStyle() & WS_VISIBLE);
}

// View menu: shows or hides the kits toolbar.
// 0x0042f350
void CMainFrame::OnViewKitBar()
{
    int bDelay = 0;
    DWORD style = m_kitBar.GetStyle();
    ShowControlBar(&m_kitBar, ~style >> 0x1c & 1, bDelay);
}

// Ticks the View menu item while the kits toolbar is visible.
// 0x0042f380
void CMainFrame::OnUpdateViewKitBar(CCmdUI* pCmdUI)
{
    // m_kitBar is at this+0x11b8; the argument is the raw masked style, not normalised
    pCmdUI->SetCheck(m_kitBar.GetStyle() & WS_VISIBLE);
}

// Turns the text labels under the toolbar buttons on or off, for all four toolbars together.
// 0x0042f3b0
void CMainFrame::OnToolbarLabels()
{
    if (m_mainBar.m_showText == 0) {
        m_mainBar.ShowText(TRUE);
        m_speechBar.ShowText(TRUE);
        m_kitBar.ShowText(TRUE);
        m_pointerBar.ShowText(TRUE);
        return;
    }
    m_mainBar.ShowText(FALSE);
    m_speechBar.ShowText(FALSE);
    m_kitBar.ShowText(FALSE);
    m_pointerBar.ShowText(FALSE);
}

// Ticks the menu item while labels are shown.
// 0x0042f460
void CMainFrame::OnUpdateToolbarLabels(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_mainBar.m_showText);
}

// Ticks the full-screen menu item while full screen is on.
// 0x0042f490
void CMainFrame::OnUpdateFullScreen(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_fullScreen);
}

// Switches full-screen mode. Going full screen removes the title bar, menu and the view's scroll bars; coming back
// restores them. Each switch shows the window in the state remembered from the switch before (maximised the first
// time) and remembers the current one for next time.
// 0x0042f4b0
void CMainFrame::OnFullScreen()
{
    // FIXED (was ORIGINAL QUIRK): removed unused static `s_menu`.
    WINDOWPLACEMENT placement;
    // FIXED (was ORIGINAL QUIRK): set placement.length before calling GetWindowPlacement.
    placement.length = sizeof(WINDOWPLACEMENT);
    GetWindowPlacement(&placement);

    if (m_fullScreen == 0) {
        ModifyStyle(WS_CAPTION, 0, 0);
        if (placement.showCmd == SW_SHOWMAXIMIZED) {
            ModifyStyle(0, WS_BORDER, 0);
        }
        ::SetMenu(m_hWnd, NULL);
        if (g_mainView != NULL) {
            ::ShowScrollBar(g_mainView->m_hWnd, SB_HORZ, FALSE);
            ::ShowScrollBar(g_mainView->m_hWnd, SB_VERT, FALSE);
        }
        ActivateFrame(g_restoreShowCmd);
        m_fullScreen = 1;
        g_restoreShowCmd = placement.showCmd;
        return;
    }

    ModifyStyle(0, WS_CAPTION, 0);
    ::SetMenu(m_hWnd, m_menu.GetSafeHmenu());
    if (g_mainView != NULL) {
        ::ShowScrollBar(g_mainView->m_hWnd, SB_HORZ, TRUE);
        ::ShowScrollBar(g_mainView->m_hWnd, SB_VERT, TRUE);
    }
    ActivateFrame(g_restoreShowCmd);
    m_fullScreen = 0;
    g_restoreShowCmd = placement.showCmd;
}

// Tooltip text: over the world view the view supplies it (the name of the object under the pointer, for
// example); elsewhere MFC's toolbar tips are used.
// 0x0042f5f0
BOOL CMainFrame::OnToolTipText(UINT id, NMHDR* pNMHDR, LRESULT* pResult)
{
    if (g_mainView == NULL) {
        return CFrameWnd::OnToolTipText(id, pNMHDR, pResult);
    }
    RECT viewRect;
    POINT cursor;

    ::GetWindowRect(g_mainView->m_hWnd, &viewRect);
    ::GetCursorPos(&cursor);
    if (!::PtInRect(&viewRect, cursor)) {
        return CFrameWnd::OnToolTipText(id, pNMHDR, pResult);
    }
    return g_mainView->GetToolTip(reinterpret_cast<TOOLTIPTEXTA*>(pNMHDR)->szText);
}

// WM_SIZE: pauses the object sounds and the sound manager while the window is minimised and resumes them when it
// is restored.
// 0x0042f670
void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
    CFrameWnd::OnSize(nType, cx, cy);
    if (g_objectSounds != NULL) {
        if (nType == SIZE_MINIMIZED) {
            g_objectSounds->Pause();
            if (g_soundManager != NULL) {
                g_soundManager->Pause();
                return;
            }
        } else {
            g_objectSounds->Resume();
            if (g_soundManager != NULL) {
                g_soundManager->Resume();
            }
        }
    }
    return;
}

// Help menu web links: each opens one of the game's web pages in the browser (SFCApp::OpenLink with its number).
// 0x0042f6d0
void CMainFrame::OnLinkFaq()
{
    ((SFCApp*)g_app)->OpenLink(2);
}

// Help menu: the "free stuff" page (link 0).
// 0x0042f6e0
void CMainFrame::OnLinkFreeStuff()
{
    ((SFCApp*)g_app)->OpenLink(0);
}

// Help menu: the home page (link 4).
// 0x0042f6f0
void CMainFrame::OnLinkHomePage()
{
    ((SFCApp*)g_app)->OpenLink(4);
}

// Help menu: the online support page (link 3).
// 0x0042f700
void CMainFrame::OnLinkOnlineSupport()
{
    ((SFCApp*)g_app)->OpenLink(3);
}

// Help menu: the product news page (link 1).
// 0x0042f710
void CMainFrame::OnLinkProductNews()
{
    reinterpret_cast<SFCApp*>(g_app)->OpenLink(1);
}

// Help menu: Life Kit #1 Help (link 5, added in official CyberLife v1.0.38 update).
void CMainFrame::OnLinkLifeKit1Help()
{
    reinterpret_cast<SFCApp*>(g_app)->OpenLink(5);
}

// Enables the Life Kit #1 Help menu command when the Current World registry key exists (official v1.0.38).
void CMainFrame::OnUpdateLinkLifeKit1Help(CCmdUI* pCmdUI)
{
    RegKey regKey;
    CString path("SOFTWARE\\CyberLife Technology\\Creatures 2\\Current World");
    pCmdUI->Enable(regKey.Exists(path, HKEY_CURRENT_USER) ? TRUE : FALSE);
}

// Notes that a menu is open (m_inMenu), so that other code can tell.
// 0x0042f720
void CMainFrame::OnEnterMenuLoop(BOOL bIsTrackPopupMenu)
{
    m_inMenu = 1;
}

// Notes that the menu has closed.
// 0x0042f730
void CMainFrame::OnExitMenuLoop(BOOL bIsTrackPopupMenu)
{
    m_inMenu = 0;
}
