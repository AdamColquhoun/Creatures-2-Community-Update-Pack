// Creatures 2 map data: the world's layout and calendar.
//
// MapData holds the rooms of the world (up to 300 CRoom objects, linked by doors), the time of day, the day of the
// year (which gives the season) and the year. It answers geometric questions such as "which room is this point in",
// "where is the ground below here" and "can a creature see from here to there through the doors", and it drives
// the rooms' seasonal property changes and the spread of bacteria (disease) between rooms and creatures.
//
// It is a saved object holding a reference-counted backing store (the "Back" buffer, one byte per map cell) and up
// to 300 owned objects. Members are in src/map_data.cpp; the DECLARE_SERIAL members are written out.
// Related: src/room.h (CRoom, CDoor), src/world_geometry.h (wrapping round the world), src/sfc_doc.cpp (g_map).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "gallery.h"  // CBacking (the reference counted buffer), AcquireBacking, ReleaseBacking

extern int g_mapWidth;   // 0x00480510
extern int g_mapHeight;  // 0x00480514

extern int g_fileVersion;  // 0x004738e8 (sfc_doc.h) the version of the file being loaded (MapData::Serialize sets it)

class MapData;
extern MapData* g_map;  // 0x00480528 the map of the world
// 0x0042ff40 (Creature::Step416010; stdcall: RET 8) the distance (WorldDeltaX) from the creature's x to the centre of a lift (classifier
// 0x20a, m_vars[2] clear) whose Slota4 is not above its head (m_limbs[0]'s y) and that it can see within 300, on side 0 (left)
// or 1 (right) of it: the last such lift g_objects gives (sic: not the nearest), -1 when none.
// Used by creatures deciding how far it is to a lift to go up or down.
class Creature;
int __stdcall FindLiftDistance(int side, Creature* creature);

class CRoom;

// The world's map: rooms, doors between them, and the calendar.
class MapData : public CObject {  // vtable 0x00464664, CRuntimeClass 0x00472058
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0042f7e0
    static const CRuntimeClass classMapData;          // 0x00472058
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0042f840

    DWORD m_field04;        // +0x04  1 when constructed; saved and loaded but otherwise unused here (meaning unknown)
    CBacking* m_backing;    // +0x08  0, or the 'Back' buffer when constructed with withBacking
    int m_timeOfDay;        // +0x0c  0 .. 4 (AdvanceTime): five parts of each day
    int m_day;              // +0x10  day of the year 0 .. 15: the season is m_day / 4
    int m_year;             // +0x14
    CObject* m_slots[300];  // +0x18  the rooms (CRoom*, owned: deleted through their virtual destructor)
    int m_count;            // +0x4c8 the number of rooms (reported to scripts and tools)
    BOOL m_running;         // +0x4cc  1 when constructed; UpdateRooms does nothing while it is 0

    MapData(int withBacking);                         // 0x0042f890
    // 0x00430080 (SubPhase44e430) one creature at random (g_creatures; none: nothing) may catch a bacterium of the room at
    // its place (Slota0, Slota4; RoomAt): one chance in 501, or in MaxNorns / creatures * 250 + 1 once g_creatureList holds
    // more than half of MaxNorns (the application's +0xb48); the bacterium is one of the room's 100 at random (Infect)
    void Update430080();
    // 0x004302b0 m_slots[slot] deleted and replaced by a new CRoom (m_id slot, m_map this), m_count + 1; returns m_slots[slot]
    // (a CException is reported)
    CRoom* NewRoom(int slot);
    // 0x00430360 nothing for an empty slot; else the room is deleted, the slot cleared and every object of g_objects (not
    // checked for being empty) then of g_handleObjects whose room was it, or that has none and m_value14 other than 3, gets
    // UpdateLimits; creatures (family 4) whose m_room26c / m_room260 was it get RoomAt of m_point264 (m_point258 copied
    // from m_point264 first); m_count - 1 (a CException is reported)
    void DeleteRoom(int slot);
    virtual ~MapData();                               // vtable +0x04 (scalar deleting 0x0042f930), body 0x0042f950
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0042f9d0 (class 249)

    void SetRunning(BOOL running);           // 0x0042fe70
    BOOL IsRunning();                        // 0x0042fe80
    int FindGroundY(int x, CRoom* room);     // 0x0042fe90 the floor y of the first type 1 room below `room` (RoomAt(x, 0)
                                             // when NULL) through its bottom doors, depth first; the world height / 3 when none
    int RoomIndexAt(int x, int y);           // 0x00430170 the slot of the first room containing (x wrapped, y), -1 when none
    CRoom* RoomAt(int x, int y);             // 0x004301e0 NULL when none
    // 0x00430580 whether (x2, y2) can be seen from (x1, y1) within range (both axes; x the short way round the world)
    // through doors whose m_flags (and, leaving by the bottom, the room's value 0x70) is at least the permeability; in the
    // end room the floors must be on the same side unless the source room's value 0x70 is at least the permeability
    BOOL CanSee(int x1, int y1, int x2, int y2, int permeability, int range);
    void AdvanceTime();                      // 0x00430210 m_timeOfDay, then m_day (mod 16), then m_year
    void UpdateRooms();                      // 0x00430240 UpdateProperties(season, time of day) of every room, then ApplyProperties
    void ComputeLargestRoomArea();           // 0x00430530 g_largestRoomArea (room.h): at least 1
};
VALIDATE_SIZE(MapData, 0x4d0);
VALIDATE_OFFSET(MapData, m_field04, 0x04);
VALIDATE_OFFSET(MapData, m_backing, 0x08);
VALIDATE_OFFSET(MapData, m_timeOfDay, 0x0c);
VALIDATE_OFFSET(MapData, m_day, 0x10);
VALIDATE_OFFSET(MapData, m_year, 0x14);
VALIDATE_OFFSET(MapData, m_slots, 0x18);
VALIDATE_OFFSET(MapData, m_count, 0x4c8);
VALIDATE_OFFSET(MapData, m_running, 0x4cc);

// IMPLEMENT_SERIAL's extraction operator (0x0042f870, not hooked)
CArchive& __stdcall operator>>(CArchive& ar, MapData*& pOb);
