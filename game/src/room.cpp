// Creatures 2 room: a rectangle of the world with doors, a sloping floor, an environment (heat, pressure, wind, light,
// radiation) that flows between rooms, and bacteria. Class declaration and overview: src/room.h.
// Expanded from IMPLEMENT_SERIAL(CRoom, CObject, VERSIONABLE_SCHEMA | 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit), 0x004495e0
// scalar deleting destructor, 0x00449600 / 0x00449620 the CDoorArray constructor / scalar deleting destructor,
// 0x00449f09 / 0x0044a152 the code after the catch blocks of GetDoor / GetPoint. UpdateProperties passes the static
// flows (HeatFlow .. RadiationFlow) to AverageOverDoors as function pointers. Library code: 0x0045e9f6 / 0x0045ea78
// (vector constructor / destructor helpers), 0x004427a0 CArray<CPoint, CPoint&>::SetSize, 0x004421f0 its Serialize.
#include <windows.h>
#include "room.h"
#include "map_data.h"
#include "random.h"
#include "world_geometry.h"
#include "object.h"

// RE_CLASS(CRoom)
// RE_HOOK(CreateObject, 0x004492c0)
// RE_HOOK(GetRuntimeClass, 0x00449320)
// RE_HOOK(OppositeSide, 0x00449370)
// RE_HOOK(CRoom, 0x004494c0)
// RE_HOOK(CRoom, 0x00449640)
// RE_HOOK(~CRoom, 0x00449790)
// RE_HOOK(Serialize, 0x00449860)
// RE_HOOK(GetRect, 0x00449d20)
// RE_HOOK(GetType, 0x00449d30)
// RE_HOOK(GetValue70, 0x00449d40)
// RE_HOOK(GetValue72, 0x00449d50)
// RE_HOOK(GetValue71, 0x00449d60)
// RE_HOOK(GetValue74, 0x00449d70)
// RE_HOOK(GetValue78, 0x00449d80)
// RE_HOOK(GetValue7d, 0x00449d90)
// RE_HOOK(GetValue88, 0x00449da0)
// RE_HOOK(GetPoint80, 0x00449db0)
// RE_HOOK(GetValue8d, 0x00449dd0)
// RE_HOOK(GetValue90, 0x00449de0)
// RE_HOOK(GetValue95, 0x00449df0)
// RE_HOOK(GetValue98, 0x00449e00)
// RE_HOOK(GetBacteria, 0x00449e10)
// RE_HOOK(GetDoorCount, 0x00449e20)
// RE_HOOK(FindDoor, 0x00449e30)
// RE_HOOK(GetDoor, 0x00449e80)
// RE_HOOK(ClearDoors, 0x0044a040)
// RE_HOOK(GetPointCount, 0x0044a0c0)
// RE_HOOK(GetPoint, 0x0044a0d0)
// RE_HOOK(ClearPoints, 0x0044a870)
// RE_HOOK(UpdateProperties, 0x0044a8a0)
// RE_HOOK(ApplyProperties, 0x0044aaa0)
// RE_HOOK(AverageOverDoors, 0x0044ab60)
// RE_HOOK(SpreadBacteriaThroughDoors, 0x0044abb0)
// RE_HOOK(HeatFlow, 0x0044ac00)
// RE_HOOK(PressureFlow, 0x0044ac50)
// RE_HOOK(WindFlow, 0x0044ac90)
// RE_HOOK(LightFlow, 0x0044acd0)
// RE_HOOK(RadiationFlow, 0x0044ad00)
// RE_HOOK(SpreadBacteria, 0x0044ad40)
// RE_HOOK(IsValue54cSet, 0x0044ade0)
// RE_HOOK(AdvanceValue54c, 0x0044ae00)
// RE_HOOK(SetValue54cTo0, 0x0044ae20)
// RE_HOOK(SetValue54cTo1, 0x0044ae30)
// RE_HOOK(GetName, 0x0044ae40)
// RE_HOOK(DoorAt, 0x00449f30)
// RE_HOOK(EdgeDistance, 0x0044a180)
// RE_HOOK(FindWall, 0x0044a240)
// RE_HOOK(GetEdgePermeability, 0x0044a330)
// RE_HOOK(GetEdge, 0x0044a3d0)
// RE_HOOK(GetFloorY, 0x0044a460)
// RE_HOOK(GetFloorSlope, 0x0044a570)
// RE_HOOK(FindFloorLeft, 0x0044a660)
// RE_HOOK(FindFloorRight, 0x0044a760)
// RE_HOOK(FindExit, 0x0044ae50)
// RE_HOOK(operator>>, 0x00449350)

int g_largestRoomArea = 1;  // 0x00473750 (set by the map from its rooms' rectangles)

