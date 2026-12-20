// GraveyardKit.exe: the "Graveyard" tab (dialog 0x82), a CBasePage (tiled sheet
// wallpaper) holding a list of the dead creatures whose deaths have been registered (one gravestone icon each, the
// creature's name under it, read from the game's history directory by CGameLog). Clicking a creature hides the list and
// shows its gravestone (CGraveWnd, src/grave_wnd.h, created over the frame control 0x3f4) and the "Back" button, which
// returns to the list.
// Layout from the constructor 0x004069f0 / destructor 0x00406af0 (member order and offsets, the inline CButton / CListCtrl
// constructors and the inline CGameLog destructor), the class record's size (0x348, = CreateObject's `new`),
// DoDataExchange 0x00406c00 (control ids) and SetSheet 0x00406bf0 (BreedersKit's CAphrodisiacPage::SetSheet bytes: its
// m_sheet is at +0x15c too). Members are in src/graveyard_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members
// are written out.
#pragma once
#include "base_page.h"
#include "base_sheet.h"
#include "game_log.h"
#include "grave_wnd.h"
#include "creature_register.h"

// Dialog 0x82 "Graveyard" controls
static const UINT IDC_GRAVE_FRAME = 0x3f4;     // the frame the gravestone window is created over
static const UINT IDC_DECEASED_LIST = 0x3f5;   // SysListView32: the registered dead
static const UINT IDC_BACK = 0x3f6;            // "Back"
static const UINT IDC_DECEASED_GROUP = 0x3f8;  // group box "The Deceased"

// The Graveyard tab: a list of registered dead creatures, each opening its gravestone.
class CGraveyardPage : public CBasePage {  // vtable 0x0040cf18, CRuntimeClass 0x0040ce98; 0x348 bytes
public:
    CButton m_deceasedGroup;     // +0x9c  IDC_DECEASED_GROUP (constructed inline: CButton's vtable copy 0x0040c890)
    CButton m_back;              // +0xdc  IDC_BACK
    CListCtrl m_deceasedList;    // +0x11c IDC_DECEASED_LIST (CListCtrl's vtable copy 0x0040d010); item data = the moniker
    CBaseSheet* m_sheet;         // +0x15c the owning sheet (set by SetSheet; NULL when constructed)
    CGameLog m_log;              // +0x160 the history directory's creature registers
    CGraveWnd m_grave;           // +0x180 the gravestone (0x1bc bytes; hidden while the list is shown)
    CCreatureRegister* m_record; // +0x33c the creature on the gravestone (owned: ShowCreature / the destructor delete it)
    CImageList m_icons;          // +0x340 the list's icon (bitmap 0x86)

    CGraveyardPage();
    virtual ~CGraveyardPage();
    void SetSheet(CBaseSheet* sheet);  // 0x00406bf0 (called by the sheet's constructor)
    void FillList();                   // the list = every registered death in the history directory
    void ShowCreature(DWORD moniker);  // loads the creature's register onto the gravestone
    void Refresh();                    // FillList once the page has a window (the sheet's game message 8)
    void OnListClick(NMHDR* pNMHDR, LRESULT* pResult);        // NM_CLICK of the list
    void OnBack();                                            // BN_CLICKED IDC_BACK
    void OnListItemChanged(NMHDR* pNMHDR, LRESULT* pResult);  // LVN_ITEMCHANGED of the list
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4
    virtual BOOL OnSetActive();                       // vtable +0xe0
    virtual BOOL OnKillActive();                      // vtable +0xe4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCGraveyardPage;   // 0x0040ce98 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040ceb8
    static const AFX_MSGMAP messageMap;               // 0x0040ceb0 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CGraveyardPage, 0x348);
VALIDATE_OFFSET(CGraveyardPage, m_deceasedGroup, 0x9c);
VALIDATE_OFFSET(CGraveyardPage, m_back, 0xdc);
VALIDATE_OFFSET(CGraveyardPage, m_deceasedList, 0x11c);
VALIDATE_OFFSET(CGraveyardPage, m_sheet, 0x15c);
VALIDATE_OFFSET(CGraveyardPage, m_log, 0x160);
VALIDATE_OFFSET(CGraveyardPage, m_grave, 0x180);
VALIDATE_OFFSET(CGraveyardPage, m_record, 0x33c);
VALIDATE_OFFSET(CGraveyardPage, m_icons, 0x340);
