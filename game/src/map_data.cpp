// Creatures 2 map data: the world's rooms, calendar, line-of-sight test and room-related creature helpers.
// Class declaration and overview: src/map_data.h.
// Expanded from IMPLEMENT_SERIAL(MapData, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0042f930 scalar deleting destructor.
#include <windows.h>
#include <new>
#include "map_data.h"
#include "room.h"
#include "world_geometry.h"
#include "object.h"
#include "skeleton.h"
#include "creature.h"
#include "bacterium.h"
#include "file_path.h"
#include "random.h"

// RE_CLASS(MapData)
// RE_HOOK(CreateObject, 0x0042f7e0)
// RE_HOOK(GetRuntimeClass, 0x0042f840)
// RE_HOOK(MapData, 0x0042f890)
// RE_HOOK(~MapData, 0x0042f950)
// RE_HOOK(Serialize, 0x0042f9d0)
// RE_HOOK(SetRunning, 0x0042fe70)
// RE_HOOK(IsRunning, 0x0042fe80)
// RE_HOOK(FindGroundY, 0x0042fe90)
// RE_HOOK(RoomIndexAt, 0x00430170)
// RE_HOOK(RoomAt, 0x004301e0)
// RE_HOOK(AdvanceTime, 0x00430210)
// RE_HOOK(UpdateRooms, 0x00430240)
// RE_HOOK(NewRoom, 0x004302b0)
// RE_HOOK(DeleteRoom, 0x00430360)
// RE_HOOK(ComputeLargestRoomArea, 0x00430530)
// RE_HOOK(CanSee, 0x00430580)
// RE_HOOK(operator>>, 0x0042f870)
// RE_HOOK(Update430080, 0x00430080)
// RE_HOOK(FindLiftDistance, 0x0042ff40)

// MFC run-time class plumbing: MapData's base class is CObject.
static CRuntimeClass* __stdcall MapData_GetBaseClass()  // 0x0044b0d0 (shared; 0x0042f870 is the extraction operator)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass MapData::classMapData = {  // schema: the original's (VERSIONABLE_SCHEMA | 2); was 1 (linking)
    "MapData", sizeof(MapData), 0x80000002, &MapData::CreateObject, &MapData_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_MapData(RUNTIME_CLASS(MapData));

// Makes an empty map (without a backing buffer) when one is read from a saved world.
// 0x0042f7e0
CObject* __stdcall MapData::CreateObject()
{
    return new MapData(0);
}

// MFC run-time type information.
// 0x0042f840
CRuntimeClass* MapData::GetRuntimeClass() const
{
    return (CRuntimeClass*)&MapData::classMapData;
}

// An empty map at the start of year 0, running. A new world also gets the "Back" buffer of one byte per map cell.
// 0x0042f890
MapData::MapData(int withBacking)
{
    m_field04 = 1;
    m_running = 1;
    m_timeOfDay = 0;
    m_day = 0;
    m_year = 0;
    m_count = 0;
    for (int i = 0; i < 300; i++) {
        m_slots[i] = 0;
    }
    m_backing = 0;
    if (withBacking != 0) {
        m_backing = AcquireBacking(0x6b636142, 0, g_mapWidth * g_mapHeight, 0);  // the tag "Back" (0x6b636142)
    }
}

// Releases the backing buffer and deletes every room.
// 0x0042f950
MapData::~MapData()
{
    ReleaseBacking(m_backing);
    m_backing = NULL;
    for (int i = 0; i < 300; i++) {
        if (m_slots[i] != NULL) {
            delete m_slots[i];
        }
        m_slots[i] = NULL;
    }
}

