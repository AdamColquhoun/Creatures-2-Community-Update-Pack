// ObservationKit.exe Alarms page: the player sets up chemical alarms (src/alarm.cpp) for one creature or for all, and
// every 5 seconds the page asks the game which enabled alarms hold and shows them in a pop-up (src/alarm_dialog.cpp).
// The alarms are kept in the registry under the kit's "Alarms" key. Class declaration: src/alarms_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CAlarmsPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated or library code, not reconstructed as source: 0x00401500 scalar deleting destructor; the MFC
// afxtempl.h instantiations for CList<CAlarm*, CAlarm*> (0x00403320 destructor, 0x00403390 Serialize, 0x00403550
// RemoveAll, 0x00403580 ConstructElements, 0x00403530 scalar deleting destructor) and CArray<DWORD, DWORD>
// (0x00403190 Serialize, 0x004034d0 destructor, 0x004034b0); the control scalar deleting destructors 0x004035c0 ..
// 0x00403630; CCreatureEntry's constructor 0x00401600. _GetBaseClass is CBasePage::GetRuntimeClass (folded).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alarms_page.h"
#include "base_sheet.h"
#include "kit.h"
#include "macro_reply.h"
#include "registry_key.h"

// RE_CLASS(CAlarmsPage)
// RE_HOOK(CreateObject, 0x00401220)
// RE_HOOK(GetRuntimeClass, 0x00401290)
// RE_HOOK(CAlarmsPage, 0x004012a0)
// RE_HOOK(~CAlarmsPage, 0x00401620)
// RE_HOOK(SetSheet, 0x00401830)
// RE_HOOK(DoDataExchange, 0x00401840)
// RE_HOOK(GetMessageMap, 0x004018f0)
// RE_HOOK(OnInitDialog, 0x00401900)
// RE_HOOK(StartTimer, 0x00401aa0)
// RE_HOOK(OnTimer, 0x00401b20)
// RE_HOOK(OnSetActive, 0x00401be0)
// RE_HOOK(OnKillActive, 0x00401bf0)
// RE_HOOK(ShowAlarm, 0x00401c00)
// RE_HOOK(FillList, 0x00401eb0)
// RE_HOOK(Describe, 0x00401fd0)
// RE_HOOK(OnSelchangeList, 0x00402230)
// RE_HOOK(ApplyEdits, 0x004022c0)
// RE_HOOK(OnSelchangeChemical, 0x00402440)
// RE_HOOK(OnChangeThreshold, 0x00402450)
// RE_HOOK(OnSelchangeCreature, 0x004024e0)
// RE_HOOK(OnAdd, 0x00402570)
// RE_HOOK(OnDelete, 0x00402780)
// RE_HOOK(ReadCreatures, 0x004028b0)
// RE_HOOK(FindCreature, 0x00402980)
// RE_HOOK(OnEditchangeCreature, 0x004029e0)
// RE_HOOK(OnDropdownCreature, 0x004029f0)
// RE_HOOK(FillCreatureCombo, 0x00402a00)
// RE_HOOK(CheckAlarms, 0x00402b30)
// RE_HOOK(Refresh, 0x00402c90)
// RE_HOOK(LoadAlarms, 0x00402d10)
// RE_HOOK(SaveAlarms, 0x00403000)
// RE_HOOK(PurgeGoneCreatures, 0x00403110)

// enum 4 1 0 walks family 4, genus 1: as in src/alarm.cpp this appears to cover Norns only.
// 0x0040f100: the macro that lists the creatures in the world as name|moniker| pairs
static LPCSTR g_readCreaturesMacro = "inst,enum 4 1 0,dde: getb cnam,dde: getb monk,next,endm";

// Overflow storage for creatures beyond the 64-entry fixed m_creatures array in CAlarmsPage
// (kept outside CAlarmsPage to preserve its binary layout).
struct ExtraCreatureNode {
    const CAlarmsPage* owner;
    CCreatureEntry entry;
    ExtraCreatureNode* next;
};
static ExtraCreatureNode* g_extraCreatures = NULL;

