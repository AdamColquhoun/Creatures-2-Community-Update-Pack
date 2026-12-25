// InjectorKit.exe's own property sheet: the kit window with its three pages, the applet menu, and drag-and-drop of COB
// files onto the window. Class declaration: src/injector_sheet.h.
// Expanded from IMPLEMENT_DYNAMIC(CInjectorSheet, CBaseSheet) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004088e0 the scalar deleting destructor, the
// catch funclets 0x00408ab1 (OnInitDialog), 0x00408d58 (LoadAgents), 0x00408ee7 / 0x00408f69 (OnDropFiles), the eh
// tail 0x00408f87 (OnDropFiles' code after its try block, the catch continuation jumps there), 0x004090a0 / 0x004090c0 this
// module's copies of CMenu's scalar deleting destructor and inline destructor (OnInitDialog's CMenu). The comdat
// MedicineCabinet::~MedicineCabinet 0x00408850 in this object is listed in src/medicine_cabinet.cpp (the destructor 0x00408900
// expands the same inline body in place).
// Identical-code folding: _GetBaseClass is CBaseSheet::GetRuntimeClass (0x004026a0) and _GetBaseMessageMap is
// CBaseSheet::GetMessageMap (0x00402950); the class record and the message map reference those functions (file statics
// here, as OwnerKit.exe's COwnerSheet).
// OnInitDialog is byte-identical to HealthKit.exe's CHealthSheet::OnInitDialog (OwnerKit.exe's COwnerSheet::OnInitDialog
// code, the unused CString included); OnInitMenu / OnOnTop are byte-identical to OwnerKit.exe's COwnerSheet members (listed
// here, as folded code is listed under the class whose object file holds it). OnGameConnected follows
// COwnerSheet's (two pages, three tab icons, green mask) and then loads the cabinet; OnDropFiles / IsCobFile / LoadAgents
// have no relative.
#include <windows.h>
#include <stdlib.h>
#include "injector_sheet.h"
#include "kit.h"

// RE_CLASS(CInjectorSheet)
// RE_HOOK(GetRuntimeClass, 0x00408760)
// RE_HOOK(CInjectorSheet, 0x00408770)
// RE_HOOK(~CInjectorSheet, 0x00408900)
// RE_HOOK(GetMessageMap, 0x00408a10)
// RE_HOOK(OnInitDialog, 0x00408a20)
// RE_HOOK(OnGameConnected, 0x00408b10)
// RE_HOOK(LoadAgents, 0x00408d00)
// RE_HOOK(OnInitMenu, 0x00408d70)
// RE_HOOK(OnOnTop, 0x00408da0)
// RE_HOOK(OnDropFiles, 0x00408dc0)
// RE_HOOK(IsCobFile, 0x00408fd0)

// Resource ids (InjectorKit.exe resources).
enum {
    IDD_COVER = 0x81,                  // the cover page's dialog template
    IDB_TAB_ICONS = 0x83,              // the 16x16 tab icons, green background
    IDR_APPLET_MENU = 0x87,            // the sheet's menu, unless HKCU ...\1.0 has "NoAppletMenus"
    ID_KEEP_ON_TOP = 0x8008,           // applet menu commands
    ID_HIDE = 0x8009
};
enum {  // the kit framework's string table (English texts)
    IDS_FILE_READ_ERROR = 0x18c8,      // "Error reading from file \"%s\""
    IDS_FILE_WRITE_ERROR = 0x18c9,     // "Error writing to file \"%s\""
    IDS_NOT_A_COB_FILE = 0x18fd        // "Error: \"%s\" is not a Creatures 2 Cob file"
};
static const char kCoverImage[] = "Injector.bmp";
static const char kSettingsKey[] = "InjectorKit";
static const char kSettingsVersion[] = "1.0";
static const char kCobExtension[] = ".cob";
static const int kCobExtensionLength = 4;
static const int OBJECTS_DIRECTORY = 2;  // CBaseSheet::GetDirectory: the game's Objects directory (the COB files)
static const COLORREF TAB_ICON_MASK = RGB(0x00, 0xff, 0x00);
static const int TAB_ICON_SIZE = 16;
static const int TAB_ICON_GROW = 8;
static const int AGENTS_PAGE_INDEX = 1;  // the sheet's pages: cover 0, Agents 1, Analysis 2