// The weather: heat added each update to outdoor rooms (type 1), by [season][time of day]. Seasons appear to be
// spring, summer, autumn and winter, in that order (summer is the only warm row).
// 0x00465a4c
const int g_outdoorHeat[4][5] = {
    {-3, -2, -1, 1, -4}, {1, 3, 5, 5, -1}, {-3, -3, -2, -3, -5}, {-6, -6, -5, -8, -10}};

// MFC run-time class plumbing: CRoom's base class is CObject.
static CRuntimeClass* __stdcall CRoom_GetBaseClass()  // 0x0044b0d0 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRoom::classCRoom = {
    "CRoom", sizeof(CRoom), 0x80000001, &CRoom::CreateObject, &CRoom_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRoom(RUNTIME_CLASS(CRoom));

// Reads a CRoom pointer from an archive (MFC's standard extraction operator).
// 0x00449350
CArchive& __stdcall operator>>(CArchive& ar, CRoom*& pOb)
{
    pOb = (CRoom*)ar.ReadObject(RUNTIME_CLASS(CRoom));
    return ar;
}

// Makes an empty room when one is read from a saved world.
// 0x004492c0
CObject* __stdcall CRoom::CreateObject()
{
    return new CRoom;
}

// MFC run-time type information.
// 0x00449320
CRuntimeClass* CRoom::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRoom::classCRoom;
}

// The side facing the given one: left <-> right, top <-> bottom; 4 for anything else.
// 0x00449370
int __cdecl CRoom::OppositeSide(int side)
{
    switch (side) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 3;
    case 3:
        return 2;
    }
    return 4;
}

// An empty room with mid-range environment values and no doors, floor or map.
// 0x004494c0
CRoom::CRoom()
{
    m_rect.left = 0;
    m_rect.top = 0;
    m_rect.right = 0;
    m_rect.bottom = 0;
    m_point80.x = 0;
    m_point80.y = 0;
    m_id = -1;
    m_type = -1;
    m_value73 = 0x7f;
    m_value74 = 0x7f;
    m_value7c = 0x7f;
    m_value7d = 0x7f;
    m_value8d = 0x7f;
    m_value8c = 0x7f;
    m_value94 = 0x7f;
    m_value95 = 0x7f;
    m_map = NULL;
    m_value70 = 0x7e;
    m_value72 = 0;
    m_value71 = 0;
    m_value78 = 0;
    m_value88 = 0;
    m_value90 = 0;
    m_value98 = 0;
    m_value54c = 0;
    m_value568 = 1;
}

// A room with its rectangle and every environment setting given (used when converting old-format worlds).
// The "next" heat and pressure start equal to the current ones.
// 0x00449640
CRoom::CRoom(int id, MapData* map, int left, int top, int right, int bottom, int type, BYTE value70, BYTE value72,
             BYTE value71, BYTE value73, int value78, BYTE value7c, int value88, BYTE value8d, int value90, BYTE value95,
             int value98)
{
    m_rect.left = left;
    m_rect.top = top;
    m_rect.right = right;
    m_rect.bottom = bottom;
    m_point80.x = 0;
    m_point80.y = 0;
    m_map = map;
    m_type = type;
    m_value72 = value72;
    m_id = id;
    m_value73 = value73;
    m_value74 = value73;
    m_value71 = value71;
    m_value7c = value7c;
    m_value7d = value7c;
    m_value70 = value70;
    m_value8c = value8d;
    m_value8d = value8d;
    m_value88 = value88;
    m_value78 = value78;
    m_value94 = value95;
    m_value98 = value98;
    m_value95 = value95;
    m_value90 = value90;
    m_value54c = 0;
    m_value568 = 1;
}

// Deletes the room's doors (the arrays only hold pointers).
// 0x00449790
CRoom::~CRoom()
{
    // RECONSTRUCTION NOTE: the vtable stores, ~CString(m_name), the CPointArray teardown (m_pData freed with
    // operator delete), and the vector destructors for m_bacteria and m_doors are all
    // compiler-generated member and base destruction; they must not be written out.
    for (int side = 0; side < 4; side++) {
        ClearDoors(side);
    }
}

