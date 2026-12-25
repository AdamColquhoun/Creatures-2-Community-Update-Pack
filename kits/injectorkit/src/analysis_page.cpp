// InjectorKit.exe "Analysis" property page: scans an agent's CAOS scripts and shows its source file, scripts, the
// chemicals it injects and any dangerous commands. Class declaration: src/analysis_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CAnalysisPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00401170 / 0x004011a0 CChemicalGroup's
// implicit constructor / destructor (the eh vector iterators' callbacks for m_chemicals.m_groups), 0x00401210 the scalar
// deleting destructor, 0x00401230 CChemicalTable's implicit destructor (out-of-line copy for the unwind funclets), the
// catch funclet 0x0040150b (OnInitDialog), CObject's inline members 0x00401520..0x00401560 / 0x004015e0,
// CStringArray::GetAt 0x00401ca0 (afxcoll.inl, out of line), CArray<DWORD, DWORD>'s / CGdiObject's / CBitmap's
// destructors 0x004021c0..0x00402315, CListBox's / CTreeCtrl's scalar deleting destructors 0x00402340 / 0x00402360
// (their vtable copies are emitted here because the controls are constructed inline). Comdat functions in this object listed
// under other units: CChemicalTable::GetName 0x00401cd0 (src/chemical_table.cpp), CBasePage::BeginModalState /
// EndModalState 0x00402320 / 0x00402330 (src/base_page.cpp).
// Identical-code folding (a folded body is listed under the object file that holds it): the body at 0x00401060 (`mov eax,
// &CBasePage::classCBasePage`) lies in this object, so it is listed as CAnalysisPage::_GetBaseClass (CBasePage::GetRuntimeClass
// and the other pages' base getters are folded into it: unlisted copies); likewise 0x004013b0 (`mov eax,
// &CBasePage::messageMap`) is CAnalysisPage::_GetBaseMessageMap (CBasePage::GetMessageMap and the other pages' map base
// getters are folded into it).
#include <windows.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "analysis_page.h"
#include "injector_sheet.h"
#include "medicine.h"
#include "kit.h"

// RE_CLASS(CAnalysisPage)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(_GetBaseClass, 0x00401060)
// RE_HOOK(GetRuntimeClass, 0x00401070)
// RE_HOOK(CAnalysisPage, 0x00401080)
// RE_HOOK(~CAnalysisPage, 0x004012a0)
// RE_HOOK(SetSheet, 0x00401360)
// RE_HOOK(DoDataExchange, 0x00401370)
// RE_HOOK(_GetBaseMessageMap, 0x004013b0)
// RE_HOOK(GetMessageMap, 0x004013c0)
// RE_HOOK(OnInitDialog, 0x004013d0)
// RE_HOOK(FillAgentList, 0x00401570)
// RE_HOOK(OnSelchangeAgentList, 0x004015f0)
// RE_HOOK(Analyse, 0x00401650)
// RE_HOOK(FindChemicals, 0x00401d00)
// RE_HOOK(FindWarnings, 0x00401f30)
// RE_HOOK(NextToken, 0x00402140)

