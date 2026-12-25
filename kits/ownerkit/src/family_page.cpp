// OwnerKit.exe family page: the "Family" tab, a tree of the selected creature's parents and children built from the
// creature registers in the game's history directory. Class declaration: src/family_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CFamilyPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004061f0 scalar deleting destructor, the catch funclets
// (OnInitDialog 0x0040644b / 0x0040645c, InsertCreature 0x0040688a, InsertGroups 0x00406b9e, InsertChildren 0x00406c88,
// Update 0x00406d4f), the eh tail 0x004068aa; library code: 0x00406d60 CTreeCtrl's scalar deleting destructor (its
// vtable 0x0040fe38 is emitted here because m_tree is constructed inline).
// Identical-code folding: CFamilyPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070) and _GetBaseMessageMap is
// CBasePage::GetMessageMap (0x00401140). SetSheet 0x004062c0 is also CLifeSpanPage's (its m_sheet is at +0xdc too); it
// sits in this unit, so the row is this class's.
#include <windows.h>
#include "family_page.h"
#include "owner_sheet.h"
#include "creature_register.h"
#include "kit.h"

// RE_CLASS(CFamilyPage)
// RE_HOOK(CreateObject, 0x004060f0)
// RE_HOOK(GetRuntimeClass, 0x00406150)
// RE_HOOK(CFamilyPage, 0x00406160)
// RE_HOOK(~CFamilyPage, 0x00406210)
// RE_HOOK(SetSheet, 0x004062c0)
// RE_HOOK(DoDataExchange, 0x004062d0)
// RE_HOOK(GetMessageMap, 0x00406300)
// RE_HOOK(OnInitDialog, 0x00406310)
// RE_HOOK(IsCreatureItem, 0x00406480)
// RE_HOOK(OnItemExpanding, 0x004064a0)
// RE_HOOK(OnItemExpanded, 0x00406600)
// RE_HOOK(InsertCreature, 0x00406680)  // InsertCreature(LPCSTR, HTREEITEM)
// RE_HOOK(InsertCreature, 0x004066c0)  // InsertCreature(DWORD, HTREEITEM)
// RE_HOOK(InsertGroups, 0x004068f0)
// RE_HOOK(InsertChildren, 0x00406bc0)
// RE_HOOK(Update, 0x00406cb0)

static const UINT IDD_FAMILY = 0x84;         // "Family"
static const UINT IDC_FAMILY_TREE = 0x3ec;
static const UINT IDB_FAMILY_ICONS = 0x86;   // five 16 x 16 icons, green (the mask colour) background

// The tree's icons (images of the bitmap).
enum {
    kUnregisteredImage = 0,
    kMaleImage = 1,
    kFemaleImage = 2,
    kClosedGroupImage = 3,
    kOpenGroupImage = 4
};
static const int kIconSize = 16;
static const int kIconGrow = 8;
static const COLORREF kIconMask = RGB(0, 255, 0);

// Item data: a creature item's moniker, or one of these markers (an unregistered creature's item has 0 too).
static const DWORD kParentsItem = 0;
static const DWORD kChildrenItem = 1;

// String resources.
static const UINT IDS_UNREGISTERED = 0x67;   // "<Unregistered>"
static const UINT IDS_DEAD = 0x68;
static const UINT IDS_EXPORTED = 0x69;
static const UINT IDS_PARENTS = 0x6a;
static const UINT IDS_CHILDREN = 0x6b;

// CCreatureRegister::m_state / m_sex values.
static const int kDead = 1;
static const int kExported = 2;
static const int kMale = 1;

// CBaseSheet::GetDirectory
static const int kHistoryDirectory = 6;