// Saves or loads the map. Version 2 is the Creatures 2 format; older files (an earlier, fixed layout of at most 40
// rooms with one shared set of bacteria) are converted while loading.
// 0x0042f9d0
// (class 249) stores m_field04, m_timeOfDay, m_day, m_year, the backing (WriteObject), m_count and the 300 slots
// (WriteObject). Loading takes g_fileVersion from the schema: version 2 reads the same; an older file holds m_field04,
// m_timeOfDay, the backing, m_count, each room's rectangle (16 raw bytes) and type, the world width / 32 words (skipped)
// and 100 bacteria; a room is built for each of the first m_count slots and given a copy of the bacteria
void MapData::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_field04;
        ar << m_timeOfDay;
        ar << m_day;
        ar << m_year;
        ar << m_backing;
        ar << m_count;
        for (int k = 0; k < 300; k++) {
            ar << m_slots[k];
        }
        return;
    }
    g_fileVersion = ar.GetObjectSchema();
    if (g_fileVersion == 2) {
        ar >> m_field04;
        ar >> m_timeOfDay;
        ar >> m_day;
        ar >> m_year;
        ar >> m_backing;
        ar >> m_count;
        if (m_count < 0) m_count = 0;
        else if (m_count > 300) m_count = 300;
        if (m_timeOfDay < 0 || m_timeOfDay >= 5) m_timeOfDay = 0;
        if (m_day < 0 || m_day >= 16) m_day = 0;
        for (int k = 0; k < 300; k++) {
            ar >> (CRoom*&)m_slots[k];
        }
        return;
    }
    // FIXED (was ORIGINAL BUG): support up to 300 old-format rooms (matching m_slots), discard any beyond 300
    // while keeping the stream aligned, and skip world-width words without a fixed-size stack buffer.
    struct OldRoom {
        RECT rect;
        DWORD type;
    } rooms[300];
    ar >> m_field04;
    ar >> m_timeOfDay;
    ar >> m_backing;
    int savedCount = 0;
    ar >> savedCount;
    if (savedCount < 0) {
        savedCount = 0;
    }
    m_count = savedCount > 300 ? 300 : savedCount;
    for (int i = 0; i < savedCount; i++) {
        OldRoom tmp;
        ar.Read(&tmp.rect, sizeof(RECT));
        ar >> tmp.type;
        if (i < 300) {
            rooms[i] = tmp;
        }
    }
    int skipCount = g_defaultEntityField10 / 32;
    for (int i = 0; i < skipCount; i++) {  // one word per 32 pixels of world width, not used now
        DWORD dummy = 0;
        ar >> dummy;
    }
    CBacterium bacteria[100];
    for (int k = 0; k < 100; k++) {
        bacteria[k].Serialize(ar);
    }
    for (int i = 0; i < m_count; i++) {
        // Default property values (0x7f is the mid-point) for the settings the old format did not have.
        CRoom* room = new CRoom(i, this, rooms[i].rect.left, rooms[i].rect.top, rooms[i].rect.right, rooms[i].rect.bottom,
                                (WORD)rooms[i].type, 0x7f, 0x7f, 0, 0, 0, 0x7f, 0, 0x7f, 0, 0x7f, 0);
        m_slots[i] = room;
        for (int k = 0; k < 100; k++) {
            room->GetBacteria()[k].Copy(bacteria[k]);
        }
    }
}

// Turns the rooms' seasonal updates on or off (see UpdateRooms).
// 0x0042fe70
void MapData::SetRunning(BOOL running)
{
    m_running = running;
}

// Whether the rooms' seasonal updates are on.
// 0x0042fe80
BOOL MapData::IsRunning()
{
    return m_running;
}

static int FindGroundYImpl(MapData* map, int x, CRoom* room, int depth)
{
    int y = g_defaultEntityField14 / 3;  // a third of the world height when no ground is found
    if (depth > 300) {
        return y;
    }
    CRoom* current = room;
    if (current == NULL) {
        current = map->RoomAt(x, 0);
        if (current == NULL) {
            return y;
        }
    }
    int count = current->GetDoorCount(3);  // side 3: doors in the floor (0 left, 1 right, 2 ceiling, 3 floor)
    int i = 0;
    if (0 < count) {
        CRoom* below;
        while (true) {
            CDoor* door = current->GetDoor(3, &i);
            if (door != NULL && door->m_link >= 0 && door->m_link < 300) {
                below = (CRoom*)map->m_slots[door->m_link];
                if (below != NULL && below != current) {
                    if (*below->GetType() == 1) {
                        return below->GetFloorY(x, 0, NULL, NULL);
                    }
                    y = FindGroundYImpl(map, x, below, depth + 1);
                }
            }
            i = i + 1;
            if (count <= i) {
                return y;
            }
        }
    }
    return y;
}

