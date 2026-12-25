// ObservationKit.exe Details page: a list of every creature in the world (name, sex icon and three text columns),
// refreshed from the game every 10 seconds while the page is open; double-click selects a creature in the game.
// Class declaration: src/details_page.h. Records are parsed by src/creature_overview.cpp.
// Expanded from IMPLEMENT_DYNCREATE(CDetailsPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00406510 scalar deleting destructor, 0x00406530 / 0x004065b0 the
// CCreatureOverview constructor / destructor (eh vector iterators), 0x00406f10 the CListCtrl scalar deleting destructor.
// OnSetActive's call of CPropertyPage::OnSetActive sits in a separate block (0x00406b85) after the try.
#include <windows.h>
#include <stdlib.h>
#include "details_page.h"
#include "observation_sheet.h"
#include "kit.h"
#include "game_link.h"

// RE_CLASS(CDetailsPage)
// RE_HOOK(CreateObject, 0x004063f0)
// RE_HOOK(GetRuntimeClass, 0x00406450)
// RE_HOOK(CDetailsPage, 0x00406460)
// RE_HOOK(SetSheet, 0x00406630)
// RE_HOOK(~CDetailsPage, 0x00406650)
// RE_HOOK(DoDataExchange, 0x004066e0)
// RE_HOOK(GetMessageMap, 0x00406710)
// RE_HOOK(OnInitDialog, 0x00406720)
// RE_HOOK(OnShowWindow, 0x00406940)
// RE_HOOK(OnTimer, 0x00406950)
// RE_HOOK(StartTimer, 0x004069f0)
// RE_HOOK(Create, 0x00406a40)
// RE_HOOK(PreCreateWindow, 0x00406a70)
// RE_HOOK(OnSize, 0x00406a80)
// RE_HOOK(ResizeList, 0x00406ab0)
// RE_HOOK(OnSetActive, 0x00406b00)
// RE_HOOK(OnKillActive, 0x00406bb0)
// RE_HOOK(OnDblclkList, 0x00406c10)
// RE_HOOK(ReadOverview, 0x00406d00)
// RE_HOOK(FillList, 0x00406db0)

static CRuntimeClass* __stdcall CDetailsPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CDetailsPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CDetailsPage::classCDetailsPage = {
    "CDetailsPage", sizeof(CDetailsPage), 0xFFFF, &CDetailsPage::CreateObject, &CDetailsPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CDetailsPage::_messageEntries[] = {
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CDetailsPage::OnShowWindow},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CDetailsPage::OnTimer},
    {WM_SIZE, 0, 0, 0, 17 /* AfxSig_vwii */, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CDetailsPage::OnSize},
    {WM_NOTIFY, (WORD)NM_DBLCLK, 0x3e9, 0x3e9, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CDetailsPage::OnDblclkList},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CDetailsPage::messageMap = {&CDetailsPage_GetBaseMessageMap, &CDetailsPage::_messageEntries[0]};

// Creates the page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x004063f0
CObject* __stdcall CDetailsPage::CreateObject()
{
    return new CDetailsPage;
}

// MFC runtime-class plumbing.
// 0x00406450
CRuntimeClass* CDetailsPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CDetailsPage);
}

// Builds the page from dialog template 0x81; no sheet and no timer yet.
// 0x00406460
CDetailsPage::CDetailsPage()
    : CBasePage(0x81)
{
    m_game = NULL;
    m_timer = 0;
    m_sheet = NULL;
    m_count = 0;
    m_width = 0;
    m_height = 0;
}

// Remembers the owning sheet and its connection to the game.
// 0x00406630
void CDetailsPage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
    m_game = (sheet != NULL) ? &sheet->m_game : NULL;
}

// Nothing to do: the members clean themselves up.
// 0x00406650
CDetailsPage::~CDetailsPage()
{
}

// Binds the creature list (control 0x3e9).
// 0x004066e0
void CDetailsPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, 0x3e9, m_list);
}

// MFC message-map plumbing.
// 0x00406710
const AFX_MSGMAP* CDetailsPage::GetMessageMap() const
{
    return &CDetailsPage::messageMap;
}

