// NeuroscienceKit.exe main window: the kit's property sheet with its four pages (cover, brain Activity, brain Layout and
// Decisions). It adds the brain pages once the game is connected and reloads them when the selected creature changes.
// Functions 0x004092d0..0x00409a10. Class declaration: src/neuroscience_sheet.h; base class src/base_sheet.h.
#include <windows.h>
#include "neuroscience_sheet.h"
#include "kit.h"

// RE_CLASS(CNeuroScienceSheet)
// RE_HOOK(GetRuntimeClass, 0x004092d0)
// RE_HOOK(CNeuroScienceSheet, 0x004092e0)
// RE_HOOK(~CNeuroScienceSheet, 0x004093d0)
// RE_HOOK(_GetBaseMessageMap, 0x00409470)
// RE_HOOK(GetMessageMap, 0x00409480)
// RE_HOOK(OnGameConnected, 0x00409490)
// RE_HOOK(OnMessage6, 0x00409670)
// RE_HOOK(OnMessage8, 0x00409690)
// RE_HOOK(OnCreate, 0x004096b0)
// RE_HOOK(OnInitDialog, 0x004096d0)
// RE_HOOK(OnSize, 0x00409820)
// RE_HOOK(OnInitMenu, 0x00409950)
// RE_HOOK(OnOnTopButton, 0x00409980)

namespace {
enum { IDD_COVER = 0x84, IDB_TAB_ICONS = 0xab, IDR_APPLET_MENU = 0x87,
       ID_KEEP_ON_TOP = 0x8008 };
static const char kSettingsKey[] = "NeuroScienceKit";
static const char kSettingsVersion[] = "1.0";
static const char kCoverImage[] = "NeuroScience.bmp";
static const COLORREF kTabMask = RGB(0, 255, 255);

struct NeuroTabItem {
    UINT mask;
    DWORD state;
    DWORD stateMask;
    LPSTR text;
    int textLength;
    int image;
    LPARAM parameter;
};

CRuntimeClass* __stdcall CNeuroScienceSheet_GetBaseClass()
{
    return RUNTIME_CLASS(CBaseSheet);
}
}

const CRuntimeClass CNeuroScienceSheet::classCNeuroScienceSheet = {
    "CNeuroScienceSheet", sizeof(CNeuroScienceSheet), 0xFFFF, NULL,
    &CNeuroScienceSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CNeuroScienceSheet::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */,
     (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CNeuroScienceSheet::OnCreate},
    {WM_SIZE, 0, 0, 0, 17 /* AfxSig_vwii */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CNeuroScienceSheet::OnSize},
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */,
     (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CNeuroScienceSheet::OnInitMenu},
    {WM_COMMAND, 0, ID_KEEP_ON_TOP, ID_KEEP_ON_TOP, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CNeuroScienceSheet::OnOnTopButton},
    {WM_COMMAND, 0, 0x8009, 0x8009, 12 /* AfxSig_vv */, (AFX_PMSG)&CBaseSheet::OnHideButton},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNeuroScienceSheet::messageMap = {
    &CNeuroScienceSheet::_GetBaseMessageMap, &CNeuroScienceSheet::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x004092d0
CRuntimeClass* CNeuroScienceSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CNeuroScienceSheet);
}

// Creates the sheet with only the cover page; the brain pages are added once the game is connected.
// 0x004092e0
CNeuroScienceSheet::CNeuroScienceSheet(LPCSTR caption, CWnd* parentWnd)
    : CBaseSheet(caption, parentWnd, kSettingsKey, kSettingsVersion)
{
    m_pageOffsetX = 0;
    m_pageOffsetY = 0;
    m_cover.Init(this, IDD_COVER, kCoverImage);
    AddPage(&m_cover);
}

// Nothing to do: the pages and image list are members and clean themselves up.
// 0x004093d0
CNeuroScienceSheet::~CNeuroScienceSheet()
{
    // The compiler emits reverse member teardown: m_images, m_decisions, m_layout, m_activity, m_cover, then CBaseSheet.
    // The observed calls are 0x40a49e, 0x4078a0, 0x405970, 0x403fc0, 0x4074c0, and 0x401530.
}

// MFC message-map plumbing: the base map is CBaseSheet's.
// 0x00409470 (folded base-map getter in this sheet's object)
const AFX_MSGMAP* __stdcall CNeuroScienceSheet::_GetBaseMessageMap()
{
    return &CBaseSheet::messageMap;
}

// MFC message-map plumbing.
// 0x00409480
const AFX_MSGMAP* CNeuroScienceSheet::GetMessageMap() const
{
    return &CNeuroScienceSheet::messageMap;
}

