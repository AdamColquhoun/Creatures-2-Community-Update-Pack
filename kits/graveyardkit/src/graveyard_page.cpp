// GraveyardKit.exe: the "Graveyard" tab, listing the dead creatures and showing a chosen one's
// gravestone. Class declaration: src/graveyard_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CGraveyardPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00406ad0 scalar deleting destructor, the catch funclets 0x00406e7a /
// 0x00406e8b (OnInitDialog) and 0x004070b8 (ShowCreature); library code: 0x00407260 CListCtrl's scalar deleting destructor
// (its vtable 0x0040d010 is emitted here because m_deceasedList is constructed inline).
// Identical-code folding: CGraveyardPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070) and _GetBaseMessageMap
// is CBasePage::GetMessageMap (0x00401140). SetSheet 0x00406bf0 has BreedersKit's CAphrodisiacPage::SetSheet bytes and
// OnKillActive 0x00407240 OwnerKit's CCertificatePage::OnKillActive bytes; both sit in this unit, so the rows are this
// class's.
#include <windows.h>
#include "graveyard_page.h"
#include "kit.h"

// RE_CLASS(CGraveyardPage)
// RE_HOOK(CreateObject, 0x00406980)
// RE_HOOK(GetRuntimeClass, 0x004069e0)
// RE_HOOK(CGraveyardPage, 0x004069f0)
// RE_HOOK(~CGraveyardPage, 0x00406af0)
// RE_HOOK(SetSheet, 0x00406bf0)
// RE_HOOK(DoDataExchange, 0x00406c00)
// RE_HOOK(GetMessageMap, 0x00406c50)
// RE_HOOK(OnInitDialog, 0x00406c60)
// RE_HOOK(FillList, 0x00406eb0)
// RE_HOOK(ShowCreature, 0x00406fe0)
// RE_HOOK(Refresh, 0x004070e0)
// RE_HOOK(OnListClick, 0x004070f0)
// RE_HOOK(OnBack, 0x004071c0)
// RE_HOOK(OnSetActive, 0x00407200)
// RE_HOOK(OnKillActive, 0x00407240)
// RE_HOOK(OnListItemChanged, 0x00407250)

static const UINT IDD_GRAVEYARD = 0x82;     // "Graveyard"
static const UINT IDB_GRAVE_ICON = 0x86;    // the list's 32 x 32 gravestone icon, green (the mask colour) background
static const UINT IDC_GRAVE = 0x2a;         // the gravestone window's child id
static const int kIconSize = 32;
static const int kIconGrow = 1;
static const int kGraveIcon = 0;            // every item shows the one icon
static const COLORREF kIconMask = RGB(0, 255, 0);
static const DWORD kGraveStyle = WS_CHILD | WS_VISIBLE;  // hidden again at once: the list is shown first
static const char kGraveCreateFailed[] = "Internal error (CGraveWnd::Create() failed)";

// CBaseSheet::GetDirectory
static const int kAppletDataDirectory = 3;  // Grave.bmp
static const int kHistoryDirectory = 6;     // the creature registers and the photo albums

// CCreatureRegister::m_state
static const int kDead = 1;

