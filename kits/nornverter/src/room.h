// NornVerter.exe's copy of CRoom from Creatures 2: one rectangular room of the world map, with doors on its four
// sides, environment values (heat, pressure, light, radiation) that flow between rooms, 100 bacteria, a sloping floor
// (a list of points) and a name. 0x56c bytes, the same layout as Creatures2.exe's. NornVerter.exe links only the
// factory, the default constructor, the destructor and Serialize; the other members below are Creatures2.exe's and
// are declared only. Members are in src/room.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"
#include "bacterium.h"
#include "door.h"

class Object;

class MapData;

// the doors on one side of a room; vtable 0x00416dac (inline constructor 0x0040e0d0, scalar deleting destructor 0x0040e0f0)
typedef CTypedPtrArray<CObArray, CDoor*> CDoorArray;

// the floor points of a room: CArray<CPoint, CPoint&> itself, as in Creatures2.exe (vtable 0x00416b0c; SetSize Creatures2.exe
// 0x004427a0; its Serialize 0x0040bc10 is out-of-line template code, bound by replay/template_addrs.tsv, not reconstructed)
#ifdef _MSC_VER
// the plain instantiation, as in the original (F1b, xpvalidate/NOTES.md); its Serialize is CArray's
typedef CArray<CPoint, CPoint&> CPointArray;
#else
class CPointArray : public CArray<CPoint, CPoint&> {   // the behaviour gates' build (no MSVC ABI): a named Serialize
public:
    virtual void Serialize(CArchive& ar);  // 0x0040bc10
};
#endif

// One room of the world: rectangle, doors, floor, environment and bacteria.
class CRoom : public PersistentObject {  // vtable 0x00416d98, CRuntimeClass 0x0041ac40
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040ddd0
    static const CRuntimeClass classCRoom;            // 0x0041ac40 (schema 0x80000001; its _GetBaseClass, Creatures2.exe 0x0044b0d0,
                                                      // returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040de30

    int m_id;                  // +0x04  -1 at first
    MapData* m_map;            // +0x08
    RECT m_rect;               // +0x0c
    CDoorArray m_doors[4];     // +0x1c  by side (OppositeSide pairs 0-1 and 2-3); vtable 0x00416dac
    int m_type;                // +0x6c  -1 at first
    BYTE m_value70;            // +0x70  0x7e at first
    BYTE m_value71;            // +0x71
    BYTE m_value72;            // +0x72
    BYTE m_value73;            // +0x73  0x7f at first (the constructor with values sets it and m_value74 alike);
                               //        the next m_value74 (heat), computed by UpdateProperties
    BYTE m_value74;            // +0x74  0x7f at first; heat, flows through doors (HeatFlow)
    int m_value78;             // +0x78  heat source
    BYTE m_value7c;            // +0x7c  0x7f at first (with m_value7d); the next m_value7d
    BYTE m_value7d;            // +0x7d  0x7f at first; pressure, flows through doors (PressureFlow, WindFlow)
    POINT m_point80;           // +0x80  saved as 8 raw bytes; the wind (pressure differences, side 0 - 1 and 2 - 3)
    int m_value88;             // +0x88  pressure source
    BYTE m_value8c;            // +0x8c  the next m_value8d (not saved)
    BYTE m_value8d;            // +0x8d  0x7f at first; light (LightFlow)
    int m_value90;             // +0x90  light source (the light never drops below it)
    BYTE m_value94;            // +0x94  the next m_value95 (not saved)
    BYTE m_value95;            // +0x95  0x7f at first; radiation (RadiationFlow)
    int m_value98;             // +0x98  radiation source
    CBacterium m_bacteria[100];  // +0x9c
    int m_value54c;            // +0x54c  0, 1 or 2 (SetValue54cTo0 / SetValue54cTo1 / AdvanceValue54c)
    CPointArray m_points;      // +0x550
    CString m_name;            // +0x564
    int m_value568;            // +0x568  1 at first