// Finds the height of the ground below x: from `room` (or the room at the top of the world at x) it follows the
// doors in the room's floor downwards until it reaches a room of type 1 (outdoors), and returns that room's floor y at x.
// Used by the "grnd" script command (src/macro.cpp).
// FIXED (was ORIGINAL BUG): return the fallback height if RoomAt(x, 0) is NULL, validate door links, and bound
// recursion depth so cyclic floor links cannot overflow the stack.
// LOGIC NOTE: the search does not stop when a deeper call finds ground: a later floor door's result replaces an
// earlier one, so with several doors in a floor the last door's answer wins.
// 0x0042fe90
int MapData::FindGroundY(int x, CRoom* room)
{
    return FindGroundYImpl(this, x, room, 0);
}

// Finds which room slot contains the point (x wrapped round the world). Where rooms overlap the lowest slot wins.
// 0x00430170
int MapData::RoomIndexAt(int x, int y)
{
    WrapX(&x);
    POINT point;
    point.x = x;
    point.y = y;
    int i = 0;
    CObject** slot = m_slots;
    do {
        if ((CRoom*)*slot != NULL) {
            if (PtInWorldRect(((CRoom*)*slot)->GetRect(), &point) != 0) {
                return i;
            }
        }
        i++;
        slot++;
    } while (i < 300);
    return -1;
}

// Finds the room containing the point, or NULL when it is outside every room.
// 0x004301e0
CRoom* MapData::RoomAt(int x, int y)
{
    int index = RoomIndexAt(x, y);
    if (index == -1) {
        return NULL;
    }
    return (CRoom*)m_slots[index];
}

// Moves the clock on: five times of day make a day, 16 days a year (four seasons of four days).
// 0x00430210
void MapData::AdvanceTime()
{
    m_timeOfDay = (m_timeOfDay + 1) % 5;
    if (m_timeOfDay == 0) {
        m_day = (m_day + 1) % 16;
        if (m_day == 0) {
            m_year++;
        }
    }
}

// Updates every room's environment for the current season and time of day.
// LOGIC NOTE: this is done in two passes: all rooms work out their new heat, pressure, light and radiation first,
// then all apply them, so for those values no room sees a neighbour's half-updated state. Two things do depend on
// slot order: bacteria are copied between rooms straight away in the first pass, and the wind (worked out in
// ApplyProperties) reads neighbours' pressure, which earlier slots have already updated.
// RECONSTRUCTION NOTE: the two loops with separate pointers and count-down counters mirror the original's code.
// 0x00430240
void MapData::UpdateRooms()
{
    if (m_running != 0) {
        int day = m_day;
        CObject** slot = m_slots;
        int remaining = 300;
        CObject** cursor = slot;
        do {
            if ((CRoom*)*cursor != NULL) {
                ((CRoom*)*cursor)->UpdateProperties(day / 4, m_timeOfDay);
            }
            cursor = cursor + 1;
            remaining = remaining - 1;
        } while (remaining != 0);
        remaining = 300;
        do {
            if ((CRoom*)*slot != NULL) {
                ((CRoom*)*slot)->ApplyProperties();
            }
            slot = slot + 1;
            remaining = remaining - 1;
        } while (remaining != 0);
    }
}

// Creates an empty room in the given slot (replacing any room already there) and returns it.
// LOGIC NOTE: m_count goes up even when an existing room was replaced, so it would over-count if NewRoom were used
// on an occupied slot.
// 0x004302b0
CRoom* MapData::NewRoom(int slot)
{
    if (slot < 0 || slot >= 300) {
        return NULL;
    }
    try {
        bool hadRoom = (m_slots[slot] != NULL);
        delete m_slots[slot];
        m_slots[slot] = NULL;
        CRoom* room = new CRoom;
        m_slots[slot] = room;
        room->m_id = slot;
        room->m_map = this;
        if (!hadRoom) {
            m_count++;
        }
    } catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }
    return (CRoom*)m_slots[slot];
}

