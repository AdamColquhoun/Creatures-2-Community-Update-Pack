// InjectorKit.exe main window, the Injector Kit's property sheet (code range 0x00408760..0x00409110). The player uses it
// to put agents (COB files) into the running game or remove them. Built on the shared base, it is
// a CBaseSheet holding the cover page, the "Agents" page, the "Analysis" page, the tab icons and the medicine
// cabinet (every agent of the COB files in the game's Objects directory). COB files dropped on the window are moved into
// that directory and added to the cabinet.
// DECLARE_DYNAMIC and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040d2a0 ("CInjectorSheet", 0xd74 bytes, no
// CreateObject, base getter 0x004026a0 = CBaseSheet::GetRuntimeClass), vtable 0x0040d338 (CBaseSheet's 60 slots, overriding
// GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30, OnInitDialog +0xc8, OnGameConnected +0xcc), message map
// 0x0040d2b8 (base getter 0x00402950 = CBaseSheet::GetMessageMap; WM_INITMENU, command 0x8008, command 0x8009 ->
// CBaseSheet::OnHideButton, WM_DROPFILES).
// Layout from the constructor 0x00408770 (member construction order and offsets: CBaseSheet(caption, parent,
// "InjectorKit", "1.0"), CCoverPage 0x004070b0 +0x19c, CInjectorPage 0x00407a80 +0x260, CAnalysisPage 0x00401080 +0x504,
// CImageList #384 +0xd40, CString #540 +0xd48, MedicineCabinet 0x004050d0 +0xd4c), the destructor 0x00408900 (the reverse
// order; MedicineCabinet's inline destructor expanded in place), the class record's size (0xd74 = InitInstance's `new`) and
// the member accesses of every member function (and of the pages: m_cabinet +0xd4c, m_background +0x17c).
// Members are in src/injector_sheet.cpp.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "injector_page.h"
#include "analysis_page.h"
#include "medicine.h"
#include "layout_check.h"

class CInjectorSheet : public CBaseSheet {  // vtable 0x0040d338 (60 slots), CRuntimeClass 0x0040d2a0; 0xd74 bytes
public:
    CCoverPage m_cover;              // +0x19c page "Injector.bmp" (added by the constructor)
    CInjectorPage m_injector;        // +0x260 "Agents" (added once the game is connected)
    CAnalysisPage m_analysis;        // +0x504 "Analysis" (added once the game is connected)
    CImageList m_images;             // +0xd40 the tab icons (bitmap 0x83, green background)
    // ORIGINAL QUIRK: a member that is constructed and destroyed but never used
    CString m_unused;                // +0xd48 constructed and destroyed, never used
    MedicineCabinet m_cabinet;       // +0xd4c every agent of the COB files in the Objects directory

    CInjectorSheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00408770
    virtual ~CInjectorSheet();                            // 0x00408900 (scalar deleting destructor 0x004088e0)

    virtual BOOL OnInitDialog();                    // vtable +0xc8 0x00408a20: the applet menu
    virtual BOOL OnGameConnected(GameLink* game);   // vtable +0xcc 0x00408b10: pages, tab icons, the cabinet, drag and drop
    void LoadAgents(LPCSTR directory);              // 0x00408d00 refills the cabinet from the directory's COB files
    void OnInitMenu(CMenu* pMenu);                  // WM_INITMENU 0x00408d70
    void OnOnTop();                                 // command 0x8008 (applet menu "Keep on top") 0x00408da0
    void OnDropFiles(HDROP hDropInfo);              // WM_DROPFILES 0x00408dc0
    BOOL IsCobFile(LPCSTR path);                    // 0x00408fd0 the name ends in ".cob" (case sensitive)

    static const CRuntimeClass classCInjectorSheet;    // 0x0040d2a0 (its _GetBaseClass is CBaseSheet::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 0x00408760

    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 0x00408a10
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x0040d2c0
    static const AFX_MSGMAP messageMap;                // 0x0040d2b8 (its _GetBaseMessageMap is CBaseSheet::GetMessageMap, folded)
};
VALIDATE_SIZE(CInjectorSheet, 0xd74);
VALIDATE_OFFSET(CInjectorSheet, m_cover, 0x19c);
VALIDATE_OFFSET(CInjectorSheet, m_injector, 0x260);
VALIDATE_OFFSET(CInjectorSheet, m_analysis, 0x504);
VALIDATE_OFFSET(CInjectorSheet, m_images, 0xd40);
VALIDATE_OFFSET(CInjectorSheet, m_unused, 0xd48);
VALIDATE_OFFSET(CInjectorSheet, m_cabinet, 0xd4c);
