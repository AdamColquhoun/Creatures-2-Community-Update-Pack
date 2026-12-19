// HealthKit.exe's main window: a CBaseSheet holding the cover page, the four health pages (CNewFitnessPage,
// CBrainMonitorPage, CDrivesPage, CDoctorsPage, in tab order) and the tab icons. Members are in src/health_sheet.cpp;
// IMPLEMENT_DYNAMIC (CRuntimeClass 0x004117b8, no CreateObject) and DECLARE_MESSAGE_MAP (map 0x004117d0) are written out.
// Layout from the constructor 0x00409990 (member construction order and offsets), the destructor 0x00409a90, the size in
// the class record (0xee8, = InitInstance's `new`) and the member offsets OnGameConnected 0x00409c40 uses. Unlike
// ScienceKit.exe's sheet there is no shared table: the pages only get the sheet.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "doctors_page.h"
#include "drives_page.h"
#include "new_fitness_page.h"
#include "brain_monitor_page.h"
#include "layout_check.h"

class CHealthSheet : public CBaseSheet {  // vtable 0x00411838, CRuntimeClass 0x004117b8; 0xee8 bytes
public:
    CCoverPage m_cover;                // +0x19c page "HealthCover.bmp" (added by the constructor)
    CDoctorsPage m_doctors;            // +0x260 the other four pages are added once the game is connected
    CDrivesPage m_drives;              // +0x654
    CNewFitnessPage m_newFitness;      // +0xa84
    CBrainMonitorPage m_brainMonitor;  // +0xd74
    CImageList m_images;               // +0xee0 the tab icons (bitmap 0x8b)

    CHealthSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00409990
    virtual ~CHealthSheet();                            // 0x00409a90 (scalar deleting destructor 0x00409a70)

    virtual BOOL OnInitDialog();                    // vtable +0xc8: the applet menu
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc: adds the pages and the tab icons
    virtual void OnMessage6();                      // vtable +0xd8: the pages follow the selected creature
    virtual void OnMessage8();                      // vtable +0xe4

    void OnOnTop();                                 // command 0x8008 (applet menu "Keep on top")
    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU

    static const CRuntimeClass classCHealthSheet;      // 0x004117b8
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 (0x00409980)

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 (0x00409b40)
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x004117d8
    static const AFX_MSGMAP messageMap;                // 0x004117d0
};
VALIDATE_SIZE(CHealthSheet, 0xee8);
VALIDATE_OFFSET(CHealthSheet, m_cover, 0x19c);
VALIDATE_OFFSET(CHealthSheet, m_doctors, 0x260);
VALIDATE_OFFSET(CHealthSheet, m_drives, 0x654);
VALIDATE_OFFSET(CHealthSheet, m_newFitness, 0xa84);
VALIDATE_OFFSET(CHealthSheet, m_brainMonitor, 0xd74);
VALIDATE_OFFSET(CHealthSheet, m_images, 0xee0);