// Deletes the room in the given slot, then tells every object that was in it (or in no room) to work out its
// movement limits again, and moves creatures' remembered rooms to the room now at their position.
// 0x00430360
void MapData::DeleteRoom(int slot)
{
    if (slot < 0 || slot >= 300) {
        return;
    }
    try {
        CRoom* room = (CRoom*)m_slots[slot];
        if (room == NULL) {
            return;
        }
        delete room;
        m_slots[slot] = NULL;
        // the objects that were in the room find their limits again
        // FIXED (was ORIGINAL BUG): test pos != NULL before calling GetNextAssoc so an empty g_objects does not fault.
        POSITION pos = g_objects.GetStartPosition();
        while (pos != NULL) {
            DWORD handle;
            Object* object;
            g_objects.GetNextAssoc(pos, handle, object);
            if (object == NULL) {
                continue;
            }
            if (object->m_value1ec == NULL && object->m_value14 != 3) {
                object->UpdateLimits();
            }
            if (object->m_value1ec == room) {
                object->UpdateLimits();
            }
            if (HIBYTE(object->m_classifier.m_ids) == 4) {  // creatures
                Skeleton* creature = (Skeleton*)object;
                if (creature->m_room26c == room) {
                    creature->m_room26c = RoomAt(creature->m_point264.x, creature->m_point264.y);
                }
                if (creature->m_room260 == room) {
                    creature->m_point258 = creature->m_point264;
                    creature->m_room260 = RoomAt(creature->m_point258.x, creature->m_point258.y);
                }
            }
        }
        int count = g_handleObjects.GetSize();
        for (int i = 0; i < count; i++) {
            Object* object = (Object*)g_handleObjects.GetAt(i);
            if (object == NULL) {
                continue;
            }
            if (object->m_value1ec == NULL && object->m_value14 != 3) {
                object->UpdateLimits();
            }
            if (object->m_value1ec == room) {
                object->UpdateLimits();
            }
        }
        m_count--;
    } catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }
}

// Records the area of the largest room in g_largestRoomArea (at least 1, so it can safely be divided by).
// 0x00430530
void MapData::ComputeLargestRoomArea()
{
    g_largestRoomArea = 1;
    for (int i = 0; i < 300; i++) {
        CRoom* room = (CRoom*)m_slots[i];
        if (room != NULL) {
            RECT* rect = room->GetRect();
            int area = (rect->bottom - rect->top) * (rect->right - rect->left);
            if (area > g_largestRoomArea) {
                g_largestRoomArea = area;
            }
        }
    }
}

// Line-of-sight test used by creatures: can (x2, y2) be seen from (x1, y1) within `range` pixels? The line is
// followed from room to room through the doors it crosses; each door must be at least as open as `permeability`.
// LOGIC NOTE: if the viewer is outside every room, or the target is outside every room, the answer is TRUE (as long
// as it is within range): only room-to-room views are blocked.
// 0x00430580
BOOL MapData::CanSee(int x1, int y1, int x2, int y2, int permeability, int range)
{
    // the horizontal distance the short way round the world
    int half = g_defaultEntityField10 / 2;
    int ax = x1;
    int bx = x2;
    if (x2 - x1 >= half || x2 - x1 < -half) {
        ax = x1 >= half ? x1 - half : x1 + half;
        bx = x2 >= half ? x2 - half : x2 + half;
    }
    if (abs(bx - ax) > range || abs(y2 - y1) > range) {
        return FALSE;
    }
    BOOL visible = TRUE;
    WrapX(&x1);
    WrapX(&x2);
    CRoom* room = RoomAt(x1, y1);
    CRoom* target = RoomAt(x2, y2);
    if (room != target) {
        if (room == NULL) {
            return TRUE;
        }
        if (target != NULL) {
            // from room to room through the doors the line leaves by
            int steps = 0;
            while (room != target) {
                if (++steps > 300 || room == NULL) {
                    return FALSE;
                }
                int position;
                // FIXED (was ORIGINAL BUG): check that FindExit returned a valid side (0..3) before calling DoorAt,
                // and validate door->m_link before indexing m_slots.
                int side = room->FindExit(x1, y1, x2, y2, &position);  // the wall the line leaves by, and where
                if (side < 0 || side > 3) {
                    return FALSE;
                }
                CDoor* door = room->DoorAt(side, position);
                if (door == NULL || door->m_link < 0 || door->m_link >= 300) {
                    return FALSE;
                }
                visible = door->m_flags >= permeability;
                if (side == 3) {
                    visible &= *room->GetValue70() >= permeability;
                }
                // Step the start point just through the door, into the next room.
                switch (side) {
                case 0:
                    x1 = room->GetRect()->left - 1;
                    y1 = position;
                    break;
                case 1:
                    x1 = room->GetRect()->right;
                    y1 = position;
                    break;
                case 2:
                    x1 = position;
                    y1 = room->GetRect()->top - 1;
                    break;
                case 3:
                    x1 = position;
                    y1 = room->GetRect()->bottom;
                    break;
                }
                WrapX(&x1);
                room = (CRoom*)m_slots[door->m_link];
                if (!visible || room == NULL) {
                    return FALSE;
                }
            }
        }
    }
    // In the final room: unless that room lets sight through its floor (value 0x70), the two points must be on the
    // same side of the floor line.
    if (room != NULL && target != NULL) {
        BOOL above;
        BOOL targetAbove;
        room->GetFloorY(x1, y1, &above, NULL);
        target->GetFloorY(x2, y2, &targetAbove, NULL);
        if (*room->GetValue70() < permeability && above != targetAbove) {
            return FALSE;
        }
        return TRUE;
    }
    return visible;
}

