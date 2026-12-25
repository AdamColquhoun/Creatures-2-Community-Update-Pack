// NornVerter.exe's copy of CRoom (one room of the world map) from Creatures 2. Class declaration and overview:
// src/room.h. NornVerter.exe links only the factory, the default constructor, the destructor and Serialize.
// Expanded from IMPLEMENT_SERIAL(CRoom, CObject, VERSIONABLE_SCHEMA | 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit), Creatures2.exe 0x004495e0
// scalar deleting destructor, 0x0040e0d0 / 0x0040e0f0 the CDoorArray constructor / scalar deleting destructor,
// Creatures2.exe 0x00449f09 / Creatures2.exe 0x0044a152 the code after the catch blocks of GetDoor / GetPoint. UpdateProperties passes the static
// flows (HeatFlow .. RadiationFlow) to AverageOverDoors as function pointers. Library code: 0x00413716 / 0x00413798
// (vector constructor / destructor helpers), Creatures2.exe 0x004427a0 CArray<CPoint, CPoint&>::SetSize, 0x0040bc10 its Serialize.
#include <windows.h>
#include "room.h"
#include "map_data.h"
#include "random.h"
#include "world_geometry.h"
#include "object.h"

// RE_CLASS(CRoom)
// RE_HOOK(CreateObject, 0x0040ddd0)
// RE_HOOK(GetRuntimeClass, 0x0040de30)
// (not linked into NornVerter.exe: OppositeSide, Creatures2.exe 0x00449370)
// RE_HOOK(CRoom, 0x0040df90)
// (not linked into NornVerter.exe: CRoom, Creatures2.exe 0x00449640)
// RE_HOOK(~CRoom, 0x0040e110)
// RE_HOOK(Serialize, 0x0040e1c0)
// (not linked into NornVerter.exe: GetRect, Creatures2.exe 0x00449d20)
// (not linked into NornVerter.exe: GetType, Creatures2.exe 0x00449d30)
// (not linked into NornVerter.exe: GetValue70, Creatures2.exe 0x00449d40)
// (not linked into NornVerter.exe: GetValue72, Creatures2.exe 0x00449d50)
// (not linked into NornVerter.exe: GetValue71, Creatures2.exe 0x00449d60)
// (not linked into NornVerter.exe: GetValue74, Creatures2.exe 0x00449d70)
// (not linked into NornVerter.exe: GetValue78, Creatures2.exe 0x00449d80)
// (not linked into NornVerter.exe: GetValue7d, Creatures2.exe 0x00449d90)
// (not linked into NornVerter.exe: GetValue88, Creatures2.exe 0x00449da0)
// (not linked into NornVerter.exe: GetPoint80, Creatures2.exe 0x00449db0)
// (not linked into NornVerter.exe: GetValue8d, Creatures2.exe 0x00449dd0)
// (not linked into NornVerter.exe: GetValue90, Creatures2.exe 0x00449de0)
// (not linked into NornVerter.exe: GetValue95, Creatures2.exe 0x00449df0)
// (not linked into NornVerter.exe: GetValue98, Creatures2.exe 0x00449e00)
// (not linked into NornVerter.exe: GetBacteria, Creatures2.exe 0x00449e10)
// (not linked into NornVerter.exe: GetDoorCount, Creatures2.exe 0x00449e20)
// (not linked into NornVerter.exe: FindDoor, Creatures2.exe 0x00449e30)
// (not linked into NornVerter.exe: GetDoor, Creatures2.exe 0x00449e80)
// (not linked into NornVerter.exe: ClearDoors, Creatures2.exe 0x0044a040)
// (not linked into NornVerter.exe: GetPointCount, Creatures2.exe 0x0044a0c0)
// (not linked into NornVerter.exe: GetPoint, Creatures2.exe 0x0044a0d0)
// (not linked into NornVerter.exe: ClearPoints, Creatures2.exe 0x0044a870)
// (not linked into NornVerter.exe: UpdateProperties, Creatures2.exe 0x0044a8a0)
// (not linked into NornVerter.exe: ApplyProperties, Creatures2.exe 0x0044aaa0)
// (not linked into NornVerter.exe: AverageOverDoors, Creatures2.exe 0x0044ab60)
// (not linked into NornVerter.exe: SpreadBacteriaThroughDoors, Creatures2.exe 0x0044abb0)
// (not linked into NornVerter.exe: HeatFlow, Creatures2.exe 0x0044ac00)
// (not linked into NornVerter.exe: PressureFlow, Creatures2.exe 0x0044ac50)
// (not linked into NornVerter.exe: WindFlow, Creatures2.exe 0x0044ac90)
// (not linked into NornVerter.exe: LightFlow, Creatures2.exe 0x0044acd0)
// (not linked into NornVerter.exe: RadiationFlow, Creatures2.exe 0x0044ad00)
// (not linked into NornVerter.exe: SpreadBacteria, Creatures2.exe 0x0044ad40)
// (not linked into NornVerter.exe: IsValue54cSet, Creatures2.exe 0x0044ade0)
// (not linked into NornVerter.exe: AdvanceValue54c, Creatures2.exe 0x0044ae00)
// (not linked into NornVerter.exe: SetValue54cTo0, Creatures2.exe 0x0044ae20)
// (not linked into NornVerter.exe: SetValue54cTo1, Creatures2.exe 0x0044ae30)
// (not linked into NornVerter.exe: GetName, Creatures2.exe 0x0044ae40)
// (not linked into NornVerter.exe: DoorAt, Creatures2.exe 0x00449f30)
// (not linked into NornVerter.exe: EdgeDistance, Creatures2.exe 0x0044a180)
// (not linked into NornVerter.exe: FindWall, Creatures2.exe 0x0044a240)
// (not linked into NornVerter.exe: GetEdgePermeability, Creatures2.exe 0x0044a330)
// (not linked into NornVerter.exe: GetEdge, Creatures2.exe 0x0044a3d0)
// (not linked into NornVerter.exe: GetFloorY, Creatures2.exe 0x0044a460)
// (not linked into NornVerter.exe: GetFloorSlope, Creatures2.exe 0x0044a570)
// (not linked into NornVerter.exe: FindFloorLeft, Creatures2.exe 0x0044a660)
// (not linked into NornVerter.exe: FindFloorRight, Creatures2.exe 0x0044a760)
// (not linked into NornVerter.exe: FindExit, Creatures2.exe 0x0044ae50)
// RE_HOOK(operator>>, 0x0040de60)