// Sets the wallpaper, the male / female icons and the four column headings, and picks the page's window size.
// 0x00406720
BOOL CDetailsPage::OnInitDialog()
{
    CString heading;
    CPropertyPage::OnInitDialog();
    if (m_sheet == NULL)
    {
        return TRUE;
    }
    SetBackground(m_sheet->m_background.hBitmap);

    CBitmap bitmap;
    if (m_images.Create(16, 16, 0x19, 0, 4))  // ILC_COLOR24 | ILC_MASK; pure green (0xff00) is the transparent colour
    {
        if (bitmap.Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(0x8b), RT_BITMAP), MAKEINTRESOURCE(0x8b))))
        {
            ImageList_AddMasked(m_images.m_hImageList, (HBITMAP)bitmap.GetSafeHandle(), 0xff00);
            CImageList::FromHandle((HIMAGELIST)::SendMessage(m_list.m_hWnd, LVM_SETIMAGELIST, LVSIL_SMALL,
                                                             (LPARAM)m_images.GetSafeHandle()));
        }
    }

    heading.LoadString(0x66);
    m_list.InsertColumn(0, heading, LVCFMT_LEFT, 0x78);
    heading.LoadString(0x67);
    m_list.InsertColumn(1, heading, LVCFMT_LEFT, 0x32);
    heading.LoadString(0x68);
    m_list.InsertColumn(2, heading, LVCFMT_LEFT, 0x3c);
    heading.LoadString(0x69);
    m_list.InsertColumn(3, heading, LVCFMT_LEFT, 0x46);
    DWORD style = (DWORD)::SendMessage(m_list.GetSafeHwnd(), LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
    ::SendMessage(m_list.GetSafeHwnd(), LVM_SETEXTENDEDLISTVIEWSTYLE, 0, style | LVS_EX_FULLROWSELECT | LVS_EX_HEADERDRAGDROP);

    // the sheet's size while this page is shown: as wide, two thirds as high
    RECT rect;
    ::GetWindowRect(m_sheet->m_hWnd, &rect);
    m_width = rect.right - rect.left;
    m_height = (rect.bottom - rect.top) * 2 / 3;
    return TRUE;
}

// WM_SHOWWINDOW: default handling only.
// 0x00406940
void CDetailsPage::OnShowWindow(BOOL bShow, UINT nStatus)
{
    Default();
}

// WM_TIMER: re-reads the creatures from the game and refills the list, unless the game is paused.
// 0x00406950
void CDetailsPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timer && m_sheet != NULL && !m_sheet->m_paused)
    {
        try
        {
            ReadOverview();
            FillList();
        }
        catch (CKitException e)
        {
            StartTimer(FALSE);  // the refresh stays off after an error
            e.Show();
        }
    }
    Default();
}

// Starts (timer id 0x1b, every 10 s) or stops the refresh timer.
// 0x004069f0
void CDetailsPage::StartTimer(BOOL start)
{
    if (start != 0) {
        m_timer = ::SetTimer(m_hWnd, 0x1b, 10000, NULL);
        return;
    }
    if (m_timer != 0) {
        ::KillTimer(m_hWnd, m_timer);
        m_timer = 0;
    }
}

// Forwards to CWnd::Create.
// 0x00406a40
BOOL CDetailsPage::Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect,
                          CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
    return CWnd::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}

// Forwards to CWnd::PreCreateWindow.
// 0x00406a70
BOOL CDetailsPage::PreCreateWindow(CREATESTRUCT& cs)
{
    return CWnd::PreCreateWindow(cs);
}

// WM_SIZE: keeps the list filling the page.
// 0x00406a80
void CDetailsPage::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (::IsWindowVisible(m_hWnd) && nType == SIZE_RESTORED)
    {
        ResizeList();
    }
}

// Sizes the list to the page.
// 0x00406ab0
void CDetailsPage::ResizeList()
{
    // the list fills the page with an 8-pixel margin
    RECT rect;
    ::GetClientRect(m_hWnd, &rect);
    m_list.SetWindowPos(NULL, 8, 8, (rect.right - rect.left) - 16, (rect.bottom - rect.top) - 16,
                        SWP_NOZORDER | SWP_NOACTIVATE);
}

