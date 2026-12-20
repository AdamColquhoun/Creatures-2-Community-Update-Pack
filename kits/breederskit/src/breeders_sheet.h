// BreedersKit.exe's own property sheet: the Breeder's Kit window, a CBaseSheet holding the cover page, the two breeding
// pages (CReproductivePage and CAphrodisiacPage, in tab order) and the tab icons. HealthKit.exe's CHealthSheet with two
// pages instead of four. Members are in src/breeders_sheet.cpp; IMPLEMENT_DYNAMIC (CRuntimeClass 0x0040fcd8, no
// CreateObject) and DECLARE_MESSAGE_MAP (map 0x0040fcf0) are written out.
// Layout from the constructor 0x00404a00 (member construction order and offsets), the destructor 0x00404ae0, the size in
// the class record (0x2168, = CBreedersKitApp::InitInstance's `new`) and the member offsets OnGameConnected 0x00404c60
// uses.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "reproductive_page.h"
#include "aphrodisiac_page.h"
#include "layout_check.h"

class CBreedersSheet : public CBaseSheet {  // vtable 0x0040fd58, CRuntimeClass 0x0040fcd8; 0x2168 bytes
public:
    CCoverPage m_cover;                // +0x19c page "SexCover.bmp" (added by the constructor)
    CReproductivePage m_reproductive;  // +0x260 the other two pages are added once the game is connected
    CAphrodisiacPage m_aphrodisiac;    // +0x1d2c
    CImageList m_images;               // +0x2160 the tab icons (bitmap 0x84)

    CBreedersSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00404a00
    virtual ~CBreedersSheet();                            // 0x00404ae0 (scalar deleting destructor 0x00404ac0)

    virtual BOOL OnInitDialog();                    // vtable +0xc8 0x00404b80: the applet menu
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc 0x00404c60: adds the pages and the tab icons
    virtual void OnMessage6();                      // vtable +0xd8 0x00404e20: the reproductive page follows the creature
    virtual void OnMessage8();                      // vtable +0xe4 0x00404e40

    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU 0x00404e60
    void OnOnTop();                                 // command 0x8008 (applet menu "Keep on top") 0x00404e90

    static const CRuntimeClass classCBreedersSheet;    // 0x0040fcd8
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 0x004049f0

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 0x00404b70
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x0040fcf8
    static const AFX_MSGMAP messageMap;                // 0x0040fcf0
};
VALIDATE_SIZE(CBreedersSheet, 0x2168);
VALIDATE_OFFSET(CBreedersSheet, m_cover, 0x19c);
VALIDATE_OFFSET(CBreedersSheet, m_reproductive, 0x260);
VALIDATE_OFFSET(CBreedersSheet, m_aphrodisiac, 0x1d2c);
VALIDATE_OFFSET(CBreedersSheet, m_images, 0x2160);