// Adds the Activity, Layout and Decisions pages once the game answers, and gives every tab its icon.
// 0x00409490: install the three game-backed pages and, when the tab image list loads, assign icons.
BOOL CNeuroScienceSheet::OnGameConnected(GameLink*)
{
    m_activity.SetSheet(this);
    AddPage(&m_activity);
    m_layout.SetSheet(this);
    AddPage(&m_layout);
    m_decisions.SetSheet(this);
    AddPage(&m_decisions);

    CBitmap bitmap;
    if (m_images.Create(16, 16, ILC_COLOR24 | ILC_MASK, 0, 8)) {
        if (bitmap.LoadBitmap(IDB_TAB_ICONS) && m_images.Add(&bitmap, kTabMask) != -1) {
            CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
            if (tab != NULL) {
                CImageList::FromHandle((HIMAGELIST)::SendMessage(
                    tab->m_hWnd, TCM_SETIMAGELIST, 0, (LPARAM)m_images.GetSafeHandle()));
                NeuroTabItem item = {};
                item.mask = TCIF_IMAGE;
                static const int imageIndices[] = {0, 2, 3, 4};  // cover, Activity, Layout, Decisions (image 1 of the strip is unused)
                for (int page = 0; page < 4; ++page) {
                    item.image = imageIndices[page];
                    ::SendMessage(tab->m_hWnd, TCM_SETITEM, page, (LPARAM)&item);
                }
            }
        }
    }
    return TRUE;
}

// Game message 6 (another creature selected): updates the caption, then reloads both brain pages.
// 0x00409670
void CNeuroScienceSheet::OnMessage6()
{
    CBaseSheet::OnMessage6();
    m_activity.Refresh();
    m_layout.Refresh();
}

// Game message 8: updates the caption, then reloads both brain pages.
// 0x00409690
void CNeuroScienceSheet::OnMessage8()
{
    CBaseSheet::OnMessage8();
    m_activity.Refresh();
    m_layout.Refresh();
}

// WM_CREATE: the base sheet's set-up.
// 0x004096b0
int CNeuroScienceSheet::OnCreate(LPCREATESTRUCT createStruct)
{
    return CBaseSheet::OnCreate(createStruct) == -1 ? -1 : 0;
}

// Adds the menu bar (unless the player turned applet menus off) and records the tab control's margins for OnSize.
// 0x004096d0: show the optional applet menu and remember the tab control's unused right/bottom margins.
BOOL CNeuroScienceSheet::OnInitDialog()
{
    CMenu menu;
    // FIXED (was ORIGINAL BUG): initialise result to FALSE so an early CKitException returns FALSE rather than garbage
    BOOL result = FALSE;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local
    try {  // FuncInfo 0x40f298: try state 2 covers the whole body, the base OnInitDialog included
        if (AppletMenusEnabled()) {
            menu.Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(IDR_APPLET_MENU), RT_MENU),
                                   MAKEINTRESOURCE(IDR_APPLET_MENU)));
            ::SetMenu(m_hWnd, menu.GetSafeHmenu());
            menu.Detach();
        }
        result = CBaseSheet::OnInitDialog();
        RECT client;
        ::GetClientRect(m_hWnd, &client);
        CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
        if (tab != NULL) {
            RECT tabRect;
            ::GetWindowRect(tab->m_hWnd, &tabRect);
            m_pageOffsetX = (client.right - client.left) - (tabRect.right - tabRect.left);
            m_pageOffsetY = (client.bottom - client.top) - (tabRect.bottom - tabRect.top);
        }
    } catch (CKitException e) {  // catch funclet 0x4097cb, continues at 0x4097dc
        e.Show();
    }
    return result;
}

// WM_SIZE: stretches the tab control and every created page to fill the resized window.
// 0x00409820
void CNeuroScienceSheet::OnSize(UINT type, int cx, int cy)
{
    if (IsWindowVisible(m_hWnd) && type == 0 /* SIZE_RESTORED */) {
        RECT client = {};
        ::GetClientRect(m_hWnd, &client);
        CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
        if (tab != NULL) {
            const int width = (client.right - client.left) - m_pageOffsetX;
            const int height = (client.bottom - client.top) - m_pageOffsetY;
            tab->SetWindowPos(NULL, 0, 0, width, height, SWP_NOZORDER | SWP_NOACTIVATE | 0x02);  // 0x02 = SWP_NOMOVE

            RECT pageRect = {};
            ::GetWindowRect(tab->m_hWnd, &pageRect);
            ::SendMessage(tab->m_hWnd, 0x1328 /* TCM_ADJUSTRECT */, FALSE, (LPARAM)&pageRect);  // the tab's display area: the page size
            const int pageWidth = pageRect.right - pageRect.left;
            const int pageHeight = pageRect.bottom - pageRect.top;
            for (int i = 0; i < GetPageCount(); ++i) {
                CPropertyPage* page = GetPage(i);
                if (page != NULL && page->m_hWnd != NULL)
                    page->SetWindowPos(NULL, 0, 0, pageWidth, pageHeight,
                                       SWP_NOZORDER | SWP_NOACTIVATE | 0x02);
            }
        }
    }
    CBaseSheet::OnSize(type, cx, cy);
}

// WM_INITMENU: ticks "Keep on top" in the menu to match the window.
// 0x00409950
void CNeuroScienceSheet::OnInitMenu(CMenu* menu)
{
    Default();
    if (menu != NULL)
        ::CheckMenuItem(menu->m_hMenu, ID_KEEP_ON_TOP, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
}

// Menu "Keep on top": toggles it.
// 0x00409980
void CNeuroScienceSheet::OnOnTopButton()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}
