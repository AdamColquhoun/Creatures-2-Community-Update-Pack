// ScienceKit.exe biochemistry page: samples the selected creature's 256 chemical levels and graphs up to six of them,
// with saved "themes" of favourite chemicals. Class declaration: src/biochem_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CBiochemPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404100 scalar deleting destructor, 0x00404120 GraphTrace's implicit
// destructor (the vector destructor callback of m_traces), 0x00404130 CThemeList's implicit destructor (unwind funclets),
// 0x004047c0 CNameDialog's implicit destructor, 0x00404fa0 CWnd::OnClose (afxwin2.inl, module copy for the message
// map), 0x004050a0 / 0x004050c0 / 0x004050e0 / 0x00405100 the scalar deleting destructors of CStatic / CListBox /
// CComboBox / CListCtrl (their vtables are emitted here because the controls are constructed inline).
// Identical-code folding: CBiochemPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401080),
// CBiochemPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401170) and OnBegindragChemicalList is
// 0x00407c30 (same body in CGeneticsPage's unit).
#include <windows.h>
#include <stdlib.h>
#include "biochem_page.h"
#include "science_sheet.h"
#include "chemical_table.h"
#include "name_dialog.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CBiochemPage)
// RE_HOOK(CreateObject, 0x00403f40)
// RE_HOOK(GetRuntimeClass, 0x00403fa0)
// RE_HOOK(CBiochemPage, 0x00403fb0)
// RE_HOOK(~CBiochemPage, 0x00404180)
// RE_HOOK(SetSheet, 0x00404280)
// RE_HOOK(DoDataExchange, 0x004042b0)
// RE_HOOK(GetMessageMap, 0x00404320)
// RE_HOOK(OnInitDialog, 0x00404330)
// RE_HOOK(OnTimer, 0x004045b0)
// RE_HOOK(OnSaveTheme, 0x00404670)
// RE_HOOK(OnPopGraphClosed, 0x00404820)
// RE_HOOK(OnLButtonUp, 0x00404830)
// RE_HOOK(OnMouseMove, 0x004048b0)
// RE_HOOK(OnDblclkChemicalList, 0x004048e0)
// RE_HOOK(PlotChemical, 0x004049c0)
// RE_HOOK(UpdateChemicalMarks, 0x00404a10)
// RE_HOOK(SampleChemicals, 0x00404af0)
// RE_HOOK(OnSelchangeGroupList, 0x00404c00)
// RE_HOOK(ShowGroup, 0x00404c30)
// RE_HOOK(FillThemeCombo, 0x00404dc0)
// RE_HOOK(OnSelchangeThemeCombo, 0x00404e30)
// RE_HOOK(SelectTheme, 0x00404e60)
// RE_HOOK(OnDeleteTheme, 0x00404f10)
// RE_HOOK(OnScaleButton, 0x00404f70)
// RE_HOOK(OnDestroy, 0x00404fb0)
// RE_HOOK(OnClearButton, 0x00405030)
// RE_HOOK(OnContextMenu, 0x00405050)
// RE_HOOK(OnCreatureChanged, 0x00405060)

static const UINT IDD_BIOCHEM = 0x81;
static const UINT IDB_CHEMICAL_MARKS = 0x86;     // list icons: blank, then one mark per graph slot
static const UINT IDC_DELETE_THEME = 0x3ea;
static const UINT IDC_SAVE_THEME = 0x3f7;
static const UINT IDC_GROUPS = 0x3fd;
static const UINT IDC_CHEMICALS = 0x3fe;
static const UINT IDC_THEMES = 0x3ff;
static const UINT IDC_SCALE = 0x401;
static const UINT IDC_CLEAR = 0x402;
static const UINT IDC_GRAPH_FRAME = 0x403;
static const UINT ID_GRAPH = 0x1de4;
static const UINT IDS_SAVE_THEMES_FAILED = 0x18d0;
static const UINT IDS_NEW_THEME = 0x18fc;
static const UINT kSampleTimer = 1;
static const int kDefaultSamplePeriod = 1000;    // ms
static const int kMinSamplePeriod = 200;         // ms
static const int kSmallScale = 50;
static const int kFullScale = 256;
static const int kChemicalCount = 256;
static const int kGraphSlots = 6;
static const int kNoChemical = -1;
static const int kChemicalColumnWidth = 170;

