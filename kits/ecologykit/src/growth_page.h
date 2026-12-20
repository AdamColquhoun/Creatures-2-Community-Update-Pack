// EcologyKit.exe "Growth" property page (an unfinished feature that the kit never shows; the name is the dialog
// template's caption): plots the population of up to six plant kinds of the agent schema over time. The group list
// (All / Bad Plants / Good Plants / Flowers / Fruit / Roots / Seeds, item data = the genus, -1 = all) filters the plant
// list; double-clicking a plant plots it in the first free of the graph's six slots (or removes it from its slot); the
// list icon shows the slot. While the page is active a 500 ms timer asks the game for each plant kind's total
// ("dde: putv totl <family> <genus> <species>") and the graph scrolls.
// A CPropertyPage subclass (not a CBasePage: its class record's base getter returns RUNTIME_CLASS(CPropertyPage), as
// CDisastersPage's). CEcologySheet constructs it (member +0x2b50) but never adds it to the sheet, and nothing in
// EcologyKit.exe sets its m_sheet / m_schema, so none of its handlers can run in the shipped kit (its relative is
// ScienceKit.exe's CBiochemPage, whose SetSheet this page lacks).
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040e400 (0x207c bytes, CreateObject 0x004076e0, base
// getter 0x00402020 = CBasePage::_GetBaseClass, folded), vtable 0x0040e498 (62 slots: CPropertyPage's, overriding
// GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30, DoDataExchange +0x8c, OnInitDialog +0xc4,
// OnSetActive +0xe0, OnKillActive +0xe4), message map 0x0040e418 (base getter 0x004055d0 = CDisastersPage::
// _GetBaseMessageMap, folded: &CPropertyPage::messageMap). Layout from the constructor 0x00407750 (member construction
// order and offsets, one unwind state per member: CListBox / CListCtrl / CStatic built inline as CWnd() + their vtable
// copies 0x0040e650 / 0x0040d5e8 / 0x0040e590 (GetRuntimeClass slots CListBox / CListCtrl / CStatic, destroyed by the
// imports ~CListBox / ~CListCtrl / ~CStatic), CGrapher, 21 GraphTraces through the eh vector constructor iterator, a
// CImageList), the destructor 0x00407870, DoDataExchange 0x00407930 (control ids) and the member accesses of every member
// function; members are in src/growth_page.cpp.
#pragma once
#include "mfc_app.h"
#include "grapher.h"
#include "layout_check.h"

class AgentSchema;
class CEcologySheet;

class CGrowthPage : public CPropertyPage {  // vtable 0x0040e498 (62 slots), CRuntimeClass 0x0040e400; 0x207c bytes
public:
    enum { kTraceCount = 21, kGraphSlots = CGrapher::kTraceSlots, kNoPlant = -1, kAllGenera = -1 };

    CListBox m_groupList;              // +0x90   IDC 0x3fd the plant groups (item data = genus, -1 = all)
    CListCtrl m_plantList;             // +0xd0   IDC 0x3ea the group's plants (icon = graph slot + 1, lParam = SchemaEntry*)
    CStatic m_graphFrame;              // +0x110  IDC 0x3f1 frame the graph is created in (its parent)
    CEcologySheet* m_sheet;            // +0x150  NULL from the constructor; nothing sets it (Sample sends through it)
    CGrapher m_graph;                  // +0x154  the graph control
    GraphTrace m_traces[kTraceCount];  // +0x9fc  one history per schema entry, in schema order (named by NameTraces)
    int m_plotted[kGraphSlots];        // +0x204c schema index plotted in each graph slot, -1 = empty
    UINT m_timerId;                    // +0x2064 SetTimer result, 0 = no timer (EnableTimer)
    int m_sampleCount;                 // +0x2068 samples taken since OnInitDialog
    AgentSchema* m_schema;             // +0x206c NULL from the constructor; nothing sets it
    CImageList m_images;               // +0x2070 list icons (bitmap 0x86, 16 wide)
    int m_genusFilter;                 // +0x2078 genus shown in the plant list, -1 = every genus

    virtual ~CGrowthPage();                            // 0x00407870 (scalar deleting destructor 0x00407840)
    CGrowthPage();                                     // 0x00407750
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x8c 0x00407930
    virtual BOOL OnInitDialog();                       // vtable +0xc4 0x00407990
    virtual BOOL OnSetActive();                        // vtable +0xe0 0x00408230
    virtual BOOL OnKillActive();                       // vtable +0xe4 0x00408250

    void FillPlantList();                 // 0x00407ae0 the plants of the selected group
    int FindPlant(const CString& name);   // 0x00407c00 schema index of the first entry with the name, -1 if none
    void NameTraces();                    // 0x00407c80 trace names from the schema
    void Sample();                        // 0x00407d00 one sample of every schema entry
    void ShowTraces();                    // 0x00407e10 the plotted traces into the graph slots
    void ClearPlotted();                  // 0x00407e60
    void UpdatePlantMarks();              // 0x00407fd0 list icons from m_plotted
    void FillGroupList();                 // 0x004080b0
    void ReadGroupFilter();               // 0x004081d0 m_genusFilter from the group list's selection
    void EnableTimer(bool enable);        // 0x00408270

    void OnTimer(UINT nIDEvent);                                // WM_TIMER 0x00407a70
    void OnDblclkPlantList(NMHDR* pNMHDR, LRESULT* pResult);    // NM_DBLCLK 0x3ea 0x00407e80
    void OnSelchangeGroupList();                                // LBN_SELCHANGE 0x3fd 0x00407fc0 (tail jump to FillPlantList)
    void OnDestroy();                                           // WM_DESTROY 0x00408210

    static CObject* __stdcall CreateObject();         // 0x004076e0
    static const CRuntimeClass classCGrowthPage;      // 0x0040e400
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x00407740

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00407980
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040e420
    static const AFX_MSGMAP messageMap;               // 0x0040e418
};
VALIDATE_SIZE(CGrowthPage, 0x207c);
VALIDATE_OFFSET(CGrowthPage, m_groupList, 0x90);
VALIDATE_OFFSET(CGrowthPage, m_plantList, 0xd0);
VALIDATE_OFFSET(CGrowthPage, m_graphFrame, 0x110);
VALIDATE_OFFSET(CGrowthPage, m_sheet, 0x150);
VALIDATE_OFFSET(CGrowthPage, m_graph, 0x154);
VALIDATE_OFFSET(CGrowthPage, m_traces, 0x9fc);
VALIDATE_OFFSET(CGrowthPage, m_plotted, 0x204c);
VALIDATE_OFFSET(CGrowthPage, m_timerId, 0x2064);
VALIDATE_OFFSET(CGrowthPage, m_sampleCount, 0x2068);
VALIDATE_OFFSET(CGrowthPage, m_schema, 0x206c);
VALIDATE_OFFSET(CGrowthPage, m_images, 0x2070);
VALIDATE_OFFSET(CGrowthPage, m_genusFilter, 0x2078);
