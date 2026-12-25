// EcologyKit.exe "Advanced Settings" dialog: lets the user add, change and delete the named plant kinds of the agent
// schema. Never actually shown (see the header). Class declaration: src/advanced_dialog.h.
// Expanded from BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL); the class's GetMessageMap is not in the image (see the header).
// Compiler-generated, not reconstructed as source: 0x00401590 / 0x004015a0 (CObject's empty Serialize / AssertValid /
// Dump, afx.inl), 0x00401690 (CListCtrl's scalar deleting destructor: the inline CListCtrl constructor's vtable copy).
// Between OnReset and that destructor lie CBasePage::BeginModalState / EndModalState 0x00401670 / 0x00401680 (rows in
// src/base_page.cpp, as in every kit).
#include <windows.h>
#include "advanced_dialog.h"
#include "agent_schema.h"

// RE_CLASS(CAdvancedDialog)
// RE_HOOK(_GetBaseMessageMap, 0x00401000)
// RE_HOOK(FillList, 0x00401010)
// RE_HOOK(OnClickList, 0x004011f0)
// RE_HOOK(OnAddReplace, 0x00401360)
// RE_HOOK(OnDelete, 0x004015b0)
// RE_HOOK(OnReset, 0x00401650)

// Control ids of dialog 0x86.
static const UINT IDC_SCHEMA_LIST = 0x3ea;
static const UINT IDC_ADD_REPLACE = 0x3ee;
static const UINT IDC_DELETE = 0x3ef;
static const UINT IDC_RESET = 0x3f1;

static const int MAX_SCHEME_NAME_LENGTH = 24;

const AFX_MSGMAP_ENTRY CAdvancedDialog::_messageEntries[] = {
    {WM_NOTIFY, (WORD)(int)NM_CLICK, IDC_SCHEMA_LIST, IDC_SCHEMA_LIST, 0x26 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CAdvancedDialog::OnClickList},
    {WM_COMMAND, 0 /* BN_CLICKED */, IDC_ADD_REPLACE, IDC_ADD_REPLACE, 12 /* AfxSig_vv */,
     (AFX_PMSG)(void (CCmdTarget::*)())&CAdvancedDialog::OnAddReplace},
    {WM_COMMAND, 0 /* BN_CLICKED */, IDC_DELETE, IDC_DELETE, 12 /* AfxSig_vv */,
     (AFX_PMSG)(void (CCmdTarget::*)())&CAdvancedDialog::OnDelete},
    {WM_COMMAND, 0 /* BN_CLICKED */, IDC_RESET, IDC_RESET, 12 /* AfxSig_vv */,
     (AFX_PMSG)(void (CCmdTarget::*)())&CAdvancedDialog::OnReset},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CAdvancedDialog::messageMap = {&CAdvancedDialog::_GetBaseMessageMap, &CAdvancedDialog::_messageEntries[0]};

// Message map plumbing (MFC macros written out): base map is CDialog's.
// 0x00401000
const AFX_MSGMAP* __stdcall CAdvancedDialog::_GetBaseMessageMap()
{
    return &CDialog::messageMap;
}

// Lists the schema's names, selects the first row and shows its classifier.
// 0x00401010
void CAdvancedDialog::FillList()
{
    CString name;

    m_list.DeleteAllItems();
    if (m_schema == NULL)
        return;
    POSITION pos = m_schema->m_entries.GetHeadPosition();
    for (int item = 0; pos != NULL; ++item) {
        name = m_schema->m_entries.GetNext(pos)->GetName();
        m_list.InsertItem(LVIF_TEXT, item, name, 0, 0, 0, 0);
    }
    m_list.SetItemState(0, LVIS_SELECTED, LVIS_SELECTED);
    m_name = m_list.GetItemText(0, 0);
    pos = m_schema->m_entries.GetHeadPosition();
    while (pos != NULL) {
        SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
        if (m_name == entry->GetName()) {
            m_family.Format("%d", entry->m_family);
            m_genus.Format("%d", entry->m_genus);
            m_species.Format("%d", entry->m_species);
        }
    }
    UpdateData(FALSE);
}

// Shows the classifier of the clicked row.
// 0x004011f0
void CAdvancedDialog::OnClickList(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pResult != NULL)
        *pResult = 0;
    if (m_schema == NULL)
        return;
    DWORD messagePos = ::GetMessagePos();
    POINT point = {(short)LOWORD(messagePos), (short)HIWORD(messagePos)};

    m_list.ScreenToClient(&point);
    int item = m_list.HitTest(point);
    if (item == -1)
        return;
    m_name = m_list.GetItemText(item, 0);
    POSITION pos = m_schema->m_entries.GetHeadPosition();
    while (pos != NULL) {
        SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
        if (m_name == entry->GetName()) {
            m_family.Format("%d", entry->m_family);
            m_genus.Format("%d", entry->m_genus);
            m_species.Format("%d", entry->m_species);
        }
    }
    UpdateData(FALSE);
}

// Replaces the classifier of every entry with the edited name, or adds a new entry (and list row) for it.
// 0x00401360
void CAdvancedDialog::OnAddReplace()
{
    if (m_schema == NULL)
        return;
    UpdateData(TRUE);
    CString name = m_name;
    // FIXED (was ORIGINAL BUG): check for empty or overly long name instead of comparing against NULL (which crashed and accepted empty names)
    if (name.IsEmpty() || name.GetLength() > MAX_SCHEME_NAME_LENGTH) {
        AfxMessageBox("The scheme name entered is too short/long, please re-enter name.", MB_OK, 0);
    } else {
        int family = atoi(m_family);
        if (family < 0) {
            AfxMessageBox("Unacceptable family values.", MB_OK, 0);
        } else {
            int genus = atoi(m_genus);
            if (genus < 0) {
                AfxMessageBox("Genus specified is not acceptable.", MB_OK, 0);
            } else {
                int species = atoi(m_species);
                if (species < 0) {
                    AfxMessageBox("Please check the species specified.", MB_OK, 0);
                } else {
                    BOOL replaced = FALSE;
                    POSITION pos = m_schema->m_entries.GetHeadPosition();
                    while (pos != NULL) {
                        SchemaEntry* entry = m_schema->m_entries.GetNext(pos);
                        if (name == entry->GetName()) {
                            replaced = TRUE;
                            entry->m_family = family;
                            entry->m_genus = genus;
                            entry->m_species = species;
                        }
                    }
                    if (!replaced) {
                        m_schema->Add(name, family, genus, species);
                        m_list.InsertItem(LVIF_TEXT, m_list.GetItemCount(), name, 0, 0, 0, 0);
                    }
                }
            }
        }
    }
    UpdateData(FALSE);
}

// Deletes the selected name's row and entry, then lists the schema again.
// 0x004015b0
void CAdvancedDialog::OnDelete()
{
    if (m_schema == NULL)
        return;
    LVFINDINFO find;

    find.flags = LVFI_STRING;
    // FIXED (was ORIGINAL QUIRK): check IsEmpty() instead of GetBuffer(1) == NULL (which was never true)
    if (m_name.IsEmpty()) {
        AfxMessageBox("Please select an item.", MB_OK, 0);
        return;
    }
    find.psz = (LPCSTR)m_name;
    int item = m_list.FindItem(&find, -1);
    if (item != -1)
        m_list.DeleteItem(item);
    m_schema->Remove(m_name);
    FillList();
}

// Rereads the schema file (or the built-in table) and lists it.
// 0x00401650
void CAdvancedDialog::OnReset()
{
    if (m_schema == NULL)
        return;
    m_schema->Reset();
    FillList();
}
