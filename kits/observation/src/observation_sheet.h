// ObservationKit.exe's own property sheet (constructor 0x00407ef0): a CBaseSheet holding the Cover, Details and Alarms
// pages and an image list for the tab icons. Shaped like ChroniclesKit's CChroniclesSheet. Members are in
// src/observation_sheet.cpp.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "details_page.h"
#include "alarms_page.h"

// The Observation Kit window.
class CObservationSheet : public CBaseSheet {  // vtable 0x0040c6e0, CRuntimeClass 0x0040c5e8; 0x2410 bytes
public:
    CCoverPage m_cover;          // +0x19c page 1
    CDetailsPage m_details;      // +0x260 page 2
    CAlarmsPage m_alarms;        // +0x175c page 3
    DWORD m_value23f4;           // +0x23f4 purpose unknown: nothing in the reconstructed code reads or writes it
    CImageList m_images;         // +0x23f8 the tab icons
    int m_tabMarginX;            // +0x2400 client width not covered by the tab control (OnInitDialog)
    int m_tabMarginY;            // +0x2404 client height not covered by the tab control
    int m_maxWidth;              // +0x2408 initial window width (-1 until OnInitDialog)
    int m_maxHeight;             // +0x240c initial window height

    CObservationSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00407ef0
    virtual ~CObservationSheet();                            // 0x00407fe0 (scalar deleting destructor 0x00407fc0)

    virtual BOOL OnInitDialog();                    // vtable +0xc8
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc: adds the Details and Alarms pages, builds the tab icons
    virtual void OnMessage7();                      // vtable +0xdc: refreshes the alarms page

    BOOL OnHelpInfo(HELPINFO* pHelpInfo);           // WM_HELP
    void OnContextMenu(CWnd* pWnd, CPoint point);   // WM_CONTEXTMENU
    int OnCreate(LPCREATESTRUCT lpCreateStruct);    // WM_CREATE
    void OnSize(UINT nType, int cx, int cy);        // WM_SIZE
    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU
    void OnOnTop();                                 // command 0x8008
    void OnGetMinMaxInfo(MINMAXINFO* lpMMI);        // WM_GETMINMAXINFO
    void RestoreSize();                             // 0x004085f0: back to the size saved by OnInitDialog

    static const CRuntimeClass classCObservationSheet;  // 0x0040c5e8
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x0040c608
    static const AFX_MSGMAP messageMap;                // 0x0040c600
};
VALIDATE_SIZE(CObservationSheet, 0x2410);
VALIDATE_OFFSET(CObservationSheet, m_cover, 0x19c);
VALIDATE_OFFSET(CObservationSheet, m_details, 0x260);
VALIDATE_OFFSET(CObservationSheet, m_alarms, 0x175c);
VALIDATE_OFFSET(CObservationSheet, m_images, 0x23f8);
VALIDATE_OFFSET(CObservationSheet, m_tabMarginX, 0x2400);
VALIDATE_OFFSET(CObservationSheet, m_maxWidth, 0x2408);
