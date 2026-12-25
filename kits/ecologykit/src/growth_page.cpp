// EcologyKit.exe "Growth" property page: graphs the population of chosen plant kinds over time. Unfinished: the kit
// never shows it and never connects it to the game (see the header). Class declaration: src/growth_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CGrowthPage, CPropertyPage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407840 scalar deleting destructor, 0x00407860 GraphTrace's implicit
// destructor (add ecx, 0x10c; jmp CString::~CString: the vector destructor callback of m_traces, as ScienceKit.exe
// 0x00404120 / BreedersKit.exe 0x0040a350), the catch funclet 0x00407ded (Sample), 0x004082c0 / 0x004082e0 the scalar
// deleting destructors of CStatic / CListBox (their vtable copies are emitted here because the controls are constructed
// inline; CListCtrl's 0x00401690 is in the first object).
// Identical-code folding (rows by object file, the folded-body rule): the class record's base getter is
// CBasePage::_GetBaseClass 0x00402020 and the message map's base getter CDisastersPage::_GetBaseMessageMap 0x004055d0
// (both return the CPropertyPage records); this unit keeps file-static copies without rows.
#include <windows.h>
#include <stdlib.h>
#include "growth_page.h"
#include "ecology_sheet.h"
#include "agent_schema.h"
#include "kit.h"

// RE_CLASS(CGrowthPage)
// RE_HOOK(CreateObject, 0x004076e0)
// RE_HOOK(GetRuntimeClass, 0x00407740)
// RE_HOOK(CGrowthPage, 0x00407750)
// RE_HOOK(~CGrowthPage, 0x00407870)
// RE_HOOK(DoDataExchange, 0x00407930)
// RE_HOOK(GetMessageMap, 0x00407980)
// RE_HOOK(OnInitDialog, 0x00407990)
// RE_HOOK(OnTimer, 0x00407a70)
// RE_HOOK(FillPlantList, 0x00407ae0)
// RE_HOOK(FindPlant, 0x00407c00)
// RE_HOOK(NameTraces, 0x00407c80)
// RE_HOOK(Sample, 0x00407d00)
// RE_HOOK(ShowTraces, 0x00407e10)
// RE_HOOK(ClearPlotted, 0x00407e60)
// RE_HOOK(OnDblclkPlantList, 0x00407e80)
// RE_HOOK(OnSelchangeGroupList, 0x00407fc0)
// RE_HOOK(UpdatePlantMarks, 0x00407fd0)
// RE_HOOK(FillGroupList, 0x004080b0)
// RE_HOOK(ReadGroupFilter, 0x004081d0)
// RE_HOOK(OnDestroy, 0x00408210)
// RE_HOOK(OnSetActive, 0x00408230)
// RE_HOOK(OnKillActive, 0x00408250)
// RE_HOOK(EnableTimer, 0x00408270)

enum {
    IDD_GROWTH = 0x84,          // DIALOGEX 0x84 "Growth" (lang 0x809)
    IDB_PLANT_MARKS = 0x86,     // list icons: blank, then one mark per graph slot (the bitmap ScienceKit's page uses)
    IDC_PLANT_LIST = 0x3ea,     // SysListView32 (LVS_REPORT | LVS_NOCOLUMNHEADER)
    IDC_GRAPH_FRAME = 0x3f1,    // static frame (SS_BLACKFRAME)
    IDC_GROUP_LIST = 0x3fd,     // list box (LBS_NOTIFY | LBS_SORT | LBS_NOINTEGRALHEIGHT)
};
static const UINT kSampleTimer = 1;
static const UINT kSamplePeriod = 500;     // ms between samples (also the graph's time scale)
static const int kGraphRange = 50;         // samples across the graph
static const int kIconWidth = 16;
static const int kPlantColumnWidth = 300;
// genus numbers of the plant groups (the agent schema's classifiers: family 2 = plants)
static const int kGenusBadPlant = 15;
static const int kGenusGoodPlant = 4;
static const int kGenusFlower = 24;
static const int kGenusFruit = 25;
static const int kGenusRoot = 23;
static const int kGenusSeed = 21;

static CRuntimeClass* __stdcall CGrowthPage_GetBaseClass()  // folded into CBasePage::_GetBaseClass (0x00402020)
{
    return RUNTIME_CLASS(CPropertyPage);
}
static const AFX_MSGMAP* __stdcall CGrowthPage_GetBaseMessageMap()  // folded into CDisastersPage::_GetBaseMessageMap (0x004055d0)
{
    return &CPropertyPage::messageMap;
}

