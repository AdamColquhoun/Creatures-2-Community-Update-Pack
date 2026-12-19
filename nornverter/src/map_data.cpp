// NornVerter.exe's copy of the Creatures2.exe map data (the world's rooms); only construction, destruction and the
// serialization plumbing are linked (a loaded room refers to its map). Class declaration: src/map_data.h.
// Expanded from IMPLEMENT_SERIAL(MapData, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// Creatures2.exe 0x0042f930 scalar deleting destructor.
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
// RE_HOOK(CreateObject, 0x004089d0)
// RE_HOOK(GetRuntimeClass, 0x00408a30)
// RE_HOOK(MapData, 0x00408a80)
// RE_HOOK(~MapData, 0x00408ae0)
// (not linked into NornVerter.exe: Serialize, Creatures2.exe 0x0042f9d0)
// (not linked into NornVerter.exe: SetRunning, Creatures2.exe 0x0042fe70)
// (not linked into NornVerter.exe: IsRunning, Creatures2.exe 0x0042fe80)
// (not linked into NornVerter.exe: FindGroundY, Creatures2.exe 0x0042fe90)
// (not linked into NornVerter.exe: RoomIndexAt, Creatures2.exe 0x00430170)
// (not linked into NornVerter.exe: RoomAt, Creatures2.exe 0x004301e0)
// (not linked into NornVerter.exe: AdvanceTime, Creatures2.exe 0x00430210)
// (not linked into NornVerter.exe: UpdateRooms, Creatures2.exe 0x00430240)
// (not linked into NornVerter.exe: NewRoom, Creatures2.exe 0x004302b0)
// (not linked into NornVerter.exe: DeleteRoom, Creatures2.exe 0x00430360)
// (not linked into NornVerter.exe: ComputeLargestRoomArea, Creatures2.exe 0x00430530)
// (not linked into NornVerter.exe: CanSee, Creatures2.exe 0x00430580)
// RE_HOOK(operator>>, 0x00408a60)
// (not linked into NornVerter.exe: Update430080, Creatures2.exe 0x00430080)
// (not linked into NornVerter.exe: FindLiftDistance, Creatures2.exe 0x0042ff40)

static CRuntimeClass* __stdcall MapData_GetBaseClass()  // Creatures2.exe 0x0044b0d0 (shared; 0x00408a60 is the extraction operator)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass MapData::classMapData = {  // schema: the original's (VERSIONABLE_SCHEMA | 2); was 1 (linking)
    "MapData", sizeof(MapData), 0x80000002, &MapData::CreateObject, &MapData_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_MapData(RUNTIME_CLASS(MapData));

// MFC factory used when a map is read from an archive (no backing store).
// 0x004089d0
CObject* __stdcall MapData::CreateObject()
{
    return new MapData(0);
}

// Returns the MapData runtime class.
// 0x00408a30
CRuntimeClass* MapData::GetRuntimeClass() const
{
    return (CRuntimeClass*)&MapData::classMapData;
}

// An empty map: no rooms, time and date zero, running.
// 0x00408a80
// NornVerter.exe ignores withBacking: no backing store is acquired (Creatures2.exe acquires the 'Back' buffer)
MapData::MapData(int withBacking)
{
    m_field04 = 1;
    m_running = 1;
    m_timeOfDay = 0;
    m_day = 0;
    m_year = 0;
    m_count = 0;
    memset(m_slots, 0, sizeof(m_slots));
    m_backing = NULL;
}

// Releases the backing store and deletes every room.
// ORIGINAL BUG: in NornVerter.exe m_backing is always NULL, and ReleaseBacking reads its reference count before its
// NULL test, so deleting any MapData would crash.
// 0x00408ae0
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

// Loads a MapData pointer from an archive (MFC's standard extraction operator).
// 0x00408a60 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, MapData*& pOb)
{
    pOb = (MapData*)ar.ReadObject(RUNTIME_CLASS(MapData));
    return ar;
}