static void ClearExtraCreatures(const CAlarmsPage* owner)
{
    ExtraCreatureNode** pp = &g_extraCreatures;
    while (*pp != NULL)
    {
        if ((*pp)->owner == owner)
        {
            ExtraCreatureNode* dead = *pp;
            *pp = dead->next;
            delete dead;
        }
        else
        {
            pp = &(*pp)->next;
        }
    }
}

static CRuntimeClass* __stdcall CAlarmsPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CAlarmsPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CAlarmsPage::classCAlarmsPage = {
    "CAlarmsPage", sizeof(CAlarmsPage), 0xFFFF, &CAlarmsPage::CreateObject, &CAlarmsPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CAlarmsPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CAlarmsPage::OnTimer},
    {WM_COMMAND, LBN_SELCHANGE, 0x3ef, 0x3ef, 12 /* AfxSig_vv */, (AFX_PMSG)&CAlarmsPage::OnSelchangeList},
    {WM_COMMAND, CBN_SELCHANGE, 0x3eb, 0x3eb, 12, (AFX_PMSG)&CAlarmsPage::OnSelchangeChemical},
    {WM_COMMAND, CBN_SELCHANGE, 0x3ed, 0x3ed, 12, (AFX_PMSG)&CAlarmsPage::OnSelchangeChemical},
    {WM_COMMAND, BN_CLICKED, 0x3f0, 0x3f0, 12, (AFX_PMSG)&CAlarmsPage::OnAdd},
    {WM_COMMAND, BN_CLICKED, 0x3f1, 0x3f1, 12, (AFX_PMSG)&CAlarmsPage::OnDelete},
    {WM_COMMAND, EN_CHANGE, 0x3ee, 0x3ee, 12, (AFX_PMSG)&CAlarmsPage::OnChangeThreshold},
    {WM_COMMAND, CBN_SELCHANGE, 0x3ec, 0x3ec, 12, (AFX_PMSG)&CAlarmsPage::OnSelchangeCreature},
    {WM_COMMAND, CBN_EDITCHANGE, 0x3ec, 0x3ec, 12, (AFX_PMSG)&CAlarmsPage::OnEditchangeCreature},
    {WM_COMMAND, CBN_DROPDOWN, 0x3ec, 0x3ec, 12, (AFX_PMSG)&CAlarmsPage::OnDropdownCreature},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CAlarmsPage::messageMap = {&CAlarmsPage_GetBaseMessageMap, &CAlarmsPage::_messageEntries[0]};

// Creates the page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00401220
CObject* __stdcall CAlarmsPage::CreateObject()
{
    return new CAlarmsPage;
}

// MFC runtime-class plumbing.
// 0x00401290
CRuntimeClass* CAlarmsPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CAlarmsPage);
}

// Builds the page from dialog template 0x85; no sheet, alarms or timer yet.
// 0x004012a0
CAlarmsPage::CAlarmsPage()
    : CBasePage(0x85), m_value25c(0), m_value260(0), m_value968(0)
{
    m_sheet = NULL;
    m_current = NULL;
    m_timer = 0;
    m_creatureCount = 0;
}

// Deletes every alarm.
// 0x00401620
CAlarmsPage::~CAlarmsPage()
{
    ClearExtraCreatures(this);
    while (!m_alarms.IsEmpty())
    {
        delete m_alarms.RemoveHead();
    }
}

// Remembers the owning sheet.
// 0x00401830
void CAlarmsPage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the page's seven controls.
// 0x00401840
void CAlarmsPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, 0x3f1, m_deleteButton);
    DDX_Control(pDX, 0x3f0, m_addButton);
    DDX_Control(pDX, 0x3ee, m_thresholdEdit);
    DDX_Control(pDX, 0x3ec, m_creatureCombo);
    DDX_Control(pDX, 0x3ed, m_operatorCombo);
    DDX_Control(pDX, 0x3eb, m_chemicalCombo);
    DDX_Control(pDX, 0x3ef, m_alarmList);
}

