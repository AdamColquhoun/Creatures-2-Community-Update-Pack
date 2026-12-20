// ScienceKit.exe's own property sheet: a CBaseSheet holding the Cover, Physical, Genetics, Biochemistry and Syringe
// pages, the chemical table the pages share and the tab icons. Members are in src/science_sheet.cpp; IMPLEMENT_DYNAMIC
// (CRuntimeClass 0x00417068, no CreateObject) and DECLARE_MESSAGE_MAP (map 0x00417080) are written out.
// Layout from the constructor 0x0040e670 (member construction order and offsets), the destructor 0x0040e8d0, the
// size in the class record (0x13308) and the member offsets OnGameConnected 0x0040eac0 uses.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "genetics_page.h"
#include "biochem_page.h"
#include "physical_page.h"
#include "syringe_page.h"
#include "chemical_table.h"
#include "layout_check.h"

class CScienceSheet : public CBaseSheet {  // vtable 0x00417130, CRuntimeClass 0x00417068; 0x13308 bytes
public:
    CCoverPage m_cover;          // +0x19c page "Science.bmp" (added by the constructor)
    CGeneticsPage m_genetics;    // +0x260 the other four pages are added once the game is connected
    CBiochemPage m_biochem;      // +0x628
    CPhysicalPage m_physical;    // +0x12128
    CSyringePage m_syringe;      // +0x1260c
    CChemicalTable m_chemicals;  // +0x12bfc chemical names and groups, shared by the pages
    CImageList m_images;         // +0x13300 the tab icons (bitmap 0x8d)

    CScienceSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x0040e670
    virtual ~CScienceSheet();                            // 0x0040e8d0 (scalar deleting destructor 0x0040e840)

    virtual BOOL OnInitDialog();                    // vtable +0xc8: the applet menu
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc: loads the chemical table, adds the pages, tab icons
    virtual void SetPaused(BOOL paused);            // vtable +0xd4
    virtual void OnMessage6();                      // vtable +0xd8: the pages follow the selected creature
    virtual void OnMessage8();                      // vtable +0xe4

    void OnTimer(UINT nIDEvent);                    // WM_TIMER
    void OnClose();                                 // WM_CLOSE
    int OnCreate(LPCREATESTRUCT lpCreateStruct);    // WM_CREATE
    void OnOnTop();                                 // command 0x8008 (applet menu "Keep on top")
    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU

    static const CRuntimeClass classCScienceSheet;     // 0x00417068
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 (0x0040e660)

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 (0x0040e9c0)
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x00417088
    static const AFX_MSGMAP messageMap;                // 0x00417080
};
VALIDATE_SIZE(CScienceSheet, 0x13308);
VALIDATE_OFFSET(CScienceSheet, m_cover, 0x19c);
VALIDATE_OFFSET(CScienceSheet, m_genetics, 0x260);
VALIDATE_OFFSET(CScienceSheet, m_biochem, 0x628);
VALIDATE_OFFSET(CScienceSheet, m_physical, 0x12128);
VALIDATE_OFFSET(CScienceSheet, m_syringe, 0x1260c);
VALIDATE_OFFSET(CScienceSheet, m_chemicals, 0x12bfc);
VALIDATE_OFFSET(CScienceSheet, m_images, 0x13300);
