// ObservationKit.exe's main window: the property sheet with the Cover, Details and Alarms pages. It adds the applet
// menu, resizable tabs (the Details page may be resized) and context help on top of CBaseSheet.
// Class declaration: src/observation_sheet.h. Shaped like ChroniclesKit's CChroniclesSheet. Expanded from IMPLEMENT_DYNAMIC(CObservationSheet, CBaseSheet) and
// BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x00407fc0 scalar deleting
// destructor; 0x004086d0 the CMenu scalar deleting destructor (library code).
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x00407ed0) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00408070); the class record and message map reference those functions.
// SetPaused, OnMessage6 and OnMessage8 are not overridden (the vtable holds CBaseSheet's).
#include <windows.h>
#include "observation_sheet.h"
#include "kit.h"

// RE_CLASS(CObservationSheet)
// RE_HOOK(GetRuntimeClass, 0x00407ee0)
// RE_HOOK(CObservationSheet, 0x00407ef0)
// RE_HOOK(~CObservationSheet, 0x00407fe0)
// RE_HOOK(GetMessageMap, 0x00408080)
// RE_HOOK(OnInitDialog, 0x00408090)
// RE_HOOK(OnGameConnected, 0x00408210)
// RE_HOOK(OnHelpInfo, 0x004083f0)
// RE_HOOK(OnContextMenu, 0x00408400)
// RE_HOOK(OnCreate, 0x00408420)
// RE_HOOK(OnSize, 0x00408450)
// RE_HOOK(OnMessage7, 0x00408580)
// RE_HOOK(OnInitMenu, 0x004085a0)
// RE_HOOK(OnOnTop, 0x004085d0)
// RE_HOOK(RestoreSize, 0x004085f0)
// RE_HOOK(OnGetMinMaxInfo, 0x00408610)

// 0x0040f5e8: WinHelp context ids for the sheet's controls (control id, help id; zero-terminated)
static const DWORD g_helpIds[] = {1, 1, 2, 2, 0, 0};

static CRuntimeClass* __stdcall CObservationSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall CObservationSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass CObservationSheet::classCObservationSheet = {
    "CObservationSheet", sizeof(CObservationSheet), 0xFFFF, NULL, &CObservationSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CObservationSheet::_messageEntries[] = {
    {WM_HELP, 0, 0, 0, 42 /* AfxSig_bHELPINFO */, (AFX_PMSG)(BOOL (CCmdTarget::*)(HELPINFO*))&CObservationSheet::OnHelpInfo},
    {WM_CONTEXTMENU, 0, 0, 0, 25 /* AfxSig_vWp */, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*, CPoint))&CObservationSheet::OnContextMenu},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CObservationSheet::OnCreate},
    {WM_SIZE, 0, 0, 0, 17 /* AfxSig_vwii */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CObservationSheet::OnSize},
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CObservationSheet::OnInitMenu},
    {WM_COMMAND, 0, 0x8008, 0x8008, 12 /* AfxSig_vv */, (AFX_PMSG)&CObservationSheet::OnOnTop},
    {WM_COMMAND, 0, 0x8009, 0x8009, 12 /* AfxSig_vv */, (AFX_PMSG)&CObservationSheet::OnHideButton},  // menu "Hide"
    {WM_GETMINMAXINFO, 0, 0, 0, 31 /* AfxSig_vs */, (AFX_PMSG)(void (CCmdTarget::*)(MINMAXINFO*))&CObservationSheet::OnGetMinMaxInfo},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CObservationSheet::messageMap = {&CObservationSheet_GetBaseMessageMap, &CObservationSheet::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x00407ee0
CRuntimeClass* CObservationSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CObservationSheet);
}

// Builds the sheet with only the cover page (Observation.bmp); the other pages follow once the game is connected.
// 0x00407ef0
CObservationSheet::CObservationSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, "ObservationKit", "1.0")
{
    m_cover.Init(this, 0x82, "Observation.bmp");
    AddPage(&m_cover);
    m_value23f4 = 0;
    m_tabMarginX = 0;
    m_tabMarginY = 0;
    m_maxWidth = -1;
    m_maxHeight = -1;
}

// Nothing to do: the members clean themselves up.
// 0x00407fe0
CObservationSheet::~CObservationSheet()
{
}

// MFC message-map plumbing.
// 0x00408080
const AFX_MSGMAP* CObservationSheet::GetMessageMap() const
{
    return &CObservationSheet::messageMap;
}

// Adds the applet menu (unless turned off), then measures the tab control's margins and the starting window size.
// 0x00408090
BOOL CObservationSheet::OnInitDialog()
{
    CMenu menu;
    CString text;

    try
    {
        if (AppletMenusEnabled())
        {
            HMENU hMenu = ::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(0x87), RT_MENU), MAKEINTRESOURCE(0x87));
            if (hMenu != NULL)
            {
                menu.Attach(hMenu);
                ::SetMenu(m_hWnd, menu.GetSafeHmenu());
                menu.Detach();
            }
        }
    }
    catch (CKitException e)
    {
        e.Show();
        return FALSE;
    }

    BOOL result = CBaseSheet::OnInitDialog();

    // remember how much of the client area the tab control does not cover, and the initial window size
    RECT client;
    RECT tab;
    ::GetClientRect(m_hWnd, &client);
    CWnd* tabControl = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
    if (tabControl != NULL)
    {
        ::GetWindowRect(tabControl->m_hWnd, &tab);
        m_tabMarginX = (client.right - client.left) - (tab.right - tab.left);
        m_tabMarginY = (client.bottom - client.top) - (tab.bottom - tab.top);
    }

    ::GetWindowRect(m_hWnd, &client);
    m_maxWidth = client.right - client.left;
    m_maxHeight = client.bottom - client.top;
    return result;
}