const CRuntimeClass CGrowthPage::classCGrowthPage = {
    "CGrowthPage", sizeof(CGrowthPage), 0xFFFF, &CGrowthPage::CreateObject, &CGrowthPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CGrowthPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CGrowthPage::OnTimer},
    {WM_NOTIFY, (WORD)(int)NM_DBLCLK, IDC_PLANT_LIST, IDC_PLANT_LIST, 0x26 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CGrowthPage::OnDblclkPlantList},
    {WM_COMMAND, (WORD)LBN_SELCHANGE, IDC_GROUP_LIST, IDC_GROUP_LIST, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CGrowthPage::OnSelchangeGroupList},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CGrowthPage::OnDestroy},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CGrowthPage::messageMap = {&CGrowthPage_GetBaseMessageMap, &CGrowthPage::_messageEntries[0]};

// Creates a page object for MFC's dynamic creation.
// 0x004076e0
CObject* __stdcall CGrowthPage::CreateObject()
{
    return new CGrowthPage;
}

// Returns the class record (MFC run-time type information).
// 0x00407740
CRuntimeClass* CGrowthPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CGrowthPage);
}

// Constructs the page from dialog template 0x84 with no timer and every genus shown.
// 0x00407750
CGrowthPage::CGrowthPage()
    : CPropertyPage(IDD_GROWTH), m_timerId(0), m_sampleCount(0), m_schema(NULL), m_genusFilter(kAllGenera)
{
    // ORIGINAL QUIRK: m_sheet and m_schema stay NULL: nothing in EcologyKit.exe sets them and the sheet never adds the page
    m_sheet = NULL;
    ClearPlotted();
}

// Destructor.
// 0x00407870
CGrowthPage::~CGrowthPage()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_images, the 21 traces
    // through the vector destructor iterator, m_graph, the three controls) and then the CPropertyPage base.
}

// Binds the three controls to their members.
// 0x00407930: ClassWizard's `CPropertyPage::DoDataExchange(pDX);` is CWnd's empty afxwin2.inl inline: nothing is emitted
void CGrowthPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, IDC_GROUP_LIST, m_groupList);
    DDX_Control(pDX, IDC_PLANT_LIST, m_plantList);
    DDX_Control(pDX, IDC_GRAPH_FRAME, m_graphFrame);
}

// Returns the page's message map.
// 0x00407980
const AFX_MSGMAP* CGrowthPage::GetMessageMap() const
{
    return &CGrowthPage::messageMap;
}

// Sets up the page: creates the graph inside its frame, the list icons and the group list, then shows every plant.
// 0x00407990
BOOL CGrowthPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    RECT rect;
    m_graphFrame.GetClientRect(&rect);
    // ORIGINAL QUIRK: the graph window gets the frame's own control id 0x3f1
    m_graph.Create(WS_CHILD | WS_VISIBLE, rect, &m_graphFrame, IDC_GRAPH_FRAME);
    m_graph.m_range = kGraphRange;
    m_graph.m_samplePeriod = kSamplePeriod;

    m_images.Create(IDB_PLANT_MARKS, kIconWidth, 1, RGB(0, 0, 0));
    m_plantList.SetImageList(&m_images, LVSIL_SMALL);
    m_plantList.InsertColumn(0, NULL, LVCFMT_LEFT, kPlantColumnWidth);

    NameTraces();
    FillGroupList();
    ClearPlotted();
    FillPlantList();
    m_sampleCount = 0;
    return TRUE;
}

// Sample timer: takes one sample of every plant kind and scrolls the graph.
// 0x00407a70
void CGrowthPage::OnTimer(UINT nIDEvent)
{
    // FIXED (was ORIGINAL BUG): compare nIDEvent to m_timerId instead of assigning it
    if (m_timerId != 0 && nIDEvent == m_timerId)
    {
        Sample();
        // The graph shows at least its full range: the newest sample stays at the right edge once it is filled
        m_graph.m_position = m_sampleCount > m_graph.m_range ? m_sampleCount : m_graph.m_range;
        m_graph.RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        m_sampleCount++;
    }
    CPropertyPage::OnTimer(nIDEvent);
}