static CRuntimeClass* __stdcall CGraveyardPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CGraveyardPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CGraveyardPage::classCGraveyardPage = {
    "CGraveyardPage", sizeof(CGraveyardPage), 0xFFFF, &CGraveyardPage::CreateObject, &CGraveyardPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CGraveyardPage::_messageEntries[] = {
    {WM_NOTIFY, (WORD)NM_CLICK, IDC_DECEASED_LIST, IDC_DECEASED_LIST, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CGraveyardPage::OnListClick},
    {WM_COMMAND, BN_CLICKED, IDC_BACK, IDC_BACK, 12 /* AfxSig_vv */, (AFX_PMSG)&CGraveyardPage::OnBack},
    {WM_NOTIFY, (WORD)LVN_ITEMCHANGED, IDC_DECEASED_LIST, IDC_DECEASED_LIST, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CGraveyardPage::OnListItemChanged},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGraveyardPage::messageMap = {&CGraveyardPage_GetBaseMessageMap, &CGraveyardPage::_messageEntries[0]};

// MFC factory (IMPLEMENT_DYNCREATE).
// 0x00406980
CObject* __stdcall CGraveyardPage::CreateObject()
{
    return new CGraveyardPage;
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x004069e0
CRuntimeClass* CGraveyardPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CGraveyardPage);
}

// Builds the page from dialog 0x82; no sheet or creature yet.
// 0x004069f0
CGraveyardPage::CGraveyardPage()
    : CBasePage(IDD_GRAVEYARD, 0)
{
    m_sheet = NULL;
    m_record = NULL;
}

// Frees the creature record currently on the gravestone.
// 0x00406af0: the creature shown is deleted; then the compiler destroys the members in reverse order: m_icons
// (~CImageList, MFC import), m_grave (~CGraveWnd 0x004054d0), m_log (CGameLog's destructor inline: its CArray's block is
// deleted, its CString destroyed), m_deceasedList (~CListCtrl), m_back / m_deceasedGroup (~CButton), CBasePage.
CGraveyardPage::~CGraveyardPage()
{
    delete m_record;
}

// Links the page to the main window (for the wallpaper and game directories).
// 0x00406bf0
void CGraveyardPage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the group box, "Back" button and list to their dialog controls.
// 0x00406c00
void CGraveyardPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_DECEASED_GROUP, m_deceasedGroup);
    DDX_Control(pDX, IDC_BACK, m_back);
    DDX_Control(pDX, IDC_DECEASED_LIST, m_deceasedList);
}

// MFC message-map boilerplate: returns this class's map.
// 0x00406c50
const AFX_MSGMAP* CGraveyardPage::GetMessageMap() const
{
    return &CGraveyardPage::messageMap;
}

// Sets up the page: wallpaper, gravestone window, list icon, then fills the list.
// 0x00406c60: the sheet's wallpaper, the history directory, the gravestone window over the frame control (hidden, as is
// "Back": the list shows first), the list's icon, then the list. A CKitException is shown, any other MFC exception
// reported.
BOOL CGraveyardPage::OnInitDialog()
{
    CBitmap icon;
    CBasePage::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    try {
        SetBackground(m_sheet->m_background.hBitmap);
        m_log.SetDirectory(m_sheet->GetDirectory(kHistoryDirectory));
        CRect frame(0, 0, 0, 0);
        CWnd* frameWnd = GetDlgItem(IDC_GRAVE_FRAME);
        if (frameWnd == NULL) {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatString(buffer, kGraveCreateFailed));
        }
        frameWnd->GetWindowRect(&frame);
        ScreenToClient(&frame);
        BOOL created;
        {
            // the original's temporaries, evaluated right to left: the photo directory first
            CString photoDir = m_sheet->GetDirectory(kHistoryDirectory);
            CString imageDir = m_sheet->GetDirectory(kAppletDataDirectory);
            created = m_grave.Create(imageDir, photoDir, kGraveStyle, frame, this, IDC_GRAVE);
        }
        if (!created) {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatString(buffer, kGraveCreateFailed));
        }
        m_grave.ShowWindow(SW_HIDE);
        m_back.ShowWindow(SW_HIDE);
        if (m_icons.Create(kIconSize, kIconSize, ILC_COLOR24 | ILC_MASK, 0, kIconGrow) && icon.LoadBitmap(IDB_GRAVE_ICON)
            && m_icons.Add(&icon, kIconMask) != -1)
            m_deceasedList.SetImageList(&m_icons, LVSIL_NORMAL);
        FillList();
    }
    catch (CKitException e) {
        e.Show();
    }
    catch (CException* e) {
        e->ReportError();
        e->Delete();
    }
    return TRUE;
}

