// EcologyKit.exe: one room of the game world (the name is ours). CEcologySheet holds 300 of them at +0x19c
// (constructed by the eh vector constructor iterator in CEcologySheet's constructor 0x00405c50 with the implicit
// constructor 0x00409ed0, destroyed with 0x00409f00 in its destructor) and fills them from the game's room rectangles
// ("getb rrct", 0x004061a0). Members are in src/room.cpp. The field names are provisional (from 0x004061a0 and
// CWeatherPage's painting 0x0040a290): the families that use them confirm them.
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "layout_check.h"

// A room's id, its rectangle in world coordinates and its type (appears to be the room type the game
// reports, used to colour the weather map).
class Room {  // 0x1c bytes, vtable 0x0040ea04 (one slot: the scalar deleting destructor 0x00409ee0)
public:
    int m_id;      // +0x04
    CRect m_rect;  // +0x08 (CRect::NormalizeRect is called on it)
    int m_type;    // +0x18

    virtual ~Room();  // 0x00409f00
};
VALIDATE_SIZE(Room, 0x1c);
VALIDATE_OFFSET(Room, m_id, 0x4);
VALIDATE_OFFSET(Room, m_rect, 0x8);
VALIDATE_OFFSET(Room, m_type, 0x18);