    CRoom();                                          // 0x0040df90
    CRoom(int id, MapData* map, int left, int top, int right, int bottom, int type, BYTE value70, BYTE value72,
          BYTE value71, BYTE value73, int value78, BYTE value7c, int value88, BYTE value8d, int value90, BYTE value95,
          int value98);                               // Creatures2.exe 0x00449640
    virtual ~CRoom();                                 // 0x0040e110 empty body (scalar deleting destructor 0x0040e0b0)
    virtual void Serialize(CArchive& ar);             // 0x0040e1c0, vtable +0x08

    static int __cdecl OppositeSide(int side);        // Creatures2.exe 0x00449370: 0 <-> 1, 2 <-> 3, anything else 4
    RECT* GetRect();                                  // Creatures2.exe 0x00449d20
    int* GetType();                                   // Creatures2.exe 0x00449d30
    BYTE* GetValue70();                               // Creatures2.exe 0x00449d40
    BYTE* GetValue72();                               // Creatures2.exe 0x00449d50
    BYTE* GetValue71();                               // Creatures2.exe 0x00449d60
    BYTE* GetValue74();                               // Creatures2.exe 0x00449d70
    int* GetValue78();                                // Creatures2.exe 0x00449d80
    BYTE* GetValue7d();                               // Creatures2.exe 0x00449d90
    int* GetValue88();                                // Creatures2.exe 0x00449da0
    void GetPoint80(POINT* out);                      // Creatures2.exe 0x00449db0
    BYTE* GetValue8d();                               // Creatures2.exe 0x00449dd0
    int* GetValue90();                                // Creatures2.exe 0x00449de0
    BYTE* GetValue95();                               // Creatures2.exe 0x00449df0
    int* GetValue98();                                // Creatures2.exe 0x00449e00
    CBacterium* GetBacteria();                        // Creatures2.exe 0x00449e10
    int GetDoorCount(int side);                       // Creatures2.exe 0x00449e20
    CDoor* FindDoor(int side, int link);              // Creatures2.exe 0x00449e30: the first door on that side with m_link == link
    CDoor* GetDoor(int side, int* index);             // Creatures2.exe 0x00449e80: appends a new CDoor when *index is past the end
    void ClearDoors(int side);                        // Creatures2.exe 0x0044a040
    int GetPointCount();                              // Creatures2.exe 0x0044a0c0
    CPoint* GetPoint(int* index);                     // Creatures2.exe 0x0044a0d0: appends an (uninitialised) point when *index is past the end

    void ClearPoints();                               // Creatures2.exe 0x0044a870: m_points.RemoveAll() (inline)
    void UpdateProperties(int season, int timeOfDay); // Creatures2.exe 0x0044a8a0: computes m_value73 / 7c / 8c / 94, spreads bacteria
    void ApplyProperties();                           // Creatures2.exe 0x0044aaa0: copies the next values, computes the wind
    // the average of flow(this, neighbour, door flags) over the doors on one side (0 without doors); the neighbour is
    // m_map->m_slots[door->m_link]
    int AverageOverDoors(CDoorArray* doors, int (__cdecl* flow)(CRoom*, CRoom*, BYTE));  // Creatures2.exe 0x0044ab60
    void SpreadBacteriaThroughDoors(CDoorArray* doors, CBacterium* bacteria);              // Creatures2.exe 0x0044abb0
    static int __cdecl HeatFlow(CRoom* room, CRoom* neighbour, BYTE permeability);       // Creatures2.exe 0x0044ac00
    static int __cdecl PressureFlow(CRoom* room, CRoom* neighbour, BYTE permeability);   // Creatures2.exe 0x0044ac50
    static int __cdecl WindFlow(CRoom* room, CRoom* neighbour, BYTE permeability);       // Creatures2.exe 0x0044ac90
    static int __cdecl LightFlow(CRoom* room, CRoom* neighbour, BYTE permeability);      // Creatures2.exe 0x0044acd0
    static int __cdecl RadiationFlow(CRoom* room, CRoom* neighbour, BYTE permeability);  // Creatures2.exe 0x0044ad00
    // copies RandomRange(permeability + 1) * 20 / 255 random bacteria of the neighbour into bacteria (room unused)
    static void __cdecl SpreadBacteria(CRoom* room, CRoom* neighbour, BYTE permeability, CBacterium* bacteria);  // Creatures2.exe 0x0044ad40
    BOOL IsValue54cSet();                             // Creatures2.exe 0x0044ade0: m_value54c is 1 or 2
    BOOL AdvanceValue54c();                           // Creatures2.exe 0x0044ae00: 1 -> 2 (TRUE), otherwise FALSE
    void SetValue54cTo0();                            // Creatures2.exe 0x0044ae20
    void SetValue54cTo1();                            // Creatures2.exe 0x0044ae30
    CString* GetName();                               // Creatures2.exe 0x0044ae40