// Saves or loads the room. Only the current environment values are kept; the "next" values (m_value73, 7c, 8c,
// 94) are worked out again on the next update.
// 0x00449860
void CRoom::Serialize(CArchive& ar)
{
    const int kSides = sizeof(m_doors) / sizeof(m_doors[0]);
    const int kBacteria = sizeof(m_bacteria) / sizeof(m_bacteria[0]);
    int i;
    if (ar.IsStoring()) {
        ar << m_id;
        ar.WriteObject(m_map);
        ar.Write(&m_rect, sizeof(RECT));
        for (i = 0; i < kSides; i++) {
            m_doors[i].Serialize(ar);
        }
        ar << m_type;
        ar << m_value70 << m_value72 << m_value71 << m_value74;
        ar << m_value78;
        ar << m_value7d;
        ar << m_value88;
        POINT point = m_point80;
        ar.Write(&point, sizeof(point));
        ar << m_value8d;
        ar << m_value90;
        ar << m_value95;
        ar << m_value98;
        for (i = 0; i < kBacteria; i++) {
            m_bacteria[i].Serialize(ar);
        }
        m_points.Serialize(ar);
        ar << m_value54c;
        ar << m_name;
        ar << m_value568;
        return;
    }
    ar >> m_id;
    ar >> m_map;
    ar.Read(&m_rect, sizeof(RECT));
    for (i = 0; i < kSides; i++) {
        m_doors[i].Serialize(ar);
    }
    ar >> m_type;
    ar >> m_value70 >> m_value72 >> m_value71 >> m_value74;
    ar >> m_value78;
    ar >> m_value7d;
    ar >> m_value88;
    ar.Read(&m_point80, sizeof(m_point80));
    ar >> m_value8d;
    ar >> m_value90;
    ar >> m_value95 >> m_value98;
    for (i = 0; i < kBacteria; i++) {
        m_bacteria[i].Serialize(ar);
    }
    m_points.Serialize(ar);
    ar >> m_value54c;
    ar >> m_name;
    ar >> m_value568;
}

// Accessors: each returns a pointer to one field, so callers can read or change it (used by the map, the room
// editing script commands and the external tools).
// 0x00449d20
RECT* CRoom::GetRect()
{
    return &m_rect;
}

// The room type (1 = outdoors, -1 unset).
// 0x00449d30
int* CRoom::GetType()
{
    return &m_type;
}

// The floor's permeability (m_value70).
// 0x00449d40
BYTE* CRoom::GetValue70()
{
    return &m_value70;
}

// Field m_value72 (meaning not known).
// 0x00449d50
BYTE* CRoom::GetValue72()
{
    return &m_value72;
}

// Field m_value71 (meaning not known).
// 0x00449d60
BYTE* CRoom::GetValue71()
{
    return &m_value71;
}

// The heat (m_value74).
// 0x00449d70
BYTE* CRoom::GetValue74()
{
    return &m_value74;
}

// The heat source (m_value78).
// 0x00449d80
int* CRoom::GetValue78()
{
    return &m_value78;
}

// The pressure (m_value7d).
// 0x00449d90
BYTE* CRoom::GetValue7d()
{
    return &m_value7d;
}

// The pressure source (m_value88).
// 0x00449da0
int* CRoom::GetValue88()
{
    return &m_value88;
}

// Copies out the wind vector (m_point80); unlike the others it returns a copy, not a pointer.
// 0x00449db0
void CRoom::GetPoint80(POINT* out)
{
    if (out != NULL) {
        *out = m_point80;
    }
}

// The light level (m_value8d).
// 0x00449dd0
BYTE* CRoom::GetValue8d()
{
    return &m_value8d;
}

// The light source (m_value90).
// 0x00449de0
int* CRoom::GetValue90()
{
    return &m_value90;
}

// The radiation (m_value95).
// 0x00449df0
BYTE* CRoom::GetValue95()
{
    return &m_value95;
}

// The radiation source (m_value98).
// 0x00449e00
int* CRoom::GetValue98()
{
    return &m_value98;
}

// The room's bacteria (the first of the array).
// 0x00449e10
CBacterium* CRoom::GetBacteria()
{
    return &m_bacteria[0];
}

// The number of doors on one side (0 left, 1 right, 2 top, 3 bottom).
// 0x00449e20
int CRoom::GetDoorCount(int side)
{
    if (side < 0 || side >= 4) {
        return 0;
    }
    return m_doors[side].GetSize();
}

// Finds the door on a side that leads to the room in slot `link`, or NULL.
// 0x00449e30
CDoor* CRoom::FindDoor(int side, int link)
{
    if (side < 0 || side >= 4) {
        return NULL;
    }
    int count = GetDoorCount(side);
    int i = 0;
    if (0 < count) {
        CObject** data = m_doors[side].m_pData;
        CObject** p = data;
        do {
            if (*p != NULL && ((CDoor*)*p)->m_link == link) {
                return (CDoor*)data[i];
            }
            i++;
            p++;
        } while (i < count);
    }
    return NULL;
}

// Returns door number *index on a side; asking for one past the end adds a new empty door and updates *index.
// FIXED (was ORIGINAL BUG): return NULL on allocation failure (and call e->Delete()) instead of reading past
// the end of m_doors[side], and validate side / *index bounds.
// 0x00449e80
CDoor* CRoom::GetDoor(int side, int* index)
{
    if (side < 0 || side >= 4 || index == NULL || *index < 0) {
        return NULL;
    }
    if (*index > m_doors[side].GetSize() - 1) {
        try {
            CDoor* door = new CDoor;
            int count = m_doors[side].GetSize();
            m_doors[side].SetAtGrow(count, door);
            *index = count;
        } catch (CMemoryException* e) {
            e->ReportError();
            e->Delete();
            return NULL;
        }
    }
    return m_doors[side][*index];
}