// MFC message-map plumbing.
// 0x004018f0
const AFX_MSGMAP* CAlarmsPage::GetMessageMap() const
{
    return &CAlarmsPage::messageMap;
}

// Fills the chemical list from allchemicals*.str, creates the pop-up, loads the saved alarms and starts the check timer.
// 0x00401900
BOOL CAlarmsPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    if (m_sheet == NULL)
    {
        return TRUE;
    }
    SetBackground(m_sheet->m_background.hBitmap);
    try
    {
        m_chemicals.Load(m_sheet->GetDirectory(0));
        for (int i = 0; i < 256; i++)
        {
            int index = (int)::SendMessage(m_chemicalCombo.m_hWnd, CB_ADDSTRING, 0, (LPARAM)(LPCSTR)m_chemicals.GetName((BYTE)i));
            if (index != CB_ERR)
            {
                ::SendMessage(m_chemicalCombo.m_hWnd, CB_SETITEMDATA, index, i);
            }
        }
        m_dialog.m_sheet = m_sheet;
        m_dialog.Create(0x89);
        LoadAlarms();
        ReadCreatures();
        ShowAlarm(NULL);
        FillList();
        StartTimer(TRUE);
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Starts (timer id 0x25, every 5 s) or stops the alarm check timer.
// 0x00401aa0
void CAlarmsPage::StartTimer(BOOL start)
{
    if (start)
    {
        m_timer = ::SetTimer(m_hWnd, 0x25, 5000, NULL);
        return;
    }
    if (m_timer != 0)
    {
        ::KillTimer(m_hWnd, m_timer);
        m_timer = 0;
    }
}

// WM_TIMER: re-reads the creatures, switches off alarms whose creature has gone, and checks the alarms.
// LOGIC NOTE: the timer belongs to this page but keeps running while other tabs are shown, so alarms work from any tab.
// 0x00401b20
void CAlarmsPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timer && m_sheet != NULL && !m_sheet->m_paused)
    {
        try
        {
            StartTimer(FALSE);
            ReadCreatures();
            PurgeGoneCreatures();
            CheckAlarms();
            StartTimer(TRUE);
        }
        catch (CKitException e)
        {
            StartTimer(FALSE);  // the checks stay off after an error
            e.Show();
        }
    }
    Default();
}

// Forwards to CPropertyPage.
// 0x00401be0
BOOL CAlarmsPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Forwards to CPropertyPage.
// 0x00401bf0
BOOL CAlarmsPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Shows an alarm's settings in the edit controls (pos NULL: none selected, the controls are greyed).
// 0x00401c00
void CAlarmsPage::ShowAlarm(POSITION pos)
{
    CString text;
    CString op;
    FillCreatureCombo();
    m_current = pos;
    if (pos == NULL)
    {
        m_chemicalCombo.EnableWindow(FALSE);
        m_creatureCombo.EnableWindow(FALSE);
        m_operatorCombo.EnableWindow(FALSE);
        m_addButton.EnableWindow(TRUE);
        m_deleteButton.EnableWindow(FALSE);
        m_thresholdEdit.EnableWindow(FALSE);
        return;
    }

    m_addButton.EnableWindow(TRUE);
    m_deleteButton.EnableWindow(TRUE);
    m_chemicalCombo.EnableWindow(TRUE);
    m_creatureCombo.EnableWindow(TRUE);
    m_operatorCombo.EnableWindow(TRUE);
    m_thresholdEdit.EnableWindow(TRUE);

    CAlarm* alarm = m_alarms.GetAt(pos);
    if (alarm == NULL)
    {
        return;
    }
    int chemical = alarm->m_chemical;
    // FIXED (was ORIGINAL QUIRK): use `<` instead of `<=` to avoid reading one item past the end
    for (int i = 0; i < (int)::SendMessage(m_chemicalCombo.m_hWnd, CB_GETCOUNT, 0, 0); i++)
    {
        if ((int)::SendMessage(m_chemicalCombo.m_hWnd, CB_GETITEMDATA, i, 0) == chemical)
        {
            ::SendMessage(m_chemicalCombo.m_hWnd, CB_SETCURSEL, i, 0);
            break;
        }
    }

    op = (LPCSTR)alarm->m_operator;  // operator=(LPCSTR) #860 in the original: it pushes m_operator's buffer pointer
    if (strcmp(op, "gt") == 0)
    {
        ::SendMessage(m_operatorCombo.m_hWnd, CB_SETCURSEL, 0, 0);
    }
    else if (strcmp(op, "lt") == 0)
    {
        ::SendMessage(m_operatorCombo.m_hWnd, CB_SETCURSEL, 1, 0);
    }

    text.Format("%d", alarm->m_threshold);
    m_thresholdEdit.SetWindowText(text);

    // FIXED (was ORIGINAL BUG): clear the creature selection first so a missing creature does not leave the previous row selected
    ::SendMessage(m_creatureCombo.m_hWnd, CB_SETCURSEL, (WPARAM)-1, 0);
    for (int i = 0; i < (int)::SendMessage(m_creatureCombo.m_hWnd, CB_GETCOUNT, 0, 0); i++)
    {
        if ((long)::SendMessage(m_creatureCombo.m_hWnd, CB_GETITEMDATA, i, 0) == alarm->m_creature)
        {
            ::SendMessage(m_creatureCombo.m_hWnd, CB_SETCURSEL, i, 0);
            break;
        }
    }
}

