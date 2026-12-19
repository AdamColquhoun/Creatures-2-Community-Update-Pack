// ScienceKit.exe biochemistry page: plots the chosen creature's chemical levels over time.
// The left list shows the chemicals of the group picked in the group list (CChemicalTable groups); double-clicking one
// plots it in the first free of the graph's 6 slots (or removes it); the list icon shows the slot. A timer asks the game
// for all 256 levels ("dde: getb bioc") every SamplePeriod ms and the graph scrolls. The plotted set can be saved as a
// named "theme" (CThemeList, registry "Themes"); theme 0 remembers the last plot.
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00415b10 (0x11b00 bytes, CreateObject 0x00403f40,
// base CBasePage through the folded 0x00401080), vtable 0x00415c98, message map 0x00415b28 (base CBasePage::messageMap
// through the folded 0x00401170). Layout from the constructor 0x00403fb0 (member construction order and offsets), the
// destructor 0x00404180 and the member accesses of every member function; members are in src/biochem_page.cpp.
#pragma once
#include "base_page.h"
#include "game_link.h"
#include "grapher.h"
#include "theme_list.h"
#include "layout_check.h"

class CScienceSheet;
class CChemicalTable;
class CPopGraph;

class CBiochemPage : public CBasePage {  // vtable 0x00415c98, CRuntimeClass 0x00415b10; 0x11b00 bytes
public:
    CStatic m_graphFrame;           // +0x9c    IDC 0x403 frame the graph is created in (its parent)
    CButton m_deleteThemeButton;    // +0xdc    IDC 0x3ea "Delete theme" (disabled for theme 0)
    CComboBox m_themeCombo;         // +0x11c   IDC 0x3ff the themes
    CListBox m_groupList;           // +0x15c   IDC 0x3fd the chemical groups
    CListCtrl m_chemicalList;       // +0x19c   IDC 0x3fe the group's chemicals (icon = graph slot + 1, lParam = chemical)
    CScienceSheet* m_sheet;         // +0x1dc   the owning sheet (SetSheet)
    BOOL m_hasCreature;             // +0x1e0   sampling runs only with a creature (OnCreatureChanged)
    CGrapher m_graph;               // +0x1e4   the graph control (id 0x1de4)
    CPopGraph* m_popGraph;          // +0xa8c   NULL; nothing in ScienceKit.exe sets it (OnPopGraphClosed clears it)
    int m_samplePeriod;             // +0xa90   ms between samples (registry "SamplePeriod", default 1000, at least 200)
    UINT m_timerId;                 // +0xa94   SetTimer result, 0 = no timer
    int m_sampleCount;              // +0xa98   samples taken since the creature changed
    int m_scale;                    // +0xa9c   graph y range: 50 or 256 (OnScaleButton)
    GraphTrace m_traces[256];       // +0xaa0   one history per chemical (named by OnInitDialog)
    GameLink* m_game;               // +0x11aa0 &m_sheet->m_game
    CChemicalTable* m_chemicals;    // +0x11aa4 the sheet's chemical table
    CThemeList m_themes;            // +0x11aa8
    CImageList m_images;            // +0x11ad0 list icons (bitmap 0x86, 16 wide)
    BOOL m_dragging;                // +0x11ad8 FALSE; nothing sets it (OnBegindragChemicalList only clears *pResult)
    CImageList* m_dragImage;        // +0x11adc NULL; see m_dragging
    int m_unused11ae0;              // +0x11ae0 never read or written
    int m_currentTheme;             // +0x11ae4 selected theme, -1 before the first SelectTheme
    int m_plotted[6];               // +0x11ae8 chemical in each graph slot, -1 = empty

    CBiochemPage();                 // 0x00403fb0
    virtual ~CBiochemPage();        // 0x00404180 (scalar deleting destructor 0x00404100)
    void SetSheet(CScienceSheet* sheet, CChemicalTable* chemicals);  // 0x00404280
    void OnCreatureChanged(BOOL hasCreature);                        // 0x00405060 (CScienceSheet game messages 6 / 8)
    void OnPopGraphClosed();        // 0x00404820 (CPopGraph::OnDestroy 0x0040db20 through its owner pointer)

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x004042b0
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x00404330

    void PlotChemical(int slot, int chemical);        // 0x004049c0 (chemical -1 = clear the slot)
    int UpdateChemicalMarks();                        // 0x00404a10 list icons from m_plotted; first marked item or -1
    void SampleChemicals();                           // 0x00404af0
    void ShowGroup(int group);                        // 0x00404c30
    void FillThemeCombo();                            // 0x00404dc0
    void SelectTheme(int theme);                      // 0x00404e60

    void OnTimer(UINT nIDEvent);                                     // WM_TIMER 0x004045b0
    void OnSaveTheme();                                              // BN_CLICKED 0x3f7 0x00404670
    void OnLButtonUp(UINT nFlags, CPoint point);                     // WM_LBUTTONUP 0x00404830
    void OnMouseMove(UINT nFlags, CPoint point);                     // WM_MOUSEMOVE 0x004048b0
    void OnBegindragChemicalList(NMHDR* pNMHDR, LRESULT* pResult);   // LVN_BEGINDRAG 0x3fe (folded into 0x00407c30)
    void OnDblclkChemicalList(NMHDR* pNMHDR, LRESULT* pResult);      // NM_DBLCLK 0x3fe 0x004048e0
    void OnSelchangeGroupList();                                     // LBN_SELCHANGE 0x3fd 0x00404c00
    void OnSelchangeThemeCombo();                                    // CBN_SELCHANGE 0x3ff 0x00404e30
    void OnDeleteTheme();                                            // BN_CLICKED 0x3ea 0x00404f10
    void OnDestroy();                                                // WM_DESTROY 0x00404fb0
    void OnScaleButton();                                            // BN_CLICKED 0x401 0x00404f70
    void OnClearButton();                                            // BN_CLICKED 0x402 0x00405030
    void OnContextMenu(CWnd* pWnd, CPoint point);                    // WM_CONTEXTMENU 0x00405050 (empty)

    static CObject* __stdcall CreateObject();         // 0x00403f40
    static const CRuntimeClass classCBiochemPage;     // 0x00415b10
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x00403fa0

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00404320
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00415b30
    static const AFX_MSGMAP messageMap;               // 0x00415b28
};
VALIDATE_SIZE(CBiochemPage, 0x11b00);
VALIDATE_OFFSET(CBiochemPage, m_graphFrame, 0x9c);
VALIDATE_OFFSET(CBiochemPage, m_deleteThemeButton, 0xdc);
VALIDATE_OFFSET(CBiochemPage, m_themeCombo, 0x11c);
VALIDATE_OFFSET(CBiochemPage, m_groupList, 0x15c);
VALIDATE_OFFSET(CBiochemPage, m_chemicalList, 0x19c);
VALIDATE_OFFSET(CBiochemPage, m_sheet, 0x1dc);
VALIDATE_OFFSET(CBiochemPage, m_hasCreature, 0x1e0);
VALIDATE_OFFSET(CBiochemPage, m_graph, 0x1e4);
VALIDATE_OFFSET(CBiochemPage, m_popGraph, 0xa8c);
VALIDATE_OFFSET(CBiochemPage, m_samplePeriod, 0xa90);
VALIDATE_OFFSET(CBiochemPage, m_timerId, 0xa94);
VALIDATE_OFFSET(CBiochemPage, m_sampleCount, 0xa98);
VALIDATE_OFFSET(CBiochemPage, m_scale, 0xa9c);
VALIDATE_OFFSET(CBiochemPage, m_traces, 0xaa0);
VALIDATE_OFFSET(CBiochemPage, m_game, 0x11aa0);
VALIDATE_OFFSET(CBiochemPage, m_chemicals, 0x11aa4);
VALIDATE_OFFSET(CBiochemPage, m_themes, 0x11aa8);
VALIDATE_OFFSET(CBiochemPage, m_images, 0x11ad0);
VALIDATE_OFFSET(CBiochemPage, m_dragging, 0x11ad8);
VALIDATE_OFFSET(CBiochemPage, m_dragImage, 0x11adc);
VALIDATE_OFFSET(CBiochemPage, m_unused11ae0, 0x11ae0);
VALIDATE_OFFSET(CBiochemPage, m_currentTheme, 0x11ae4);
VALIDATE_OFFSET(CBiochemPage, m_plotted, 0x11ae8);
