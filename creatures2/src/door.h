// CDoor: one connection between two neighbouring rooms of the world map.
//
// Each room (CRoom, room.h) keeps a list of doors for each of its four sides. A door records which room
// lies on the other side and how easily objects and creatures can pass through (its permeability).
// The movement code (object.cpp) reads the permeability when something reaches a room wall, the room
// simulation (room.cpp) uses it to scale what flows between rooms (including bacteria), and the CAOS
// DOOR command reads or sets it (setting both sides of the connection).
//
// Related files: door.cpp (the members), room.h / room.cpp (the door lists, DoorAt, FindDoor, GetDoor),
// map_data.cpp, object.cpp, macro.cpp.
//
// Technical notes: Creatures2.exe class CDoor, a 12-byte saved object (a link number and a flags byte).
// The DECLARE_SERIAL members are written out by hand.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A door between two rooms (see the file header).
class CDoor : public CObject {  // vtable 0x00465b40, CRuntimeClass 0x00473720
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00449230
    static const CRuntimeClass classCDoor;            // 0x00473720 (its _GetBaseClass, 0x004492b0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00449290

    int m_link;         // +0x04  -1 when constructed; the map slot (room number) of the room on the other side
    BYTE m_flags;       // +0x08  0xff when constructed; the door's permeability (how easily things pass through)

    CDoor();                                          // 0x004493b0
    virtual void Serialize(CArchive& ar);             // 0x00449400, vtable +0x08
};
VALIDATE_SIZE(CDoor, 0x0c);
VALIDATE_OFFSET(CDoor, m_link, 0x04);
VALIDATE_OFFSET(CDoor, m_flags, 0x08);