enum {
    IDD_ANALYSIS = 0x84,      // DIALOG 0x84 "Analysis"
    IDC_AGENT_LIST = 0x3e8,   // list box "Agent list"
    IDC_RESULTS = 0x3fa,      // tree view (SysTreeView32) inside the "Results of Analysis" group box
    IDB_ANALYSIS_ICONS = 0x85,  // 16x16 icons, cyan background
};
enum {  // string table (English texts)
    IDS_EVENT_DEACTIVATE = 0x65,  // "Deactivate" .. 0x71 "Eat": the names of the 13 object events 0..12
    IDS_EVENT = 0x72,             // "Event" (an event number past the table)
    IDS_GENERAL = 0x73,           // "General Information:"
    IDS_SCRIPTS = 0x74,           // "Scripts:"
    IDS_CHEMICALS = 0x75,         // "Chemicals Affected:"
    IDS_WARNINGS = 0x76,          // "Warnings:"
    IDS_FILE = 0x77,              // "File"
    IDS_INSTALL_SCRIPT = 0x78,    // "Installation script"
    IDS_NO_INSTALL_SCRIPT = 0x79, // "No Installation script"
    IDS_REMOVE_SCRIPT = 0x7a,     // "Removal script"
    IDS_NO_REMOVE_SCRIPT = 0x7b,  // "No Removal script"
    IDS_KILL_WARNING = 0x7c,      // "DANGER - contains suspicious kill commands"
    IDS_FIRE_WARNING = 0x7d,      // "Fires creature neurons"
};
enum {  // images of IDB_ANALYSIS_ICONS
    kGeneralImage = 0,
    kWarningImage = 1,
    kChemicalImage = 2,
    kScriptImage = 3,
};
static const int kMainDirectory = 0;           // CBaseSheet::GetDirectory: the game's main directory
static const int kIconSize = 16;
static const int kIconGrowBy = 8;
static const COLORREF kIconMask = RGB(0, 255, 255);
static const int kEventNameCount = 13;         // events 0..12 have a name
static const char kChemCommand[] = "chem";     // chem <chemical> <amount>
static const char kStimCommand[] = "stim";     // stim <kind> [writ <target>] <4 arguments> then 4 x <chemical> <amount>
static const char kWritKeyword[] = "writ";
static const char kEnumCommand[] = "enum";     // enum <family> <genus> <species> ... next
static const char kNextCommand[] = "next";
static const char kKillCommand[] = "kill";
static const char kFireCommand[] = "fire";

const CRuntimeClass CAnalysisPage::classCAnalysisPage = {
    "CAnalysisPage", sizeof(CAnalysisPage), 0xFFFF, &CAnalysisPage::CreateObject, &CAnalysisPage::_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CAnalysisPage::_messageEntries[] = {
    {WM_COMMAND, (WORD)LBN_SELCHANGE, IDC_AGENT_LIST, IDC_AGENT_LIST, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CAnalysisPage::OnSelchangeAgentList},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CAnalysisPage::messageMap = {&CAnalysisPage::_GetBaseMessageMap, &CAnalysisPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00401000
CObject* __stdcall CAnalysisPage::CreateObject()
{
    return new CAnalysisPage;
}

// MFC runtime-class plumbing: the base class is CBasePage.
// 0x00401060
// The class record's base getter. CBasePage::GetRuntimeClass returns the same record and is folded into this body (the
// CCoverPage / CInjectorPage records use it too).
CRuntimeClass* __stdcall CAnalysisPage::_GetBaseClass()
{
    return RUNTIME_CLASS(CBasePage);
}

// MFC runtime-class plumbing.
// 0x00401070
CRuntimeClass* CAnalysisPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CAnalysisPage);
}

// The page for dialog 0x84 "Analysis", not yet attached to a sheet.
// 0x00401080
CAnalysisPage::CAnalysisPage()
    : CBasePage(IDD_ANALYSIS, 0)
{
    m_sheet = NULL;
    m_general = NULL;
    m_scripts = NULL;
    m_chemicalsItem = NULL;
    m_warnings = NULL;
}

// Nothing to do by hand: the members clean themselves up.
// 0x004012a0
CAnalysisPage::~CAnalysisPage()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_images, m_chemicals (its
    // groups' CArray buffers and names, inline), m_agents, m_results) and the CBasePage base.
}

// Attaches the page to the kit window (for the cabinet, the wallpaper and the game directories).
// 0x00401360
void CAnalysisPage::SetSheet(CInjectorSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the tree and list box members to their dialog controls.
// 0x00401370
void CAnalysisPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_RESULTS, m_results);
    DDX_Control(pDX, IDC_AGENT_LIST, m_agents);
}

// MFC message-map plumbing: the base map is CBasePage's.
// 0x004013b0
// The message map's base getter. CBasePage::GetMessageMap returns the same map and is folded into this body (the
// CCoverPage / CInjectorPage maps use it too).
const AFX_MSGMAP* __stdcall CAnalysisPage::_GetBaseMessageMap()
{
    return &CBasePage::messageMap;
}

// MFC message-map plumbing.
// 0x004013c0
const AFX_MSGMAP* CAnalysisPage::GetMessageMap() const
{
    return &CAnalysisPage::messageMap;
}