// Lists the plant kinds of the chosen group.
// 0x00407ae0: fills the plant list with the schema entries of the selected group's genus
void CGrowthPage::FillPlantList()
{
    CString name;
    LVITEM lvi;
    lvi.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
    lvi.iSubItem = 0;

    m_plantList.DeleteAllItems();
    if (m_schema == NULL)
        return;
    ReadGroupFilter();
    int item = 0;
    POSITION pos = m_schema->m_entries.GetHeadPosition();
    while (pos != NULL)
    {
        SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
        if (entry->m_genus == m_genusFilter || m_genusFilter == kAllGenera)
        {
            name = entry->GetName();
            lvi.iItem = item;
            lvi.pszText = name.GetBuffer(0);
            lvi.iImage = 0;
            lvi.lParam = (LPARAM)entry;
            m_plantList.InsertItem(&lvi);
            name.ReleaseBuffer();
            item++;
        }
    }
    UpdatePlantMarks();
}

// Returns the schema index of the first plant kind with this name, or -1.
// 0x00407c00
int CGrowthPage::FindPlant(const CString& name)
{
    if (m_schema == NULL)
        return kNoPlant;
    int index = 0;
    POSITION pos = m_schema->m_entries.GetHeadPosition();
    while (pos != NULL)
    {
        if (m_schema->m_entries.GetNext(pos)->GetName() == name)
            return index;
        index++;
    }
    return kNoPlant;
}

// Names each trace after its plant kind.
// 0x00407c80: names the traces after the schema entries (the trace index is the entry's schema index, NULL entries
// skipped)
void CGrowthPage::NameTraces()
{
    if (m_schema == NULL)
        return;
    int trace = 0;
    POSITION pos = m_schema->m_entries.GetHeadPosition();
    while (pos != NULL && trace < kTraceCount)
    {
        SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
        if (entry != NULL)
        {
            // FIXED (was ORIGINAL BUG): stop at kTraceCount (21) to prevent out-of-bounds write past m_traces
            m_traces[trace].SetName(entry->GetName());
            trace++;
        }
    }
}

// Asks the game for the current number of each plant kind and records it.
// 0x00407d00: one sample of every schema entry: the game's total of that classifier
void CGrowthPage::Sample()
{
    if (m_schema == NULL || m_sheet == NULL)
        return;
    EnableTimer(false);
    POSITION pos = m_schema->m_entries.GetHeadPosition();
    CString macro;
    try
    {
        int trace = 0;
        while (pos != NULL && trace < kTraceCount)
        {
            SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
            if (entry != NULL)
            {
                macro.Format("dde: putv totl %d %d %d", entry->m_family, entry->m_genus, entry->m_species);
                // FIXED (was ORIGINAL BUG): stop at kTraceCount (21) and clamp population to 0..255 instead of wrapping
                LPCSTR reply = m_sheet->m_game.SendMacro((LPCSTR)macro);
                int total = (reply != NULL) ? atoi(reply) : 0;
                if (total < 0)
                    total = 0;
                else if (total > 255)
                    total = 255;
                m_traces[trace].Add((BYTE)total);
                trace++;
            }
        }
        ShowTraces();
        EnableTimer(true);
    }
    catch (CKitException e)
    {
        EnableTimer(false);
        e.Show();
    }
}

// Gives the graph the traces of the plotted plant kinds (NULL for empty slots).
// 0x00407e10
void CGrowthPage::ShowTraces()
{
    for (int slot = 0; slot < kGraphSlots; slot++)
        m_graph.SetTrace(slot, (m_plotted[slot] < 0 || m_plotted[slot] >= kTraceCount) ? NULL : &m_traces[m_plotted[slot]]);
}

// Empties every graph slot.
// 0x00407e60
void CGrowthPage::ClearPlotted()
{
    for (int slot = 0; slot < kGraphSlots; slot++)
        m_plotted[slot] = kNoPlant;
}

// Double-click on a plant: toggles it on or off the graph.
// 0x00407e80: plots the double-clicked plant in the first free slot, or removes it from its slot
void CGrowthPage::OnDblclkPlantList(NMHDR* pNMHDR, LRESULT* pResult)
{
    // FIXED (was ORIGINAL QUIRK): always initialise *pResult before any early return
    if (pResult != NULL)
        *pResult = 0;
    DWORD position = ::GetMessagePos();
    CPoint point;
    point.x = (short)LOWORD(position);
    point.y = (short)HIWORD(position);
    m_plantList.ScreenToClient(&point);
    int item = m_plantList.HitTest(point, NULL);
    if (item == -1)
        return;

    LVITEM lvi;
    lvi.mask = LVIF_IMAGE | LVIF_PARAM;
    lvi.iItem = item;
    lvi.iSubItem = 0;
    if (!m_plantList.GetItem(&lvi))
        return;

    if (lvi.iImage == 0)
    {
        int slot = 0;
        while (slot < kGraphSlots && m_plotted[slot] != kNoPlant)
            slot++;
        if (slot == kGraphSlots)
            return;
        int plant = FindPlant(m_plantList.GetItemText(item, 0));
        if (plant < 0 || plant >= kTraceCount)
            return;
        m_plotted[slot] = plant;
    }
    else if (lvi.iImage >= 1 && lvi.iImage <= kGraphSlots)
    {
        m_plotted[lvi.iImage - 1] = kNoPlant;
    }
    UpdatePlantMarks();
    Sample();
}