static CRuntimeClass* __stdcall CBiochemPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CBiochemPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CBiochemPage::classCBiochemPage = {
    "CBiochemPage", sizeof(CBiochemPage), 0xFFFF, &CBiochemPage::CreateObject, &CBiochemPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CBiochemPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CBiochemPage::OnTimer},
    {WM_COMMAND, BN_CLICKED, IDC_SAVE_THEME, IDC_SAVE_THEME, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CBiochemPage::OnSaveTheme},
    {WM_LBUTTONUP, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CBiochemPage::OnLButtonUp},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CBiochemPage::OnMouseMove},
    {WM_NOTIFY, (WORD)LVN_BEGINDRAG, IDC_CHEMICALS, IDC_CHEMICALS, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CBiochemPage::OnBegindragChemicalList},
    {WM_NOTIFY, (WORD)NM_DBLCLK, IDC_CHEMICALS, IDC_CHEMICALS, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CBiochemPage::OnDblclkChemicalList},
    {WM_COMMAND, LBN_SELCHANGE, IDC_GROUPS, IDC_GROUPS, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CBiochemPage::OnSelchangeGroupList},
    {WM_COMMAND, CBN_SELCHANGE, IDC_THEMES, IDC_THEMES, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CBiochemPage::OnSelchangeThemeCombo},
    {WM_COMMAND, BN_CLICKED, IDC_DELETE_THEME, IDC_DELETE_THEME, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CBiochemPage::OnDeleteTheme},
    {WM_CLOSE, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CBiochemPage::OnClose},  // CWnd::OnClose
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CBiochemPage::OnDestroy},
    {WM_COMMAND, BN_CLICKED, IDC_SCALE, IDC_SCALE, 12 /* AfxSig_vv */, (AFX_PMSG)&CBiochemPage::OnScaleButton},
    {WM_COMMAND, BN_CLICKED, IDC_CLEAR, IDC_CLEAR, 12 /* AfxSig_vv */, (AFX_PMSG)&CBiochemPage::OnClearButton},
    {WM_CONTEXTMENU, 0, 0, 0, 25 /* AfxSig_vWp */,
     (AFX_PMSG)(void (CCmdTarget::*)(CWnd*, CPoint))&CBiochemPage::OnContextMenu},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBiochemPage::messageMap = {&CBiochemPage_GetBaseMessageMap, &CBiochemPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00403f40
CObject* __stdcall CBiochemPage::CreateObject()
{
    return new CBiochemPage;
}

// MFC runtime-class plumbing.
// 0x00403fa0
CRuntimeClass* CBiochemPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CBiochemPage);
}

// A page on dialog template 0x81 with nothing plotted.
// 0x00403fb0
CBiochemPage::CBiochemPage() : CBasePage(IDD_BIOCHEM, 0)
{
    m_sheet = NULL;
    m_hasCreature = FALSE;
    m_popGraph = NULL;
    m_samplePeriod = kDefaultSamplePeriod;
    m_timerId = 0;
    m_sampleCount = 0;
    m_scale = kSmallScale;
    m_game = NULL;
    m_chemicals = NULL;
    m_dragging = FALSE;
    m_dragImage = NULL;
    m_unused11ae0 = 0;
    m_currentTheme = -1;
    for (int slot = 0; slot < kGraphSlots; slot++)
        m_plotted[slot] = kNoChemical;
}

// Nothing to do: the members clean themselves up.
// 0x00404180
CBiochemPage::~CBiochemPage()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_images, m_themes'
    // two string arrays, the 256 traces through the vector destructor iterator, m_graph, the five controls) and
    // then the CBasePage base.
}

