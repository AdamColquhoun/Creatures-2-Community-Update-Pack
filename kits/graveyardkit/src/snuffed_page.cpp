// GraveyardKit.exe: the "New Deaths" tab, where the player gives each newly dead Norn a gravestone
// (epitaph and photo) and registers the death. Class declaration: src/snuffed_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CSnuffedItPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004088e0 scalar deleting destructor, the catch funclets 0x00408cff
// (OnInitDialog), 0x00408ee9 (LoadDeaths), 0x00409184 / 0x0040919f (OnRegisterDeath) and LoadDeaths' code after its try
// block 0x00408f07 (Clear, the epilogue: an eh-tail Ghidra split off); library code (afxtempl.h, the
// CList<CCreatureRegister*, CCreatureRegister*> instantiation, vtable 0x0040d670): 0x00409400 its destructor, 0x00409470
// Serialize, 0x00409590 its scalar deleting destructor, 0x004095b0 RemoveAll; 0x004095e0 / 0x00409600 the scalar deleting
// destructors of CStatic / CListBox (their vtables 0x0040d684 / 0x0040d744 are emitted here because m_noDeaths /
// m_deathList are constructed inline).
// Identical-code folding: CSnuffedItPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070) and _GetBaseMessageMap
// is CBasePage::GetMessageMap (0x00401140).
#include <windows.h>
#include "snuffed_page.h"
#include "graveyard_sheet.h"
#include "kit.h"

// RE_CLASS(CSnuffedItPage)
// RE_HOOK(CreateObject, 0x00408750)
// RE_HOOK(GetRuntimeClass, 0x004087b0)
// RE_HOOK(CSnuffedItPage, 0x004087c0)
// RE_HOOK(~CSnuffedItPage, 0x00408900)
// RE_HOOK(SetSheet, 0x00408ae0)
// RE_HOOK(DoDataExchange, 0x00408af0)
// RE_HOOK(GetMessageMap, 0x00408b60)
// RE_HOOK(OnInitDialog, 0x00408b70)
// RE_HOOK(OnPreview, 0x00408d10)
// RE_HOOK(LoadDeaths, 0x00408d40)
// RE_HOOK(FillDeathList, 0x00408f50)
// RE_HOOK(OnRegisterDeath, 0x00408fb0)
// RE_HOOK(UpdateDeathCount, 0x004091b0)
// RE_HOOK(SelectDeath, 0x004092a0)
// RE_HOOK(OnDeathListSelChange, 0x004093c0)

static const UINT IDD_NEW_DEATHS = 0x84;    // "New Deaths"
static const UINT IDS_NEW_DEATHS = 0x67;    // "%d new deaths"
static const UINT IDS_ONE_NEW_DEATH = 0x68; // "1 New Death"
static const UINT IDC_GRAVE = 0x2a;         // the gravestone window's child id
static const DWORD kGraveStyle = WS_CHILD | WS_VISIBLE;
static const char kGraveCreateFailed[] = "Internal error (CGraveWnd::Create() failed)";
// the epitaph that registers nothing but adds the hidden "Groovy" page to the sheet
static const char kGroovyEpitaph[] = "wow man look at the colours on the wall";
// the CAOS macro sent once a death is registered: the creature's body leaves the world
static const char kRemoveCreatureMacro[] = "doif crea %ld ne 0,rmev crea %ld,endi";
static const UINT kDeathRegistered = 0x8057;  // posted to the sheet: its Graveyard page refreshes its list
static const int kNoSelection = -1;

// CBaseSheet::GetDirectory
static const int kAppletDataDirectory = 3;  // Grave.bmp
static const int kHistoryDirectory = 6;     // the creature registers and the photo albums

// CCreatureRegister::m_state / m_genus
static const int kDead = 1;
static const int kNorn = 1;