// Rebuilds the alarm list, one checkable line per alarm.
// 0x00401eb0
void CAlarmsPage::FillList()
{
    CString text;
    ::SendMessage(m_alarmList.m_hWnd, LB_RESETCONTENT, 0, 0);
    for (POSITION pos = m_alarms.GetHeadPosition(); pos != NULL;)
    {
        POSITION current = pos;
        CAlarm* alarm = m_alarms.GetNext(pos);
        text.LoadString(0x65);
        text += " ";
        text += Describe(alarm);
        int index = (int)::SendMessage(m_alarmList.m_hWnd, LB_INSERTSTRING, (WPARAM)-1, (LPARAM)(LPCSTR)text);
        if (index != LB_ERR)
        {
            m_alarmList.SetCheck(index, alarm->m_enabled != 0);
            ::SendMessage(m_alarmList.m_hWnd, LB_SETITEMDATA, index, (LPARAM)current);
        }
    }
}

// Builds an alarm's readable description: '"<chemical>" is <creature or any> > / < <threshold>'.
// 0x00401fd0
CString CAlarmsPage::Describe(const CAlarm* alarm)
{
    if (alarm == NULL)
    {
        return CString();
    }
    CString text;
    CString op;
    // FIXED (was ORIGINAL QUIRK): removed unused CString locals in Describe, OnAdd and FillCreatureCombo
    CString chemical;
    CString creature;
    CString is;

    chemical = m_chemicals.GetName((BYTE)alarm->m_chemical);
    if (alarm->m_creature == 0)
    {
        creature.LoadString(0x6a);  // "any creature"
    }
    else
    {
        creature = "???";  // not among the creatures last read from the game
        BOOL found = FALSE;
        for (int i = 0; i < m_creatureCount; i++)
        {
            if (m_creatures[i].m_moniker == (DWORD)alarm->m_creature)
            {
                creature = m_creatures[i].m_name;
                found = TRUE;
                break;
            }
        }
        if (!found)
        {
            for (ExtraCreatureNode* node = g_extraCreatures; node != NULL; node = node->next)
            {
                if (node->owner == this && node->entry.m_moniker == (DWORD)alarm->m_creature)
                {
                    creature = node->entry.m_name;
                    break;
                }
            }
        }
    }
    is.LoadString(0x7c);
    op = (LPCSTR)alarm->m_operator;  // operator=(LPCSTR) #860 in the original: it pushes m_operator's buffer pointer
    if (strcmp(op, "gt") == 0)
    {
        op = ">";
    }
    else if (strcmp(op, "lt") == 0)
    {
        op = "<";
    }
    text.Format("\"%s\" %s %s %s %d", (LPCSTR)chemical, (LPCSTR)is, (LPCSTR)creature, (LPCSTR)op, alarm->m_threshold);
    return CString(text);  // MSVC 5 has no NRVO: a copy (#535), then ~CString of text (#800)
}