// Attaches the page to the sheet, its game connection and the shared chemical table.
// 0x00404280
void CBiochemPage::SetSheet(CScienceSheet* sheet, CChemicalTable* chemicals)
{
    m_sheet = sheet;
    m_chemicals = chemicals;
    m_game = &sheet->m_game;
}

// Binds the dialog's controls to the members.
// 0x004042b0
void CBiochemPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_GRAPH_FRAME, m_graphFrame);
    DDX_Control(pDX, IDC_DELETE_THEME, m_deleteThemeButton);
    DDX_Control(pDX, IDC_THEMES, m_themeCombo);
    DDX_Control(pDX, IDC_GROUPS, m_groupList);
    DDX_Control(pDX, IDC_CHEMICALS, m_chemicalList);
}

// MFC message-map plumbing.
// 0x00404320
const AFX_MSGMAP* CBiochemPage::GetMessageMap() const
{
    return &CBiochemPage::messageMap;
}

// Sets the page up the first time it is shown: graph, chemical groups, themes, then starts sampling.
// 0x00404330
BOOL CBiochemPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        m_samplePeriod = kDefaultSamplePeriod;
        m_sheet->m_settings.QueryDword("SamplePeriod", (DWORD*)&m_samplePeriod);
        if (m_samplePeriod < kMinSamplePeriod)
            m_samplePeriod = kMinSamplePeriod;

        RECT rect;
        m_graphFrame.GetClientRect(&rect);
        m_graph.Create(WS_CHILD | WS_VISIBLE, rect, &m_graphFrame, ID_GRAPH);
        m_graph.m_range = m_scale = kSmallScale;
        m_graph.m_samplePeriod = m_samplePeriod;

        for (int chemical = 0; chemical < kChemicalCount; chemical++)
            m_traces[chemical].SetName(m_chemicals->GetName(chemical));
        for (int group = 0; group < m_chemicals->m_groupCount; group++)
            m_groupList.InsertString(-1, m_chemicals->m_groups[group].m_name);
        m_groupList.SetCurSel(0);

        m_images.Create(IDB_CHEMICAL_MARKS, 16, 1, RGB(0, 0, 0));
        m_chemicalList.SetImageList(&m_images, LVSIL_SMALL);
        m_chemicalList.InsertColumn(0, NULL, LVCFMT_LEFT, kChemicalColumnWidth);
        ShowGroup(0);

        m_themes.Load(m_sheet->m_settings.hKey);
        m_currentTheme = -1;
        FillThemeCombo();
        m_themeCombo.SetCurSel(0);
        SelectTheme(0);

        OnCreatureChanged(m_sheet->m_hasOwner);
        m_timerId = SetTimer(kSampleTimer, m_samplePeriod, NULL);
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// WM_TIMER: takes a sample and scrolls the graph (not while the game is paused or without a creature).
// 0x004045b0
void CBiochemPage::OnTimer(UINT nIDEvent)
{
    if (m_timerId != 0 && nIDEvent == m_timerId && m_sheet != NULL && !m_sheet->m_paused && m_hasCreature)
    {
        SampleChemicals();
        if (m_dragging)
            CImageList::DragShowNolock(FALSE);
        // the graph shows at least its full range: the newest sample stays at the right edge once it is filled
        m_graph.m_position = m_sampleCount > m_graph.m_range ? m_sampleCount : m_graph.m_range;
        m_graph.RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        if (m_dragging)
            CImageList::DragShowNolock(TRUE);
        m_sampleCount++;
    }
    CBasePage::OnTimer(nIDEvent);
}