static CRuntimeClass* __stdcall CInjectorSheet_GetBaseClass()  // folded into CBaseSheet::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBaseSheet);
}
static const AFX_MSGMAP* __stdcall CInjectorSheet_GetBaseMessageMap()  // folded into CBaseSheet::GetMessageMap
{
    return &CBaseSheet::messageMap;
}

const CRuntimeClass CInjectorSheet::classCInjectorSheet = {
    "CInjectorSheet", sizeof(CInjectorSheet), 0xFFFF, NULL, &CInjectorSheet_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CInjectorSheet::_messageEntries[] = {
    {WM_INITMENU, 0, 0, 0, 21 /* AfxSig_vM */, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CInjectorSheet::OnInitMenu},
    {WM_COMMAND, 0, ID_KEEP_ON_TOP, ID_KEEP_ON_TOP, 12 /* AfxSig_vv */, (AFX_PMSG)&CInjectorSheet::OnOnTop},
    {WM_COMMAND, 0, ID_HIDE, ID_HIDE, 12 /* AfxSig_vv */, (AFX_PMSG)&CInjectorSheet::OnHideButton},
    {WM_DROPFILES, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(HDROP))&CInjectorSheet::OnDropFiles},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CInjectorSheet::messageMap = {&CInjectorSheet_GetBaseMessageMap, &CInjectorSheet::_messageEntries[0]};

// MFC runtime-class plumbing.
// 0x00408760
CRuntimeClass* CInjectorSheet::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CInjectorSheet);
}

// Builds the kit window with its settings key "InjectorKit\1.0" and the cover page.
// (CBaseSheet's constructor initialises m_onTop to FALSE.)
// 0x00408770: only the cover page is added here; the Agents and Analysis pages follow once the game is connected
CInjectorSheet::CInjectorSheet(LPCSTR pszCaption, CWnd* pParentWnd)
    : CBaseSheet(pszCaption, pParentWnd, kSettingsKey, kSettingsVersion)
{
    m_cover.Init(this, IDD_COVER, kCoverImage);
    AddPage(&m_cover);
}

// Nothing to do by hand: the members and base clean themselves up.
// 0x00408900
CInjectorSheet::~CInjectorSheet()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_cabinet: its inline
    // destructor RemoveAll()s the COB files and frees both arrays; m_unused, m_images, m_analysis, m_injector, m_cover)
    // and the CBaseSheet base.
}

// MFC message-map plumbing.
// 0x00408a10
const AFX_MSGMAP* CInjectorSheet::GetMessageMap() const
{
    return &CInjectorSheet::messageMap;
}

