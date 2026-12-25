// GraveyardKit.exe's own main window: adds its tabs, the applet menu and the tab icons, and refreshes the
// Graveyard list when deaths are registered. Class declaration: src/graveyard_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CGraveyardSheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407370 the scalar deleting destructor, the catch funclet 0x004074c7
// (OnInitDialog), 0x004077d0 / 0x004077f0 this module's copies of CMenu's scalar deleting destructor and inline
// destructor (OnInitDialog's CMenu).
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x00401390) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00401640); the class record and the message map reference those functions (file statics
// here, as OwnerKit.exe's COwnerSheet / InjectorKit.exe's CInjectorSheet). OnHide 0x00407770 has the bytes of
// CBaseSheet::OnHideButton (ShowWindow(SW_MINIMIZE)): the linker kept this object's copy for both (CBaseSheet's
// message map 0x0040c6a8 sends command 0x1de5 here too), so the row is this object's (the folded-body rule);
// src/base_sheet.cpp keeps CBaseSheet::OnHideButton as a copy without a row.
// Relatives (references only, the bodies are written from GraveyardKit's assembly): OnInitDialog is InjectorKit.exe's
// CInjectorSheet::OnInitDialog without the unused CString; OnGameConnected follows OwnerKit.exe's COwnerSheet /
// InjectorKit's (two pages, three tab icons, green mask; nothing loaded); SetPaused has the bytes of OwnerKit's
// COwnerSheet::SetPaused, OnMessage6 of EcologyKit.exe's CEcologySheet::OnMessage6 (a tail jump, target checked:
// CBaseSheet::OnMessage6 0x004028a0), OnMessage8's shape is BreedersKit.exe's CBreedersSheet::OnMessage8, OnInitMenu /
// OnOnTop have the bytes of InjectorKit's CInjectorSheet members. AddGroovyPage / OnDeathRegistered have no relative.
#include <windows.h>
#include "graveyard_sheet.h"
#include "kit.h"

// RE_CLASS(CGraveyardSheet)
// RE_HOOK(GetRuntimeClass, 0x00407280)
// RE_HOOK(CGraveyardSheet, 0x00407290)
// RE_HOOK(~CGraveyardSheet, 0x00407390)
// RE_HOOK(GetMessageMap, 0x00407430)
// RE_HOOK(OnInitDialog, 0x00407440)
// RE_HOOK(OnGameConnected, 0x00407520)
// RE_HOOK(SetPaused, 0x004076e0)
// RE_HOOK(OnMessage6, 0x004076f0)
// RE_HOOK(OnMessage8, 0x00407700)
// RE_HOOK(OnInitMenu, 0x00407720)
// RE_HOOK(OnOnTop, 0x00407750)
// RE_HOOK(OnHide, 0x00407770)
// RE_HOOK(AddGroovyPage, 0x00407780)
// RE_HOOK(OnDeathRegistered, 0x004077b0)

// Resource ids (GraveyardKit.exe resources).
enum {
    IDD_COVER = 0x81,                  // the cover page's dialog template
    IDB_TAB_ICONS = 0x83,              // the 16x16 tab icons, green background
    IDR_APPLET_MENU = 0x87,            // the sheet's menu, unless HKCU ...\1.0 has "NoAppletMenus"
    ID_KEEP_ON_TOP = 0x8008,           // applet menu commands
    ID_HIDE = 0x8009
};
// posted by CSnuffedItPage::OnRegisterDeath once a death is registered (WM_APP + 0x57)
static const UINT WM_DEATH_REGISTERED = 0x8057;
static const char kCoverImage[] = "GraveyardCover.bmp";
static const char kSettingsKey[] = "GraveyardKit";
static const char kSettingsVersion[] = "1.0";
static const COLORREF TAB_ICON_MASK = RGB(0x00, 0xff, 0x00);
static const int TAB_ICON_SIZE = 16;
static const int TAB_ICON_GROW = 8;

static CRuntimeClass* __stdcall CGraveyardSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall CGraveyardSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass CGraveyardSheet::classCGraveyardSheet = {
    "CGraveyardSheet", sizeof(CGraveyardSheet), 0xFFFF, NULL, &CGraveyardSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CGraveyardSheet::_messageEntries[] = {
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CGraveyardSheet::OnInitMenu},
    {WM_COMMAND, 0, ID_KEEP_ON_TOP, ID_KEEP_ON_TOP, 12 /* AfxSig_vv */, (AFX_PMSG)&CGraveyardSheet::OnOnTop},
    {WM_COMMAND, 0, ID_HIDE, ID_HIDE, 12 /* AfxSig_vv */, (AFX_PMSG)&CGraveyardSheet::OnHide},
    {WM_DEATH_REGISTERED, 0, 0, 0, 10 /* AfxSig_lwl */,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CGraveyardSheet::OnDeathRegistered},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGraveyardSheet::messageMap = {&CGraveyardSheet_GetBaseMessageMap, &CGraveyardSheet::_messageEntries[0]};

// MFC runtime-class boilerplate: returns this class's record.
// 0x00407280
CRuntimeClass* CGraveyardSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CGraveyardSheet);
}

// Builds the window object with just the cover tab.
// 0x00407290: only the cover page is added here; the Graveyard and New Deaths pages follow once the game is connected,
// the Groovy page only through AddGroovyPage
CGraveyardSheet::CGraveyardSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, kSettingsKey, kSettingsVersion)
{
    m_cover.Init(this, IDD_COVER, kCoverImage);
    AddPage(&m_cover);
    m_groovyAdded = FALSE;
}