// "Save theme": asks for a name and stores the plotted chemicals as a new theme.
// 0x00404670
void CBiochemPage::OnSaveTheme()
{
    CNameDialog dialog(NULL);
    CString name;
    name.LoadString(IDS_NEW_THEME);
    dialog.m_name = name;
    if (dialog.DoModal() == IDOK)
    {
        int theme = m_themes.Add(dialog.GetName(), m_plotted, kGraphSlots);
        if (theme != -1)  // Add never fails
        {
            FillThemeCombo();
            // FIXED (was ORIGINAL BUG): select the newly saved theme (updating m_currentTheme and the Delete button)
            // so a subsequent "Delete theme" deletes the newly created theme rather than the previous one.
            m_themeCombo.SetCurSel(theme);
            SelectTheme(theme);
        }
    }
}

// The name typed into the dialog.
// 0x00404790: CNameDialog's inline accessor, emitted out of line in this unit
CString CNameDialog::GetName() const
{
    return m_name;
}

// The pop-up graph window has closed (never happens: see pop_graph.h).
// 0x00404820
void CBiochemPage::OnPopGraphClosed()
{
    m_popGraph = NULL;
}

// WM_LBUTTONUP: would end a drag of a list item.
// 0x00404830
void CBiochemPage::OnLButtonUp(UINT nFlags, CPoint point)
{
    // ORIGINAL QUIRK: drag-and-drop of list items is unfinished in ScienceKit.exe: m_dragging is never set, so this is
    // dead code.
    if (m_dragging)
    {
        ::ReleaseCapture();
        if (m_dragImage != NULL)
        {
            CImageList::DragLeave(this);
            CImageList::EndDrag();
            delete m_dragImage;
            m_dragImage = NULL;
        }
        m_dragging = FALSE;
        ChildWindowFromPoint(point);  // the drop target; the result is not used
    }
    CBasePage::OnLButtonUp(nFlags, point);
}

// WM_MOUSEMOVE: would move the drag image.
// 0x004048b0
void CBiochemPage::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_dragging)
        CImageList::DragMove(point);
    CBasePage::OnMouseMove(nFlags, point);
}

// folded into 0x00407c30 (identical body in CGeneticsPage's unit): starting a drag is not implemented
void CBiochemPage::OnBegindragChemicalList(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
        *pResult = 0;
}

// NM_DBLCLK in the chemical list: plots or unplots a chemical.
// 0x004048e0: plots the double-clicked chemical in the first free slot, or removes it from its slot
void CBiochemPage::OnDblclkChemicalList(NMHDR* pNMHDR, LRESULT* pResult)
{
    // FIXED (was ORIGINAL QUIRK): initialise *pResult on all return paths and sign-extend screen coordinates
    if (pResult != NULL)
        *pResult = 0;
    DWORD position = ::GetMessagePos();
    CPoint point;
    point.x = (short)LOWORD(position);
    point.y = (short)HIWORD(position);
    m_chemicalList.ScreenToClient(&point);
    int item = m_chemicalList.HitTest(point, NULL);
    if (item == -1)
        return;

    LVITEM lvi;
    lvi.mask = LVIF_IMAGE | LVIF_PARAM;
    lvi.iItem = item;
    lvi.iSubItem = 0;
    if (!m_chemicalList.GetItem(&lvi))
        return;

    if (lvi.iImage == 0)
    {
        int slot = 0;
        while (slot < kGraphSlots && m_plotted[slot] != kNoChemical)
            slot++;
        if (slot < kGraphSlots)
            PlotChemical(slot, (int)lvi.lParam);
    }
    else
    {
        PlotChemical(lvi.iImage - 1, kNoChemical);
    }
}

// Shows `chemical` in graph slot `slot` (kNoChemical clears the slot) and updates the list icons.
// 0x004049c0
void CBiochemPage::PlotChemical(int slot, int chemical)
{
    if (slot < 0 || slot >= kGraphSlots)
        return;
    if (chemical < kNoChemical || chemical >= kChemicalCount)
        chemical = kNoChemical;
    m_graph.SetTrace(slot, chemical == kNoChemical ? NULL : &m_traces[chemical]);
    m_plotted[slot] = chemical;
    UpdateChemicalMarks();
}

