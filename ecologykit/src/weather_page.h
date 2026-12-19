// EcologyKit.exe "Map" property page (the class name is the CRuntimeClass
// record's, "Map" the dialog template's caption): the small map of Albia (Applet Data/SmallBackground.bmp) with every room
// coloured by one environment variable of the game ("getb allr <variable>": one value per room id), blue (low) to red
// (high) in steps of 25; rooms the game has not reported in "getb newv" stay darkened. Six radio buttons choose the
// variable (Temperature, Air Pressure, Light, Radiation, Organic Nutrient, Inorganic Nutrients); a 3-second timer
// refreshes the values while the page is active and the game is not paused. The key below the map is a CLevelBar showing
// bitmap 0x87 (the colour scale "Low / Med / High").
// A CBasePage subclass (its class record's base getter is CBasePage::GetRuntimeClass 0x00402030, folded). CEcologySheet
// holds it at +0x2278, calls SetSheet once the game is connected and adds it as its first page.
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040ea08 (0x798 bytes, CreateObject 0x00409f10),
// vtable 0x0040eb18 (62 slots: CBasePage's, overriding GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30,
// DestroyWindow +0x60 (0x0040a8e0: this class's row; CLocationPage's +0x60 is folded into it), DoDataExchange +0x8c,
// OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message map 0x0040ea20 (base getter 0x004087b0 =
// CLocationPage::_GetBaseMessageMap, folded: a file-static copy without a row).
// Layout from the constructor 0x00409f80 (member construction order and offsets, one unwind state per member:
// CBasePage(0x82), CLevelBar (its out-of-line constructor 0x004051a0), six CStatics built inline as CWnd() + their vtable
// copy 0x0040e590 (GetRuntimeClass slot CStatic::GetRuntimeClass, destroyed by ~CStatic #795; the copy is emitted in
// CGrowthPage's object, its scalar deleting destructor 0x004082c0 there), three Dibs, the timer id), the destructor
// 0x0040a0d0, SetSheet 0x0040a270, DoDataExchange 0x0040a1c0 (control ids) and the member accesses of every member
// function; members are in src/weather_page.cpp.
#pragma once
#include "base_page.h"
#include "level_bar.h"
#include "dib.h"
#include "layout_check.h"

class CEcologySheet;
class GameLink;

class CWeatherPage : public CBasePage {  // vtable 0x0040eb18 (62 slots), CRuntimeClass 0x0040ea08; 0x798 bytes
public:
    enum { MAX_ROOM_IDS = 300 };        // "getb allr" returns one value per room id 0..299
    CLevelBar m_key;                    // +0x9c  IDC 0x3ec the colour key (bitmap 0x87 as both of its pictures)
    CStatic m_radiationIcon;            // +0xf4  IDC 0x3fe icon 0xa9 beside "Radiation"
    CStatic m_airPressureIcon;          // +0x134 IDC 0x3fc icon beside "Air Pressure"
    CStatic m_organicIcon;              // +0x174 IDC 0x3ff icon beside "Organic Nutrient"
    CStatic m_lightIcon;                // +0x1b4 IDC 0x3fd icon beside "Light"
    CStatic m_inorganicIcon;            // +0x1f4 IDC 0x400 icon beside "Inorganic Nutrients"
    CStatic m_temperatureIcon;          // +0x234 IDC 0x3fb icon beside "Temperature"
    CEcologySheet* m_sheet;             // +0x274 NULL from the constructor; SetSheet (the rooms, the paused flag, the directory)
    int m_values[MAX_ROOM_IDS];         // +0x278 the chosen variable per room id ("getb allr"); not initialised by the constructor
    GameLink* m_game;                   // +0x728 SetSheet; not initialised by the constructor
    HICON m_icon;                       // +0x72c the last icon LoadIcons loaded (each of the six overwrites it)
    Dib m_map;                          // +0x730 the map bitmap (SmallBackground.bmp)
    Dib m_view;                         // +0x750 the map with the coloured / darkened rooms (painted)
    Dib m_keyImage;                     // +0x770 bitmap resource 0x87 (the key's picture)
    UINT m_timerId;                     // +0x790 SetTimer result, 0 = no timer (EnableTimer)
    int m_variable;                     // +0x794 the "getb allr" variable number (the radio buttons' 6..13)

