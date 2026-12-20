// ScienceKit.exe's own property sheet, the kit's main window: the Cover, Physical, Genetics, Biochemistry and Syringe
// tabs on top of the shared CBaseSheet. It loads the chemical names and groups once the game is connected and tells
// every page when another creature is selected. Class declaration: src/science_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CScienceSheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040e840 scalar deleting destructor; 0x0040e7a0 / 0x0040e7d0
// CChemicalGroup's constructor / destructor and 0x0040e860 CChemicalTable's destructor (the arrays of m_chemicals).
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x00401390) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00401640); the class record and the message map reference those functions.
// OnInitMenu and OnOnTop are byte-identical to ObservationKit.exe's CObservationSheet members.
#include <windows.h>
#include "science_sheet.h"
#include "kit.h"
#include "locale_file.h"

// RE_CLASS(CScienceSheet)
// RE_HOOK(GetRuntimeClass, 0x0040e660)
// RE_HOOK(CScienceSheet, 0x0040e670)
// RE_HOOK(~CScienceSheet, 0x0040e8d0)
// RE_HOOK(GetMessageMap, 0x0040e9c0)
// RE_HOOK(OnInitDialog, 0x0040e9d0)
// RE_HOOK(OnGameConnected, 0x0040eac0)
// RE_HOOK(OnTimer, 0x0040ee80)
// RE_HOOK(OnClose, 0x0040ee90)
// RE_HOOK(OnCreate, 0x0040eea0)
// RE_HOOK(SetPaused, 0x0040eec0)
// RE_HOOK(OnMessage6, 0x0040eed0)
// RE_HOOK(OnMessage8, 0x0040ef10)
// RE_HOOK(OnInitMenu, 0x0040ef50)
// RE_HOOK(OnOnTop, 0x0040ef80)

// Resource ids (ScienceKit.exe resources).
enum {
    IDD_COVER = 0x85,                  // the cover page's dialog template
    IDR_APPLET_MENU = 0x87,            // the sheet's menu, unless HKCU ...\1.0 has "NoAppletMenus"
    IDB_TAB_ICONS = 0x8d,              // five 16x16 tab icons, cyan background
    ID_KEEP_ON_TOP = 0x8008,           // applet menu commands
    ID_HIDE = 0x8009,
    IDS_ERROR_READING_FILE = 0x18c8    // 'Error reading from file "%s"'
};
static const COLORREF TAB_ICON_MASK = RGB(0x00, 0xff, 0xff);

static CRuntimeClass* __stdcall CScienceSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall CScienceSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass CScienceSheet::classCScienceSheet = {
    "CScienceSheet", sizeof(CScienceSheet), 0xFFFF, NULL, &CScienceSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CScienceSheet::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CScienceSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CScienceSheet::OnClose},
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CScienceSheet::OnCreate},
    {WM_COMMAND, 0, ID_KEEP_ON_TOP, ID_KEEP_ON_TOP, 12 /* AfxSig_vv */, (AFX_PMSG)&CScienceSheet::OnOnTop},
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CScienceSheet::OnInitMenu},
    {WM_COMMAND, 0, ID_HIDE, ID_HIDE, 12 /* AfxSig_vv */, (AFX_PMSG)&CScienceSheet::OnHideButton},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CScienceSheet::messageMap = {&CScienceSheet_GetBaseMessageMap, &CScienceSheet::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x0040e660
CRuntimeClass* CScienceSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CScienceSheet);
}

// Settings go under the "ScienceKit\1.0" key; only the cover page exists until the game is connected.
// 0x0040e670
CScienceSheet::CScienceSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, "ScienceKit", "1.0")
{
    m_cover.Init(this, IDD_COVER, "Science.bmp");
    AddPage(&m_cover);
}

// Nothing to do: the pages and tables clean themselves up.
// 0x0040e8d0
CScienceSheet::~CScienceSheet()
{
}

// MFC message-map plumbing.
// 0x0040e9c0
const AFX_MSGMAP* CScienceSheet::GetMessageMap() const
{
    return &CScienceSheet::messageMap;
}

// Adds the applet menu (unless the player turned applet menus off), then the base sheet's set-up.
// 0x0040e9d0
BOOL CScienceSheet::OnInitDialog()
{
    CMenu menu;
    CString text;  // never used (but see the catch block)
    BOOL result;

    try {
        if (AppletMenusEnabled()) {
            menu.Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(IDR_APPLET_MENU), RT_MENU),
                                   MAKEINTRESOURCE(IDR_APPLET_MENU)));
            ::SetMenu(m_hWnd, menu.GetSafeHmenu());
            menu.Detach();
        }
        result = CBaseSheet::OnInitDialog();
    } catch (CKitException e) {
        e.Show();
        // ORIGINAL BUG: `result` is returned uninitialised after an error. MSVC 6 reloads it from the stack slot of
        // `text`, so the value returned is the address of the empty string's data (never FALSE); harmless in practice.
        result = (BOOL)(DWORD_PTR)(LPCSTR)text;
    }
    return result;
}

