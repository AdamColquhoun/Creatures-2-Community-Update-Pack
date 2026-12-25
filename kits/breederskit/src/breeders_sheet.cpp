// BreedersKit.exe's own property sheet: adds the pages, the tab icons and the applet menu, and passes creature changes on
// to the reproductive page. Class declaration: src/breeders_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CBreedersSheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404ac0 scalar deleting destructor, the catch funclet 0x00404c07;
// 0x00404eb0 / 0x00404ed0 the module's copies of CMenu's scalar deleting destructor and inline destructor (OnInitDialog's
// CMenu).
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x00401b30) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00401de0); the class record and the message map reference those functions.
// OnInitMenu and OnOnTop are byte-identical to HealthKit.exe's CHealthSheet members. Differences from CHealthSheet: no
// unused CString in OnInitDialog, two pages (three tab icons), the message map entries in the opposite order.
#include <windows.h>
#include "breeders_sheet.h"
#include "kit.h"

// RE_CLASS(CBreedersSheet)
// RE_HOOK(GetRuntimeClass, 0x004049f0)
// RE_HOOK(CBreedersSheet, 0x00404a00)
// RE_HOOK(~CBreedersSheet, 0x00404ae0)
// RE_HOOK(GetMessageMap, 0x00404b70)
// RE_HOOK(OnInitDialog, 0x00404b80)
// RE_HOOK(OnGameConnected, 0x00404c60)
// RE_HOOK(OnMessage6, 0x00404e20)
// RE_HOOK(OnMessage8, 0x00404e40)
// RE_HOOK(OnInitMenu, 0x00404e60)
// RE_HOOK(OnOnTop, 0x00404e90)

// Resource ids (BreedersKit.exe resources).
enum {
    IDD_COVER = 0x81,                  // the cover page's dialog template
    IDB_TAB_ICONS = 0x84,              // the 16x16 tab icons, green background
    IDR_APPLET_MENU = 0x87,            // the sheet's menu, unless HKCU ...\1.0 has "NoAppletMenus"
    ID_KEEP_ON_TOP = 0x8008,           // applet menu commands
    ID_HIDE = 0x8009
};
static const COLORREF TAB_ICON_MASK = RGB(0x00, 0xff, 0x00);
static const int TAB_ICON_SIZE = 16;
static const int TAB_ICON_GROW = 8;
static const int TAB_COUNT = 3;        // the cover page and the two breeding pages

static CRuntimeClass* __stdcall CBreedersSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall CBreedersSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass CBreedersSheet::classCBreedersSheet = {
    "CBreedersSheet", sizeof(CBreedersSheet), 0xFFFF, NULL, &CBreedersSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBreedersSheet::_messageEntries[] = {
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CBreedersSheet::OnInitMenu},
    {WM_COMMAND, 0, ID_KEEP_ON_TOP, ID_KEEP_ON_TOP, 12 /* AfxSig_vv */, (AFX_PMSG)&CBreedersSheet::OnOnTop},
    {WM_COMMAND, 0, ID_HIDE, ID_HIDE, 12 /* AfxSig_vv */, (AFX_PMSG)&CBreedersSheet::OnHideButton},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBreedersSheet::messageMap = {&CBreedersSheet_GetBaseMessageMap, &CBreedersSheet::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x004049f0
CRuntimeClass* CBreedersSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBreedersSheet);
}

// Registry key "BreedersKit\1.0"; only the cover page exists until the game is connected.
// 0x00404a00
CBreedersSheet::CBreedersSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, "BreedersKit", "1.0")
{
    m_cover.Init(this, IDD_COVER, "SexCover.bmp");
    AddPage(&m_cover);
}

// Nothing to do: the members clean themselves up.
// 0x00404ae0
CBreedersSheet::~CBreedersSheet()
{
}

// MFC message-map plumbing.
// 0x00404b70
const AFX_MSGMAP* CBreedersSheet::GetMessageMap() const
{
    return &CBreedersSheet::messageMap;
}

// Loads the applet menu (unless turned off), then does the base set-up.
// 0x00404b80: the applet menu; a failure is reported and the dialog is initialised anyway
BOOL CBreedersSheet::OnInitDialog()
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

// Adds the breeding pages and the tab icons once the game is connected.
// 0x00404c60: the two breeding pages are added with the tab icons (nothing is loaded first: always TRUE)
BOOL CBreedersSheet::OnGameConnected(GameLink* game)
{
    TCITEM item;
    item.mask = TCIF_IMAGE;
    CBitmap bitmap;

    m_reproductive.SetSheet(this);
    m_aphrodisiac.SetSheet(this);
    AddPage(&m_reproductive);
    AddPage(&m_aphrodisiac);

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

// The selected creature changed: the reproductive page starts again on the new one.
// 0x00404e20: another creature was selected in the game
void CBreedersSheet::OnMessage6()
{
    CBaseSheet::OnMessage6();
    m_reproductive.OnCreatureChanged();
}

// Game message 8: the reproductive page re-reads the creature too.
// 0x00404e40
void CBreedersSheet::OnMessage8()
{
    CBaseSheet::OnMessage8();
    m_reproductive.OnCreatureChanged();
}

// WM_INITMENU: ticks "Keep on top" in the applet menu when it is on.
// 0x00404e60
void CBreedersSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    if (pMenu != NULL && pMenu->m_hMenu != NULL) {
        ::CheckMenuItem(pMenu->m_hMenu, ID_KEEP_ON_TOP, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
    }
}

// Applet menu "Keep on top": toggles it.
// 0x00404e90
void CBreedersSheet::OnOnTop()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}