    CWeatherPage();                                   // 0x00409f80
    virtual ~CWeatherPage();                          // 0x0040a0d0 (scalar deleting destructor 0x0040a0b0)
    void SetSheet(CEcologySheet* sheet, GameLink* game);  // 0x0040a270 (called by CEcologySheet::OnGameConnected)
    virtual BOOL DestroyWindow();                     // vtable +0x60 0x0040a8e0
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x0040a1c0
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x0040a640
    virtual BOOL OnSetActive();                       // vtable +0xe0 0x0040a990
    virtual BOOL OnKillActive();                      // vtable +0xe4 0x0040a970

    void Refresh();                       // 0x0040a4b0 explored rooms ("getb newv") and the variable's values ("getb allr")
    void LoadIcons();                     // 0x0040a790 icon 0xa9 into the six statics, the key's bitmap
    void EnableTimer(bool enable);        // 0x0040a9b0

    void OnPaint();                       // WM_PAINT 0x0040a290
    void OnTimer(UINT nIDEvent);          // WM_TIMER 0x0040a480
    void OnDestroy();                     // WM_DESTROY 0x0040a8f0
    void OnTemperature();                 // BN_CLICKED 0x3f5 0x0040a910 (variable 8)
    void OnLight();                       // BN_CLICKED 0x3f7 0x0040a920 (variable 12)
    void OnOrganicNutrient();             // BN_CLICKED 0x3f9 0x0040a930 (variable 6)
    void OnAirPressure();                 // BN_CLICKED 0x3f6 0x0040a940 (variable 9)
    void OnRadiation();                   // BN_CLICKED 0x3f8 0x0040a950 (variable 13)
    void OnInorganicNutrients();          // BN_CLICKED 0x3fa 0x0040a960 (variable 7)

    static CObject* __stdcall CreateObject();         // 0x00409f10
    static const CRuntimeClass classCWeatherPage;     // 0x0040ea08
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x00409f70

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x0040a260
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040ea28
    static const AFX_MSGMAP messageMap;               // 0x0040ea20
};
VALIDATE_SIZE(CWeatherPage, 0x798);
VALIDATE_OFFSET(CWeatherPage, m_key, 0x9c);
VALIDATE_OFFSET(CWeatherPage, m_radiationIcon, 0xf4);
VALIDATE_OFFSET(CWeatherPage, m_airPressureIcon, 0x134);
VALIDATE_OFFSET(CWeatherPage, m_organicIcon, 0x174);
VALIDATE_OFFSET(CWeatherPage, m_lightIcon, 0x1b4);
VALIDATE_OFFSET(CWeatherPage, m_inorganicIcon, 0x1f4);
VALIDATE_OFFSET(CWeatherPage, m_temperatureIcon, 0x234);
VALIDATE_OFFSET(CWeatherPage, m_sheet, 0x274);
VALIDATE_OFFSET(CWeatherPage, m_values, 0x278);
VALIDATE_OFFSET(CWeatherPage, m_game, 0x728);
VALIDATE_OFFSET(CWeatherPage, m_icon, 0x72c);
VALIDATE_OFFSET(CWeatherPage, m_map, 0x730);
VALIDATE_OFFSET(CWeatherPage, m_view, 0x750);
VALIDATE_OFFSET(CWeatherPage, m_keyImage, 0x770);
VALIDATE_OFFSET(CWeatherPage, m_timerId, 0x790);
VALIDATE_OFFSET(CWeatherPage, m_variable, 0x794);