// Attaches the applet menu (Keep on top / Hide) unless the player turned applet menus off.
// 0x00408a20: the applet menu; a failure is reported and the dialog is initialised anyway
BOOL CInjectorSheet::OnInitDialog()
{
    // FIXED (was ORIGINAL QUIRK): removed unused CString local `text`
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

// Called once the game answers: adds the Agents and Analysis pages and loads every agent the game has on disk.
// 0x00408b10: the two kit pages are added with the tab icons, then the cabinet is filled from the Objects directory and
// the window accepts dropped files. Always TRUE.
BOOL CInjectorSheet::OnGameConnected(GameLink* game)
{
    TCITEM item;
    item.mask = TCIF_IMAGE;
    CBitmap bitmap;

    m_injector.SetSheet(this);
    AddPage(&m_injector);
    m_analysis.SetSheet(this);
    AddPage(&m_analysis);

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
    // FIXED (was ORIGINAL BUG): always load agents and accept dropped files even if tab icon setup fails
    LoadAgents(GetDirectory(OBJECTS_DIRECTORY));
    DragAcceptFiles(TRUE);
    return TRUE;
}

// Empties the cabinet and refills it from the COB files in `directory`.
// 0x00408d00: a failure while reading a COB file is reported (the files read before it stay in the cabinet)
void CInjectorSheet::LoadAgents(LPCSTR directory)
{
    try {
        m_cabinet.RemoveAll();
        m_cabinet.LoadDirectory(directory, 0);
    } catch (CKitException e) {
        e.Show();
    }
}

// WM_INITMENU: ticks "Keep on top" in the applet menu to match the window.
// 0x00408d70
void CInjectorSheet::OnInitMenu(CMenu* pMenu)
{
    Default();
    if (pMenu != NULL)
        ::CheckMenuItem(pMenu->m_hMenu, ID_KEEP_ON_TOP, m_onTop != 0 ? MF_CHECKED : MF_UNCHECKED);
}

// Applet menu "Keep on top": toggles the state.
// 0x00408da0
void CInjectorSheet::OnOnTop()
{
    CBaseSheet::SetOnTop(m_onTop == 0);
}

// WM_DROPFILES: installs COB files the player drags onto the kit window.
// 0x00408dc0: every dropped COB file is copied into the Objects directory (an existing file of that name is not
// overwritten), added to the cabinet and then deleted where it came from (the drop moves it). The first file that is not
// a COB file, cannot be copied or cannot be read stops the loop with a message; then the Agents page's list is refreshed
// (if the page window exists) and the Agents page is activated.
void CInjectorSheet::OnDropFiles(HDROP hDropInfo)
{
    CString target;
    CString message;

    try {
        int count = (int)::DragQueryFile(hDropInfo, (UINT)-1, NULL, 0);
        for (int i = 0; i < count; i++) {
            char path[MAX_PATH];
            char name[_MAX_FNAME];
            char extension[_MAX_EXT];
            path[0] = '\0';
            name[0] = '\0';
            extension[0] = '\0';
            if (::DragQueryFile(hDropInfo, i, path, MAX_PATH) == 0)
                continue;
            _splitpath(path, NULL, NULL, name, extension);
            // FIXED (was ORIGINAL BUG): CKitException from GetDirectory is now caught below
            target.Format("%s%s%s", (LPCSTR)GetDirectory(OBJECTS_DIRECTORY), name, extension);

            if (!IsCobFile(path)) {
                message.Format(IDS_NOT_A_COB_FILE, path);
                AfxMessageBox(message, MB_OK, 0);
                break;
            }
            if (!::CopyFile(path, target, TRUE)) {
                // FIXED (was ORIGINAL QUIRK): report copy failure with IDS_FILE_WRITE_ERROR and the destination path
                message.Format(IDS_FILE_WRITE_ERROR, (LPCSTR)target);
                AfxMessageBox(message, MB_OK, 0);
                break;
            }
            try {
                // (a COB file that cannot be read stays in the Objects directory and in its old place)
                m_cabinet.AddFile(target);
                ::DeleteFile(path);
            } catch (CKitException e) {
                e.Show();
                break;
            }
        }
        // FIXED (was ORIGINAL QUIRK): refresh both the Agents page and the Analysis page if created
        if (m_injector.m_hWnd != NULL)
            m_injector.RefreshAgentList();
        if (m_analysis.m_hWnd != NULL) {
            m_analysis.FillAgentList();
            m_analysis.Analyse(NULL);
        }
        SetActivePage(AGENTS_PAGE_INDEX);
    } catch (CKitException e) {
        e.Show();
    } catch (CException* e) {
        e->ReportError();
        e->Delete();
    }
    // FIXED (was ORIGINAL BUG): release the drop handle's memory with DragFinish
    ::DragFinish(hDropInfo);
}

// TRUE when the file name ends in ".cob" (case-insensitively).
// 0x00408fd0
BOOL CInjectorSheet::IsCobFile(LPCSTR path)
{
    CString file(path);
    // FIXED (was ORIGINAL QUIRK): compare the ".cob" extension case-insensitively
    if (_stricmp(file.Right(kCobExtensionLength), kCobExtension) != 0)
        return FALSE;
    return TRUE;
}