    // geometry: sides 0 left, 1 right (positions are y), 2 top, 3 bottom (positions are x); the floor is m_points,
    // x from m_rect.left, y up from m_rect.bottom; the world wraps around horizontally (src/world_geometry.h)
    CDoor* DoorAt(int side, int position);            // Creatures2.exe 0x00449f30: the door whose neighbour spans the (clamped) position
    int GetEdge(int x, int y, int side, BOOL* found);  // Creatures2.exe 0x0044a3d0
    int GetEdgePermeability(int x, int y, int side, BYTE* permeability, BOOL* found);  // Creatures2.exe 0x0044a330
    int FindWall(int x, int y, int side, int threshold, BYTE* permeability, BOOL* found);  // Creatures2.exe 0x0044a240
    int GetFloorY(int x, int y, BOOL* above, BOOL* hasFloor);  // Creatures2.exe 0x0044a460
    int GetFloorSlope(int x);                         // Creatures2.exe 0x0044a570: -255 .. 255
    int FindFloorLeft(int x, int y, BOOL* found);     // Creatures2.exe 0x0044a660
    int FindFloorRight(int x, int y, BOOL* found);    // Creatures2.exe 0x0044a760
    int FindExit(int x1, int y1, int x2, int y2, int* position);  // Creatures2.exe 0x0044ae50: the side the segment leaves through
    static int __cdecl EdgeDistance(int side, Object* object, int position);  // Creatures2.exe 0x0044a180: from position to a side of
        // the object's bounding rectangle (0 left: left - x, 1 right: x - right, 2 top: top - position, 3 bottom:
        // position - bottom, other sides 0x7fffffff); x is position, half a world away when the rectangle is wrapped
};

extern int g_largestRoomArea;                         // Creatures2.exe 0x00473750: the largest room area of the map (at least 1)
extern const int g_outdoorHeat[4][5];                 // Creatures2.exe 0x00465a4c: heat added to type 1 rooms by [season][timeOfDay]
VALIDATE_SIZE(CRoom, 0x56c);
VALIDATE_OFFSET(CRoom, m_id, 0x04);
VALIDATE_OFFSET(CRoom, m_rect, 0x0c);
VALIDATE_OFFSET(CRoom, m_doors, 0x1c);
VALIDATE_OFFSET(CRoom, m_type, 0x6c);
VALIDATE_OFFSET(CRoom, m_value78, 0x78);
VALIDATE_OFFSET(CRoom, m_point80, 0x80);
VALIDATE_OFFSET(CRoom, m_value88, 0x88);
VALIDATE_OFFSET(CRoom, m_value8d, 0x8d);
VALIDATE_OFFSET(CRoom, m_value95, 0x95);
VALIDATE_OFFSET(CRoom, m_value98, 0x98);
VALIDATE_OFFSET(CRoom, m_bacteria, 0x9c);
VALIDATE_OFFSET(CRoom, m_value54c, 0x54c);
VALIDATE_OFFSET(CRoom, m_points, 0x550);
VALIDATE_OFFSET(CRoom, m_name, 0x564);
VALIDATE_OFFSET(CRoom, m_value568, 0x568);

// IMPLEMENT_SERIAL's extraction operator (Creatures2.exe 0x00449350)
CArchive& __stdcall operator>>(CArchive& ar, CRoom*& pOb);