// A different plant group was chosen: refills the plant list.
// 0x00407fc0
void CGrowthPage::OnSelchangeGroupList()
{
    FillPlantList();
}

// Shows, by each plant's icon, which graph slot plots it.
// 0x00407fd0: sets each list item's icon to the graph slot (+1) plotting its entry, 0 if none (the first slot wins)
void CGrowthPage::UpdatePlantMarks()
{
    if (m_schema == NULL)
        return;
    int count = m_plantList.GetItemCount();
    for (int item = 0; item < count; item++)
    {
        LVITEM lvi;
        lvi.mask = LVIF_IMAGE | LVIF_PARAM;
        lvi.iItem = item;
        lvi.iSubItem = 0;
        if (!m_plantList.GetItem(&lvi))
            continue;

        int image = 0;
        for (int slot = 0; slot < kGraphSlots; slot++)
        {
            if (m_plotted[slot] == kNoPlant)
                continue;
            POSITION pos = m_schema->m_entries.FindIndex(m_plotted[slot]);
            if (pos == NULL)
                continue;
            SchemaEntry* entry = m_schema->m_entries.GetAt(pos);
            if (entry != NULL && (SchemaEntry*)lvi.lParam == entry)
            {
                image = slot + 1;
                break;
            }
        }
        if (image != lvi.iImage)
        {
            lvi.iImage = image;
            m_plantList.SetItem(&lvi);
        }
    }
}

// Fills the group list with the plant groups and the genus each one filters on.
// 0x004080b0
void CGrowthPage::FillGroupList()
{
    static const struct {
        const char* name;
        int genus;
    } kGroups[] = {
        {"All", kAllGenera},
        {"Bad Plants", kGenusBadPlant},
        {"Good Plants", kGenusGoodPlant},
        {"Flowers", kGenusFlower},
        {"Fruit", kGenusFruit},
        {"Roots", kGenusRoot},
        {"Seeds", kGenusSeed},
    };
    for (int i = 0; i < (int)(sizeof(kGroups) / sizeof(kGroups[0])); i++)
    {
        int idx = m_groupList.InsertString(-1, kGroups[i].name);
        if (idx != LB_ERR)
            m_groupList.SetItemData(idx, (DWORD)kGroups[i].genus);
    }
    m_groupList.SetCurSel(0);
}

// Reads the genus filter from the selected group.
// 0x004081d0
void CGrowthPage::ReadGroupFilter()
{
    // FIXED (was ORIGINAL QUIRK): handle LB_ERR explicitly and select "All" in FillGroupList()
    int sel = m_groupList.GetCurSel();
    m_genusFilter = (sel == LB_ERR) ? kAllGenera : (int)m_groupList.GetItemData(sel);
}

// On destruction: stops the sample timer.
// 0x00408210
void CGrowthPage::OnDestroy()
{
    // FIXED (was ORIGINAL QUIRK): stop the timer before tearing down the window in CPropertyPage::OnDestroy
    EnableTimer(false);
    CPropertyPage::OnDestroy();
}

// Page shown: starts sampling.
// 0x00408230
BOOL CGrowthPage::OnSetActive()
{
    BOOL active = CPropertyPage::OnSetActive();
    if (active)
        EnableTimer(true);
    return active;
}

// Page hidden: stops sampling.
// 0x00408250
BOOL CGrowthPage::OnKillActive()
{
    BOOL inactive = CPropertyPage::OnKillActive();
    if (inactive)
        EnableTimer(false);
    return inactive;
}

// Starts or stops the 500 ms sample timer.
// 0x00408270
void CGrowthPage::EnableTimer(bool enable)
{
    if (enable)
    {
        if (m_timerId == 0)
            m_timerId = SetTimer(kSampleTimer, kSamplePeriod, NULL);
    }
    else if (m_timerId != 0)
    {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
}