// Alarm list selection or tick changed: saves a changed tick and shows the selected alarm.
// 0x00402230
void CAlarmsPage::OnSelchangeList()
{
    int index = (int)::SendMessage(m_alarmList.m_hWnd, LB_GETCURSEL, 0, 0);
    if (index == LB_ERR)
    {
        ShowAlarm(NULL);
        return;
    }
    POSITION pos = (POSITION)::SendMessage(m_alarmList.m_hWnd, LB_GETITEMDATA, index, 0);
    if (pos == NULL)
    {
        ShowAlarm(NULL);
        return;
    }
    CAlarm* alarm = m_alarms.GetAt(pos);
    if (alarm == NULL)
    {
        ShowAlarm(NULL);
        return;
    }
    BOOL checked = m_alarmList.GetCheck(index) != 0;
    if (alarm->m_enabled != checked)
    {
        alarm->m_enabled = checked;
        SaveAlarms();
    }
    ShowAlarm(pos);
}

// Copies the edit controls into the current alarm, redraws the list and saves all alarms.
// 0x004022c0
void CAlarmsPage::ApplyEdits()
{
    CString text;
    try
    {
        if (m_current == NULL)
        {
            return;
        }
        int selected = (int)::SendMessage(m_alarmList.m_hWnd, LB_GETCURSEL, 0, 0);
        CAlarm* alarm = m_alarms.GetAt(m_current);
        if (alarm == NULL)
        {
            return;
        }

        int index = (int)::SendMessage(m_chemicalCombo.m_hWnd, CB_GETCURSEL, 0, 0);
        if (index != CB_ERR)
        {
            alarm->SetChemical((int)::SendMessage(m_chemicalCombo.m_hWnd, CB_GETITEMDATA, index, 0));
        }
        switch (::SendMessage(m_operatorCombo.m_hWnd, CB_GETCURSEL, 0, 0))
        {
        case 0:
            alarm->SetOperator("gt");
            break;
        case 1:
            alarm->SetOperator("lt");
            break;
        }
        m_thresholdEdit.GetWindowText(text);
        alarm->SetThreshold(atoi(text));

        index = (int)::SendMessage(m_creatureCombo.m_hWnd, CB_GETCURSEL, 0, 0);
        if (index != CB_ERR)
        {
            long creature = (long)::SendMessage(m_creatureCombo.m_hWnd, CB_GETITEMDATA, index, 0);
            alarm->SetCreature(creature);
        }

        FillList();
        if (selected != LB_ERR)
        {
            ::SendMessage(m_alarmList.m_hWnd, LB_SETCURSEL, selected, 0);
        }
        SaveAlarms();
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Chemical or comparison changed (both controls map here).
// 0x00402440
void CAlarmsPage::OnSelchangeChemical()
{
    ApplyEdits();
}

// Threshold edited: applies it if it differs from the alarm's.
// LOGIC NOTE: the comparison stops ShowAlarm's own SetWindowText from saving the alarms again.
// 0x00402450
void CAlarmsPage::OnChangeThreshold()
{
    CString text;
    if (m_current != NULL)
    {
        CAlarm* alarm = m_alarms.GetAt(m_current);
        if (alarm == NULL)
        {
            return;
        }
        m_thresholdEdit.GetWindowText(text);
        if (atoi(text) != alarm->m_threshold)
        {
            ApplyEdits();
        }
    }
}

// Creature changed: applies it if the named creature differs from the alarm's (names match case-insensitively).
// 0x004024e0
void CAlarmsPage::OnSelchangeCreature()
{
    CString text;
    if (m_current != NULL)
    {
        CAlarm* alarm = m_alarms.GetAt(m_current);
        if (alarm == NULL)
        {
            return;
        }
        m_creatureCombo.GetWindowText(text);
        if (alarm->m_creature != FindCreature(text))
        {
            ApplyEdits();
        }
    }
}

// "Add": adds a disabled alarm for the creature currently selected in the game and selects it.
// FIXED (was ORIGINAL QUIRK): save the newly added alarm to the registry right away.
// 0x00402570
void CAlarmsPage::OnAdd()
{
    if (m_sheet == NULL)
    {
        return;
    }
    try
    {
        DWORD moniker = 0;
        LPCSTR reply = m_sheet->m_game.SendMacro(CString("dde: getb monk"));
        if (reply == NULL || sscanf(reply, "%lx", &moniker) != 1)
        {
            moniker = 0;
        }
        CAlarm* alarm = new CAlarm;
        alarm->SetCreature((long)moniker);
        try
        {
            m_alarms.AddTail(alarm);
        }
        catch (...)
        {
            delete alarm;
            throw;
        }
        SaveAlarms();
        FillList();
        int count = (int)::SendMessage(m_alarmList.m_hWnd, LB_GETCOUNT, 0, 0);
        if (count == LB_ERR || count <= 0)
        {
            ShowAlarm(NULL);
        }
        else
        {
            ShowAlarm((POSITION)::SendMessage(m_alarmList.m_hWnd, LB_GETITEMDATA, count - 1, 0));
            ::SendMessage(m_alarmList.m_hWnd, LB_SETCURSEL, count - 1, 0);
        }
    }
    catch (CException* e)
    {
        StartTimer(FALSE);
        e->ReportError();
        e->Delete();
    }
    catch (CKitException e)
    {
        StartTimer(FALSE);
        e.Show();
    }
}

// "Delete": removes the current alarm and saves the rest.
// 0x00402780
void CAlarmsPage::OnDelete()
{
    if (m_current == NULL)
    {
        return;
    }
    CAlarm* alarm = m_alarms.GetAt(m_current);
    if (alarm == NULL)
    {
        return;
    }
    m_alarms.RemoveAt(m_current);
    delete alarm;
    FillList();
    ShowAlarm(NULL);
    SaveAlarms();
}

// Asks the game for the name and moniker of all creatures in the world.
// 0x004028b0
void CAlarmsPage::ReadCreatures()
{
    char field[64];
    DWORD moniker;
    m_creatureCount = 0;
    ClearExtraCreatures(this);
    ExtraCreatureNode** tail = &g_extraCreatures;
    while (*tail != NULL)
    {
        tail = &(*tail)->next;
    }
    if (m_sheet == NULL)
    {
        return;
    }
    LPCSTR reply = m_sheet->m_game.SendMacro(g_readCreaturesMacro);
    if (reply == NULL)
    {
        return;
    }
    // FIXED (was ORIGINAL BUG): store creatures beyond 64 in an overflow list instead of dropping them
    while (*reply != '\0')
    {
        ReadReplyField(&reply, field, 64);
        CString name(field);
        ReadReplyField(&reply, field, 64);
        moniker = 0;
        if (sscanf(field, "%lx", &moniker) != 1)  // monikers come back in hex
        {
            moniker = 0;
        }
        if (m_creatureCount < 64)
        {
            m_creatures[m_creatureCount].m_name = name;
            m_creatures[m_creatureCount].m_moniker = moniker;
            m_creatureCount++;
        }
        else
        {
            ExtraCreatureNode* node = new ExtraCreatureNode;
            node->owner = this;
            node->entry.m_name = name;
            node->entry.m_moniker = moniker;
            node->next = NULL;
            *tail = node;
            tail = &node->next;
        }
    }
}

// The moniker of the creature with this name (case-insensitive), 0 if none.
// 0x00402980
long CAlarmsPage::FindCreature(LPCSTR name)
{
    if (name == NULL)
    {
        return 0;
    }
    for (int i = 0; i < m_creatureCount; i++)
    {
        if (_stricmp(m_creatures[i].m_name, name) == 0)
        {
            return (long)m_creatures[i].m_moniker;
        }
    }
    for (ExtraCreatureNode* node = g_extraCreatures; node != NULL; node = node->next)
    {
        if (node->owner == this && _stricmp(node->entry.m_name, name) == 0)
        {
            return (long)node->entry.m_moniker;
        }
    }
    return 0;
}

// Typing in the creature box: nothing to do.
// 0x004029e0
void CAlarmsPage::OnEditchangeCreature()
{
}

// Creature box opened: refreshes its list.
// 0x004029f0
void CAlarmsPage::OnDropdownCreature()
{
    FillCreatureCombo();
}

// Refills the creature box ("any creature" first, then each creature), keeping the selected row by position.
// 0x00402a00
void CAlarmsPage::FillCreatureCombo()
{
    CString any;
    int selected = (int)::SendMessage(m_creatureCombo.m_hWnd, CB_GETCURSEL, 0, 0);
    ::SendMessage(m_creatureCombo.m_hWnd, CB_RESETCONTENT, 0, 0);
    any.LoadString(0x6a);
    int index = (int)::SendMessage(m_creatureCombo.m_hWnd, CB_ADDSTRING, 0, (LPARAM)(LPCSTR)any);
    if (index != CB_ERR)
    {
        ::SendMessage(m_creatureCombo.m_hWnd, CB_SETITEMDATA, index, 0);
    }
    for (int i = 0; i < m_creatureCount; i++)
    {
        index = (int)::SendMessage(m_creatureCombo.m_hWnd, CB_ADDSTRING, 0, (LPARAM)(LPCSTR)m_creatures[i].m_name);
        if (index != CB_ERR)
        {
            ::SendMessage(m_creatureCombo.m_hWnd, CB_SETITEMDATA, index, m_creatures[i].m_moniker);
        }
    }
    for (ExtraCreatureNode* node = g_extraCreatures; node != NULL; node = node->next)
    {
        if (node->owner == this)
        {
            index = (int)::SendMessage(m_creatureCombo.m_hWnd, CB_ADDSTRING, 0, (LPARAM)(LPCSTR)node->entry.m_name);
            if (index != CB_ERR)
            {
                ::SendMessage(m_creatureCombo.m_hWnd, CB_SETITEMDATA, index, node->entry.m_moniker);
            }
        }
    }
    if (selected != CB_ERR)
    {
        ::SendMessage(m_creatureCombo.m_hWnd, CB_SETCURSEL, selected, 0);
    }
}

// Sends one macro with the test of every enabled alarm and pops up the ones that hold.
// 0x00402b30
void CAlarmsPage::CheckAlarms()
{
    CString macro;
    CString report;
    int count = 0;
    macro = "inst,";
    for (POSITION pos = m_alarms.GetHeadPosition(); pos != NULL;)
    {
        CAlarm* alarm = m_alarms.GetNext(pos);
        if (alarm->m_enabled)
        {
            macro += alarm->GetText();
            macro += ",";
            count++;
        }
    }
    macro += "endm";
    if (count <= 0 || m_sheet == NULL)
    {
        return;
    }

    // one reply value per enabled alarm: 1 when it holds
    LPCSTR reply = m_sheet->m_game.SendMacro(macro);
    if (reply == NULL)
    {
        return;
    }
    int triggered = 0;
    for (POSITION pos = m_alarms.GetHeadPosition(); pos != NULL;)
    {
        CAlarm* alarm = m_alarms.GetNext(pos);
        if (alarm->m_enabled && ReadReplyInt(&reply) != 0)
        {
            report += Describe(alarm);
            report += "\r\n";
            triggered++;
        }
    }
    if (triggered > 0)
    {
        m_dialog.Show(report);
    }
}

// Game message 7 (from the sheet): re-reads the creatures and redraws the page.
// 0x00402c90
void CAlarmsPage::Refresh()
{
    if (m_hWnd == NULL)
    {
        return;
    }
    try
    {
        StartTimer(FALSE);
        ReadCreatures();
        ShowAlarm(NULL);
        FillList();
        StartTimer(TRUE);
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Replaces the alarm list with the alarms saved under the "Alarms" registry key.
// 0x00402d10
void CAlarmsPage::LoadAlarms()
{
    RegistryKey key;
    while (!m_alarms.IsEmpty())
    {
        delete m_alarms.RemoveHead();
    }
    if (m_sheet == NULL)
    {
        return;
    }
    CAlarm* pendingAlarm = NULL;
    try
    {
        DWORD disposition;
        key.CreateUnder(m_sheet->m_settings, "Alarms", &disposition);
        if (disposition == REG_OPENED_EXISTING_KEY)  // a newly created key has no alarms
        {
            char name[32];
            BYTE data[128];
            DWORD index = 0;
            LONG result;
            do
            {
                DWORD nameSize = sizeof name;
                DWORD dataSize = sizeof data - 1;
                DWORD type;
                result = RegEnumValue(key.hKey, index, name, &nameSize, NULL, &type, data, &dataSize);
                if (result == ERROR_SUCCESS && type == REG_SZ)
                {
                    data[dataSize < sizeof(data) ? dataSize : sizeof(data) - 1] = '\0';
                    pendingAlarm = new CAlarm;
                    pendingAlarm->Parse((LPCSTR)data);
                    m_alarms.AddTail(pendingAlarm);
                    pendingAlarm = NULL;
                }
                index++;
            } while (result == ERROR_SUCCESS || result == ERROR_MORE_DATA);
        }
    }
    catch (CMemoryException* e)
    {
        delete pendingAlarm;
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, 0x18ca));
    }
    catch (...)
    {
        delete pendingAlarm;
        throw;
    }
    key.Close();
}

// Saves every alarm as "Alarm0", "Alarm1", ... under a fresh "Alarms" key.
// 0x00403000
void CAlarmsPage::SaveAlarms()
{
    if (m_sheet == NULL)
    {
        return;
    }
    RegistryKey key;
    CString value;
    CString name;
    m_sheet->m_settings.DeleteSubKey("Alarms");
    key.CreateUnder(m_sheet->m_settings, "Alarms", NULL);
    int index = 0;
    for (POSITION pos = m_alarms.GetHeadPosition(); pos != NULL;)
    {
        CAlarm* alarm = m_alarms.GetNext(pos);
        alarm->GetRegistryValue(value);
        name.Format("Alarm%d", index++);
        key.SetString(name, value);
    }
    key.Close();
}

// Disables (and sets to any creature) every enabled alarm whose creature is no longer in the world.
// 0x00403110
void CAlarmsPage::PurgeGoneCreatures()
{
    BOOL changed = FALSE;
    for (POSITION pos = m_alarms.GetHeadPosition(); pos != NULL;)
    {
        CAlarm* alarm = m_alarms.GetNext(pos);
        if (alarm->m_creature == 0)
        {
            continue;
        }
        BOOL found = FALSE;
        for (int i = 0; i < m_creatureCount; i++)
        {
            if (m_creatures[i].m_moniker == (DWORD)alarm->m_creature)
            {
                // FIXED (was ORIGINAL QUIRK): break out of the search loop once found
                found = TRUE;
                break;
            }
        }
        if (!found)
        {
            for (ExtraCreatureNode* node = g_extraCreatures; node != NULL; node = node->next)
            {
                if (node->owner == this && node->entry.m_moniker == (DWORD)alarm->m_creature)
                {
                    found = TRUE;
                    break;
                }
            }
        }
        if (!found && alarm->m_enabled)
        {
            alarm->m_enabled = FALSE;
            alarm->SetCreature(0);
            changed = TRUE;
        }
    }
    if (changed)
    {
        SaveAlarms();
        FillList();
    }
}