// Lists the dead creatures whose deaths have been registered.
// 0x00406eb0: one item per dead creature whose death has been registered (m_value54 set), in the log's order; the item
// text is the name, the item data the moniker.
void CGraveyardPage::FillList()
{
    CCreatureRegister record;
    // FIXED (was ORIGINAL QUIRK): removed unused local CString.
    m_deceasedList.DeleteAllItems();
    m_log.Scan();
    for (int i = 0; i < m_log.GetCount(); i++) {
        DWORD moniker = m_log.GetMoniker(i);
        try {
            m_log.Load(moniker, &record);
        }
        catch (CException* e) {
            e->Delete();
            continue;
        }
        if (record.m_state == kDead && record.m_value54 != 0) {
            int item = m_deceasedList.InsertItem(LVIF_TEXT | LVIF_IMAGE, i, record.m_name, 0, 0, kGraveIcon, 0);
            if (item != -1)
                m_deceasedList.SetItemData(item, moniker);
        }
    }
    m_log.Clear();
}

// Loads a creature's record and puts it on the gravestone.
// 0x00406fe0: a logged creature replaces the one on the gravestone (the previous register is deleted); an unknown one
// empties the stone. A CException (from Load) is reported without leaking the new register or corrupting m_record.
void CGraveyardPage::ShowCreature(DWORD moniker)
{
    CCreatureRegister* newRecord = NULL;
    try {
        // FIXED (was ORIGINAL BUG): always initialise record pointers safely so the else path never deletes garbage,
        // and clean up newRecord if Load throws so nothing leaks or dangles.
        // FIXED (was ORIGINAL QUIRK): removed unused local CString.
        if (m_log.Exists(moniker)) {
            newRecord = new CCreatureRegister;
            m_log.Load(moniker, newRecord);
            CCreatureRegister* previous = m_record;
            m_record = newRecord;
            newRecord = NULL;
            m_grave.SetRecord(m_record);
            delete previous;
        } else {
            m_grave.SetRecord(NULL);
            delete m_record;
            m_record = NULL;
        }
    }
    catch (CException* e) {
        delete newRecord;
        e->ReportError();
        e->Delete();
    }
}

// Rebuilds the list (after the game reports a creature event).
// 0x004070e0: called by the sheet after game message 8
void CGraveyardPage::Refresh()
{
    if (m_hWnd != NULL)
        FillList();
}

// Clicking a creature in the list swaps the list for its gravestone.
// 0x004070f0: a click on an item (its icon, label or state icon) shows that creature's gravestone instead of the list
void CGraveyardPage::OnListClick(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
        *pResult = 0;
    const MSG* msg = GetCurrentMessage();
    if (msg == NULL)
        return;
    CPoint point(msg->pt);
    m_deceasedList.ScreenToClient(&point);
    UINT flags;
    int item = m_deceasedList.HitTest(point, &flags);
    if (item != -1 && (flags & LVHT_ONITEM)) {
        ShowCreature(m_deceasedList.GetItemData(item));
        m_deceasedGroup.ShowWindow(SW_HIDE);
        m_deceasedList.ShowWindow(SW_HIDE);
        m_grave.ShowWindow(SW_SHOW);
        m_back.ShowWindow(SW_SHOW);
    }
}

// "Back" button: return to the list.
// 0x004071c0: back from the gravestone to the list
void CGraveyardPage::OnBack()
{
    m_deceasedGroup.ShowWindow(SW_SHOW);
    m_deceasedList.ShowWindow(SW_SHOW);
    m_grave.ShowWindow(SW_HIDE);
    m_back.ShowWindow(SW_HIDE);
}

// The tab is shown: always start on the list.
// 0x00407200: the page always opens on the list (OnBack's four calls, written out)
BOOL CGraveyardPage::OnSetActive()
{
    m_deceasedGroup.ShowWindow(SW_SHOW);
    m_deceasedList.ShowWindow(SW_SHOW);
    m_grave.ShowWindow(SW_HIDE);
    m_back.ShowWindow(SW_HIDE);
    return CBasePage::OnSetActive();
}

// The tab is left: default handling only.
// 0x00407240
BOOL CGraveyardPage::OnKillActive()
{
    return CBasePage::OnKillActive();
}

// List selection changed: nothing to do (the click handler does the work).
// 0x00407250
void CGraveyardPage::OnListItemChanged(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
        *pResult = 0;
}
