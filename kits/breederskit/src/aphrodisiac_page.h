// BreedersKit.exe aphrodisiac page: the "Aphrodisiacs" tab (dialog template 0x82). It shows the aphrodisiacs found in
// the aphrodisiac directory (Applet Data\Aphrodisiacs[<language>]\*.cob, a MedicineCabinet) on the shelves of
// AphroShelves.bmp (a CMedicineShelf over the placeholder control 0x3e8); picking one shows its name and description,
// and the "Add" button gives it to the game. HealthKit.exe's CDoctorsPage with other member offsets, another shelf
// layout, two text controls and no WM_CREATE handler.
// Code range 0x00401000..0x004017a0. DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040f538,
// CreateObject 0x00401000, vtable 0x0040f5b8 (CBasePage's 62 slots; overrides GetRuntimeClass +0x00, the destructor
// +0x04, GetMessageMap +0x30, DoDataExchange +0x8c, OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message
// map 0x0040f550 (WM_TIMER, BN_CLICKED of 0x3e9, WM_MEDICINE_SELECTED). 0x434 bytes. Layout from the constructor
// 0x00401080, the destructor 0x00401170 and the member accesses of every member function; members are in
// src/aphrodisiac_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "medicine.h"
#include "medicine_shelf.h"
#include "layout_check.h"

class CBreedersSheet;

class CAphrodisiacPage : public CBasePage {
public:
    CStatic m_selected;               // +0x9c IDC 0x3f4 the selected aphrodisiac's name (inline-constructed: vtable 0x0040f774)
    CStatic m_description;            // +0xdc IDC 0x3f3 its description
    CButton m_addButton;              // +0x11c IDC 0x3e9 "Add": gives it to the game (inline-constructed: vtable 0x0040f6b0)
    CBreedersSheet* m_sheet;          // +0x15c the owning sheet (SetSheet)
    Dib m_shelvesPicture;             // +0x160 AphroShelves.bmp
    CMedicineShelf m_shelf;           // +0x180 shows them
    MedicineCabinet m_cabinet;        // +0x40c the aphrodisiacs

    CAphrodisiacPage();                                    // 0x00401080
    virtual ~CAphrodisiacPage();                           // 0x00401170 (scalar deleting destructor 0x00401150)
    void SetSheet(CBreedersSheet* sheet);                  // 0x00401280
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x00401290
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x004012f0
    virtual BOOL OnSetActive();                            // vtable +0xe0 0x00401530
    virtual BOOL OnKillActive();                           // vtable +0xe4 0x00401540 (also CReproductivePage's: its copy has no row)

    void OnTimer(UINT nIDEvent);                           // WM_TIMER (folded: CLevelBar::OnTimer 0x00407d80)
    void OnAddClicked();                                   // BN_CLICKED 0x3e9 0x00401550
    LRESULT OnMedicineSelected(WPARAM wParam, LPARAM lParam);  // WM_MEDICINE_SELECTED 0x004015c0

    static CObject* __stdcall CreateObject();              // 0x00401000
    static const CRuntimeClass classCAphrodisiacPage;      // 0x0040f538 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00401070

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x004012e0
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x0040f558
    static const AFX_MSGMAP messageMap;                    // 0x0040f550 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CAphrodisiacPage, 0x434);
VALIDATE_OFFSET(CAphrodisiacPage, m_selected, 0x9c);
VALIDATE_OFFSET(CAphrodisiacPage, m_description, 0xdc);
VALIDATE_OFFSET(CAphrodisiacPage, m_addButton, 0x11c);
VALIDATE_OFFSET(CAphrodisiacPage, m_sheet, 0x15c);
VALIDATE_OFFSET(CAphrodisiacPage, m_shelvesPicture, 0x160);
VALIDATE_OFFSET(CAphrodisiacPage, m_shelf, 0x180);
VALIDATE_OFFSET(CAphrodisiacPage, m_cabinet, 0x40c);