// Deletes every door on one side.
// 0x0044a040
void CRoom::ClearDoors(int side)
{
    if (side < 0 || side >= 4) {
        return;
    }
    try {
        while (m_doors[side].GetSize() != 0) {
            CDoor* door = m_doors[side][0];
            m_doors[side].RemoveAt(0, 1);
            delete door;
        }
    } catch (CMemoryException* e) {
        e->ReportError();
        // FIXED (was ORIGINAL QUIRK): call e->Delete() after reporting the MFC exception.
        e->Delete();
    }
}

// The number of floor points.
// 0x0044a0c0
int CRoom::GetPointCount()
{
    return m_points.GetSize();
}

// Returns floor point number *index; asking for one past the end adds a new point and updates *index.
// 0x0044a0d0
CPoint* CRoom::GetPoint(int* index)
{
    if (index == NULL || *index < 0) {
        return NULL;
    }
    if (*index > m_points.GetSize() - 1) {
        try {
            CPoint point;
            point.x = 0;
            point.y = 0;
            *index = m_points.Add(point);
        } catch (CMemoryException* e) {
            e->ReportError();
            e->Delete();
            return NULL;
        }
    }
    return &m_points[*index];
}

// Removes every floor point (the room then has a flat floor at its bottom edge).
// 0x0044a870
void CRoom::ClearPoints()
{
    m_points.RemoveAll();
}

// First half of a room's environment update (see MapData::UpdateRooms): works out the next heat, pressure, light
// and radiation from the room's own sources and what flows in through its doors, and lets bacteria drift in from
// neighbouring rooms.
// LOGIC NOTE: sources are divided by `scale` (1..10, the room's area relative to the largest room), so a small room
// is heated or pressurised faster by the same source than a large one.
// 0x0044a8a0
void CRoom::UpdateProperties(int season, int timeOfDay)
{
    // How big the room is compared with the largest room: 1 .. 10.
    int area = (m_rect.bottom - m_rect.top) * (m_rect.right - m_rect.left);
    int scaledArea = (area > 0 && g_largestRoomArea > 0) ? (area * 10) / g_largestRoomArea : 1;
    if (scaledArea < 1) scaledArea = 1;
    else if (scaledArea > 10) scaledArea = 10;
    BYTE scale = (BYTE)scaledArea;
    int heat = m_value78;
    if (m_type == 1 && season >= 0 && season < 4 && timeOfDay >= 0 && timeOfDay < 5) {
        heat += g_outdoorHeat[season][timeOfDay];
    }
    int flow = 0;
    CDoorArray* doors = m_doors;
    int n = 4;
    do {
        flow += AverageOverDoors(doors, HeatFlow);
        doors++;
        n--;
    } while (n != 0);
    int value = heat / scale + m_value74 + flow / 4;
    if (value < 0) value = 0;
    if (value > 255) value = 255;
    m_value73 = (BYTE)value;  // next heat
    flow = 0;
    doors = m_doors;
    n = 4;
    do {
        flow += AverageOverDoors(doors, PressureFlow);
        doors++;
        n--;
    } while (n != 0);
    value = m_value88 / scale + m_value7d + flow / 4;
    if (value < 0) value = 0;
    if (value > 255) value = 255;
    m_value7c = (BYTE)value;  // next pressure
    doors = m_doors;
    // Light: the larger of what comes through the ceiling and a quarter each from the left, right and floor doors;
    // never below the room's own light source.
    int light = AverageOverDoors(&m_doors[0], LightFlow) / 4 + AverageOverDoors(&m_doors[1], LightFlow) / 4 + AverageOverDoors(&m_doors[3], LightFlow) / 4;
    int above = AverageOverDoors(&m_doors[2], LightFlow);
    if (above > light) light = above;
    if (light < m_value90) light = m_value90;
    if (light < 0) light = 0;
    if (light > 255) light = 255;
    m_value8c = (BYTE)light;
    flow = 0;
    n = 4;
    do {
        flow += AverageOverDoors(doors, RadiationFlow);
        doors++;
        n--;
    } while (n != 0);
    // FIXED (was ORIGINAL BUG): compute next radiation in an int and clamp to 0..255 so it cannot wrap in a BYTE.
    value = flow / 4 + m_value98;
    if (value < 0) value = 0;
    if (value > 255) value = 255;
    m_value94 = (BYTE)value;
    doors = m_doors;
    n = 4;
    do {
        SpreadBacteriaThroughDoors(doors, m_bacteria);
        doors++;
        n--;
    } while (n != 0);
}

