// ChroniclesKit.exe historical page: builds the list of every creature on record. Class declaration: src/historical_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CHistoricalPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00406060 scalar deleting destructor; library code:
// 0x00406620 CListCtrl scalar deleting destructor.
// Identical-code folding: _GetBaseClass is CBasePage::GetRuntimeClass (0x00405d10) and _GetBaseMessageMap is
// CBasePage::GetMessageMap (0x004013a0).
#include <windows.h>
#include "historical_page.h"
#include "kit.h"

// Dialog template, control and string resource IDs (the binary has no resource header; named after their use).
enum {
    IDD_HISTORICAL_PAGE = 0x85,
    IDC_HISTORY_LIST = 0x407,

    IDS_GENUS_NORN = 0x6b,
    IDS_GENUS_GRENDEL = 0x6c,
    IDS_GENUS_ETTIN = 0x6d,
    IDS_SEX_MALE = 0x6e,
    IDS_SEX_FEMALE = 0x6f,
    IDS_STATE_ALIVE = 0x70,
    IDS_STATE_DEAD = 0x71,
    IDS_STATE_EXPORTED = 0x72,
    IDS_COLUMN_NAME = 0x73,
    IDS_COLUMN_SEX = 0x74,
    IDS_COLUMN_GENUS = 0x75,
    IDS_COLUMN_BORN = 0x76,
    IDS_COLUMN_STATE = 0x77,
    IDS_COLUMN_MOTHER = 0x78,
    IDS_COLUMN_FATHER = 0x79,
    IDS_COLUMN_LIFE_STAGE = 0x7a,
    IDS_LIFE_STAGE_BABY = 0x1901,  // .. IDS_LIFE_STAGE_BABY + 6 Senile
};
const int kLifeStageCount = 7;
const int kHistoryDirectory = 6;  // CBaseSheet::GetDirectory index of the game's History directory

// list columns, in order
enum { COLUMN_NAME, COLUMN_SEX, COLUMN_GENUS, COLUMN_STATE, COLUMN_LIFE_STAGE, COLUMN_BORN, COLUMN_MOTHER, COLUMN_FATHER };

// RE_CLASS(CHistoricalPage)
// RE_HOOK(CreateObject, 0x00405f70)
// RE_HOOK(GetRuntimeClass, 0x00405fd0)
// RE_HOOK(CHistoricalPage, 0x00405fe0)
// RE_HOOK(~CHistoricalPage, 0x00406080)
// RE_HOOK(DoDataExchange, 0x00406130)
// RE_HOOK(SetSheet, 0x00406160)
// RE_HOOK(GetMessageMap, 0x00406170)
// RE_HOOK(OnInitDialog, 0x00406180)
// RE_HOOK(FillList, 0x00406360)

static CRuntimeClass* __stdcall CHistoricalPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CHistoricalPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CHistoricalPage::classCHistoricalPage = {
    "CHistoricalPage", sizeof(CHistoricalPage), 0xFFFF, &CHistoricalPage::CreateObject, &CHistoricalPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CHistoricalPage::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CHistoricalPage::messageMap = {&CHistoricalPage_GetBaseMessageMap, &CHistoricalPage::_messageEntries[0]};

// MFC factory (DECLARE_DYNCREATE).
// 0x00405f70
CObject* __stdcall CHistoricalPage::CreateObject()
{
    return new CHistoricalPage;
}

// Returns the class record for MFC run-time type checks.
// 0x00405fd0
CRuntimeClass* CHistoricalPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CHistoricalPage);
}

// A history page using dialog template 0x85, not yet attached to a sheet.
// 0x00405fe0
CHistoricalPage::CHistoricalPage()
    : CBasePage(IDD_HISTORICAL_PAGE)
{
    m_sheet = NULL;
}

// Nothing to free beyond the members.
// 0x00406080
CHistoricalPage::~CHistoricalPage()
{
}

// Binds the list to its dialog control.
// 0x00406130
void CHistoricalPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_HISTORY_LIST, m_list);
}

// Sets the owning sheet (needed for the game's directories).
// 0x00406160
void CHistoricalPage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
}

// Returns this class's (empty) message map.
// 0x00406170
const AFX_MSGMAP* CHistoricalPage::GetMessageMap() const
{
    return &CHistoricalPage::messageMap;
}

