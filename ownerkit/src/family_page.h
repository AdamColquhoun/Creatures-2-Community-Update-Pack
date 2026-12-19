// OwnerKit.exe family page: the "Family" tab (dialog 0x84), a CBasePage (tiled sheet
// wallpaper) holding a tree control that shows the selected creature's family from the game's history directory (the
// creature registers CGameLog reads, src/game_log.h). Every creature item gets two group items when it is expanded:
// "Parents" (its mother and father) and "Children" (every logged creature that names it as a parent, filled in when the
// group is expanded). Collapsing an item deletes its children again.
// Layout from the constructor 0x00406160 / destructor 0x00406210 (member order and offsets), the class record's size
// (0x108, = CreateObject's `new`), DoDataExchange 0x004062d0 (control id) and SetSheet 0x004062c0 (which CLifeSpanPage
// shares by identical-code folding: m_sheet is at +0xdc in both classes).
// Members are in src/family_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "game_log.h"

class COwnerSheet;

// The "Family" tab: a browsable family tree of the selected creature.
class CFamilyPage : public CBasePage {  // vtable 0x0040fd40, CRuntimeClass 0x0040fcd8; 0x108 bytes
public:
    CTreeCtrl m_tree;          // +0x9c  id 0x3ec the family tree (constructed inline: CTreeCtrl's vtable 0x0040fe38)
    COwnerSheet* m_sheet;      // +0xdc  the owning sheet (set by SetSheet; NULL when constructed)
    CGameLog m_log;            // +0xe0  the history directory's creature registers
    CImageList m_images;       // +0x100 the tree's icons (bitmap 0x86)

    CFamilyPage();
    virtual ~CFamilyPage();
    void SetSheet(COwnerSheet* sheet);  // 0x004062c0, also CLifeSpanPage's (identical-code folding)
    void Update();                      // rebuilds the tree from the selected creature
    BOOL IsCreatureItem(DWORD itemData);                    // an item's data is a moniker, not a group marker
    void InsertCreature(LPCSTR moniker, HTREEITEM parent);  // the moniker as its four characters
    void InsertCreature(DWORD moniker, HTREEITEM parent);   // one creature item under parent
    void InsertGroups(HTREEITEM item);                      // "Parents" (filled) and "Children" under a creature item
    int InsertChildren(DWORD parent, HTREEITEM group);      // every logged child of parent under group; their count
    void OnItemExpanding(NMHDR* pNMHDR, LRESULT* pResult);  // TVN_ITEMEXPANDING of the tree
    void OnItemExpanded(NMHDR* pNMHDR, LRESULT* pResult);   // TVN_ITEMEXPANDED of the tree
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCFamilyPage;      // 0x0040fcd8 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040fcf8
    static const AFX_MSGMAP messageMap;               // 0x0040fcf0 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CFamilyPage, 0x108);
VALIDATE_OFFSET(CFamilyPage, m_tree, 0x9c);
VALIDATE_OFFSET(CFamilyPage, m_sheet, 0xdc);
VALIDATE_OFFSET(CFamilyPage, m_log, 0xe0);
VALIDATE_OFFSET(CFamilyPage, m_images, 0x100);