static CRuntimeClass* __stdcall CSnuffedItPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CSnuffedItPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CSnuffedItPage::classCSnuffedItPage = {
    "CSnuffedItPage", sizeof(CSnuffedItPage), 0xFFFF, &CSnuffedItPage::CreateObject, &CSnuffedItPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CSnuffedItPage::_messageEntries[] = {
    {WM_COMMAND, BN_CLICKED, IDC_PREVIEW, IDC_PREVIEW, 12 /* AfxSig_vv */, (AFX_PMSG)&CSnuffedItPage::OnPreview},
    {WM_COMMAND, BN_CLICKED, IDC_REGISTER_DEATH, IDC_REGISTER_DEATH, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CSnuffedItPage::OnRegisterDeath},
    {WM_COMMAND, LBN_SELCHANGE, IDC_DEATH_LIST, IDC_DEATH_LIST, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CSnuffedItPage::OnDeathListSelChange},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CSnuffedItPage::messageMap = {&CSnuffedItPage_GetBaseMessageMap, &CSnuffedItPage::_messageEntries[0]};

// MFC factory (IMPLEMENT_DYNCREATE).
// 0x00408750
CObject* __stdcall CSnuffedItPage::CreateObject()
{
    return new CSnuffedItPage;
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x004087b0
CRuntimeClass* CSnuffedItPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CSnuffedItPage);
}

// Builds the page from dialog 0x84; nothing selected.
// 0x004087c0: the members are constructed in order (CIconLabel's constructor 0x00409fe0, the inline CListBox / CStatic /
// CButton constructors, CGraveWnd's 0x00405320, CGameLog's 0x00404990, the inline CList with blocks of 10 nodes)
CSnuffedItPage::CSnuffedItPage()
    : CBasePage(IDD_NEW_DEATHS, 0)
{
    m_sheet = NULL;
    m_selection = kNoSelection;
}

// Frees the records of the deaths still listed.
// 0x00408900: the registers still listed are deleted; then the compiler destroys the members in reverse order: m_deaths
// (the CList's destructor inline: RemoveAll), m_log (CGameLog's destructor inline: its CArray's block is deleted, its
// CString destroyed), m_grave (~CGraveWnd 0x004054d0), m_preview / m_registerDeath (~CButton), m_noDeaths (~CStatic),
// m_deathList (~CListBox), m_deathCount (~CIconLabel 0x0040a020), CBasePage.
CSnuffedItPage::~CSnuffedItPage()
{
    while (m_deaths.GetCount() != 0)
        delete m_deaths.RemoveHead();
}

// Links the page to the main window.
// 0x00408ae0
void CSnuffedItPage::SetSheet(CGraveyardSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the label, list, static text and buttons to their dialog controls.
// 0x00408af0
void CSnuffedItPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_DEATH_COUNT, m_deathCount);
    DDX_Control(pDX, IDC_DEATH_LIST, m_deathList);
    DDX_Control(pDX, IDC_NO_DEATHS, m_noDeaths);
    DDX_Control(pDX, IDC_REGISTER_DEATH, m_registerDeath);
    DDX_Control(pDX, IDC_PREVIEW, m_preview);
}

// MFC message-map boilerplate: returns this class's map.
// 0x00408b60
const AFX_MSGMAP* CSnuffedItPage::GetMessageMap() const
{
    return &CSnuffedItPage::messageMap;
}

// Sets up the page: wallpaper, gravestone window, the list of new deaths, first one selected.
// 0x00408b70: the sheet's wallpaper, the gravestone window over the "no deaths" text, the history directory, the dead,
// the stone's editing state from "Preview", then the first creature (or none). A CKitException (the base call included:
// the try encloses it) is shown; any other exception passes on.
BOOL CSnuffedItPage::OnInitDialog()
{
    try {
        CBasePage::OnInitDialog();
        if (m_sheet == NULL)
            return TRUE;
        SetBackground(m_sheet->m_background.hBitmap);
        CRect frame;
        m_noDeaths.GetWindowRect(&frame);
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
        m_log.SetDirectory(m_sheet->GetDirectory(kHistoryDirectory));
        LoadDeaths();
        m_grave.SetEditable(!m_preview.GetCheck());
        SelectDeath(m_deaths.GetCount() != 0 ? 0 : kNoSelection);
    }
    catch (CKitException e) {
        e.Show();
    }
    return TRUE;
}

// "Preview" check box: show the stone as it will look, or in edit mode.
// 0x00408d10: "Preview" checked = the stone as the Graveyard page shows it (no epitaph box, no photo buttons)
void CSnuffedItPage::OnPreview()
{
    m_grave.SetEditable(!m_preview.GetCheck());
}

// Finds every dead Norn whose death is not yet registered.
// 0x00408d40: every dead Norn of the log whose death has not been registered (m_value54 clear) is loaded into a register
// of its own and appended to m_deaths, in the log's order; then the list box. A CException is reported (the deaths
// loaded so far stay listed, the list box is not filled).
void CSnuffedItPage::LoadDeaths()
{
    // FIXED (was ORIGINAL QUIRK): removed unused local CString and read each file only once instead of twice.
    // FIXED (was ORIGINAL BUG): track the pending CCreatureRegister* so an exception from Load deletes it instead of leaking.
    CCreatureRegister* death = NULL;
    try {
        m_log.Scan();
        for (int i = 0; i < m_log.GetCount(); i++) {
            DWORD moniker = m_log.GetMoniker(i);
            if (death == NULL)
                death = new CCreatureRegister;
            m_log.Load(moniker, death);
            if (death->m_state == kDead && death->m_genus == kNorn && death->m_value54 == 0) {
                m_deaths.AddTail(death);
                death = NULL;
            }
        }
        delete death;
        death = NULL;
    }
    catch (CException* e) {
        delete death;
        e->ReportError();
        e->Delete();
    }
    FillDeathList();
    m_log.Clear();
}

