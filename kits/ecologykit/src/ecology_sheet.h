// EcologyKit.exe's own property sheet, the kit window: a CBaseSheet holding the
// game's room table, the tab icons, the four kit pages (only the weather and location pages are ever added) and the cover
// page. Members are in src/ecology_sheet.cpp; IMPLEMENT_DYNAMIC (CRuntimeClass 0x0040e108, no CreateObject) and
// DECLARE_MESSAGE_MAP (map 0x0040e120, no entries) are written out.
// Layout from the constructor 0x00405c50 (member construction order and offsets: the eh vector constructor iterator builds
// 300 Room records of 0x1c at +0x19c), the destructor 0x00405d70, the class record's size 0x4d2c (= CEcologyKitApp::
// InitInstance's `new`), OnGameConnected 0x00405e80 (+0x226c, +0x2270, +0x4d28) and the room getters 0x00406300 / 0x00406330.
#pragma once
#include "base_sheet.h"
#include "cover_page.h"
#include "disasters_page.h"
#include "growth_page.h"
#include "location_page.h"
#include "room.h"
#include "weather_page.h"
#include "layout_check.h"

class AgentSchema;

class CEcologySheet : public CBaseSheet {  // vtable 0x0040e140 (60 slots), CRuntimeClass 0x0040e108; 0x4d2c bytes
public:
    enum { MAX_ROOMS = 300 };

    Room m_rooms[MAX_ROOMS];       // +0x19c the game's rooms ("getb rrct", ReadRooms)
    int m_roomCount;               // +0x226c rooms read (not initialised by the constructor)
    CImageList m_images;           // +0x2270 the tab icons (bitmap 0x88)
    CWeatherPage m_weather;        // +0x2278 added once the game is connected
    CLocationPage m_location;      // +0x2a10 added once the game is connected
    CGrowthPage m_growth;          // +0x2b50 never added
    CDisastersPage m_disasters;    // +0x4bcc never added
    CCoverPage m_cover;            // +0x4c60 page "EcologyCover.bmp" (added by the constructor)
    DWORD m_unused;                // +0x4d24 never written or read
    AgentSchema* m_schema;         // +0x4d28 "AgentSchema.txt", created by OnGameConnected, deleted by the destructor

    CEcologySheet(LPCSTR pszCaption, CWnd* pParentWnd);  // 0x00405c50
    virtual ~CEcologySheet();                            // 0x00405d70 (scalar deleting destructor 0x00405d50)

    virtual BOOL OnGameConnected(GameLink* game);  // vtable +0xcc 0x00405e80: the schema, the pages, the icons, the rooms
    virtual void OnMessage6();                     // vtable +0xd8 0x00406180
    virtual void OnMessage8();                     // vtable +0xe4 0x00406190

    void ReadRooms(LPCSTR reply);                  // 0x004061a0 parses the "getb rrct" reply into m_rooms
    Room* GetRoom(int index);                      // 0x00406300 NULL from index MAX_ROOMS on
    int GetRoomCount();                            // 0x00406330

    static const CRuntimeClass classCEcologySheet;     // 0x0040e108
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00 0x00405c40

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00405e60
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30 0x00405e70
    static const AFX_MSGMAP_ENTRY _messageEntries[];   // 0x0040e128 (the terminator only)
    static const AFX_MSGMAP messageMap;                // 0x0040e120
};
VALIDATE_SIZE(CEcologySheet, 0x4d2c);
VALIDATE_OFFSET(CEcologySheet, m_rooms, 0x19c);
VALIDATE_OFFSET(CEcologySheet, m_roomCount, 0x226c);
VALIDATE_OFFSET(CEcologySheet, m_images, 0x2270);
VALIDATE_OFFSET(CEcologySheet, m_weather, 0x2278);
VALIDATE_OFFSET(CEcologySheet, m_location, 0x2a10);
VALIDATE_OFFSET(CEcologySheet, m_growth, 0x2b50);
VALIDATE_OFFSET(CEcologySheet, m_disasters, 0x4bcc);
VALIDATE_OFFSET(CEcologySheet, m_cover, 0x4c60);
VALIDATE_OFFSET(CEcologySheet, m_unused, 0x4d24);
VALIDATE_OFFSET(CEcologySheet, m_schema, 0x4d28);
