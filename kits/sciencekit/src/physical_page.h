// ScienceKit.exe physical page: the "Physical" tab. It shows the selected creature's organs in
// a COrganList (name, energy cost, a flashing LED with the clock rate, life force; a click shows the organ's receptor,
// emitter and reaction counts below), an ECG trace (HeartTrace) that beats whenever the heart organ's LED flashes, and
// the body temperature in a three-digit LED display (led.s16), in Fahrenheit when the user's locale is not metric. While
// the page is active a 100 ms timer animates the trace and every 20th tick rereads the organs and the temperature from
// the game. A dead creature, or none, gets a flat trace, a blank display and an empty list.
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00416b48 (0x4e4 bytes, CreateObject 0x0040c810,
// base CBasePage through the folded 0x00401080), vtable 0x00416be0 (DoDataExchange +0x8c, OnInitDialog +0xc4,
// OnSetActive +0xe0, OnKillActive +0xe4), message map 0x00416b60 (base CBasePage::messageMap through the folded
// 0x00401170). Layout from the constructor 0x0040c880 (member construction order and offsets), the destructor
// 0x0040ca80, DoDataExchange 0x0040cc10 (control ids; dialog template 0x83) and the member accesses of every member
// function; members are in src/physical_page.cpp.
#pragma once
#include "base_page.h"
#include "icon_label.h"
#include "dib.h"
#include "heart_trace.h"
#include "sprite_file.h"
#include "organ.h"
#include "organ_list.h"
#include "game_link.h"
#include "layout_check.h"

class CScienceSheet;

class CPhysicalPage : public CBasePage {  // vtable 0x00416be0, CRuntimeClass 0x00416b48; 0x4e4 bytes
public:
    CStatic m_lifeForceHeader;     // +0x09c IDC 0x436 column header "Life force"
    CStatic m_valuesHeader;        // +0x0dc IDC 0x435 column header "Values" (LED and clock rate)
    CStatic m_costHeader;          // +0x11c IDC 0x434 column header "Cost"
    CStatic m_organHeader;         // +0x15c IDC 0x433 column header "Organ"
    CStatic m_temperature;         // +0x19c IDC 0x42d the temperature display (shows m_temperatureDib)
    CIconLabel m_receptorsLabel;   // +0x1dc IDC 0x419 "Receptors" (icon 0x90)
    CIconLabel m_reactionsLabel;   // +0x22c IDC 0x418 "Reactions" (icon 0x8f)
    CIconLabel m_emittersLabel;    // +0x27c IDC 0x417 "Emitters" (icon 0x8e)
    CStatic m_reactionCount;       // +0x2cc IDC 0x414 the selected organ's reactions
    CStatic m_receptorCount;       // +0x30c IDC 0x415 its receptors
    CStatic m_emitterCount;        // +0x34c IDC 0x416 its emitters
    CStatic m_heartMonitor;        // +0x38c IDC 0x413 the ECG trace (shows m_heartDib)
    CScienceSheet* m_sheet;        // +0x3cc the owning sheet (SetSheet; NULL when constructed)
    GameLink* m_game;              // +0x3d0 &m_sheet->m_game (SetSheet; NULL when constructed)
    UINT m_timerId;                // +0x3d4 the page timer, 0 = stopped
    int m_tick;                    // +0x3d8 timer ticks 0..19; the organs and the temperature are read at 0
    BOOL m_fahrenheit;             // +0x3dc the user's locale is not metric (OnInitDialog)
    Dib m_heartDib;                // +0x3e0 the ECG trace's image, the size of m_heartMonitor
    HeartTrace m_heart;            // +0x400
    Dib m_temperatureDib;          // +0x418 the temperature display's image, 60 x 32
    SpriteFile m_digits;           // +0x438 led.s16: the digits 0..9, a blank, the degree signs
    OrganTable m_organs;           // +0x44c the creature's organs
    COrganList m_organList;        // +0x454 created over the hidden frame IDC 0x40a

    CPhysicalPage();               // 0x0040c880
    virtual ~CPhysicalPage();      // 0x0040ca80 (scalar deleting destructor 0x0040ca60)
    void SetSheet(CScienceSheet* sheet);  // 0x0040cbf0
    void OnCreatureChanged();      // 0x0040d0f0 (CScienceSheet game messages 6 / 8, OnInitDialog)

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x0040cc10
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x0040cd60
    virtual BOOL OnSetActive();                       // vtable +0xe0 0x0040cd20
    virtual BOOL OnKillActive();                      // vtable +0xe4 0x0040cd40

    void EnableTimer(BOOL enable);       // 0x0040d090
    void ShowOrganDetails();             // 0x0040d400 the selected organ's counts
    void UpdateTemperature();            // 0x0040d510 asks the game for the two temperature chemicals
    void ShowTemperature(int celsius);   // 0x0040d610

    int OnCreate(LPCREATESTRUCT lpCreateStruct);             // WM_CREATE 0x0040cd10
    void OnTimer(UINT nIDEvent);                             // WM_TIMER 0x0040d2b0
    LRESULT OnOrganSelected(WPARAM wParam, LPARAM lParam);   // WM_ORGAN_SELECTED 0x0040d3e0
    LRESULT OnHeartbeat(WPARAM wParam, LPARAM lParam);       // WM_HEARTBEAT 0x0040d3f0

    static CObject* __stdcall CreateObject();         // 0x0040c810
    static const CRuntimeClass classCPhysicalPage;    // 0x00416b48
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x0040c870

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x0040cd00
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00416b68
    static const AFX_MSGMAP messageMap;               // 0x00416b60
};
VALIDATE_SIZE(CPhysicalPage, 0x4e4);
VALIDATE_OFFSET(CPhysicalPage, m_lifeForceHeader, 0x9c);
VALIDATE_OFFSET(CPhysicalPage, m_valuesHeader, 0xdc);
VALIDATE_OFFSET(CPhysicalPage, m_costHeader, 0x11c);
VALIDATE_OFFSET(CPhysicalPage, m_organHeader, 0x15c);
VALIDATE_OFFSET(CPhysicalPage, m_temperature, 0x19c);
VALIDATE_OFFSET(CPhysicalPage, m_receptorsLabel, 0x1dc);
VALIDATE_OFFSET(CPhysicalPage, m_reactionsLabel, 0x22c);
VALIDATE_OFFSET(CPhysicalPage, m_emittersLabel, 0x27c);
VALIDATE_OFFSET(CPhysicalPage, m_reactionCount, 0x2cc);
VALIDATE_OFFSET(CPhysicalPage, m_receptorCount, 0x30c);
VALIDATE_OFFSET(CPhysicalPage, m_emitterCount, 0x34c);
VALIDATE_OFFSET(CPhysicalPage, m_heartMonitor, 0x38c);
VALIDATE_OFFSET(CPhysicalPage, m_sheet, 0x3cc);
VALIDATE_OFFSET(CPhysicalPage, m_game, 0x3d0);
VALIDATE_OFFSET(CPhysicalPage, m_timerId, 0x3d4);
VALIDATE_OFFSET(CPhysicalPage, m_tick, 0x3d8);
VALIDATE_OFFSET(CPhysicalPage, m_fahrenheit, 0x3dc);
VALIDATE_OFFSET(CPhysicalPage, m_heartDib, 0x3e0);
VALIDATE_OFFSET(CPhysicalPage, m_heart, 0x400);
VALIDATE_OFFSET(CPhysicalPage, m_temperatureDib, 0x418);
VALIDATE_OFFSET(CPhysicalPage, m_digits, 0x438);
VALIDATE_OFFSET(CPhysicalPage, m_organs, 0x44c);
VALIDATE_OFFSET(CPhysicalPage, m_organList, 0x454);