static CRuntimeClass* __stdcall CFamilyPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CFamilyPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CFamilyPage::classCFamilyPage = {
    "CFamilyPage", sizeof(CFamilyPage), 0xFFFF, &CFamilyPage::CreateObject, &CFamilyPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CFamilyPage::_messageEntries[] = {
    {WM_NOTIFY, (WORD)TVN_ITEMEXPANDING, IDC_FAMILY_TREE, IDC_FAMILY_TREE, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CFamilyPage::OnItemExpanding},
    {WM_NOTIFY, (WORD)TVN_ITEMEXPANDED, IDC_FAMILY_TREE, IDC_FAMILY_TREE, 38 /* AfxSig_vNMHDRpl */,
     (AFX_PMSG)(void (CCmdTarget::*)(NMHDR*, LRESULT*))&CFamilyPage::OnItemExpanded},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CFamilyPage::messageMap = {&CFamilyPage_GetBaseMessageMap, &CFamilyPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x004060f0
CObject* __stdcall CFamilyPage::CreateObject()
{
    return new CFamilyPage;
}

// MFC runtime-class plumbing.
// 0x00406150
CRuntimeClass* CFamilyPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CFamilyPage);
}

// A page for the "Family" dialog template, with no sheet yet.
// 0x00406160
CFamilyPage::CFamilyPage()
    : CBasePage(IDD_FAMILY, 0)
{
    m_sheet = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x00406210
CFamilyPage::~CFamilyPage()
{
}

// Sets the owning sheet (the life-span page shares this body).
// 0x004062c0
void CFamilyPage::SetSheet(COwnerSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the tree control to its dialog item.
// 0x004062d0
void CFamilyPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_FAMILY_TREE, m_tree);
}

// MFC message-map plumbing.
// 0x00406300
const AFX_MSGMAP* CFamilyPage::GetMessageMap() const
{
    return &CFamilyPage::messageMap;
}

// Page set-up: wallpaper, history directory, icons, then the tree for the selected creature.
// 0x00406310: the sheet's wallpaper, the history directory, the tree's icons, then the tree. A CKitException is shown, any
// other MFC exception reported.
BOOL CFamilyPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    CBitmap icons;
    try {
        SetBackground(m_sheet->m_background.hBitmap);
        m_log.SetDirectory(m_sheet->GetDirectory(kHistoryDirectory));
        if (m_images.Create(kIconSize, kIconSize, ILC_COLOR24 | ILC_MASK, 0, kIconGrow)
            && icons.LoadBitmap(IDB_FAMILY_ICONS)) {
            m_images.Add(&icons, kIconMask);
            m_tree.SetImageList(&m_images, TVSIL_NORMAL);
        }
        Update();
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

// Tells creature items from the two group items.
// 0x00406480: FALSE for the "Parents" / "Children" group items (and an unregistered creature's item, whose data is 0)
BOOL CFamilyPage::IsCreatureItem(DWORD itemData)
{
    return itemData != kParentsItem && itemData != kChildrenItem;
}

// TVN_ITEMEXPANDING: fills an item's subtree just before it opens and swaps the folder icons.
// 0x004064a0: a creature item gets its "Parents" and "Children" groups; an opening group shows the open folder and the
// "Children" group is filled with the creature's children (without any it loses its expand button); a closing group
// shows the closed folder.
void CFamilyPage::OnItemExpanding(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pNMHDR == NULL) {
        if (pResult != NULL)
            *pResult = 0;
        return;
    }
    NMTREEVIEW* notify = (NMTREEVIEW*)pNMHDR;
    HTREEITEM item = notify->itemNew.hItem;
    DWORD data = m_tree.GetItemData(item);
    if (IsCreatureItem(data)) {
        if (notify->action == TVE_EXPAND)
            InsertGroups(item);
    } else if (notify->action == TVE_EXPAND) {
        m_tree.SetItem(item, TVIF_IMAGE | TVIF_SELECTEDIMAGE, NULL, kOpenGroupImage, kOpenGroupImage, 0, 0, 0);
        if (data == kChildrenItem) {
            HTREEITEM creatureItem = m_tree.GetParentItem(item);
            if (creatureItem != NULL) {
                DWORD moniker = m_tree.GetItemData(creatureItem);
                if (IsCreatureItem(moniker) && InsertChildren(moniker, item) == 0) {
                    m_tree.SetItem(item, TVIF_IMAGE | TVIF_SELECTEDIMAGE, NULL, kClosedGroupImage, kClosedGroupImage, 0, 0,
                                   0);
                    TVITEM noChildren;
                    noChildren.mask = TVIF_CHILDREN;
                    noChildren.hItem = item;
                    noChildren.cChildren = 0;
                    m_tree.SetItem(&noChildren);
                }
            }
        }
    } else {
        m_tree.SetItem(item, TVIF_IMAGE | TVIF_SELECTEDIMAGE, NULL, kClosedGroupImage, kClosedGroupImage, 0, 0, 0);
    }
    if (pResult != NULL)
        *pResult = 0;
}

// TVN_ITEMEXPANDED: throws away a collapsed item's subtree so it is rebuilt fresh next time.
// 0x00406600: a collapsed creature item or "Children" group loses its children (they are inserted again when it is
// expanded); the "Parents" group keeps them.
void CFamilyPage::OnItemExpanded(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (pNMHDR != NULL) {
        NMTREEVIEW* notify = (NMTREEVIEW*)pNMHDR;
        HTREEITEM item = notify->itemNew.hItem;
        if (notify->action == TVE_COLLAPSE && m_tree.GetItemData(item) != kParentsItem) {
            HTREEITEM child;
            while ((child = m_tree.GetChildItem(item)) != NULL)
                m_tree.DeleteItem(child);
        }
    }
    if (pResult != NULL)
        *pResult = 0;
}

// Adds a creature item given its moniker as text (packs the four characters into a number).
// 0x00406680: the moniker's four characters, the first in the lowest byte (as CGameLog::MonikerString writes them)
void CFamilyPage::InsertCreature(LPCSTR moniker, HTREEITEM parent)
{
    // FIXED (was ORIGINAL QUIRK): cast moniker characters to BYTE to avoid sign-extension, and guard against short/NULL strings.
    if (moniker == NULL || strlen(moniker) < 4) {
        InsertCreature((DWORD)0, parent);
        return;
    }
    DWORD packed = (DWORD)(BYTE)moniker[3];
    packed = (packed << 8) | (DWORD)(BYTE)moniker[2];
    packed = (packed << 8) | (DWORD)(BYTE)moniker[1];
    packed = (packed << 8) | (DWORD)(BYTE)moniker[0];
    InsertCreature(packed, parent);
}

// Adds one creature item under `parent`.
// 0x004066c0: the creature's name ("Dead" / "Exported" in brackets) with its sex's icon and an expand button, or
// "<Unregistered>" when the history has no register of it. Any MFC exception is reported.
void CFamilyPage::InsertCreature(DWORD moniker, HTREEITEM parent)
{
    CCreatureRegister creature;
    CString text;
    CString state;
    TVINSERTSTRUCT insert;
    insert.hParent = parent;
    insert.hInsertAfter = TVI_LAST;
    insert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_CHILDREN | TVIF_PARAM;
    try {
        if (m_log.Exists(moniker)) {
            m_log.Load(moniker, &creature);
            text = (LPCSTR)creature.m_name;
            switch (creature.m_state) {
            case kDead:
                state.LoadString(IDS_DEAD);
                text += " (" + state + ")";
                break;
            case kExported:
                state.LoadString(IDS_EXPORTED);
                text += " (" + state + ")";
                break;
            }
            int image = creature.m_sex == kMale ? kMaleImage : kFemaleImage;
            insert.item.iImage = image;
            insert.item.iSelectedImage = image;
            insert.item.cChildren = 1;
            insert.item.lParam = moniker;
        } else {
            insert.item.iImage = kUnregisteredImage;
            insert.item.iSelectedImage = kUnregisteredImage;
            insert.item.cChildren = 0;
            insert.item.lParam = 0;
            text.LoadString(IDS_UNREGISTERED);
        }
        insert.item.pszText = text.LockBuffer();
        m_tree.InsertItem(&insert);
        text.UnlockBuffer();
    }
    catch (CException* e) {
        e->ReportError();
        e->Delete();
    }
}

// Adds the "Parents" and "Children" groups under a creature item.
// 0x004068f0: the "Parents" group (the mother, then the father) and the empty "Children" group under a creature item.
// A parent the history has no register of but whose name the creature's register holds gets a plain item with that name;
// otherwise InsertCreature (which shows "<Unregistered>" for an unknown parent). Any MFC exception is reported.
void CFamilyPage::InsertGroups(HTREEITEM item)
{
    // FIXED (was ORIGINAL QUIRK): removed unused local CStrings and CCreatureRegisters.
    CCreatureRegister creature;
    CString text;
    TVINSERTSTRUCT insert;
    try {
        DWORD moniker = m_tree.GetItemData(item);
        if (moniker == 0)
            return;
        m_log.Load(moniker, &creature);
        insert.hParent = item;
        insert.hInsertAfter = TVI_LAST;
        insert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_CHILDREN | TVIF_PARAM;
        insert.item.iImage = kClosedGroupImage;
        insert.item.iSelectedImage = kClosedGroupImage;
        insert.item.cChildren = 1;
        insert.item.lParam = kParentsItem;
        text.LoadString(IDS_PARENTS);
        insert.item.pszText = text.LockBuffer();
        HTREEITEM parents = m_tree.InsertItem(&insert);
        text.UnlockBuffer();

        insert.item.lParam = kChildrenItem;
        text.LoadString(IDS_CHILDREN);
        insert.item.pszText = text.LockBuffer();
        m_tree.InsertItem(&insert);
        text.UnlockBuffer();
        if (parents == NULL)
            return;

        CString name;
        name = (LPCSTR)creature.m_mother;
        if (!m_log.Exists(creature.m_motherMoniker) && !name.IsEmpty()) {
            m_tree.InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM, name.LockBuffer(), kFemaleImage,
                              kFemaleImage, 0, 0, 0, parents, TVI_LAST);
            name.UnlockBuffer();
        } else {
            InsertCreature(creature.m_motherMoniker, parents);
        }
        name = (LPCSTR)creature.m_father;
        if (!m_log.Exists(creature.m_fatherMoniker) && !name.IsEmpty()) {
            m_tree.InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM, name.LockBuffer(), kMaleImage,
                              kMaleImage, 0, 0, 0, parents, TVI_LAST);
            name.UnlockBuffer();
        } else {
            InsertCreature(creature.m_fatherMoniker, parents);
        }
    }
    catch (CException* e) {
        e->ReportError();
        e->Delete();
    }
}