// Sets up the list's columns and fills it from the History directory; errors are shown, the page still opens.
// 0x00406180
BOOL CHistoricalPage::OnInitDialog()
{
    static const struct {
        UINT heading;  // string resource
        int width;     // pixels
    } kColumns[] = {
        {IDS_COLUMN_NAME, 100}, {IDS_COLUMN_SEX, 40}, {IDS_COLUMN_GENUS, 60}, {IDS_COLUMN_STATE, 60},
        {IDS_COLUMN_LIFE_STAGE, 60}, {IDS_COLUMN_BORN, 130}, {IDS_COLUMN_MOTHER, 100}, {IDS_COLUMN_FATHER, 100},
    };

    CString heading;
    try {
        CBasePage::OnInitDialog();
        if (m_sheet == NULL)
            return TRUE;
        m_log.SetDirectory(m_sheet->GetDirectory(kHistoryDirectory));

        // ListView_SetExtendedListViewStyle (commctrl.h macro) on the list control's safe HWND
        DWORD style = (DWORD)::SendMessage(m_list.GetSafeHwnd(), LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0);
        ::SendMessage(m_list.GetSafeHwnd(), LVM_SETEXTENDEDLISTVIEWSTYLE, 0,
                      style | LVS_EX_HEADERDRAGDROP | LVS_EX_FULLROWSELECT);

        for (int column = 0; column < (int)(sizeof(kColumns) / sizeof(kColumns[0])); column++) {
            heading.LoadString(kColumns[column].heading);
            m_list.InsertColumn(column, heading, LVCFMT_LEFT, kColumns[column].width, column);
        }

        FillList();
    } catch (CKitException e) {
        e.Show();
    }
    return TRUE;
}

// Adds one row per creature register file, translating the coded fields into text.
// LOGIC NOTE: only CKitException is caught by the caller; a register file that vanishes or is corrupt makes
// Load throw an MFC CFileException / CArchiveException, which MFC's own message handling reports.
// 0x00406360
void CHistoricalPage::FillList()
{
    CCreatureRegister reg;
    CString text;

    m_log.Scan();
    for (int i = 0; i < m_log.GetCount(); i++) {
        try {
            m_log.Load(m_log.GetMoniker(i), &reg);
        } catch (CException* e) {
            e->Delete();
            continue;
        }

        text = reg.m_name;
        // FIXED (was ORIGINAL BUG): capture the row index returned by InsertItem and pass it to every SetItemText call
        int row = m_list.InsertItem(LVIF_TEXT, i, text, 0, 0, 0, 0);
        if (row == -1)
            continue;

        switch (reg.m_sex) {
        case 1: text.LoadString(IDS_SEX_MALE); break;
        case 2: text.LoadString(IDS_SEX_FEMALE); break;
        default: text = "?"; break;
        }
        m_list.SetItemText(row, COLUMN_SEX, text);

        switch (reg.m_genus) {
        case 1: text.LoadString(IDS_GENUS_NORN); break;
        case 2: text.LoadString(IDS_GENUS_GRENDEL); break;
        case 3: text.LoadString(IDS_GENUS_ETTIN); break;
        default: text = "?"; break;
        }
        m_list.SetItemText(row, COLUMN_GENUS, text);

        switch (reg.m_state) {
        case 0: text.LoadString(IDS_STATE_ALIVE); break;
        case 1: text.LoadString(IDS_STATE_DEAD); break;
        case 2: text.LoadString(IDS_STATE_EXPORTED); break;
        default: text = "?"; break;
        }
        m_list.SetItemText(row, COLUMN_STATE, text);

        // only a living creature has a life stage
        if (reg.m_state != 0)
            text = "-";
        else if (reg.m_lifeStage < 0 || reg.m_lifeStage >= kLifeStageCount)
            text = "?";
        else
            text.LoadString(IDS_LIFE_STAGE_BABY + reg.m_lifeStage);
        m_list.SetItemText(row, COLUMN_LIFE_STAGE, text);

        CTime born = reg.m_birthTime;
        text = born.Format("%a %d %b %y, %I:%M%p");
        m_list.SetItemText(row, COLUMN_BORN, text);

        text = (LPCSTR)reg.m_mother;  // assigned as a C string (CString::operator=(LPCSTR)), not copied
        if (text.IsEmpty())
            text = "-";
        m_list.SetItemText(row, COLUMN_MOTHER, text);

        text = (LPCSTR)reg.m_father;
        if (text.IsEmpty())
            text = "-";
        m_list.SetItemText(row, COLUMN_FATHER, text);
    }
    m_log.Clear();
}
