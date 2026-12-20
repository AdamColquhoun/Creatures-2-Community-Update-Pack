// GraveyardKit.exe: the "New Deaths" tab (dialog 0x84), a CBasePage (tiled sheet
// wallpaper) listing the dead Norns whose deaths have not been registered yet (read from the game's history directory by
// CGameLog). Selecting one shows its gravestone (CGraveWnd, src/grave_wnd.h, created over the static "There are no
// unregistered deaths." 0x3ed) with the epitaph box and photo buttons (unless "Preview" is checked); "Register Death" marks
// the creature's register as registered (it then shows on the Graveyard page), saves it, has the game remove the body and
// drops the creature from the list. The class name is its CRuntimeClass's ("CSnuffedItPage").
// Layout from the constructor 0x004087c0 / destructor 0x00408900 (member order and offsets, the inline CListBox / CStatic /
// CButton constructors, the inline CList constructor / destructor and the inline CGameLog destructor), the class record's
// size (0x3ec, = CreateObject's `new`), DoDataExchange 0x00408af0 (control ids) and SetSheet 0x00408ae0. Members are in
// src/snuffed_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "game_log.h"
#include "grave_wnd.h"
#include "icon_label.h"
#include "creature_register.h"

class CGraveyardSheet;

// Dialog 0x84 "New Deaths" controls
static const UINT IDC_NO_DEATHS = 0x3ed;       // static "There are no unregistered deaths." (the gravestone is created over it)
static const UINT IDC_PREVIEW = 0x3ee;         // check box "Preview": the stone as the Graveyard page will show it
static const UINT IDC_REGISTER_DEATH = 0x3ef;  // "Register Death"
static const UINT IDC_DEATH_LIST = 0x3fb;      // list box: the unregistered dead, by name
static const UINT IDC_DEATH_COUNT = 0x3fc;     // the "<n> new deaths" label

// The New Deaths tab: lists dead Norns not yet buried, lets the player write an epitaph and register the death.
class CSnuffedItPage : public CBasePage {  // vtable 0x0040d578, CRuntimeClass 0x0040d4f8; 0x3ec bytes
public:
    CIconLabel m_deathCount;     // +0x9c  IDC_DEATH_COUNT (hidden while there are no deaths)
    CListBox m_deathList;        // +0xec  IDC_DEATH_LIST (CListBox's vtable copy 0x0040d744); item i = m_deaths' i-th
    CStatic m_noDeaths;          // +0x12c IDC_NO_DEATHS (CStatic's vtable copy 0x0040d684)
    CButton m_registerDeath;     // +0x16c IDC_REGISTER_DEATH (CButton's vtable copy 0x0040c890)
    CButton m_preview;           // +0x1ac IDC_PREVIEW
    CGraveyardSheet* m_sheet;    // +0x1ec the owning sheet (set by SetSheet; NULL when constructed)
    CGraveWnd m_grave;           // +0x1f0 the gravestone (0x1bc bytes; shown while there are deaths)
    CGameLog m_log;              // +0x3ac the history directory's creature registers
    CList<CCreatureRegister*, CCreatureRegister*> m_deaths;  // +0x3cc the unregistered dead (owned; vtable 0x0040d670,
                                 //        block size 10: m_pNodeHead +0x3d0, m_nCount +0x3d8)
    int m_selection;             // +0x3e8 index in m_deaths of the creature shown, -1 = none

    CSnuffedItPage();
    virtual ~CSnuffedItPage();
    void SetSheet(CGraveyardSheet* sheet);  // 0x00408ae0 (called by the sheet's constructor at 0x0040757c)
    void LoadDeaths();                      // m_deaths = every unregistered dead Norn of the history directory
    void FillDeathList();                   // the list box = m_deaths' names
    void UpdateDeathCount();                // the "<n> new deaths" label / the stone or the "no deaths" text
    void SelectDeath(int index);            // shows m_deaths' index-th creature (-1: none)
    void OnPreview();                       // BN_CLICKED IDC_PREVIEW
    void OnRegisterDeath();                 // BN_CLICKED IDC_REGISTER_DEATH
    void OnDeathListSelChange();            // LBN_SELCHANGE IDC_DEATH_LIST
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCSnuffedItPage;   // 0x0040d4f8 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040d518
    static const AFX_MSGMAP messageMap;               // 0x0040d510 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CSnuffedItPage, 0x3ec);
VALIDATE_OFFSET(CSnuffedItPage, m_deathCount, 0x9c);
VALIDATE_OFFSET(CSnuffedItPage, m_deathList, 0xec);
VALIDATE_OFFSET(CSnuffedItPage, m_noDeaths, 0x12c);
VALIDATE_OFFSET(CSnuffedItPage, m_registerDeath, 0x16c);
VALIDATE_OFFSET(CSnuffedItPage, m_preview, 0x1ac);
VALIDATE_OFFSET(CSnuffedItPage, m_sheet, 0x1ec);
VALIDATE_OFFSET(CSnuffedItPage, m_grave, 0x1f0);
VALIDATE_OFFSET(CSnuffedItPage, m_log, 0x3ac);
VALIDATE_OFFSET(CSnuffedItPage, m_deaths, 0x3cc);
VALIDATE_OFFSET(CSnuffedItPage, m_selection, 0x3e8);
