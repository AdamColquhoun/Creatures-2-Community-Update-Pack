// HealthKit.exe's main window, the property sheet (see src/health_sheet.h): adds the pages once the game is connected,
// gives them their tab icons, and tells the drives and fitness pages when another creature is selected.
// Expanded from IMPLEMENT_DYNAMIC(CHealthSheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00409a70 scalar deleting destructor; 0x00409ef0 / 0x00409f10 the
// module's copies of CMenu's scalar deleting destructor and inline destructor (OnInitDialog's CMenu).
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x00401390) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00401640); the class record and the message map reference those functions.
// OnInitMenu and OnOnTop are byte-identical to ScienceKit.exe's CScienceSheet members. The sheet has no OnTimer /
// OnClose / OnCreate / SetPaused of its own (ScienceKit.exe's has): the vtable and the map use CBaseSheet's.
#include <windows.h>
#include "health_sheet.h"
#include "kit.h"

// RE_CLASS(CHealthSheet)
// RE_HOOK(GetRuntimeClass, 0x00409980)
// RE_HOOK(CHealthSheet, 0x00409990)
// RE_HOOK(~CHealthSheet, 0x00409a90)
// RE_HOOK(GetMessageMap, 0x00409b40)
// RE_HOOK(OnInitDialog, 0x00409b50)
// RE_HOOK(OnGameConnected, 0x00409c40)
// RE_HOOK(OnMessage6, 0x00409e60)
// RE_HOOK(OnMessage8, 0x00409e80)
// RE_HOOK(OnInitMenu, 0x00409ea0)
// RE_HOOK(OnOnTop, 0x00409ed0)

// Resource ids (HealthKit.exe resources).
enum {
    IDD_COVER = 0x85,                  // the cover page's dialog template
    IDR_APPLET_MENU = 0x87,            // the sheet's menu, unless HKCU ...\1.0 has "NoAppletMenus"
    IDB_TAB_ICONS = 0x8b,              // five 16x16 tab icons, green background
    ID_KEEP_ON_TOP = 0x8008,           // applet menu commands
    ID_HIDE = 0x8009
};
static const COLORREF TAB_ICON_MASK = RGB(0x00, 0xff, 0x00);
static const int TAB_ICON_SIZE = 16;
static const int TAB_ICON_GROW = 8;
static const int TAB_COUNT = 5;        // the cover page and the four health pages

static CRuntimeClass* __stdcall CHealthSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall CHealthSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass CHealthSheet::classCHealthSheet = {
    "CHealthSheet", sizeof(CHealthSheet), 0xFFFF, NULL, &CHealthSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CHealthSheet::_messageEntries[] = {
    {WM_COMMAND, 0, ID_HIDE, ID_HIDE, 12 /* AfxSig_vv */, (AFX_PMSG)&CHealthSheet::OnHideButton},
    {WM_COMMAND, 0, ID_KEEP_ON_TOP, ID_KEEP_ON_TOP, 12 /* AfxSig_vv */, (AFX_PMSG)&CHealthSheet::OnOnTop},
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CHealthSheet::OnInitMenu},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CHealthSheet::messageMap = {&CHealthSheet_GetBaseMessageMap, &CHealthSheet::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x00409980
CRuntimeClass* CHealthSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CHealthSheet);
}

// Names the settings key "HealthKit" and shows only the cover page until the game is connected.
// 0x00409990
CHealthSheet::CHealthSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, "HealthKit", "1.0")
{
    m_cover.Init(this, IDD_COVER, "HealthCover.bmp");
    AddPage(&m_cover);
}

// Nothing to do: the pages and image list clean themselves up.
// 0x00409a90
CHealthSheet::~CHealthSheet()
{
}

// MFC message-map plumbing.
// 0x00409b40
const AFX_MSGMAP* CHealthSheet::GetMessageMap() const
{
    return &CHealthSheet::messageMap;
}

// Adds the applet menu (unless turned off in the registry), then does the base set-up.
// 0x00409b50: the applet menu; a failure is reported and the dialog is initialised anyway
BOOL CHealthSheet::OnInitDialog()
{
    CMenu menu;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local `text`

    try {
        if (AppletMenusEnabled()) {
            menu.Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(IDR_APPLET_MENU), RT_MENU),
                                   MAKEINTRESOURCE(IDR_APPLET_MENU)));
            ::SetMenu(m_hWnd, menu.GetSafeHmenu());
            menu.Detach();
        }
    } catch (CKitException e) {
        e.Show();
    }
    return CBaseSheet::OnInitDialog();
}

// Adds the four health pages and gives every tab its icon.
// 0x00409c40: the four health pages are added with the tab icons (nothing is loaded first: always TRUE)
BOOL CHealthSheet::OnGameConnected(GameLink* game)
{
    TCITEM item;
    item.mask = TCIF_IMAGE;
    CBitmap bitmap;

    m_doctors.SetSheet(this);
    m_drives.SetSheet(this);
    m_brainMonitor.SetSheet(this);
    m_newFitness.SetSheet(this);
    AddPage(&m_newFitness);
    AddPage(&m_brainMonitor);
    AddPage(&m_drives);
    AddPage(&m_doctors);

    if (m_images.Create(TAB_ICON_SIZE, TAB_ICON_SIZE, ILC_COLOR24 | ILC_MASK, 0, TAB_ICON_GROW)) {
        if (bitmap.LoadBitmap(IDB_TAB_ICONS)) {
            if (ImageList_AddMasked(m_images.m_hImageList, (HBITMAP)bitmap.GetSafeHandle(), TAB_ICON_MASK) != -1) {
                CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
                if (tab != NULL) {
                    CImageList::FromHandle((HIMAGELIST)::SendMessage(tab->m_hWnd, TCM_SETIMAGELIST, 0,
                                                                     (LPARAM)m_images.GetSafeHandle()));
                    for (int page = 0; page < TAB_COUNT; ++page) {
                        item.iImage = page;
                        ::SendMessage(tab->m_hWnd, TCM_SETITEM, page, (LPARAM)&item);
                    }
                }
            }
        }
    }
    return TRUE;
}

// Another creature was selected: the fitness and drives pages re-read it.
// 0x00409e60: another creature was selected in the game
void CHealthSheet::OnMessage6()
{
    CBaseSheet::OnMessage6();
    m_newFitness.OnCreatureChanged();
    m_drives.OnCreatureChanged();
}

// Game message 8: the fitness and drives pages re-read the creature.
// 0x00409e80
void CHealthSheet::OnMessage8()
{
    CBaseSheet::OnMessage8();
    m_newFitness.OnCreatureChanged();
    m_drives.OnCreatureChanged();
}

// Ticks "Keep on top" in the applet menu when the window is topmost.
// 0x00409ea0
void CHealthSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    if (pMenu != NULL)
        ::CheckMenuItem(pMenu->m_hMenu, ID_KEEP_ON_TOP, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
}

// Applet menu "Keep on top": toggles the topmost state.
// 0x00409ed0
void CHealthSheet::OnOnTop()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}
