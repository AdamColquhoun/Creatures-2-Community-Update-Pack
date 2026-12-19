// InjectorKit.exe "Analysis" property page (its object file is the program's first, 0x00401000..0x00402380): lets the
// player check what an agent will do before injecting it.
// The page lists the agents of the sheet's medicine cabinet (every "agnt" block of the COB files in the Objects directory)
// and, for the selected one, shows a tree of what its CAOS scripts do: the file it came from, whether it has
// installation / removal scripts and how many event scripts, the chemicals the scripts inject ("chem" and "stim"
// commands), and warnings ("kill" inside an "enum" over a whole family / genus, "fire" of creature neurons).
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040c520 (0x83c bytes, CreateObject 0x00401000,
// base getter 0x00401060), vtable 0x0040c570 (CBasePage's 62 slots, overriding GetRuntimeClass +0x00, the destructor
// +0x04, GetMessageMap +0x30, DoDataExchange +0x8c, OnInitDialog +0xc4), message map 0x0040c538 (base getter
// 0x004013b0; one entry: LBN_SELCHANGE of 0x3e8). Dialog 0x84 "Analysis": list box 0x3e8 ("Agent list"; LBS_NOTIFY |
// LBS_SORT | LBS_NOINTEGRALHEIGHT | WS_VSCROLL: the agents are sorted by name), group box "Results of Analysis", tree view 0x3fa (TVS_HASBUTTONS | TVS_LINESATROOT).
// Layout from the constructor 0x00401080 (member construction order and offsets: CBasePage(0x84, 0), a CTreeCtrl and a
// CListBox built inline as CWnd() + their vtable copies (0x0040c740: GetRuntimeClass slot CTreeCtrl::GetRuntimeClass,
// destroyed by ~CTreeCtrl #810; 0x0040c668: CListBox::GetRuntimeClass, ~CListBox #692), the CChemicalTable built inline
// (two eh vector constructor iterator calls: CString[256], then 32 CChemicalGroup records of 0x18 bytes (0x00401170), and
// m_groupCount = 0), a CImageList), the destructor 0x004012a0, DoDataExchange 0x00401370 (control ids), SetSheet
// 0x00401360 and the member accesses of every member function; members are in src/analysis_page.cpp.
#pragma once
#include "base_page.h"
#include "chemical_table.h"
#include "layout_check.h"

class CInjectorSheet;
class Medicine;

class CAnalysisPage : public CBasePage {  // vtable 0x0040c570 (62 slots), CRuntimeClass 0x0040c520; 0x83c bytes
public:
    enum { kChemicalCount = 256 };   // chemical numbers 1..255 are recorded (0 is not a chemical)

    CTreeCtrl m_results;             // +0x9c  IDC 0x3fa the analysis tree
    CListBox m_agents;               // +0xdc  IDC 0x3e8 the cabinet's agents (item data = index in m_medicines)
    CInjectorSheet* m_sheet;         // +0x11c the owning sheet (SetSheet; NULL from the constructor)
    CChemicalTable m_chemicals;      // +0x120 chemical names (Load in OnInitDialog; the groups are never read here)
    CImageList m_images;             // +0x824 the tree's icons (bitmap 0x85: 0 file, 1 warning, 2 chemical, 3 script)
    HTREEITEM m_general;             // +0x82c "General Information:" (Analyse; uninitialised before the first one)
    HTREEITEM m_scripts;             // +0x830 "Scripts:"
    HTREEITEM m_chemicalsItem;       // +0x834 "Chemicals Affected:"
    HTREEITEM m_warnings;            // +0x838 "Warnings:"

    CAnalysisPage();                                       // 0x00401080
    virtual ~CAnalysisPage();                              // 0x004012a0 (scalar deleting destructor 0x00401210)
    void SetSheet(CInjectorSheet* sheet);                  // 0x00401360
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x00401370
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x004013d0

    void FillAgentList();                                  // 0x00401570 the cabinet's agent names into m_agents
    void OnSelchangeAgentList();                           // LBN_SELCHANGE 0x3e8 0x004015f0
    void Analyse(Medicine* medicine);                      // 0x00401650 rebuilds the tree (NULL: just clears it)
    void FindChemicals(LPCSTR script, int* chemicals);     // 0x00401d00 marks chemicals[n] = 1 for "chem" / "stim"
    void FindWarnings(LPCSTR script);                      // 0x00401f30 adds the "kill" / "fire" warnings
    LPSTR NextToken(LPCSTR* cursor);                       // 0x00402140 the next word (static buffer), advances *cursor

    static CObject* __stdcall CreateObject();              // 0x00401000
    static CRuntimeClass* __stdcall _GetBaseClass();       // 0x00401060 (CBasePage::GetRuntimeClass is folded into it)
    static const CRuntimeClass classCAnalysisPage;         // 0x0040c520
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00401070

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x004013b0 (CBasePage::GetMessageMap is folded into it)
    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x004013c0
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x0040c540
    static const AFX_MSGMAP messageMap;                    // 0x0040c538
};
VALIDATE_SIZE(CAnalysisPage, 0x83c);
VALIDATE_OFFSET(CAnalysisPage, m_results, 0x9c);
VALIDATE_OFFSET(CAnalysisPage, m_agents, 0xdc);
VALIDATE_OFFSET(CAnalysisPage, m_sheet, 0x11c);
VALIDATE_OFFSET(CAnalysisPage, m_chemicals, 0x120);
VALIDATE_OFFSET(CAnalysisPage, m_images, 0x824);
VALIDATE_OFFSET(CAnalysisPage, m_general, 0x82c);
VALIDATE_OFFSET(CAnalysisPage, m_scripts, 0x830);
VALIDATE_OFFSET(CAnalysisPage, m_chemicalsItem, 0x834);
VALIDATE_OFFSET(CAnalysisPage, m_warnings, 0x838);