// Second half of the update: makes the next heat, pressure, light and radiation current and works out the wind from
// the pressure differences across the room (left minus right, top minus bottom).
// 0x0044aaa0
void CRoom::ApplyProperties()
{
    m_value7d = m_value7c;
    m_value74 = m_value73;
    int x = AverageOverDoors(&m_doors[0], WindFlow) - AverageOverDoors(&m_doors[1], WindFlow);
    int y = AverageOverDoors(&m_doors[2], WindFlow) - AverageOverDoors(&m_doors[3], WindFlow);
    if (x < -255) {
        x = -255;
    } else if (x > 254) {
        x = 255;
    }
    if (y < -255) {
        y = -255;
    } else if (y > 254) {
        y = 255;
    }
    BYTE value8c = m_value8c;
    BYTE value94 = m_value94;
    m_point80.x = x;
    m_point80.y = y;
    m_value8d = value8c;
    m_value95 = value94;
}

// The average of `flow` over the doors on one side (0 when there are none).
// 0x0044ab60
int CRoom::AverageOverDoors(CDoorArray* doors, int (__cdecl* flow)(CRoom*, CRoom*, BYTE))
{
    int count = doors->GetSize();
    int total = 0;
    int valid = 0;
    int i = 0;
    if (0 < count && m_map != NULL) {
        do {
            CDoor* door = (*doors)[i];
            if (door != NULL && door->m_link >= 0 && door->m_link < 300 && m_map->m_slots[door->m_link] != NULL) {
                total += flow(this, (CRoom*)m_map->m_slots[door->m_link], door->m_flags);
                valid++;
            }
            i++;
        } while (i < count);
    }
    int average = 0;
    if (valid != 0) {
        average = total / valid;
    }
    return average;
}

// Lets bacteria drift in from the room behind each door on one side.
// 0x0044abb0
void CRoom::SpreadBacteriaThroughDoors(CDoorArray* doors, CBacterium* bacteria)
{
    int count = doors->GetSize();
    int i = 0;
    if (0 < count && m_map != NULL) {
        do {
            CDoor* door = (*doors)[i];
            if (door != NULL && door->m_link >= 0 && door->m_link < 300 && m_map->m_slots[door->m_link] != NULL) {
                SpreadBacteria(this, (CRoom*)m_map->m_slots[door->m_link], door->m_flags, bacteria);
            }
            i++;
        } while (i < count);
    }
}

// Heat drawn in from a neighbour: proportional to the temperature difference and the door's permeability.
// LOGIC NOTE: the permeability is never taken as less than 26 (about 10%), so some heat leaks even through a closed
// door.
// 0x0044ac00
int __cdecl CRoom::HeatFlow(CRoom* room, CRoom* neighbour, BYTE permeability)
{
    if (permeability < 26) {
        permeability = 26;
    }
    return ((neighbour->m_value74 - room->m_value74) * permeability * 50) / 25500;
}

// Pressure drawn in from a neighbour: proportional to the difference and the door's permeability.
// 0x0044ac50
int __cdecl CRoom::PressureFlow(CRoom* room, CRoom* neighbour, BYTE permeability)
{
    return ((neighbour->m_value7d - room->m_value7d) * permeability * 50) / 25500;
}

// The wind through a door: the pressure difference scaled by permeability (up to twice the difference).
// 0x0044ac90
int __cdecl CRoom::WindFlow(CRoom* room, CRoom* neighbour, BYTE permeability)
{
    return ((neighbour->m_value7d - room->m_value7d) * permeability * 2) / 255;
}

// Light coming in from a neighbour: its light level scaled by the door's permeability.
// 0x0044acd0
int __cdecl CRoom::LightFlow(CRoom* room, CRoom* neighbour, BYTE permeability)
{
    return (neighbour->m_value8d * permeability) / 255;
}

// Radiation coming in from a neighbour, scaled by the door's permeability; as with heat, at least 13 (about 5%)
// gets through any door.
// 0x0044ad00
int __cdecl CRoom::RadiationFlow(CRoom* room, CRoom* neighbour, BYTE permeability)
{
    unsigned int p = permeability < 13 ? 13 : permeability;
    return (unsigned int)(neighbour->m_value95 * p) / 255;
}

// Copies up to 20 random bacteria from the neighbour into this room's set (more for more open doors). Each copied
// bacterium replaces the one at the same index.
// 0x0044ad40
void __cdecl CRoom::SpreadBacteria(CRoom* room, CRoom* neighbour, BYTE permeability, CBacterium* bacteria)
{
    unsigned int count = (unsigned int)(RandomRange(permeability + 1) * 20) / 255;
    if (count != 0) {
        do {
            // FIXED (was ORIGINAL QUIRK): removed discarded RandomRange(100) call.
            int i = RandomRange(100);
            bacteria[i].Copy(neighbour->m_bacteria[i]);
            count = count - 1;
        } while (count != 0);
    }
}