// Fills a "Children" group by reading every register in the history.
// 0x00406bc0: every creature of the history whose mother or father is parent, under group; their count. Any MFC exception
// is reported (the count so far is returned).
int CFamilyPage::InsertChildren(DWORD parent, HTREEITEM group)
{
    CCreatureRegister creature;
    int count = 0;
    try {
        m_log.Scan();
        for (int i = 0; i < m_log.GetCount(); i++) {
            DWORD moniker = m_log.GetMoniker(i);
            m_log.Load(moniker, &creature);
            if (creature.m_motherMoniker == parent || creature.m_fatherMoniker == parent) {
                InsertCreature(moniker, group);
                count++;
            }
        }
        m_log.Clear();  // skipped when an exception leaves the loop early; harmless, the next Scan starts afresh
    }
    catch (CException* e) {
        m_log.Clear();
        e->ReportError();
        e->Delete();
    }
    return count;
}

// Rebuilds the tree for the creature now selected in the game.
// 0x00406cb0: the tree starts again from the selected creature (empty while the game reports no owner; nothing while the
// page has no window). A CKitException is shown.
void CFamilyPage::Update()
{
    if (m_hWnd == NULL)
        return;

    try {
        m_tree.DeleteAllItems();
        if (m_sheet->m_hasOwner) {
            CString moniker;
            m_sheet->GetCreatureMoniker(moniker);
            InsertCreature(moniker, TVI_ROOT);
        }
    }
    catch (CKitException e) {
        e.Show();
    }
}
