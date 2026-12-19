// HealthKit.exe doctor's page (code range 0x00407a30..0x004080f0): the "Doctor" tab. It shows the medicines of the
// medicine directory (Applet Data\medicine[<language>]\*.cob, a MedicineCabinet) on the shelves of Shelves.bmp (a
// CMedicineShelf over the placeholder control 0x3eb); picking one shows its name and description and enables the
// button that gives it to the creature. Related: src/medicine.h, src/medicine_shelf.h.
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00411008, CreateObject 0x00407a30, vtable
// 0x00411088 (CBasePage's 62 slots; overrides GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30,
// DoDataExchange +0x8c, OnInitDialog +0xc4), message map 0x00411020 (WM_CREATE, BN_CLICKED of 0x3f9,
// WM_MEDICINE_SELECTED). 0x3f4 bytes. Layout from the constructor 0x00407aa0, the destructor 0x00407c00 and the member
// accesses of every member function; members are in src/doctors_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "medicine.h"
#include "medicine_shelf.h"
#include "layout_check.h"

class CHealthSheet;

class CDoctorsPage : public CBasePage {
public:
    CButton m_useButton;              // +0x9c IDC 0x3f9 "give the medicine" (inline-constructed: vtable 0x00410888)
    CStatic m_description;            // +0xdc IDC 0x401 the selected medicine's name and description (vtable 0x00411180)
    CHealthSheet* m_sheet;            // +0x11c the owning sheet (SetSheet)
    Dib m_shelvesPicture;             // +0x120 Shelves.bmp
    MedicineCabinet m_cabinet;        // +0x140 the medicines
    CMedicineShelf m_shelf;           // +0x168 shows them

    CDoctorsPage();                                        // 0x00407aa0
    virtual ~CDoctorsPage();                               // 0x00407c00 (scalar deleting destructor 0x00407be0)
    void SetSheet(CHealthSheet* sheet);                    // 0x00407cf0
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x00407d00
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x00407d60

    int OnCreate(LPCREATESTRUCT lpCreateStruct);           // WM_CREATE 0x00407d50 (also CBrainMonitorPage's / CLevelBar's)
    void OnUseClicked();                                   // BN_CLICKED 0x3f9 0x00407fb0
    LRESULT OnMedicineSelected(WPARAM wParam, LPARAM lParam);  // WM_MEDICINE_SELECTED 0x00408020

    static CObject* __stdcall CreateObject();              // 0x00407a30
    static const CRuntimeClass classCDoctorsPage;          // 0x00411008 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00407a90

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x00407d40
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x00411028
    static const AFX_MSGMAP messageMap;                    // 0x00411020 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CDoctorsPage, 0x3f4);
VALIDATE_OFFSET(CDoctorsPage, m_useButton, 0x9c);
VALIDATE_OFFSET(CDoctorsPage, m_description, 0xdc);
VALIDATE_OFFSET(CDoctorsPage, m_sheet, 0x11c);
VALIDATE_OFFSET(CDoctorsPage, m_shelvesPicture, 0x120);
VALIDATE_OFFSET(CDoctorsPage, m_cabinet, 0x140);
VALIDATE_OFFSET(CDoctorsPage, m_shelf, 0x168);
