// GraveyardKit.exe: the kit's main window (code range 0x00407280..0x00407840), a CBaseSheet holding the cover page,
// the "Graveyard" page (the registered dead), the "New Deaths" page (the
// unregistered dead), the hidden "Groovy" page (added by the easter-egg epitaph) and the tab icons.
// DECLARE_DYNAMIC and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040d0d8 ("CGraveyardSheet", 0xa54 bytes, no
// CreateObject, base getter 0x00401390 = CBaseSheet::GetRuntimeClass), vtable 0x0040d170 (CBaseSheet's 60 slots,
// overriding GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30, OnInitDialog +0xc8, OnGameConnected +0xcc,
// SetPaused +0xd4, OnMessage6 +0xd8, OnMessage8 +0xe4), message map 0x0040d0f0 (base getter 0x00401640 =
// CBaseSheet::GetMessageMap; WM_INITMENU, command 0x8008, command 0x8009, message 0x8057).
// Layout from the constructor 0x00407290 (member construction order and offsets: CBaseSheet(caption, parent,
// "GraveyardKit", "1.0"), CCoverPage 0x00405030 +0x19c, CGraveyardPage 0x004069f0 +0x260, CSnuffedItPage 0x004087c0
// +0x5a8, CGroovyPage 0x004078b0 +0x994, CImageList #384 +0xa48, then the flag +0xa50 cleared), the destructor 0x00407390
// (the reverse order), the class record's size (0xa54 = InitInstance's `new`) and the member accesses of every member
// function (AddGroovyPage +0x994 / +0xa50, OnGameConnected's image list +0xa48 / +0xa4c, OnDeathRegistered's page window
// +0x280 = m_graveyard.m_hWnd). Members are in src/graveyard_sheet.cpp.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "graveyard_page.h"
#include "snuffed_page.h"
#include "groovy_page.h"
#include "layout_check.h"

// The Graveyard kit window: cover, Graveyard and New Deaths tabs, plus the hidden Groovy tab.
class CGraveyardSheet : public CBaseSheet {  // vtable 0x0040d170 (60 slots), CRuntimeClass 0x0040d0d8; 0xa54 bytes
public:
    CCoverPage m_cover;              // +0x19c page "GraveyardCover.bmp" (added by the constructor)
    CGraveyardPage m_graveyard;      // +0x260 "Graveyard" (added once the game is connected)
    CSnuffedItPage m_newDeaths;      // +0x5a8 "New Deaths" (added once the game is connected)
    CGroovyPage m_groovy;            // +0x994 "Groovy" (added by AddGroovyPage only)
    CImageList m_images;             // +0xa48 the tab icons (bitmap 0x83, green background)
    BOOL m_groovyAdded;              // +0xa50 AddGroovyPage has added m_groovy

    CGraveyardSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00407290
    virtual ~CGraveyardSheet();                            // 0x00407390 (scalar deleting destructor 0x00407370)

    virtual BOOL OnInitDialog();                    // vtable +0xc8 0x00407440: the applet menu
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc 0x00407520: the two kit pages and the tab icons
    virtual void SetPaused(BOOL paused);            // vtable +0xd4 0x004076e0: only the base
    virtual void OnMessage6();                      // vtable +0xd8 0x004076f0: only the base (a tail jump)
    virtual void OnMessage8();                      // vtable +0xe4 0x00407700: the base, then the Graveyard page's list
    // 0x00407780: adds the "Groovy" page once; called by CSnuffedItPage::OnRegisterDeath for the easter-egg epitaph
    void AddGroovyPage();
    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU 0x00407720
    void OnOnTop();                                 // command 0x8008 (applet menu "Keep on top") 0x00407750
    void OnHide();                                  // command 0x8009 (applet menu "Hide") 0x00407770
    LRESULT OnDeathRegistered(WPARAM wParam, LPARAM lParam);  // message 0x8057 0x004077b0 (posted by the New Deaths page)

    static const CRuntimeClass classCGraveyardSheet;   // 0x0040d0d8 (its _GetBaseClass is CBaseSheet::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 0x00407280

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 0x00407430
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x0040d0f8
    static const AFX_MSGMAP messageMap;                // 0x0040d0f0 (its _GetBaseMessageMap is CBaseSheet::GetMessageMap, folded)
};
VALIDATE_SIZE(CGraveyardSheet, 0xa54);
VALIDATE_OFFSET(CGraveyardSheet, m_cover, 0x19c);
VALIDATE_OFFSET(CGraveyardSheet, m_graveyard, 0x260);
VALIDATE_OFFSET(CGraveyardSheet, m_newDeaths, 0x5a8);
VALIDATE_OFFSET(CGraveyardSheet, m_groovy, 0x994);
VALIDATE_OFFSET(CGraveyardSheet, m_images, 0xa48);
VALIDATE_OFFSET(CGraveyardSheet, m_groovyAdded, 0xa50);
