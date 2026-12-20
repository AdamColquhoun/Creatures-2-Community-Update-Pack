// OwnerKit.exe life-span page: the "Life" tab, which lists the selected creature's life events (born, named, new life
// stage, exported, imported, died) from the game's GameLog file. Class declaration: src/life_span_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CLifeSpanPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL; the map has no
// entries).
// Compiler-generated, not reconstructed as source: 0x00407250 scalar deleting destructor, the catch funclets 0x004074f3
// (OnInitDialog) and 0x00407609 (Update); library code: 0x00407ac0 the SpriteFile image CArray's scalar deleting
// destructor, 0x00407b40 CListCtrl's (its vtable 0x004101f4 is emitted because m_list is constructed inline).
// Identical-code folding: CLifeSpanPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070), _GetBaseMessageMap is
// CBasePage::GetMessageMap (0x00401140) and SetSheet is CFamilyPage::SetSheet (0x004062c0, family_page.cpp's row); this
// unit's copies have no rows.
#include <windows.h>
#include <ctype.h>
#include <stdlib.h>
#include "life_span_page.h"
#include "owner_sheet.h"
#include "creature_register.h"
#include "macro_reply.h"
#include "kit.h"

// RE_CLASS(CLifeSpanPage)
// RE_HOOK(CreateObject, 0x00407140)
// RE_HOOK(GetRuntimeClass, 0x004071a0)
// RE_HOOK(CLifeSpanPage, 0x004071b0)
// RE_HOOK(~CLifeSpanPage, 0x00407270)
// RE_HOOK(DoDataExchange, 0x00407330)
// RE_HOOK(GetMessageMap, 0x00407360)
// RE_HOOK(OnInitDialog, 0x00407370)
// RE_HOOK(Update, 0x00407510)
// RE_HOOK(ShowEvents, 0x00407620)

static const UINT IDD_LIFE_SPAN = 0x83;  // "Life"
static const UINT IDC_EVENT_LIST = 0x402;

// The list's columns.
enum { kDateColumn = 0, kTimeColumn = 1, kDetailsColumn = 2 };
static const int kDateWidth = 80;
static const int kTimeWidth = 80;
static const int kDetailsWidth = 130;

// String resources.
static const UINT IDS_EXPORTED = 0x69;
static const UINT IDS_DATE = 0x6c;
static const UINT IDS_TIME = 0x6d;
static const UINT IDS_DETAILS = 0x6e;
static const UINT IDS_NEW_LIFE_STAGE = 0x6f;    // "New life stage:"
static const UINT IDS_BORN = 0x70;
static const UINT IDS_IMPORTED = 0x71;
static const UINT IDS_DIED = 0x72;
static const UINT IDS_NAMED = 0x73;
static const UINT IDS_FIRST_LIFE_STAGE = 0x1901;  // "Baby" .. 0x1907 "Senile"
static const int kLifeStages = 7;

// CBaseSheet::GetDirectory
static const int kAppletDataDirectory = 3;
static const int kHistoryDirectory = 6;

static const char kSpriteFileName[] = "StatSprites.s16";  // in the Applet Data directory
static const char kGameLogName[] = "GameLog";             // in the History directory
static const int kLineLength = 128;                       // GameLog lines and their fields
static const char kDateFormat[] = "%d-%B-%y";
static const char kTimeFormat[] = "%I:%M:%S %p";