// Fills the list box with the names of the listed creatures.
// 0x00408f50: one line per listed creature (its name), in m_deaths' order
void CSnuffedItPage::FillDeathList()
{
    m_deathList.ResetContent();
    if (m_deaths.GetCount() != 0) {
        POSITION pos = m_deaths.GetHeadPosition();
        while (pos != NULL)
            m_deathList.AddString(m_deaths.GetNext(pos)->m_name);
    }
}

// "Register Death": saves the epitaph, removes the body from the world and moves the creature to the Graveyard.
// 0x00408fb0: the creature shown is registered: its register is marked (m_value54 = 1, the Graveyard page lists it) and
// saved, the game removes its body, it leaves m_deaths (the next one, or the new last one, is shown) and the sheet is
// told (its Graveyard page refreshes). The easter-egg epitaph registers nothing: it adds the "Groovy" page instead.
// A CException is reported, a CKitException shown.
void CSnuffedItPage::OnRegisterDeath()
{
    if (m_sheet == NULL)
        return;
    CString text;
    try {
        if (m_selection != kNoSelection) {
            POSITION pos = m_deaths.FindIndex(m_selection);
            if (pos == NULL)
                return;
            CCreatureRegister* record = m_deaths.GetAt(pos);
            text = (LPCSTR)record->m_text40;
            if (_stricmp(text, kGroovyEpitaph) == 0) {
                m_sheet->AddGroovyPage();
            } else {
                record->m_value54 = TRUE;
                m_log.Save(record);
                text.Format(kRemoveCreatureMacro, record->m_value04, record->m_value04);
                m_sheet->m_game.SendMacro(text);
                m_deaths.RemoveAt(pos);
                int selection = m_selection;
                if (selection >= m_deaths.GetCount())
                    selection--;
                FillDeathList();
                // FIXED (was ORIGINAL QUIRK): removed redundant m_grave.SetRecord call; SelectDeath sets it once.
                SelectDeath(selection);
                delete record;
                m_sheet->PostMessage(kDeathRegistered);
            }
        }
    }
    catch (CException* e) {
        e->ReportError();
        e->Delete();
    }
    catch (CKitException e) {
        e.Show();
    }
}

// Shows how many new deaths there are, or the "no deaths" text.
// 0x004091b0: with deaths listed, the count label ("1 New Death" / "<n> new deaths") and the stone show; without, the
// "There are no unregistered deaths." text. The label is hidden first and shown again with its new text.
void CSnuffedItPage::UpdateDeathCount()
{
    CString text;
    m_deathCount.ShowWindow(SW_HIDE);
    if (m_deaths.GetCount() != 0) {
        m_noDeaths.ShowWindow(SW_HIDE);
        m_grave.ShowWindow(SW_SHOW);
        int count = m_deaths.GetCount();
        if (count == 1)
            text.LoadString(IDS_ONE_NEW_DEATH);
        else
            text.Format(IDS_NEW_DEATHS, count);
        m_deathCount.SetWindowText(text);
        m_deathCount.ShowWindow(SW_SHOW);
    } else {
        m_noDeaths.ShowWindow(SW_SHOW);
        m_grave.ShowWindow(SW_HIDE);
    }
}

// Shows the chosen creature on the gravestone and enables the buttons.
// 0x004092a0: index is not range-checked (the callers pass a valid index or -1); the buttons work only with a creature
// shown
void CSnuffedItPage::SelectDeath(int index)
{
    m_selection = index;
    POSITION pos = (m_deaths.GetCount() != 0 && index != kNoSelection) ? m_deaths.FindIndex(m_selection) : NULL;
    if (pos != NULL) {
        // FIXED (was ORIGINAL QUIRK): removed unused local CString.
        m_grave.SetRecord(m_deaths.GetAt(pos));
    } else {
        m_selection = kNoSelection;
        m_grave.SetRecord(NULL);
    }
    if (m_selection != kNoSelection) {
        m_registerDeath.EnableWindow(TRUE);
        m_preview.EnableWindow(TRUE);
    } else {
        m_registerDeath.EnableWindow(FALSE);
        m_preview.EnableWindow(FALSE);
    }
    if (m_selection != kNoSelection)
        m_deathList.SetCurSel(m_selection);
    else
        m_deathList.SetCurSel(kNoSelection);
    UpdateDeathCount();
}

// The player picked a name in the list.
// 0x004093c0
void CSnuffedItPage::OnDeathListSelChange()
{
    int selection = m_deathList.GetCurSel();
    // FIXED (was ORIGINAL QUIRK): removed redundant `selection != LB_ERR` test (covered by `selection >= 0`).
    if (selection >= 0 && selection < m_deaths.GetCount())
        SelectDeath(selection);
    else
        SelectDeath(kNoSelection);
}
