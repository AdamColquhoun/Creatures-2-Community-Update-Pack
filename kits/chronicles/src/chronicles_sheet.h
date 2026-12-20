// ChroniclesKit.exe's own window (the Albian Chronicles kit, a record of the creatures that have lived in
// the world): a CBaseSheet holding the Cover, Statistics and Historical pages, an image list for the tab
// icons (bitmap 0x83) and the optional applet menu (resource 0x87) with the "keep on top" item.
// Members are in src/chronicles_sheet.cpp; the DECLARE_DYNAMIC and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "historical_page.h"
#include "statistics_page.h"

class CChroniclesSheet : public CBaseSheet {  // vtable 0x0040bc30, CRuntimeClass 0x0040bbb0; 0x968 bytes
public:
    CImageList m_images;         // +0x19c the tab icons (16x16, bitmap 0x83)
    CCoverPage m_cover;          // +0x1a4 page 1 (dialog 0x81, ChroniclesCover.bmp)
    CStatisticsPage m_stats;     // +0x268 page 2
    CHistoricalPage m_history;   // +0x868 page 3

    CChroniclesSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00405420
    virtual ~CChroniclesSheet();                            // 0x00405500 (scalar deleting destructor 0x004054e0)

    virtual BOOL OnInitDialog();                    // vtable +0xc8
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc: adds the pages, builds the tab icons
    virtual void SetPaused(BOOL paused);            // vtable +0xd4
    virtual void OnMessage6();                      // vtable +0xd8
    virtual void OnMessage8();                      // vtable +0xe4

    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU
    void OnOnTop();                                 // command 0x8008

    static const CRuntimeClass classCChroniclesSheet;  // 0x0040bbb0 (its _GetBaseClass is CBaseSheet::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x0040bbd0
    static const AFX_MSGMAP messageMap;                // 0x0040bbc8 (its _GetBaseMessageMap is CBaseSheet::GetMessageMap, folded)
};
VALIDATE_SIZE(CChroniclesSheet, 0x968);
VALIDATE_OFFSET(CChroniclesSheet, m_images, 0x19c);
VALIDATE_OFFSET(CChroniclesSheet, m_cover, 0x1a4);
VALIDATE_OFFSET(CChroniclesSheet, m_stats, 0x268);
VALIDATE_OFFSET(CChroniclesSheet, m_history, 0x868);