// Whether m_value54c is 1 or 2 (reported to the external tools with the room list).
// 0x0044ade0
BOOL CRoom::IsValue54cSet()
{
    if (m_value54c == 1 || m_value54c == 2) {
        return TRUE;
    }
    return FALSE;
}

// Moves m_value54c from 1 to 2 and returns TRUE, so each room is reported only once; FALSE otherwise.
// 0x0044ae00
BOOL CRoom::AdvanceValue54c()
{
    if (m_value54c == 1) {
        m_value54c = 2;
        return TRUE;
    }
    return FALSE;
}

// Sets m_value54c to 0.
// 0x0044ae20
void CRoom::SetValue54cTo0()
{
    m_value54c = 0;
}

// Sets m_value54c to 1.
// 0x0044ae30
void CRoom::SetValue54cTo1()
{
    m_value54c = 1;
}

// The room's name.
// 0x0044ae40
CString* CRoom::GetName()
{
    return &m_name;
}

// Finds the door on a side whose neighbouring room spans the given position (a y for the left and right sides, an x
// for the top and bottom). The position is first clamped to this room's own edge. NULL when there is none.
// 0x00449f30
CDoor* CRoom::DoorAt(int side, int position)
{
    if (side < 0 || side >= 4 || m_map == NULL) {
        return NULL;
    }
    if (side == 2 || side == 3) {
        if (position < m_rect.left) {
            position = m_rect.left;
        }
        if (m_rect.right <= position) {
            position = m_rect.right - 1;
        }
        WrapX(&position);
    } else {
        if (position < m_rect.top) {
            position = m_rect.top;
        }
        if (m_rect.bottom <= position) {
            position = m_rect.bottom - 1;
        }
    }
    int i = 0;
    int count = m_doors[side].GetSize();
    if (count < 1) {
        return NULL;
    }
    do {
        CDoor* door = m_doors[side][i];
        if (door != NULL && door->m_link >= 0 && door->m_link < 300) {
            CRoom* neighbour = (CRoom*)m_map->m_slots[door->m_link];
            if (neighbour != NULL) {
                if (side == 0 || side == 1) {
                    if (neighbour->GetRect()->top <= position && position < neighbour->GetRect()->bottom) {
                        return door;
                    }
                } else {
                    if (neighbour->GetRect()->left <= position && position < neighbour->GetRect()->right) {
                        return door;
                    }
                }
            }
        }
        i++;
    } while (i < count);
    return NULL;
}

// The distance from a position to one side of an object's bounding box, allowing for the world wrapping round
// (positive when the position is outside that side).
// 0x0044a180
int __cdecl CRoom::EdgeDistance(int side, Object* object, int position)
{
    if (object == NULL) {
        return 0x7fffffff;
    }
    RECT bound;
    object->GetBound(&bound);
    int x = position;
    int delta = bound.left - position;
    if (delta >= g_defaultEntityField10 / 2 || delta < -(g_defaultEntityField10 / 2)) {
        WrapRect(&bound);
        int half = g_defaultEntityField10 / 2;
        if (position >= half)
            x = position - half;
        else
            x = position + half;
    }
    switch (side) {
    case 0:
        return bound.left - x;
    case 1:
        return x - bound.right;
    case 2:
        return bound.top - position;
    case 3:
        return position - bound.bottom;
    }
    return 0x7fffffff;
}

// Finds the wall that stops movement from (x, y) towards a side: the floor rising on the left or right, the ceiling,
// or the floor below. Returns its position, or -1 when a door open to at least `threshold` lets the movement through.
// *permeability receives how open the floor or door is; *found whether the stop is the floor itself.
// 0x0044a240
int CRoom::FindWall(int x, int y, int side, int threshold, BYTE* permeability, BOOL* found)
{
    BOOL floor = side;  // RECONSTRUCTION NOTE: starts as `side` (non-zero for an unknown side), as in the original
    int edge = 0;
    int position = 0;

    switch (side) {
    case 0:
        edge = FindFloorLeft(x, y, &floor);
        position = y;
        break;
    case 1:
        edge = FindFloorRight(x, y, &floor);
        position = y;
        break;
    case 2:
        edge = m_rect.top;
        floor = FALSE;  // the ceiling: only its doors let through
        position = x;
        break;
    case 3:
        edge = GetFloorY(x, y, &floor, NULL);
        position = x;
        break;
    }
    if (floor && threshold > (int)m_value70) {
        // the floor stops it
        if (permeability != NULL) {
            *permeability = m_value70;
        }
    } else {
        // through a door when its permeability reaches the threshold (-1: no wall)
        CDoor* door = DoorAt(side, position);
        if (door != NULL) {
            if (permeability != NULL) {
                *permeability = door->m_flags;
            }
            if (threshold <= (int)door->m_flags) {
                edge = -1;
            }
        } else if (permeability != NULL) {
            *permeability = 0;
        }
    }
    if (found != NULL) {
        *found = floor;
    }
    return edge;
}