static CRuntimeClass* __stdcall CLifeSpanPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CLifeSpanPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CLifeSpanPage::classCLifeSpanPage = {
    "CLifeSpanPage", sizeof(CLifeSpanPage), 0xFFFF, &CLifeSpanPage::CreateObject, &CLifeSpanPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CLifeSpanPage::_messageEntries[] = {
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CLifeSpanPage::messageMap = {&CLifeSpanPage_GetBaseMessageMap, &CLifeSpanPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00407140
CObject* __stdcall CLifeSpanPage::CreateObject()
{
    return new CLifeSpanPage;
}

// MFC runtime-class plumbing.
// 0x004071a0
CRuntimeClass* CLifeSpanPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CLifeSpanPage);
}

// A page for the "Life" dialog template, with no sheet yet.
// 0x004071b0
CLifeSpanPage::CLifeSpanPage()
    : CBasePage(IDD_LIFE_SPAN, 0)
{
    m_sheet = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x00407270
CLifeSpanPage::~CLifeSpanPage()
{
}

// Sets the owning sheet. CFamilyPage::SetSheet 0x004062c0 in the binary (identical-code folding)
void CLifeSpanPage::SetSheet(COwnerSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the list control to its dialog item.
// 0x00407330
void CLifeSpanPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EVENT_LIST, m_list);
}

// MFC message-map plumbing.
// 0x00407360
const AFX_MSGMAP* CLifeSpanPage::GetMessageMap() const
{
    return &CLifeSpanPage::messageMap;
}

// Page set-up: wallpaper, sprites, history directory and the Date / Time / Details columns, then the events.
// 0x00407370: the sheet's wallpaper, the sprites, the history directory, the list's columns, then the events. A
// CKitException is shown.
BOOL CLifeSpanPage::OnInitDialog()
{
    CString directory;
    CString heading;
    CBasePage::OnInitDialog();
    try {
        SetBackground(m_sheet->m_background.hBitmap);
        directory = m_sheet->GetDirectory(kAppletDataDirectory);
        m_sprites.Load(directory + kSpriteFileName);  // ORIGINAL QUIRK: loaded and never drawn by this page
        m_log.SetDirectory(m_sheet->GetDirectory(kHistoryDirectory));
        heading.LoadString(IDS_DATE);
        m_list.InsertColumn(kDateColumn, heading, LVCFMT_LEFT, kDateWidth, kDateColumn);
        heading.LoadString(IDS_TIME);
        m_list.InsertColumn(kTimeColumn, heading, LVCFMT_LEFT, kTimeWidth, kTimeColumn);
        heading.LoadString(IDS_DETAILS);
        m_list.InsertColumn(kDetailsColumn, heading, LVCFMT_LEFT, kDetailsWidth, kDetailsColumn);
        Update();
    }
    catch (CKitException e) {
        e.Show();
    }
    return TRUE;
}

// Refreshes the list for the creature now selected in the game.
// 0x00407510: the selected creature's events, when the game reports an owner and the history has the creature's register
// (nothing while the page has no window). Any MFC exception is reported.
void CLifeSpanPage::Update()
{
    CCreatureRegister creature;
    CString monikerText;
    if (m_hWnd == NULL)
        return;

    try {
        // ORIGINAL BUG: only ShowEvents clears the list, so without an owner or a register the previous creature's
        // events stay listed
        if (m_sheet->m_hasOwner) {
            m_sheet->GetCreatureMoniker(monikerText);
            // the four characters, the first in the lowest byte (as CGameLog::MonikerString writes them)
            // ORIGINAL QUIRK: the characters are sign-extended chars, so one above 0x7f sets every higher byte
            DWORD moniker = (DWORD)monikerText[3];
            moniker = moniker << 8 | (DWORD)monikerText[2];
            moniker = moniker << 8 | (DWORD)monikerText[1];
            moniker = moniker << 8 | (DWORD)monikerText[0];
            if (!m_log.Exists(moniker))
                return;
            m_log.Load(moniker, &creature);  // ORIGINAL QUIRK: the register is read and never used
            ShowEvents(moniker);
        }
    }
    catch (CException* e) {
        e->ReportError();  // ORIGINAL BUG: the exception is never deleted (no e->Delete()): it leaks
    }
}

// Reads the GameLog file and lists every event that belongs to this creature.
// 0x00407620: the list is filled with the creature's lines of the GameLog file: "<moniker>|<time_t>|<event>", the event a
// letter and its argument: a<life stage>, b (born), d (died), e (exported), i (imported), n<name> (named), anything
// else "?". A failing file throws (to Update's catch).
void CLifeSpanPage::ShowEvents(DWORD moniker)
{
    CString monikerText;
    CString date;
    CString time;
    CString details;
    CString word;
    monikerText = CGameLog::MonikerString(moniker);
    m_list.DeleteAllItems();
    CStdioFile file(m_sheet->GetDirectory(kHistoryDirectory) + kGameLogName, CFile::modeRead | CFile::typeText);
    char line[kLineLength];
    // LOGIC NOTE: a line longer than 127 characters is read in pieces; the later pieces do not start with the moniker
    // and are skipped.
    while (file.ReadString(line, sizeof line)) {
        LPCSTR cursor = line;
        char field[kLineLength];
        ReadReplyField(&cursor, field, sizeof field);
        if (monikerText != field)
            continue;

        ReadReplyField(&cursor, field, sizeof field);
        CTime when = {atol(field)};  // the field is a time_t (seconds since 1970)
        date = when.Format(kDateFormat);
        time = when.Format(kTimeFormat);

        ReadReplyField(&cursor, field, sizeof field);
        const char* argument = field + 1;
        switch (tolower(field[0])) {
        case 'a': {
            int stage = atoi(argument);
            details.LoadString(IDS_NEW_LIFE_STAGE);
            if (stage >= 0 && stage < kLifeStages)
                word.LoadString(IDS_FIRST_LIFE_STAGE + stage);
            else
                word = "???";
            details += " " + word;
            break;
        }
        case 'b':
            details.LoadString(IDS_BORN);
            break;
        case 'd':
            details.LoadString(IDS_DIED);
            break;
        case 'e':
            details.LoadString(IDS_EXPORTED);
            break;
        case 'i':
            details.LoadString(IDS_IMPORTED);
            break;
        case 'n':
            word.LoadString(IDS_NAMED);
            details.Format("%s \"%s\"", (LPCSTR)word, argument);
            break;
        default:
            details = "?";
            break;
        }

        int item = m_list.InsertItem(LVIF_TEXT, m_list.GetItemCount(), "", 0, 0, 0, 0);
        if (item != -1) {
            m_list.SetItemText(item, kDateColumn, date);
            m_list.SetItemText(item, kTimeColumn, time);
            m_list.SetItemText(item, kDetailsColumn, details);
        }
    }
}