// Game connected: adds the Details and Alarms pages and gives the three tabs their icons.
// 0x00408210
BOOL CObservationSheet::OnGameConnected(GameLink* game)
{
    CBitmap bitmap;
    TCITEM item;

    try
    {
        item.mask = TCIF_IMAGE;

        m_details.SetSheet(this);
        AddPage(&m_details);
        m_alarms.SetSheet(this);
        AddPage(&m_alarms);

        if (m_images.Create(16, 16, 0x19, 0, 8))
        {
            if (bitmap.Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(0x88), RT_BITMAP), MAKEINTRESOURCE(0x88))))
            {
                if (ImageList_AddMasked(m_images.m_hImageList, (HBITMAP)bitmap.GetSafeHandle(), 0xff00) != -1)
                {
                    // FIXED (was ORIGINAL QUIRK): removed redundant item.mask = TCIF_IMAGE assignment
                    CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
                    // create every page's window before the tab icons are set
                    SetActivePage(2);
                    SetActivePage(0);
                    if (tab != NULL)
                    {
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
    }
    catch (CKitException e)
    {
        e.Show();
    }

    return TRUE;
}

// WM_HELP: default handling.
// 0x004083f0
BOOL CObservationSheet::OnHelpInfo(HELPINFO* pHelpInfo)
{
    return CWnd::OnHelpInfo(pHelpInfo);
}

// Right-click: shows the "What's this?" help from GEN32.HLP for the sheet's controls.
// 0x00408400
void CObservationSheet::OnContextMenu(CWnd* pWnd, CPoint point)
{
    ::WinHelp(m_hWnd, "GEN32.HLP", HELP_CONTEXTMENU, (DWORD_PTR)g_helpIds);
}

// WM_CREATE: as the base sheet, plus a resizable frame.
// 0x00408420
int CObservationSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CBaseSheet::OnCreate(lpCreateStruct) == -1)
    {
        return -1;
    }
    ModifyStyle(0, WS_THICKFRAME);
    return 0;
}

// WM_SIZE: stretches the tab control and every created page with the window.
// 0x00408450
void CObservationSheet::OnSize(UINT nType, int cx, int cy)
{
    if (::IsWindowVisible(m_hWnd) && nType == SIZE_RESTORED)
    {
        // the tab control fills the client area less the margins measured by OnInitDialog,
        // and every created page fills the tab control's display area
        RECT rect;
        ::GetClientRect(m_hWnd, &rect);
        CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
        if (tab != NULL)
        {
            tab->SetWindowPos(NULL, 0, 0, (rect.right - m_tabMarginX) - rect.left, (rect.bottom - m_tabMarginY) - rect.top,
                              SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            ::GetWindowRect(tab->m_hWnd, &rect);
            ::SendMessage(tab->m_hWnd, TCM_ADJUSTRECT, FALSE, (LPARAM)&rect);
            for (int i = 0; i < GetPageCount(); i++)
            {
                CPropertyPage* page = GetPage(i);
                if (page != NULL && page->m_hWnd != NULL)
                {
                    page->SetWindowPos(NULL, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                                       SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                }
            }
        }
    }
    CBaseSheet::OnSize(nType, cx, cy);
}

// Game message 7: as the base sheet, then refreshes the Alarms page if it exists.
// 0x00408580
void CObservationSheet::OnMessage7()
{
    CBaseSheet::OnMessage7();
    if (m_alarms.m_hWnd != NULL)
    {
        m_alarms.Refresh();
    }
}

// Ticks the menu's Keep-on-top item to match the current state.
// 0x004085a0
void CObservationSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    if (pMenu != NULL && pMenu->m_hMenu != NULL)
        ::CheckMenuItem(pMenu->m_hMenu, 0x8008, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
}

// Menu command 0x8008: toggles Keep on top.
// 0x004085d0
void CObservationSheet::OnOnTop()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}

// Puts the window back to the size measured by OnInitDialog (used when leaving the Details page).
// 0x004085f0
void CObservationSheet::RestoreSize()
{
    SetWindowPos(NULL, 0, 0, m_maxWidth, m_maxHeight, SWP_NOMOVE | SWP_NOZORDER);
}

// Fixes the window size, except on the Details tab where it may grow and may shrink to half its height.
// 0x00408610
void CObservationSheet::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    // the window keeps its initial size; on the Details tab (index 1) only a minimum is set
    // FIXED (was ORIGINAL QUIRK): test m_hWnd != NULL before sending PSM_GETTABCONTROL to it
    if (lpMMI != NULL && m_hWnd != NULL && m_maxWidth != -1 && m_maxHeight != -1)
    {
        CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
        if (tab != NULL)
        {
            if (::SendMessage(tab->m_hWnd, TCM_GETCURSEL, 0, 0) == 1)
            {
                lpMMI->ptMinTrackSize.x = m_maxWidth - 0x20;
                lpMMI->ptMinTrackSize.y = m_maxHeight / 2;
                Default();
                return;
            }
            lpMMI->ptMinTrackSize.x = m_maxWidth;
            lpMMI->ptMinTrackSize.y = m_maxHeight;
            lpMMI->ptMaxTrackSize.x = m_maxWidth;
            lpMMI->ptMaxTrackSize.y = m_maxHeight;
        }
    }
    Default();
}