// Like GetEdge, and also reports how open that edge is: the floor's permeability when the floor is the edge,
// otherwise the permeability of the door at that place (0 for a solid wall).
// 0x0044a330
int CRoom::GetEdgePermeability(int x, int y, int side, BYTE* permeability, BOOL* found)
{
    int flag;
    int edge = GetEdge(x, y, side, &flag);
    if (permeability != NULL) {
        if (flag) {
            *permeability = *GetValue70();
        } else {
            CDoor* door = NULL;
            switch (side) {
            case 0:
            case 1:
                door = DoorAt(side, y);
                break;
            case 2:
            case 3:
                door = DoorAt(side, x);
                break;
            }
            if (door != NULL) {
                *permeability = door->m_flags;
            } else {
                *permeability = 0;
            }
        }
    }
    if (found != NULL) {
        *found = flag;
    }
    return edge;
}

// The position of the edge met moving from (x, y) towards a side: the floor rising on the left or right (else the
// wall), the ceiling, or the floor below. *found tells whether the floor was the edge.
// 0x0044a3d0
int CRoom::GetEdge(int x, int y, int side, BOOL* found)
{
    int flag = side;  // RECONSTRUCTION NOTE: as in FindWall, starts as `side`
    int edge = 0;
    switch (side) {
    case 0:
        edge = FindFloorLeft(x, y, &flag);
        break;
    case 1:
        edge = FindFloorRight(x, y, &flag);
        break;
    case 2:
        edge = m_rect.top;
        flag = 0;
        break;
    case 3:
        edge = GetFloorY(x, y, &flag, NULL);
        break;
    }
    if (found != NULL) {
        *found = flag;
    }
    return edge;
}

// The y of the floor at x, interpolated between floor points; *above tells whether y is above it, *hasFloor whether
// the room has any floor points.
// LOGIC NOTE: when x is outside every floor segment (or the room has no points) the answer is the room's bottom
// edge, and *above stays FALSE even when y is above that edge.
// 0x0044a460
int CRoom::GetFloorY(int x, int y, BOOL* above, BOOL* hasFloor)
{
    // x relative to the room, the short way round the world
    int left = m_rect.left;
    int half = g_defaultEntityField10 / 2;
    if (x - left >= half || x - left < -half) {
        x += x >= half ? -half : half;
        left += left < half ? half : -half;
    }
    int dx = x - left;
    // the floor's segment under x: its height above the bottom, interpolated
    int floor = m_rect.bottom;
    int count = m_points.m_nSize;
    BOOL isAbove = FALSE;
    for (int i = 0; i < count - 1; i++) {
        const CPoint& p = m_points.m_pData[i];
        const CPoint& q = m_points.m_pData[i + 1];
        if (p.x <= dx && dx < q.x) {
            int height = (int)((double)(q.y - p.y) / (double)(q.x - p.x) * (double)(dx - p.x));
            floor -= height + p.y;
            if (y < floor) {
                isAbove = TRUE;
            }
            break;
        }
    }
    if (above != NULL) {
        *above = isAbove;
    }
    if (hasFloor != NULL) {
        *hasFloor = count != 0;
    }
    return floor;
}

// The floor's slope at x, as -255 .. 255 (255 is a 45 degree rise to the right); 0 off the floor.
// FIXED (was ORIGINAL BUG): shift both x and m_rect.left by half a world when far apart (as GetFloorY does),
// so rooms crossing the world seam compute the right offset.
// 0x0044a570
int CRoom::GetFloorSlope(int x)
{
    int left = m_rect.left;
    int half = g_defaultEntityField10 / 2;
    if (x - left >= half || x - left < -half) {
        x += x >= half ? -half : half;
        left += left < half ? half : -half;
    }
    int dx = x - left;
    int segment = 0;
    int last = m_points.GetSize() - 1;
    if (last < 1) {
        return 0;
    }
    while (dx < m_points[segment].x || m_points[segment + 1].x <= dx) {
        segment = segment + 1;
        if (last <= segment) {
            return 0;
        }
    }
    // FIXED (was ORIGINAL QUIRK): removed unreachable `if (segment == -1)` check.
    CPoint p = m_points[segment];
    CPoint q = m_points[segment + 1];
    if (q.x == p.x) {
        return 0;
    }
    int slope = (int)((double)(q.y - p.y) / (double)(q.x - p.x) * 255.0);
    if (0xfe < slope) {
        return 0xff;
    }
    if (slope < -0xfe) {
        return -0xff;
    }
    return slope;
}

