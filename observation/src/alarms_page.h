// ObservationKit.exe Alarms page: page 3 of the sheet. The user sets alarms ("chemical C of creature X,
// or of any creature, greater / less than T"); every 5 seconds the page asks the game which enabled alarms hold and shows
// them in a pop-up. Alarms are kept in the registry ("Alarms" under the kit's key). Definitions are in
// src/alarms_page.cpp; the DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "base_page.h"
#include "alarm.h"
#include "alarm_dialog.h"
#include "chemical_table.h"

// One creature in the world, as last read from the game.
struct CCreatureEntry {  // 8 bytes (ctor 0x00401600, compiler-generated)
    CString m_name;      // +0x00
    DWORD m_moniker;     // +0x04
};

// The page where the player sets chemical alarms.
class CAlarmsPage : public CBasePage {  // vtable 0x0040b678, CRuntimeClass 0x0040b550, 0xc98 bytes
public:
    CButton m_deleteButton;          // +0x09c control 0x3f1
    CButton m_addButton;             // +0x0dc control 0x3f0
    CEdit m_thresholdEdit;           // +0x11c control 0x3ee
    CComboBox m_creatureCombo;       // +0x15c control 0x3ec (item data = moniker, 0 = any creature)
    CComboBox m_operatorCombo;       // +0x19c control 0x3ed (0 "gt", 1 "lt")
    CComboBox m_chemicalCombo;       // +0x1dc control 0x3eb (item data = chemical number)
    CCheckListBox m_alarmList;       // +0x21c control 0x3ef (item data = POSITION in m_alarms)
    DWORD m_value25c;                // +0x25c purpose unknown: set to 0 by the constructor, otherwise unused
    DWORD m_value260;                // +0x260 purpose unknown: set to 0 by the constructor, otherwise unused
    CBaseSheet* m_sheet;             // +0x264
    CChemicalTable m_chemicals;      // +0x268
    DWORD m_value968;                // +0x968 purpose unknown: set to 0 by the constructor, otherwise unused
    CList<CAlarm*, CAlarm*> m_alarms;  // +0x96c (vtable 0x0040b770)
    POSITION m_current;              // +0x988 the alarm shown in the controls, NULL = none
    UINT_PTR m_timer;                // +0x98c the 5-second check timer, 0 = stopped
    CAlarmDialog m_dialog;           // +0x990 the pop-up
    CCreatureEntry m_creatures[64];  // +0xa94 the creatures in the world (name, moniker)
    int m_creatureCount;             // +0xc94

    CAlarmsPage();                   // 0x004012a0
    virtual ~CAlarmsPage();          // 0x00401620
    void SetSheet(CBaseSheet* sheet);  // 0x00401830
    void Refresh();                  // 0x00402c90

    virtual void DoDataExchange(CDataExchange* pDX);  // 0x00401840 (vtable +0x8c)
    virtual BOOL OnInitDialog();                      // 0x00401900 (vtable +0xc4)
    virtual BOOL OnSetActive();                       // 0x00401be0 (vtable +0xe0)
    virtual BOOL OnKillActive();                      // 0x00401bf0 (vtable +0xe4)

    void StartTimer(BOOL start);           // 0x00401aa0
    void ShowAlarm(POSITION pos);          // 0x00401c00
    void FillList();                       // 0x00401eb0
    CString Describe(const CAlarm* alarm); // 0x00401fd0
    void ApplyEdits();                     // 0x004022c0
    void ReadCreatures();                  // 0x004028b0
    long FindCreature(LPCSTR name);        // 0x00402980
    void FillCreatureCombo();              // 0x00402a00
    void CheckAlarms();                    // 0x00402b30
    void LoadAlarms();                     // 0x00402d10
    void SaveAlarms();                     // 0x00403000
    void PurgeGoneCreatures();             // 0x00403110

    void OnTimer(UINT nIDEvent);           // WM_TIMER 0x00401b20
    void OnSelchangeList();                // 0x3ef LBN_SELCHANGE 0x00402230
    void OnSelchangeChemical();            // 0x3eb / 0x3ed CBN_SELCHANGE 0x00402440
    void OnChangeThreshold();              // 0x3ee EN_CHANGE 0x00402450
    void OnSelchangeCreature();            // 0x3ec CBN_SELCHANGE 0x004024e0
    void OnAdd();                          // 0x3f0 BN_CLICKED 0x00402570
    void OnDelete();                       // 0x3f1 BN_CLICKED 0x00402780
    void OnEditchangeCreature();           // 0x3ec CBN_EDITCHANGE 0x004029e0
    void OnDropdownCreature();             // 0x3ec CBN_DROPDOWN 0x004029f0

    static CObject* __stdcall CreateObject();         // 0x00401220
    static const CRuntimeClass classCAlarmsPage;      // 0x0040b550
    virtual CRuntimeClass* GetRuntimeClass() const;   // 0x00401290 (vtable +0x00)
    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x004018f0 (vtable +0x30)
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040b570
    static const AFX_MSGMAP messageMap;               // 0x0040b568
};
VALIDATE_SIZE(CAlarmsPage, 0xc98);
VALIDATE_OFFSET(CAlarmsPage, m_sheet, 0x264);
VALIDATE_OFFSET(CAlarmsPage, m_chemicals, 0x268);
VALIDATE_OFFSET(CAlarmsPage, m_alarms, 0x96c);
VALIDATE_OFFSET(CAlarmsPage, m_dialog, 0x990);
VALIDATE_OFFSET(CAlarmsPage, m_creatures, 0xa94);
VALIDATE_OFFSET(CAlarmsPage, m_creatureCount, 0xc94);