// The largest room area of the map (at least 1); declared for the Creatures 2 code, unused here.
int g_largestRoomArea = 1;  // Creatures2.exe 0x00473750 (set by the map from its rooms' rectangles)

// MFC class record (IMPLEMENT_SERIAL, schema 1, versionable), named CObject as its base by 0x00401090, the base-class
// function the class records share, and registered with MFC as in Creatures2.exe. Added for linking: the record is
// data in the original.
static CRuntimeClass* __stdcall CRoom_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}
const CRuntimeClass CRoom::classCRoom = {  // 0x0041ac40
    "CRoom", sizeof(CRoom), 0x80000001, &CRoom::CreateObject, &CRoom_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRoom(RUNTIME_CLASS(CRoom));

// Makes an empty room when one is read from a saved world.
// 0x0040ddd0
CObject* __stdcall CRoom::CreateObject()
{
    return new CRoom;
}

// MFC run-time type information.
// 0x0040de30
CRuntimeClass* CRoom::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRoom::classCRoom;
}

// Reads a room pointer from a saved file (MFC's typed extraction operator).
// 0x0040de60 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CRoom*& pOb)
{
    pOb = (CRoom*)ar.ReadObject(RUNTIME_CLASS(CRoom));
    return ar;
}

// An empty room with mid-range environment values and no doors, floor or map.
// 0x0040df90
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
    m_value95 = 0x7f;
    m_value94 = 0x7f;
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