// 0x0040eac0: loads the chemical names (Applet Data's allchemicals*.str) and the localised "ChemGroups" file; a
// failure is reported and the sheet stays on its cover page. Then the four pages are added with their tab icons.
BOOL CScienceSheet::OnGameConnected(GameLink* game)
{
    TCITEM item;
    item.mask = TCIF_IMAGE;
    CBitmap bitmap;
    CString groupsFile;

    try {
        char text[512];
        m_chemicals.Load(GetDirectory(0));
        if (!FindLocalisedFile(GetDirectory(3), "ChemGroups", "", groupsFile)) {
            throw CKitException(*(CKitException*)FormatResourceString(text, IDS_ERROR_READING_FILE,
                                                                      (LPCSTR)(GetDirectory(3) + "ChemGroups")));
        }
        if (!m_chemicals.LoadGroups(groupsFile)) {
            throw CKitException(*(CKitException*)FormatResourceString(text, IDS_ERROR_READING_FILE, (LPCSTR)groupsFile));
        }
    } catch (CKitException e) {
        e.Show();
        return FALSE;
    }

    m_physical.SetSheet(this);
    m_genetics.SetSheet(this, &m_chemicals);
    m_biochem.SetSheet(this, &m_chemicals);
    m_syringe.SetSheet(this, &m_chemicals);
    AddPage(&m_physical);
    AddPage(&m_genetics);
    AddPage(&m_biochem);
    AddPage(&m_syringe);

    if (m_images.Create(16, 16, ILC_COLOR24 | ILC_MASK, 0, 8)) {
        if (bitmap.Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(IDB_TAB_ICONS), RT_BITMAP),
                                       MAKEINTRESOURCE(IDB_TAB_ICONS)))) {
            if (ImageList_AddMasked(m_images.m_hImageList, (HBITMAP)bitmap.GetSafeHandle(), TAB_ICON_MASK) != -1) {
                item.mask = TCIF_IMAGE;
                CWnd* tab = CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0));
                CImageList::FromHandle((HIMAGELIST)::SendMessage(tab->m_hWnd, TCM_SETIMAGELIST, 0,
                                                                 (LPARAM)m_images.GetSafeHandle()));
                item.iImage = 0;
                ::SendMessage(tab->m_hWnd, TCM_SETITEM, 0, (LPARAM)&item);
                item.iImage = 1;
                ::SendMessage(tab->m_hWnd, TCM_SETITEM, 1, (LPARAM)&item);
                item.iImage = 2;
                ::SendMessage(tab->m_hWnd, TCM_SETITEM, 2, (LPARAM)&item);
                item.iImage = 3;
                ::SendMessage(tab->m_hWnd, TCM_SETITEM, 3, (LPARAM)&item);
                item.iImage = 4;
                ::SendMessage(tab->m_hWnd, TCM_SETITEM, 4, (LPARAM)&item);
                // create the biochemistry page's window, then show the cover page again
                SetActivePage(&m_biochem);
                SetActivePage(0);
            }
        }
    }
    return TRUE;
}

// WM_TIMER: the base sheet's handling only.
// 0x0040ee80
void CScienceSheet::OnTimer(UINT nIDEvent)
{
    CBaseSheet::OnTimer(nIDEvent);
}

// WM_CLOSE: the base sheet's handling only.
// 0x0040ee90
void CScienceSheet::OnClose()
{
    CBaseSheet::OnClose();
}

// WM_CREATE: the base sheet's handling only.
// 0x0040eea0
int CScienceSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CBaseSheet::OnCreate(lpCreateStruct) == -1) {
        return -1;
    }
    return 0;
}

// Game paused or resumed: the base sheet's handling only.
// 0x0040eec0
void CScienceSheet::SetPaused(BOOL paused)
{
    CBaseSheet::SetPaused(paused);
}

// Game message 6: every page reloads its data for the newly selected creature.
// 0x0040eed0: another creature was selected in the game
void CScienceSheet::OnMessage6()
{
    CBaseSheet::OnMessage6();
    m_biochem.OnCreatureChanged(m_hasOwner);
    m_physical.OnCreatureChanged();
    m_genetics.OnCreatureChanged();
}

// Game message 8: as message 6, the pages reload for the selected creature.
// 0x0040ef10
void CScienceSheet::OnMessage8()
{
    CBaseSheet::OnMessage8();
    m_biochem.OnCreatureChanged(m_hasOwner);
    m_physical.OnCreatureChanged();
    m_genetics.OnCreatureChanged();
}

// Ticks the applet menu's "Keep on top" item to match the window.
// 0x0040ef50
void CScienceSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    ::CheckMenuItem(pMenu->m_hMenu, ID_KEEP_ON_TOP, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
}

// Applet menu "Keep on top": toggles the window's topmost state.
// 0x0040ef80
void CScienceSheet::OnOnTop()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}