// Looking left from (x, y), finds where the floor rises to y's height (a wall made by the floor). Returns that x
// (with *found TRUE), or the room's left edge.
// FIXED (was ORIGINAL BUG): measure height as m_rect.bottom - y (matching FindFloorRight) instead of bottom - y - 1,
// and avoid division by zero on flat or vertical floor segments.
// 0x0044a660
int CRoom::FindFloorLeft(int x, int y, BOOL* found)
{
    if (found != NULL) {
        *found = FALSE;
    }
    int count = m_points.GetSize();
    BOOL above;
    GetFloorY(x, y, &above, NULL);
    int height = m_rect.bottom - y;
    int dx = x - m_rect.left;
    int edge = m_rect.left;
    if (count > 0 && above) {
        // the last point left of x as high as y: the floor rises to y on its segment
        int segment = -1;
        int last = count - 1;
        for (int i = 0; i < last && m_points[i].x <= dx; i++) {
            if (m_points[i].y >= height) {
                segment = i;
            }
        }
        if (segment != -1) {
            if (found != NULL) {
                *found = TRUE;
            }
            CPoint p = m_points[segment];
            CPoint q = m_points[segment + 1];
            if (q.y != p.y) {
                edge += (int)((double)(height - p.y) * (double)(q.x - p.x) / (double)(q.y - p.y)) + p.x;
            } else {
                edge += q.x;
            }
        }
    }
    WrapX(&edge);
    return edge;
}

// Looking right from (x, y), finds where the floor rises to y's height. Returns that x (with *found TRUE), or the
// room's right edge.
// 0x0044a760
int CRoom::FindFloorRight(int x, int y, BOOL* found)
{
    if (found != NULL) {
        *found = FALSE;
    }
    int count = m_points.GetSize();
    BOOL above;
    GetFloorY(x, y, &above, NULL);
    int edge = m_rect.right;
    int dx = x - m_rect.left;
    if (count > 0 && above) {
        // the first point right of x as high as y: the floor rises to y on the segment before it
        int height = m_rect.bottom - y;
        int segment = -1;
        for (int i = count - 1; i > 0 && m_points[i].x >= dx; i--) {
            if (height <= m_points[i].y) {
                segment = i;
            }
        }
        if (segment != -1) {
            if (found != NULL) {
                *found = TRUE;
            }
            CPoint p = m_points[segment - 1];
            CPoint q = m_points[segment];
            if (q.y != p.y) {
                edge = (int)((double)(height - p.y) * (double)(q.x - p.x) / (double)(q.y - p.y)) + p.x + m_rect.left;
            } else {
                edge = p.x + m_rect.left;
            }
        }
    }
    WrapX(&edge);
    return edge;
}

// Finds which side of the room the line from (x1, y1) to (x2, y2) leaves by and where (*position); used to follow
// a line of sight from room to room. Top or bottom is preferred when the line crosses both. Returns 4 (and
// position -1) when it crosses no edge. Handles rooms and lines that cross the world's wrap-round seam by moving
// everything half a world over and back.
// 0x0044ae50
int CRoom::FindExit(int x1, int y1, int x2, int y2, int* position)
{
    RECT rect = m_rect;
    BOOL wrapped;
    int half = g_defaultEntityField10 / 2;
    if ((x2 - x1 < half) && (-half <= x2 - x1)) {
        wrapped = FALSE;
    } else {
        wrapped = TRUE;
        WrapRect(&rect);
        half = g_defaultEntityField10 / 2;
        int adjust = half;
        if (half <= x1) {
            adjust = -half;
        }
        x1 = x1 + adjust;
        if (x2 < half) {
            x2 = x2 + half;
        } else {
            x2 = x2 - half;
        }
    }
    int horizontal = 4;
    int vertical = 4;
    if (x2 - x1 < 1) {
        if (x2 - x1 < 0) {
            horizontal = 0;
        }
    } else {
        horizontal = 1;
    }
    if (y2 - y1 < 1) {
        if (y2 - y1 < 0) {
            vertical = 2;
        }
    } else {
        vertical = 3;
    }
    int verticalHit = -1;
    int horizontalHit = -1;
    if (vertical != 4) {
        verticalHit = IntersectEdge(vertical, x1, y1, x2, y2, rect);
    }
    if (horizontal != 4) {
        horizontalHit = IntersectEdge(horizontal, x1, y1, x2, y2, rect);
    }
    if (verticalHit == -1) {
        if (horizontalHit == -1) {
            if (position != NULL) *position = -1;
            return 4;
        }
        if (position != NULL) *position = horizontalHit;
        return horizontal;
    }
    if (!wrapped) {
        if (position != NULL) *position = verticalHit;
        return vertical;
    }
    half = g_defaultEntityField10 / 2;
    if (verticalHit < half) {
        if (position != NULL) *position = verticalHit + half;
        return vertical;
    }
    if (position != NULL) *position = verticalHit - half;
    return vertical;
}