// Page shown: resizes the sheet to this page's size, fills the list and starts the refresh timer.
// 0x00406b00
BOOL CDetailsPage::OnSetActive()
{
    try
    {
        if (m_sheet != NULL)
        {
            m_sheet->SetWindowPos(NULL, 0, 0, m_width, m_height, SWP_NOMOVE | SWP_NOZORDER);
        }
        ResizeList();
        ReadOverview();
        FillList();
        StartTimer(TRUE);
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return CPropertyPage::OnSetActive();
}

// Page left: stops the timer, remembers the sheet's size and gives the sheet back its normal size.
// 0x00406bb0
BOOL CDetailsPage::OnKillActive()
{
    RECT rect;

    StartTimer(FALSE);
    if (m_sheet != NULL)
    {
        ::GetWindowRect(m_sheet->m_hWnd, &rect);
        m_width = rect.right - rect.left;
        m_height = rect.bottom - rect.top;
        ((CObservationSheet*)m_sheet)->RestoreSize();
    }
    return CPropertyPage::OnKillActive();
}

// Double-click: makes the clicked creature the game's selected creature.
// 0x00406c10
void CDetailsPage::OnDblclkList(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
    {
        *pResult = 0;
    }
    CString macro;
    try
    {
        // select the double-clicked creature in the game
        const MSG* message = GetCurrentMessage();
        if (message != NULL && m_sheet != NULL)
        {
            POINT point = message->pt;
            ::ScreenToClient(m_list.m_hWnd, &point);
            int item = m_list.HitTest(point);
            if (item != -1)
            {
                DWORD moniker = m_list.GetItemData(item);
                if (moniker != 0)
                {
                    macro.Format("setv norn crea %ld", (long)moniker);
                    m_sheet->m_game.SendMacro(macro);
                }
            }
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Asks the game for the overview of all creatures and parses up to 128 records; none if no creature is selected.
// LOGIC NOTE: the list is empty whenever the game reports no selected creature (m_hasOwner), even if creatures exist.
// 0x00406d00
void CDetailsPage::ReadOverview()
{
    m_count = 0;
    if (m_sheet == NULL || !m_sheet->m_hasOwner)
    {
        return;
    }
    LPCSTR reply = m_sheet->m_game.SendMacro("inst,dde: getb ovvd,endm");
    if (reply == NULL)
    {
        return;
    }
    while (*reply != '\0' && m_count < 128)  // records beyond 128 are silently ignored
    {
        reply = m_creatures[m_count++].Parse(reply);
        if (reply == NULL)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal Error: getb ovvd returned silly stuff"));
        }
        if (*reply == '&')
        {
            reply++;
        }
    }
}

// Rebuilds the list from the parsed records, keeping the selected row (by position).
// 0x00406db0
void CDetailsPage::FillList()
{
    // keep the selection across the refill
    int selected = -1;
    for (int i = 0; i < (int)::SendMessage(m_list.m_hWnd, LVM_GETITEMCOUNT, 0, 0); i++)
    {
        if (::SendMessage(m_list.m_hWnd, LVM_GETITEMSTATE, i, LVIS_SELECTED) & LVIS_SELECTED)
        {
            selected = i;
            break;
        }
    }
    ::SendMessage(m_list.m_hWnd, LVM_DELETEALLITEMS, 0, 0);
    for (int i = 0; i < m_count; i++)
    {
        const CCreatureOverview& creature = m_creatures[i];
        int item = m_list.InsertItem(LVIF_TEXT | LVIF_IMAGE, i, creature.m_name, 0, 0, creature.m_sex != 'M', 0);  // icon 0 male, 1 other
        if (item != -1)
        {
            m_list.SetItemText(item, 1, creature.m_text0c);
            m_list.SetItemText(item, 2, creature.m_text10);
            m_list.SetItemText(item, 3, creature.m_text18);
            m_list.SetItem(item, 0, LVIF_PARAM, NULL, 0, 0, 0, atol(creature.m_moniker));
        }
    }
    if (selected != -1 && selected < (int)::SendMessage(m_list.m_hWnd, LVM_GETITEMCOUNT, 0, 0))
    {
        m_list.SetItemState(selected, LVIS_SELECTED, LVIS_SELECTED);
    }
}
