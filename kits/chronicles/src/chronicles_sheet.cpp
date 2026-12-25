// ChroniclesKit.exe's own window: sets up its pages, tab icons and applet menu, and passes game events
// on to the statistics page. Class declaration: src/chronicles_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CChroniclesSheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004054e0 scalar deleting destructor. Library code:
// 0x004058e0 / 0x00405900 CMenu scalar deleting destructor and destructor.
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x004015c0) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00401870); the class record and message map reference those functions.
#include <windows.h>
#include "chronicles_sheet.h"
#include "kit.h"

// RE_CLASS(CChroniclesSheet)
// RE_HOOK(GetRuntimeClass, 0x00405410)
// RE_HOOK(CChroniclesSheet, 0x00405420)
// RE_HOOK(~CChroniclesSheet, 0x00405500)
// RE_HOOK(GetMessageMap, 0x00405590)
// RE_HOOK(OnInitDialog, 0x004055a0)
// RE_HOOK(OnGameConnected, 0x00405690)
// RE_HOOK(SetPaused, 0x00405850)
// RE_HOOK(OnMessage6, 0x00405860)
// RE_HOOK(OnMessage8, 0x00405870)
// RE_HOOK(OnInitMenu, 0x00405890)
// RE_HOOK(OnOnTop, 0x004058c0)

// Resources and command ids.
static const UINT IDD_COVER = 0x81;            // the cover page's dialog template
static const UINT IDB_TAB_ICONS = 0x83;        // three 16x16 tab icons on a green (masked) background
static const UINT IDR_APPLET_MENU = 0x87;      // the applet menu (shown unless "NoAppletMenus" is set)
static const UINT ID_ON_TOP = 0x8008;          // applet menu: Keep on top
static const UINT ID_HIDE = 0x8009;            // applet menu: Hide

static const int kIconSize = 16;
static const UINT kImageListFlags = 0x19;      // ILC_COLOR24 | ILC_MASK
static const int kImageListGrow = 4;
static const COLORREF kIconMaskColour = RGB(0, 255, 0);
static const int kTabCount = 3;                // Cover, Statistics, Historical

static CRuntimeClass* __stdcall CChroniclesSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall CChroniclesSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass CChroniclesSheet::classCChroniclesSheet = {
    "CChroniclesSheet", sizeof(CChroniclesSheet), 0xFFFF, NULL, &CChroniclesSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CChroniclesSheet::_messageEntries[] = {
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CChroniclesSheet::OnInitMenu},
    {WM_COMMAND, 0, ID_ON_TOP, ID_ON_TOP, 12 /* AfxSig_vv */, (AFX_PMSG)&CChroniclesSheet::OnOnTop},
    {WM_COMMAND, 0, ID_HIDE, ID_HIDE, 12 /* AfxSig_vv */, (AFX_PMSG)&CChroniclesSheet::OnHideButton},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CChroniclesSheet::messageMap = {&CChroniclesSheet_GetBaseMessageMap, &CChroniclesSheet::_messageEntries[0]};

// CBitmap::LoadBitmap(UINT) (afxwin.inl), not modelled in src/mfc_min.h
static BOOL LoadBitmapResource(CBitmap& bitmap, UINT id)
{
    return bitmap.Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(id), RT_BITMAP), MAKEINTRESOURCE(id)));
}

// Returns the class record for MFC run-time type checks.
// 0x00405410
CRuntimeClass* CChroniclesSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CChroniclesSheet);
}

// Builds the window with the cover page only; the other two are added once the game is connected.
// 0x00405420
CChroniclesSheet::CChroniclesSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, "ChroniclesKit", "1.0")
{
    m_cover.Init(this, IDD_COVER, "ChroniclesCover.bmp");
    AddPage(&m_cover);
}

// The members' destructors do all the work.
// 0x00405500
CChroniclesSheet::~CChroniclesSheet()
{
}

// Returns this class's message map (menu set-up, Keep on top, Hide).
// 0x00405590
const AFX_MSGMAP* CChroniclesSheet::GetMessageMap() const
{
    return &CChroniclesSheet::messageMap;
}

// Attaches the applet menu to the window (unless switched off), then does the base set-up.
// 0x004055a0
BOOL CChroniclesSheet::OnInitDialog()
{
    CMenu menu;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local

    try {
        if (AppletMenusEnabled()) {
            if (menu.LoadMenu(IDR_APPLET_MENU)) {
                SetMenu(&menu);
                menu.Detach();  // the window owns the menu now
            }
        }
    } catch (CKitException e) {
        e.Show();
    }

    return CBaseSheet::OnInitDialog();
}

// Once the game is connected: adds the Statistics and Historical pages and gives the three tabs their icons.
// 0x00405690
BOOL CChroniclesSheet::OnGameConnected(GameLink* game)
{
    CBitmap bitmap;
    TCITEM item;

    item.mask = TCIF_IMAGE;

    m_stats.SetSheet(this);
    m_history.SetSheet(this);
    AddPage(&m_stats);
    AddPage(&m_history);

    if (m_images.Create(kIconSize, kIconSize, kImageListFlags, 0, kImageListGrow) &&
        LoadBitmapResource(bitmap, IDB_TAB_ICONS) &&
        ImageList_AddMasked(m_images.m_hImageList, (HBITMAP)bitmap.GetSafeHandle(), kIconMaskColour) != -1) {
        // CPropertySheet::GetTabControl, CTabCtrl::SetImageList / SetItem (MFC inlines)
        item.mask = TCIF_IMAGE;
        CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
        if (tab != NULL) {
            CImageList::FromHandle((HIMAGELIST)::SendMessage(tab->m_hWnd, TCM_SETIMAGELIST, 0, (LPARAM)m_images.GetSafeHandle()));
            for (int i = 0; i < kTabCount; ++i) {
                item.iImage = i;
                ::SendMessage(tab->m_hWnd, TCM_SETITEM, i, (LPARAM)&item);
            }
        }
    }

    return TRUE;
}

// Game paused or resumed: as the base sheet (the override adds nothing).
// 0x00405850
void CChroniclesSheet::SetPaused(BOOL paused)
{
    CBaseSheet::SetPaused(paused);
}

// Game event 6: as the base sheet (the override adds nothing).
// 0x00405860
void CChroniclesSheet::OnMessage6()
{
    CBaseSheet::OnMessage6();
}

// Game event 8: also refreshes the statistics page's scores.
// 0x00405870
void CChroniclesSheet::OnMessage8()
{
    CBaseSheet::OnMessage8();
    m_stats.UpdateScores();
}

// WM_INITMENU (CWnd::OnInitMenu), then ticks Keep on top to match the sheet.
// 0x00405890
void CChroniclesSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    if (pMenu != NULL && pMenu->m_hMenu != NULL) {
        ::CheckMenuItem(pMenu->m_hMenu, ID_ON_TOP, m_onTop ? MF_CHECKED : MF_UNCHECKED);
    }
}

// Applet menu Keep on top: toggles the state.
// 0x004058c0
void CChroniclesSheet::OnOnTop()
{
    SetOnTop(!m_onTop);
}