// Reads a MapData pointer from an archive (MFC's standard extraction operator).
// 0x0042f870 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, MapData*& pOb)
{
    pOb = (MapData*)ar.ReadObject(RUNTIME_CLASS(MapData));
    return ar;
}

// Disease spread: picks one creature at random and, with a small chance, infects it with one of the bacteria living
// in the room it is in. The chance grows when the population is large (over half the MaxNorns setting).
// LOGIC NOTE: maxNorns / population is integer division, so the odds move in coarse steps: 1 in 251 while the
// population is above half of MaxNorns and up to MaxNorns, then 1 in 1 (every call) once it is above MaxNorns.
// FIXED (was ORIGINAL QUIRK): use `this->RoomAt(x, y)` rather than global `g_map`.
// 0x00430080
void MapData::Update430080()
{
    if (g_creatures.GetSize() == 0 || g_app == NULL) {
        return;
    }
    int chance = 500;
    int maxNorns = *(int*)(g_app + 0xb48);  // the application's MaxNorns setting
    if (g_creatureList.GetSize() > 0 && maxNorns > 0 && maxNorns / 2 < g_creatureList.GetSize()) {
        chance = maxNorns / g_creatureList.GetSize() * 250;
    }
    if (chance < 0) {
        chance = 0;
    }
    Object* creature = (Object*)g_creatures.GetAt(RandomRange(g_creatures.GetSize()));
    if (creature == NULL) {
        return;
    }
    int y = creature->Slota4();
    int x = creature->Slota0();
    CRoom* room = RoomAt(x, y);
    if (RandomRange(chance + 1) == 0 && room != NULL) {
        room->GetBacteria()[RandomRange(100)].Infect(reinterpret_cast<Creature*>(creature));
    }
}

// How far (round the world) the creature is from the nearest usable lift on the given side; -1 when none.
// FIXED (was ORIGINAL BUG): keep the smallest distance across all matching lifts instead of overwriting with the last one.
// FIXED (was ORIGINAL QUIRK): determine left/right using wrapped signed WorldDeltaX instead of raw x comparison.
// 0x0042ff40
int __stdcall FindLiftDistance(int side, Creature* creature)
{
    if (creature == NULL || creature->m_limbs[0] == NULL) {
        return -1;
    }
    int distance = 0x7fffffff;
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* object;
        g_objects.GetNextAssoc(pos, handle, object);
        if (object == NULL || object->m_killed) {
            continue;
        }
        if (object->m_classifier.m_ids != 0x20a || object->m_vars[2] != 0) {  // 0x20a: a lift (genus 10)
            continue;
        }
        if (creature->m_limbs[0]->m_field14 <= object->Slota4() && creature->CanSee(object, 300)) {
            int dx = WorldDeltaX(object->GetCentre().x, creature->m_x, FALSE);
            if ((side == 0 && dx < 0) || (side == 1 && dx > 0)) {
                int absDist = dx < 0 ? -dx : dx;
                if (absDist < distance) {
                    distance = absDist;
                }
            }
        }
    }
    return distance != 0x7fffffff ? distance : -1;
}