// Updates the list icons to show which chemicals are plotted.
// 0x00404a10: sets each list item's icon to the graph slot (+1) showing its chemical, 0 if none
int CBiochemPage::UpdateChemicalMarks()
{
    int firstMarked = -1;
    int count = m_chemicalList.GetItemCount();
    for (int item = 0; item < count; item++)
    {
        LVITEM lvi;
        lvi.mask = LVIF_IMAGE | LVIF_PARAM;
        lvi.iItem = item;
        lvi.iSubItem = 0;
        if (!m_chemicalList.GetItem(&lvi))
            continue;

        int image = 0;
        for (int slot = 0; slot < kGraphSlots; slot++)
        {
            if (m_plotted[slot] != kNoChemical && lvi.lParam == m_plotted[slot])
                image = slot + 1;  // the last slot wins when a chemical is plotted twice
        }
        if (image != lvi.iImage)
        {
            lvi.iImage = image;
            m_chemicalList.SetItem(&lvi);
        }
        if (image != 0 && firstMarked == -1)
            firstMarked = item;
    }
    return firstMarked;
}

// Asks the game for every chemical level and adds them to the histories.
// 0x00404af0: one sample of every chemical; the reply is 256 numbers separated by '|'
void CBiochemPage::SampleChemicals()
{
    if (m_game == NULL)
        return;
    try
    {
        LPCSTR reply = m_game->SendMacro(CString("inst,dde: getb bioc,endm"));
        if (!IsReplyValid(reply))
            return;

        for (int chemical = 0; chemical < kChemicalCount; chemical++)
        {
            char field[8];
            int length = 0;
            while (*reply != '|' && *reply != '\0')
            {
                field[length] = *reply++;
                if (length < (int)sizeof field - 1)
                    length++;  // longer numbers keep overwriting the last character
            }
            field[length] = '\0';
            m_traces[chemical].Add(atoi(field));
            if (*reply == '|')
                reply++;
        }
    }
    catch (CKitException e)
    {
        if (m_timerId != 0)
        {
            KillTimer(m_timerId);
            m_timerId = 0;
        }
        e.Show();
    }
}

// LBN_SELCHANGE in the group list: shows that group's chemicals.
// 0x00404c00
void CBiochemPage::OnSelchangeGroupList()
{
    int group = m_groupList.GetCurSel();
    if (group != LB_ERR)
        ShowGroup(group);
}

// Lists the chemicals of one group.
// 0x00404c30: fills the chemical list with the group's chemicals
void CBiochemPage::ShowGroup(int group)
{
    if (m_chemicals == NULL || group < 0 || group >= m_chemicals->m_groupCount)
        return;
    CString name;
    LVITEM lvi;
    lvi.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
    lvi.iSubItem = 0;

    m_chemicalList.ShowWindow(SW_HIDE);
    m_chemicalList.DeleteAllItems();
    CArray<DWORD, DWORD>& members = m_chemicals->m_groups[group].m_members;
    m_chemicalList.SetItemCount(members.GetSize());
    for (int i = 0; i < members.GetSize(); i++)
    {
        DWORD chemical = members[i];
        name = m_chemicals->GetName((BYTE)chemical);
        lvi.iItem = i;
        lvi.pszText = name.GetBuffer(0);
        lvi.iImage = 0;
        lvi.lParam = chemical;
        m_chemicalList.InsertItem(&lvi);
        name.ReleaseBuffer();
    }
    m_chemicalList.ShowWindow(SW_SHOW);

    int firstMarked = UpdateChemicalMarks();
    if (firstMarked != -1)
        m_chemicalList.EnsureVisible(firstMarked, FALSE);
}

// Refills the theme combo box from the theme list.
// 0x00404dc0
void CBiochemPage::FillThemeCombo()
{
    m_themeCombo.ResetContent();
    for (int theme = 0; theme < m_themes.m_names.GetSize(); theme++)
        m_themeCombo.InsertString(-1, m_themes.GetName(theme));
}