// Deletes every CDoor owned by the room's four door arrays before member and base destruction.
// FIXED (was ORIGINAL QUIRK): free the CDoor objects held by m_doors so destroying a room does not leak them.
// 0x0040e110
CRoom::~CRoom()
{
    for (int side = 0; side < 4; side++) {
        while (m_doors[side].GetSize() != 0) {
            CDoor* door = m_doors[side][0];
            m_doors[side].RemoveAt(0);
            delete door;
        }
    }
}

// Saves or loads the room. Only the current environment values are kept; the "next" values (m_value73, 7c, 8c,
// 94) are worked out again on the next update.
// 0x0040e1c0
void CRoom::Serialize(CArchive& ar)
{
    int i;
    if (ar.IsStoring()) {
        int iValue;
        BYTE bValue;
        // m_id
        iValue = m_id;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        ar.WriteObject(m_map);
        ar.Write(&m_rect, sizeof(RECT));
        for (i = 0; i < 4; i++) {
            CObArray* doors = &m_doors[i];
            doors->Serialize(ar);
        }
        // m_type
        iValue = m_type;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        // m_value70
        bValue = m_value70;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = bValue;
        ar.m_lpBufCur += 1;
        // m_value72
        bValue = m_value72;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = bValue;
        ar.m_lpBufCur += 1;
        // m_value71
        bValue = m_value71;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = bValue;
        ar.m_lpBufCur += 1;
        // m_value74
        bValue = m_value74;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = bValue;
        ar.m_lpBufCur += 1;
        // m_value78
        iValue = m_value78;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        // m_value7d
        bValue = m_value7d;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = bValue;
        ar.m_lpBufCur += 1;
        // m_value88
        iValue = m_value88;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        POINT point = m_point80;
        ar.Write(&point, 8);
        // m_value8d
        bValue = m_value8d;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = bValue;
        ar.m_lpBufCur += 1;
        // m_value90
        iValue = m_value90;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        // m_value95
        bValue = m_value95;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = bValue;
        ar.m_lpBufCur += 1;
        // m_value98
        iValue = m_value98;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        for (i = 0; i < 100; i++) {
            CObject* bacterium = &m_bacteria[i];
            bacterium->Serialize(ar);
        }
        CObject* points = &m_points;
        points->Serialize(ar);
        // m_value54c
        iValue = m_value54c;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        ar << m_name;
        // m_value568
        iValue = m_value568;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = iValue;
        ar.m_lpBufCur += 4;
        return;
    }
    ar >> m_id;                       // out-of-line int extractor (0x00402480)
    ar >> m_map;                      // operator>>(CArchive&, MapData*&) (0x00408a60)
    ar.Read(&m_rect, sizeof(RECT));
    for (i = 0; i < 4; i++) {
        CObArray* doors = &m_doors[i];
        doors->Serialize(ar);
    }
    // m_type
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_type = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;
    // m_value70
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_value70 = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;
    // m_value72
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_value72 = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;
    // m_value71
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_value71 = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;
    // m_value74
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_value74 = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;
    ar >> m_value78;                  // 0x00402480
    // m_value7d
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_value7d = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;
    ar >> m_value88;                  // 0x00402480
    ar.Read(&m_point80, 8);
    // m_value8d
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_value8d = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;
    ar >> m_value90;                  // 0x00402480
    (ar >> m_value95) >> m_value98;   // 0x00402440 (BYTE, returns archive), then 0x00402480
    for (i = 0; i < 100; i++) {
        CObject* bacterium = &m_bacteria[i];
        bacterium->Serialize(ar);
    }
    CObject* points = &m_points;
    points->Serialize(ar);
    ar >> m_value54c;                 // 0x00402480
    ar >> m_name;
    ar >> m_value568;                 // 0x00402480
}