// Members clean themselves up.
// 0x00407390
CGraveyardSheet::~CGraveyardSheet()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_images, m_groovy
    // (~CGroovyPage 0x00407930), m_newDeaths (0x00408900), m_graveyard (0x00406af0), m_cover (0x004050c0)) and the
    // CBaseSheet base.
}

// MFC message-map boilerplate: returns this class's map.
// 0x00407430
const AFX_MSGMAP* CGraveyardSheet::GetMessageMap() const
{
    return &CGraveyardSheet::messageMap;
}

// Adds the applet menu (unless turned off), then the base set-up.
// 0x00407440: the applet menu; a failure is reported and the dialog is initialised anyway
BOOL CGraveyardSheet::OnInitDialog()
{
    CMenu menu;

    try {
        if (AppletMenusEnabled()) {
            HMENU hMenu = ::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(IDR_APPLET_MENU), RT_MENU),
                                     MAKEINTRESOURCE(IDR_APPLET_MENU));
            if (hMenu != NULL) {
                menu.Attach(hMenu);
                ::SetMenu(m_hWnd, menu.GetSafeHmenu());
                menu.Detach();
            }
        }
    } catch (CKitException e) {
        e.Show();
    }
    return CBaseSheet::OnInitDialog();
}

// Game connected: adds the Graveyard and New Deaths tabs and gives every tab its icon.
// 0x00407520: the two kit pages are added with the tab icons (cover, Graveyard, New Deaths). Always TRUE.
BOOL CGraveyardSheet::OnGameConnected(GameLink* game)
{
    TCITEM item;
    item.mask = TCIF_IMAGE;
    CBitmap bitmap;

    m_graveyard.SetSheet(this);
    AddPage(&m_graveyard);
    m_newDeaths.SetSheet(this);
    AddPage(&m_newDeaths);

    if (m_images.Create(TAB_ICON_SIZE, TAB_ICON_SIZE, ILC_COLOR24 | ILC_MASK, 0, TAB_ICON_GROW)) {
        if (bitmap.LoadBitmap(IDB_TAB_ICONS)) {
            if (ImageList_AddMasked(m_images.m_hImageList, (HBITMAP)bitmap.GetSafeHandle(), TAB_ICON_MASK) != -1) {
                CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
                if (tab != NULL) {
                    CImageList::FromHandle((HIMAGELIST)::SendMessage(tab->m_hWnd, TCM_SETIMAGELIST, 0,
                                                                     (LPARAM)m_images.GetSafeHandle()));
                    item.iImage = 0;
                    ::SendMessage(tab->m_hWnd, TCM_SETITEM, 0, (LPARAM)&item);
                    item.iImage = 1;
                    ::SendMessage(tab->m_hWnd, TCM_SETITEM, 1, (LPARAM)&item);
                    item.iImage = 2;
                    ::SendMessage(tab->m_hWnd, TCM_SETITEM, 2, (LPARAM)&item);
                }
            }
        }
    }
    return TRUE;
}

// Game paused or resumed: base behaviour only.
// 0x004076e0: only the base behaviour
void CGraveyardSheet::SetPaused(BOOL paused)
{
    CBaseSheet::SetPaused(paused);  // ORIGINAL QUIRK: an override that only forwards to the base
}

// Game message 6: base behaviour only.
// 0x004076f0: a tail jump to the base (jump target checked: CBaseSheet::OnMessage6 0x004028a0)
void CGraveyardSheet::OnMessage6()
{
    CBaseSheet::OnMessage6();  // ORIGINAL QUIRK: an override that only forwards to the base
}

// Game message 8 (a creature event): refreshes the caption and the Graveyard list.
// 0x00407700: game message 8; the Graveyard page re-reads its list (when it has a window)
void CGraveyardSheet::OnMessage8()
{
    CBaseSheet::OnMessage8();
    m_graveyard.Refresh();
}

// Menu about to open: ticks "Keep on top" to match the current state.
// 0x00407720
void CGraveyardSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    if (pMenu != NULL && pMenu->m_hMenu != NULL)
        ::CheckMenuItem(pMenu->m_hMenu, ID_KEEP_ON_TOP, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
}

// Applet menu "Keep on top": toggles it.
// 0x00407750
void CGraveyardSheet::OnOnTop()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}

// Applet menu "Hide": minimises the window.
// 0x00407770: applet menu "Hide" (the bytes of CBaseSheet::OnHideButton, folded with it: see the file comment)
void CGraveyardSheet::OnHide()
{
    ShowWindow(SW_MINIMIZE);
}

// Adds the secret Groovy tab (once), unlocked by a special epitaph on the New Deaths tab.
// 0x00407780: the Groovy page is added once (later easter-egg epitaphs do nothing)
void CGraveyardSheet::AddGroovyPage()
{
    if (!m_groovyAdded) {
        m_groovyAdded = TRUE;
        AddPage(&m_groovy);
    }
}

// The New Deaths tab registered a death: refresh the Graveyard list.
// 0x004077b0: a death was registered on the New Deaths page: the Graveyard page re-reads its list if its window exists
LRESULT CGraveyardSheet::OnDeathRegistered(WPARAM wParam, LPARAM lParam)
{
    // FIXED (was ORIGINAL QUIRK): removed redundant m_hWnd check (Refresh checks m_hWnd itself).
    m_graveyard.Refresh();
    return 0;
}