// CBN_SELCHANGE in the theme combo: plots the chosen theme.
// 0x00404e30
void CBiochemPage::OnSelchangeThemeCombo()
{
    int theme = m_themeCombo.GetCurSel();
    if (theme != CB_ERR)
        SelectTheme(theme);
}

// Plots the chemicals of a theme.
// 0x00404e60: plots the theme's chemicals; leaving theme 0 first stores the current plot in it
void CBiochemPage::SelectTheme(int theme)
{
    m_deleteThemeButton.EnableWindow(theme != 0);
    if (m_currentTheme == 0 && theme != 0)
        m_themes.SetValues(0, m_plotted, kGraphSlots);

    int chemicals[kGraphSlots];
    m_themes.GetValues(theme, chemicals, kGraphSlots);
    // FIXED (was ORIGINAL BUG): range-check chemical indices against -1..255 before plotting (PlotChemical also guards)
    for (int slot = 0; slot < kGraphSlots; slot++)
    {
        int chemical = chemicals[slot];
        if (chemical < kNoChemical || chemical >= kChemicalCount)
            chemical = kNoChemical;
        PlotChemical(slot, chemical);
    }

    int firstMarked = UpdateChemicalMarks();
    if (firstMarked != -1)
        m_chemicalList.EnsureVisible(firstMarked, FALSE);
    m_currentTheme = theme;
}

// "Delete theme": removes the current theme (never theme 0) and shows its neighbour.
// 0x00404f10
void CBiochemPage::OnDeleteTheme()
{
    // FIXED (was ORIGINAL QUIRK): exclude m_currentTheme <= 0 (including -1 before selection) and out-of-range indices
    if (m_currentTheme <= 0 || m_currentTheme >= m_themes.m_names.GetSize())
        return;

    m_themes.Remove(m_currentTheme);
    FillThemeCombo();
    int theme = m_currentTheme;
    if (theme >= m_themes.m_names.GetSize() - 1)
        theme = m_themes.m_names.GetSize() - 1;
    m_themeCombo.SetCurSel(theme);
    SelectTheme(theme);
}

// "Scale" button.
// 0x00404f70: toggles the y range between 50 and 256 (the graph redraws on the next sample)
void CBiochemPage::OnScaleButton()
{
    m_scale = m_scale == kFullScale ? kSmallScale : kFullScale;
    m_graph.m_range = m_scale;
}

// WM_DESTROY: stops sampling and saves the themes to the registry.
// 0x00404fb0
void CBiochemPage::OnDestroy()
{
    CBasePage::OnDestroy();
    if (m_timerId != 0)
    {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
    if (m_currentTheme == 0)
        m_themes.SetValues(0, m_plotted, kGraphSlots);

    if (m_sheet != NULL)
    {
        HKEY settings = m_sheet->m_settings.hKey;
        if (settings != NULL && !m_themes.Save(settings))
            AfxMessageBox(IDS_SAVE_THEMES_FAILED, MB_OK, (UINT)-1);
    }
}

// "Clear" button: empties every graph slot.
// 0x00405030
void CBiochemPage::OnClearButton()
{
    for (int slot = 0; slot < kGraphSlots; slot++)
        PlotChemical(slot, kNoChemical);
}

// WM_CONTEXTMENU: nothing (no context menu).
// 0x00405050
void CBiochemPage::OnContextMenu(CWnd* pWnd, CPoint point)
{
}

// The game selected another creature (or none).
// 0x00405060: a creature was selected (or deselected): the histories start again
void CBiochemPage::OnCreatureChanged(BOOL hasCreature)
{
    m_hasCreature = hasCreature;
    m_sampleCount = 0;
    for (int chemical = 0; chemical < kChemicalCount; chemical++)
        m_traces[chemical].Reset();
}
