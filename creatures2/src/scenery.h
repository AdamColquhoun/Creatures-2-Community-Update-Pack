// Scenery: a fixed piece of decoration drawn over the background.
//
// Scenery is the simplest kind of object (family 1): one sprite (an Entity) with a position, a frame and
// a drawing plane, and no behaviour of its own beyond its scripts. Scenery objects are numbered separately
// from ordinary objects: their handles have the top bit set and are an index into g_handleObjects.
//
// Related files: scenery.cpp (the members), object.h (the base class, the virtual slots), entity.h (the
// sprite), object.cpp (the handle renumbering when scenery is removed), macro.cpp ("escn", scenery
// enumeration).
//
// Technical notes: Creatures2.exe class Scenery; an Object drawn by one Entity sprite (m_part). Scenery
// objects get a handle with the high bit (an index into g_handleObjects) and family 1. Members are in
// src/scenery.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "object.h"
#include "entity.h"

// A single-sprite decoration object (see the file header).
class Scenery : public Object {  // vtable 0x00464a40, CRuntimeClass g_classScenery 0x00472798, size 0x21c
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00437390
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004373f0 (the class record is g_classScenery,
                                                      // schema 0x80000002, base Object)

    Entity* m_part;  // +0x218  the sprite (deleted by the destructor)

    Scenery();                                                         // 0x0043ad00 Object(), Init, UpdateLimits
    Scenery(CGallery* gallery, BYTE frame, int x, int y, DWORD plane);  // 0x0043adb0 Object(gallery), Init, a new
                                                                       // Entity(plane, x, y, m_gallery, frame), UpdateLimits
    virtual ~Scenery();                               // vtable +0x04 (scalar deleting 0x0043ad90), body 0x0043ae50
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x00438330 Object::Serialize, then m_part
    void Init();                                      // 0x0043ac60 family 1, flags 0x10, no part, a g_handleObjects handle
    // Position and size queries and moves, all passed to the sprite (see object.h for the slot meanings:
    // 0x68 move by, 0x70 / 0x78 move to (0x78 also redraws), 0x94 plane, 0xa0 / 0xa4 x / y, 0xa8 / 0xac size).
    virtual void Slot68(int dx, int dy);              // 0x0043af00 m_part->MoveBy
    virtual void Slot70(int x, int y);                // 0x0043aee0 m_part->SetPosition
    virtual void Slot78(int x, int y);                // 0x0043af20 m_part->SetPosition, the old and new bound redrawn
    virtual void GetBound(RECT* rect);                // 0x0043c3d0 the part's bound (empty without a part)
    virtual int Slot94();                             // 0x0043c400 the plane's low word
    virtual int Slota0();                             // 0x0043ad50 the part's x
    virtual int Slota4();                             // 0x0043b410 the part's y
    virtual int Slota8();                             // 0x0043ad60 the frame's width
    virtual int Slotac();                             // 0x0043b420 the frame's height
};
VALIDATE_OFFSET(Scenery, m_part, 0x218);
VALIDATE_SIZE(Scenery, 0x21c);
