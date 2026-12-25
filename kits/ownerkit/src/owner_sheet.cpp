// OwnerKit.exe's own property sheet, the kit's main window: adds the five pages once the game is connected and keeps them
// in step with the creature selected in the game. Class declaration: src/owner_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(COwnerSheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00408e70 scalar deleting destructor, the catch funclet 0x00408ff1;
// 0x00408d50 the module's copy of CStatic's scalar deleting destructor (COwnerPage's CStatic members); 0x00409400 /
// 0x00409420 the module's copies of CMenu's scalar deleting destructor and inline destructor (OnInitDialog's CMenu).
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x00401390) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00401640); the class record and the message map reference those functions.
// OnInitMenu and OnOnTop are byte-identical to BreedersKit.exe's CBreedersSheet members. Differences from CBreedersSheet:
// an unused CString in OnInitDialog (as HealthKit.exe's CHealthSheet), five pages (six tab icons, cyan mask), a SetPaused
// override and OnMessage7 / OnMessage9 overrides.
#include <windows.h>
#include "owner_sheet.h"
#include "kit.h"

// RE_CLASS(COwnerSheet)
// RE_HOOK(GetRuntimeClass, 0x00408d70)
// RE_HOOK(COwnerSheet, 0x00408d80)
// RE_HOOK(~COwnerSheet, 0x00408e90)
// RE_HOOK(GetMessageMap, 0x00408f50)
// RE_HOOK(OnInitDialog, 0x00408f60)
// RE_HOOK(OnGameConnected, 0x00409060)
// RE_HOOK(SetPaused, 0x004092b0)
// RE_HOOK(OnMessage6, 0x004092c0)
// RE_HOOK(OnMessage8, 0x00409310)
// RE_HOOK(OnMessage7, 0x00409360)
// RE_HOOK(OnMessage9, 0x00409390)
// RE_HOOK(OnInitMenu, 0x004093b0)
// RE_HOOK(OnOnTop, 0x004093e0)

// Resource ids (OwnerKit.exe resources).
enum {
    IDD_COVER = 0x81,                  // the cover page's dialog template
    IDR_APPLET_MENU = 0x87,            // the sheet's menu, unless HKCU ...\1.0 has "NoAppletMenus"
    IDB_TAB_ICONS = 0x89,              // the 16x16 tab icons, cyan background
    ID_KEEP_ON_TOP = 0x8008,           // applet menu commands
    ID_HIDE = 0x8009
};
static const char kCoverImage[] = "Owner.bmp";
static const char kSettingsKey[] = "OwnerKit";
static const char kSettingsVersion[] = "1.0";
static const COLORREF TAB_ICON_MASK = RGB(0x00, 0xff, 0xff);
static const int TAB_ICON_SIZE = 16;
static const int TAB_ICON_GROW = 8;
static const int TAB_COUNT = 6;        // the cover page and the five kit pages

static CRuntimeClass* __stdcall COwnerSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall COwnerSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass COwnerSheet::classCOwnerSheet = {
    "COwnerSheet", sizeof(COwnerSheet), 0xFFFF, NULL, &COwnerSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY COwnerSheet::_messageEntries[] = {
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&COwnerSheet::OnInitMenu},
    {WM_COMMAND, 0, ID_KEEP_ON_TOP, ID_KEEP_ON_TOP, 12 /* AfxSig_vv */, (AFX_PMSG)&COwnerSheet::OnOnTop},
    {WM_COMMAND, 0, ID_HIDE, ID_HIDE, 12 /* AfxSig_vv */, (AFX_PMSG)&COwnerSheet::OnHideButton},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP COwnerSheet::messageMap = {&COwnerSheet_GetBaseMessageMap, &COwnerSheet::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x00408d70
CRuntimeClass* COwnerSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(COwnerSheet);
}

// Sets the registry key ("OwnerKit\1.0") and adds the cover page; the other pages wait for the game.
// 0x00408d80
COwnerSheet::COwnerSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, kSettingsKey, kSettingsVersion)
{
    m_cover.Init(this, IDD_COVER, kCoverImage);
    AddPage(&m_cover);
}

// Nothing to do: the pages clean themselves up.
// 0x00408e90
COwnerSheet::~COwnerSheet()
{
}

// MFC message-map plumbing.
// 0x00408f50
const AFX_MSGMAP* COwnerSheet::GetMessageMap() const
{
    return &COwnerSheet::messageMap;
}

// Dialog set-up: attaches the applet menu (unless the player turned applet menus off).
// 0x00408f60: the applet menu; a failure is reported and the dialog is initialised anyway
BOOL COwnerSheet::OnInitDialog()
{
    // FIXED (was ORIGINAL QUIRK): removed unused local CString.
    CMenu menu;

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

// Called once the game is connected: adds the five pages and gives each tab its icon.
// 0x00409060: the five kit pages are added with the tab icons (nothing is loaded first: always TRUE). The life-span page
// comes before the family page in the sheet but after it in the tab order.
BOOL COwnerSheet::OnGameConnected(GameLink* game)
{
    TCITEM item;
    item.mask = TCIF_IMAGE;
    CBitmap bitmap;

    m_owner.SetSheet(this);
    m_certificate.SetSheet(this);
    m_family.SetSheet(this);
    m_lifeSpan.SetSheet(this);
    m_photo.SetSheet(this);
    AddPage(&m_owner);
    AddPage(&m_family);
    AddPage(&m_lifeSpan);
    AddPage(&m_certificate);
    AddPage(&m_photo);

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

// Game message 10 (pause state): nothing beyond the base.
// 0x004092b0: only the base behaviour
void COwnerSheet::SetPaused(BOOL paused)
{
    CBaseSheet::SetPaused(paused);
}

// Game message 6: refreshes every page for the new creature.
// 0x004092c0: another creature was selected in the game
void COwnerSheet::OnMessage6()
{
    CBaseSheet::OnMessage6();
    m_owner.Update();
    m_certificate.Update();
    m_family.Update();
    m_photo.Update();
    m_lifeSpan.Update();
}

// Game message 8: refreshes every page.
// 0x00409310
void COwnerSheet::OnMessage8()
{
    CBaseSheet::OnMessage8();
    m_owner.Update();
    m_certificate.Update();
    m_family.Update();
    m_photo.Update();
    m_lifeSpan.Update();
}

// Game message 7: refreshes the pages read from the history files (certificate, family, life span).
// 0x00409360
void COwnerSheet::OnMessage7()
{
    CBaseSheet::OnMessage7();
    m_certificate.Update();
    m_family.Update();
    m_lifeSpan.Update();
}

// Game message 9: refreshes the life-span list (a new life event, presumably).
// 0x00409390
void COwnerSheet::OnMessage9()
{
    CBaseSheet::OnMessage9();
    m_lifeSpan.Update();
}

// WM_INITMENU: ticks "Keep on top" to match the window state.
// 0x004093b0
void COwnerSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    if (pMenu != NULL)
        ::CheckMenuItem(pMenu->m_hMenu, ID_KEEP_ON_TOP, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
}

// Applet menu "Keep on top": toggles it.
// 0x004093e0
void COwnerSheet::OnOnTop()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}
