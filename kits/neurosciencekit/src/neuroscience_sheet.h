// NeuroscienceKit.exe main property sheet (CBaseSheet subclass): the cover, Activity, Layout and Decisions pages and the
// tab icons. The four pages are embedded so their offsets and the InitInstance allocation size (0x95c4) match the
// original 32-bit executable. Members are in src/neuroscience_sheet.cpp.
#pragma once
#include "base_sheet.h"
#include "brain_activity_page.h"
#include "brain_layout_page.h"
#include "cover_page.h"
#include "decision_lobe_page.h"
#include "layout_check.h"

class CNeuroScienceSheet : public CBaseSheet {  // record 0x40d8e8; size 0x95c4
public:
    CCoverPage m_cover;                    // +0x19c, dialog 0x84
    CBrainActivityPage m_activity;          // +0x260
    CBrainLayoutPage m_layout;              // +0x668c
    CDecisionLobePage m_decisions;          // +0x8e5c
    CImageList m_images;                    // +0x95b4, resource 0xab
    int m_pageOffsetX;                      // +0x95bc, tab display area offset
    int m_pageOffsetY;                      // +0x95c0, tab display area offset

    CNeuroScienceSheet(LPCSTR caption, CWnd* parentWnd);  // 0x004092e0
    virtual ~CNeuroScienceSheet();                         // 0x004093d0
    virtual BOOL OnGameConnected(GameLink* game);          // 0x00409490
    virtual BOOL OnInitDialog();                           // 0x004096d0
    virtual void OnMessage6();                             // 0x00409670
    virtual void OnMessage8();                             // 0x00409690
    int OnCreate(LPCREATESTRUCT createStruct);             // 0x004096b0
    void OnInitMenu(CMenu* menu);                          // 0x00409950
    void OnSize(UINT type, int cx, int cy);                // 0x00409820
    void OnOnTopButton();                                  // 0x00409980

    static const CRuntimeClass classCNeuroScienceSheet;    // 0x0040d8e8
    virtual CRuntimeClass* GetRuntimeClass() const;        // 0x004092d0
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap(); // 0x00409470
    virtual const AFX_MSGMAP* GetMessageMap() const;       // 0x00409480
    static const AFX_MSGMAP_ENTRY _messageEntries[];
    static const AFX_MSGMAP messageMap;                    // 0x0040d900
};

VALIDATE_SIZE(CNeuroScienceSheet, 0x95c4);
VALIDATE_OFFSET(CNeuroScienceSheet, m_cover, 0x19c);
VALIDATE_OFFSET(CNeuroScienceSheet, m_activity, 0x260);
VALIDATE_OFFSET(CNeuroScienceSheet, m_layout, 0x668c);
VALIDATE_OFFSET(CNeuroScienceSheet, m_decisions, 0x8e5c);
VALIDATE_OFFSET(CNeuroScienceSheet, m_images, 0x95b4);
VALIDATE_OFFSET(CNeuroScienceSheet, m_pageOffsetX, 0x95bc);
VALIDATE_OFFSET(CNeuroScienceSheet, m_pageOffsetY, 0x95c0);
