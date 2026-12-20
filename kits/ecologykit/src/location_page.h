// EcologyKit.exe "Location" property page (the name is the dialog
// template's caption): a small map of Albia (Applet Data/SmallBackground.bmp) with the game's rooms; rooms the game has not
// reported in "getb newv" stay darkened, and the objects of the kind chosen in the combo box (an agent schema entry:
// family / genus / species) are marked with green squares ("getb lvob"). A once-a-second timer refreshes both while the
// page is active and the game is not paused; clicking an explored room moves the game's camera there ("sys: cmra").
// A CBasePage subclass (its class record's base getter is CBasePage::GetRuntimeClass 0x00402030, folded). CEcologySheet
// holds it at +0x2a10, calls SetSheet once the game is connected and adds it as its second page.
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x0040e730 (0x140 bytes, CreateObject 0x00408590),
// vtable 0x0040e828 (62 slots: CBasePage's, overriding GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30,
// DestroyWindow +0x60 (0x0040a8e0, folded with CWeatherPage's override: the row is CWeatherPage's), DoDataExchange +0x8c,
// OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message map 0x0040e748 (base getter 0x004087b0 =
// CLocationPage::_GetBaseMessageMap, this object's row; CBasePage::GetMessageMap and the CCoverPage / CWeatherPage map base
// getters are folded into it).
// Layout from the constructor 0x00408600 (member construction order and offsets: CBasePage(0x83), a CComboBox built inline
// as CWnd() + its vtable copy 0x0040e934 (GetRuntimeClass slot CComboBox::GetRuntimeClass, destroyed by ~CComboBox #616),
// a CArray<CPoint, CPoint> built inline (vtable 0x0040e920: CObject's slots with the template's scalar deleting destructor
// 0x004097d0 and Serialize 0x00409650; its destructor, inlined into ours and out-of-line at 0x004095f0, stores 0x0040e920,
// frees m_pData and stores CObject's vtable 0x0040daf4), the timer id, two Dibs), the destructor 0x004086d0, SetSheet
// 0x004087d0, DoDataExchange 0x00408780 (control id) and the member accesses of every member function; members are in
// src/location_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "layout_check.h"

class CEcologySheet;
class AgentSchema;
class GameLink;

class CLocationPage : public CBasePage {  // vtable 0x0040e828 (62 slots), CRuntimeClass 0x0040e730; 0x140 bytes
public:
    CComboBox m_kindList;              // +0x9c  IDC 0x3e8 the agent schema's entry names (the object kind to locate)
    CEcologySheet* m_sheet;            // +0xdc  NULL from the constructor; SetSheet (the rooms, the paused flag, the directory)
    GameLink* m_game;                  // +0xe0  SetSheet; not initialised by the constructor
    CArray<CPoint, CPoint> m_objects;  // +0xe4  map positions of the chosen kind's objects ("getb lvob" / 16)
    UINT m_timerId;                    // +0xf8  SetTimer result, 0 = no timer (EnableTimer)
    Dib m_map;                         // +0xfc  the map bitmap (SmallBackground.bmp)
    Dib m_view;                        // +0x11c the map with the marks and the darkened rooms (painted)
    AgentSchema* m_schema;             // +0x13c SetSheet; not initialised by the constructor

    CLocationPage();                                   // 0x00408600
    virtual ~CLocationPage();                          // 0x004086d0 (scalar deleting destructor 0x004086b0)
    void SetSheet(CEcologySheet* sheet, AgentSchema* schema, GameLink* game);  // 0x004087d0
    virtual BOOL DestroyWindow();                      // vtable +0x60 0x0040a8e0 (CWeatherPage's object: folded copy here)
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x8c 0x00408780
    virtual BOOL OnInitDialog();                       // vtable +0xc4 0x00408800
    virtual BOOL OnSetActive();                        // vtable +0xe0 0x00409450
    virtual BOOL OnKillActive();                       // vtable +0xe4 0x00409430

    void FillKindList();                  // 0x00408a40 the schema's entry names into the combo box
    void DrawMap();                       // 0x00408b90 m_view = m_map + object marks + darkened unexplored rooms
    void ReadObjects(LPCSTR reply);       // 0x00408f30 m_objects from a "getb lvob" reply
    void EnableTimer(bool enable);        // 0x00409470

    void OnDestroy();                                // WM_DESTROY 0x00408b20
    void OnPaint();                                  // WM_PAINT 0x00408c50
    void OnTimer(UINT nIDEvent);                     // WM_TIMER 0x00408ce0
    void OnAdvanced();                               // BN_CLICKED 0x3e9 0x00409150 (empty)
    void OnSelchangeKindList();                      // CBN_SELCHANGE 0x3e8 (empty, folded into 0x00409150)
    void OnDropdownKindList();                       // CBN_DROPDOWN 0x3e8 (empty, folded into 0x00409150)
    void OnCloseupKindList();                        // CBN_CLOSEUP 0x3e8 0x00409160
    void OnLButtonDown(UINT nFlags, CPoint point);   // WM_LBUTTONDOWN 0x004092f0

    static CObject* __stdcall CreateObject();         // 0x00408590
    static const CRuntimeClass classCLocationPage;    // 0x0040e730
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x004085f0

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x004087b0
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x004087c0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040e750
    static const AFX_MSGMAP messageMap;               // 0x0040e748
};
VALIDATE_SIZE(CLocationPage, 0x140);
VALIDATE_OFFSET(CLocationPage, m_kindList, 0x9c);
VALIDATE_OFFSET(CLocationPage, m_sheet, 0xdc);
VALIDATE_OFFSET(CLocationPage, m_game, 0xe0);
VALIDATE_OFFSET(CLocationPage, m_objects, 0xe4);
VALIDATE_OFFSET(CLocationPage, m_timerId, 0xf8);
VALIDATE_OFFSET(CLocationPage, m_map, 0xfc);
VALIDATE_OFFSET(CLocationPage, m_view, 0x11c);
VALIDATE_OFFSET(CLocationPage, m_schema, 0x13c);