// Sets the page up when it is first shown.
// 0x004013d0
// The sheet's wallpaper as background, the agent list, the chemical names from the game directory, and the tree's
// icons. A CKitException from loading the chemical names is shown and the rest skipped; the image list is only attached
// when it was created, the bitmap loaded and added.
BOOL CAnalysisPage::OnInitDialog()
{
    CBitmap icons;
    CBasePage::OnInitDialog();
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        FillAgentList();
        m_chemicals.Load(m_sheet->GetDirectory(kMainDirectory));
        if (m_images.Create(kIconSize, kIconSize, ILC_COLOR24 | ILC_MASK, 0, kIconGrowBy) &&
            icons.LoadBitmap(IDB_ANALYSIS_ICONS) && m_images.Add(&icons, kIconMask) != -1)
        {
            m_results.SetImageList(&m_images, TVSIL_NORMAL);
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Lists the cabinet's agents by name.
// 0x00401570
// One list entry per agent of the cabinet; the list box sorts them, so each keeps its cabinet index as item data.
void CAnalysisPage::FillAgentList()
{
    if (m_sheet == NULL)
        return;
    MedicineCabinet& cabinet = m_sheet->m_cabinet;
    m_agents.ResetContent();
    for (int i = 0; i < cabinet.m_medicines.GetSize(); i++)
    {
        int index = m_agents.AddString(cabinet.m_medicines[i]->m_name);
        if (index != LB_ERR)
            m_agents.SetItemData(index, i);
    }
}

// LBN_SELCHANGE: analyses the agent the player picked.
// 0x004015f0
// No selection clears the tree (Analyse(NULL)); a selected entry without item data does nothing.
void CAnalysisPage::OnSelchangeAgentList()
{
    if (m_sheet == NULL)
        return;
    Medicine* medicine = NULL;
    int selection = m_agents.GetCurSel();
    if (selection != LB_ERR)
    {
        int index = (int)m_agents.GetItemData(selection);
        if (index < 0 || index >= m_sheet->m_cabinet.m_medicines.GetSize())
            return;
        medicine = m_sheet->m_cabinet.m_medicines[index];
    }
    Analyse(medicine);
}

// Fills the results tree for one agent.
// 0x00401650
// Clears the tree, then (for an agent) adds the four headings and under them: the agent's COB file name, whether it has an
// installation / removal script, one line per event script ("<family genus species> event name"), the names of the
// chemicals its scripts inject, and the warnings; the warnings heading is expanded. Nothing is added below the headings
// when one of them could not be inserted.
void CAnalysisPage::Analyse(Medicine* medicine)
{
    CString text;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local `unusedName`
    CString heading;
    char fileName[_MAX_FNAME];
    char extension[_MAX_EXT];
    int chemicals[kChemicalCount];
    UINT eventNames[kEventNameCount] = {
        IDS_EVENT_DEACTIVATE, IDS_EVENT_DEACTIVATE + 1, IDS_EVENT_DEACTIVATE + 2, IDS_EVENT_DEACTIVATE + 3,
        IDS_EVENT_DEACTIVATE + 4, IDS_EVENT_DEACTIVATE + 5, IDS_EVENT_DEACTIVATE + 6, IDS_EVENT_DEACTIVATE + 7,
        IDS_EVENT_DEACTIVATE + 8, IDS_EVENT_DEACTIVATE + 9, IDS_EVENT_DEACTIVATE + 10, IDS_EVENT_DEACTIVATE + 11,
        IDS_EVENT_DEACTIVATE + 12};
    memset(chemicals, 0, sizeof chemicals);

    m_results.DeleteAllItems();
    if (medicine == NULL)
        return;

    heading.LoadString(IDS_GENERAL);
    m_general = m_results.InsertItem(heading, kGeneralImage, kGeneralImage, TVI_ROOT, TVI_LAST);
    heading.LoadString(IDS_SCRIPTS);
    m_scripts = m_results.InsertItem(heading, kScriptImage, kScriptImage, TVI_ROOT, TVI_LAST);
    heading.LoadString(IDS_CHEMICALS);
    m_chemicalsItem = m_results.InsertItem(heading, kChemicalImage, kChemicalImage, TVI_ROOT, TVI_LAST);
    heading.LoadString(IDS_WARNINGS);
    m_warnings = m_results.InsertItem(heading, kWarningImage, kWarningImage, TVI_ROOT, TVI_LAST);
    if (m_general == NULL || m_scripts == NULL || m_chemicalsItem == NULL || m_warnings == NULL)
        return;

    // General Information: File "<name><extension>" of the agent's COB file
    if (medicine->m_cob != NULL)
    {
        _splitpath(medicine->m_cob->m_path, NULL, NULL, fileName, extension);
        heading.LoadString(IDS_FILE);
        text.Format("%s \"%s%s\"", (LPCSTR)heading, fileName, extension);
        m_results.InsertItem(text, kGeneralImage, kGeneralImage, m_general, TVI_LAST);
    }

    // Scripts: installation / removal script, or a warning that it is missing
    text = (LPCSTR)medicine->m_installScript;
    if (!text.IsEmpty())
    {
        heading.LoadString(IDS_INSTALL_SCRIPT);
        m_results.InsertItem(heading, kScriptImage, kScriptImage, m_scripts, TVI_LAST);
    }
    else
    {
        heading.LoadString(IDS_NO_INSTALL_SCRIPT);
        m_results.InsertItem(heading, kWarningImage, kWarningImage, m_warnings, TVI_LAST);
    }
    text = (LPCSTR)medicine->m_removeScript;
    if (!text.IsEmpty())
    {
        heading.LoadString(IDS_REMOVE_SCRIPT);
        m_results.InsertItem(heading, kScriptImage, kScriptImage, m_scripts, TVI_LAST);
    }
    else
    {
        heading.LoadString(IDS_NO_REMOVE_SCRIPT);
        m_results.InsertItem(heading, kWarningImage, kWarningImage, m_warnings, TVI_LAST);
    }

    // Scripts: each event script starts "scrp <family> <genus> <species> <event>"
    for (int i = 0; i < medicine->m_eventScripts.GetSize(); i++)
    {
        LPCSTR cursor = medicine->m_eventScripts.ElementAt(i);
        NextToken(&cursor);  // "scrp"
        int family = atoi(NextToken(&cursor));
        int genus = atoi(NextToken(&cursor));
        int species = atoi(NextToken(&cursor));
        int event = atoi(NextToken(&cursor));
        // FIXED (was ORIGINAL BUG): check lower bound (event >= 0) before indexing eventNames
        if (event >= 0 && event < kEventNameCount)
        {
            CString name;
            name.LoadString(eventNames[event]);
            text.Format("<%d %d %d> %s", family, genus, species, (LPCSTR)name);
        }
        else
        {
            CString name;
            name.LoadString(IDS_EVENT);
            text.Format("<%d %d %d> %s %d", family, genus, species, (LPCSTR)name, event);
        }
        m_results.InsertItem(text, kScriptImage, kScriptImage, m_scripts, TVI_LAST);
    }

    // Chemicals Affected: every chemical any script injects, in chemical order
    FindChemicals(medicine->m_installScript, chemicals);
    for (int i = 0; i < medicine->m_eventScripts.GetSize(); i++)
    {
        LPCSTR script = medicine->m_eventScripts.ElementAt(i);
        FindChemicals(script, chemicals);
    }
    FindChemicals(medicine->m_removeScript, chemicals);
    for (int chemical = 0; chemical < kChemicalCount; chemical++)
    {
        if (chemicals[chemical] != 0)
        {
            text.Format("%s", (LPCSTR)m_chemicals.GetName((BYTE)chemical));
            m_results.InsertItem(text, kChemicalImage, kChemicalImage, m_chemicalsItem, TVI_LAST);
        }
    }

    // Warnings
    FindWarnings(medicine->m_installScript);
    for (int i = 0; i < medicine->m_eventScripts.GetSize(); i++)
    {
        LPCSTR script = medicine->m_eventScripts.ElementAt(i);
        FindWarnings(script);
    }
    FindWarnings(medicine->m_removeScript);
    m_results.Expand(m_warnings, TVE_EXPAND);
}

// Finds which chemicals a script gives to creatures.
// 0x00401d00
// Marks the chemicals a script injects: "chem <chemical> <amount>" and the four <chemical> <amount> pairs of a
// "stim" command (after its kind, an optional "writ <target>" and four more arguments). Chemical 0 and numbers outside
// 1..255 are ignored.
void CAnalysisPage::FindChemicals(LPCSTR script, int* chemicals)
{
    if (script == NULL || chemicals == NULL)
        return;
    LPCSTR cursor = script;
    while (*cursor != '\0')
    {
        LPCSTR word = NextToken(&cursor);
        if (strcmp(word, kChemCommand) == 0)
        {
            int chemical = atoi(NextToken(&cursor));
            if (chemical > 0 && chemical < kChemicalCount)
                chemicals[chemical] = 1;
            NextToken(&cursor);  // the amount
        }
        else if (strcmp(word, kStimCommand) == 0)
        {
            if (strcmp(NextToken(&cursor), kWritKeyword) == 0)
                NextToken(&cursor);  // the target
            NextToken(&cursor);
            NextToken(&cursor);
            NextToken(&cursor);
            NextToken(&cursor);
            for (int pair = 0; pair < 4; pair++)
            {
                int chemical = atoi(NextToken(&cursor));
                if (chemical > 0 && chemical < kChemicalCount)
                    chemicals[chemical] = 1;
                NextToken(&cursor);  // the amount
            }
        }
    }
}

// Flags dangerous commands in a script.
// 0x00401f30
// Adds a warning under "Warnings:" for every "fire" command, and for a "kill" command inside an "enum" whose genus or
// species is 0 (a wildcard: every object of that kind); "next" ends the enum. After a warning the enum no longer counts.
void CAnalysisPage::FindWarnings(LPCSTR script)
{
    if (script == NULL)
        return;
    CString text;
    BOOL wildEnum = FALSE;
    LPCSTR cursor = script;
    while (*cursor != '\0')
    {
        LPCSTR word = NextToken(&cursor);
        if (strcmp(word, kEnumCommand) == 0)
        {
            // FIXED (was ORIGINAL QUIRK): also treat a wildcard family (0) as a wildcard enum
            int family = atoi(NextToken(&cursor));
            int genus = atoi(NextToken(&cursor));
            int species = atoi(NextToken(&cursor));
            if (family == 0 || genus == 0 || species == 0)
                wildEnum = TRUE;
        }
        else if (strcmp(word, kNextCommand) == 0)
        {
            wildEnum = FALSE;
        }
        else if (strcmp(word, kKillCommand) == 0 && wildEnum)
        {
            text.LoadString(IDS_KILL_WARNING);
            m_results.InsertItem(text, kWarningImage, kWarningImage, m_warnings, TVI_LAST);
            wildEnum = FALSE;
        }
        else if (strcmp(word, kFireCommand) == 0)
        {
            text.LoadString(IDS_FIRE_WARNING);
            m_results.InsertItem(text, kWarningImage, kWarningImage, m_warnings, TVI_LAST);
            wildEnum = FALSE;
        }
    }
}

// A minimal CAOS tokeniser.
// 0x00402140
// Skips white space and commas, then copies the word up to the next white space, comma or the end of the text into a
// static buffer (at most 255 characters; the rest of a longer word is skipped) and leaves *cursor after it. Every call
// overwrites the buffer.
LPSTR CAnalysisPage::NextToken(LPCSTR* cursor)
{
    static char token[256];  // 0x00410558
    if (cursor == NULL || *cursor == NULL)
    {
        token[0] = '\0';
        return token;
    }
    LPCSTR p = *cursor;
    UINT length = 0;
    // FIXED (was ORIGINAL BUG): cast *p to unsigned char before passing to isspace
    while (*p != '\0' && (isspace((unsigned char)*p) || *p == ','))
        p++;
    while (*p != '\0' && !isspace((unsigned char)*p) && *p != ',')
    {
        if (length < sizeof token - 1)
            token[length++] = *p;
        p++;
    }
    *cursor = p;
    token[length] = '\0';
    return token;
}
