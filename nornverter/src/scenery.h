// NornVerter.exe's cut-down copy of Scenery from Creatures 2: a background decoration object drawn by one Entity
// sprite (m_part). Members are in src/scenery.cpp; the DECLARE_SERIAL members are written out. Creatures2.exe's Scenery
// (0x21c bytes) keeps m_part at +0x218; NornVerter.exe's Object is 8 bytes longer, so m_part is at +0x220.
// NornVerter.exe has none of Creatures2.exe's Init / movement members.
#pragma once
#include "object.h"
#include "entity.h"

// A single-sprite decoration object (see the file header).
class Scenery : public Object {  // vtable 0x00416adc, CRuntimeClass g_classScenery 0x0041a948, size 0x224
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a160 new Scenery
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a1c0 (the class record is g_classScenery,
                                                      // schema 0x80000002, base Object)

    Entity* m_part;  // +0x220  the sprite (deleted by the destructor; the constructor leaves it alone)

    Scenery();                                        // 0x0040b220 Object() only
    virtual ~Scenery();                               // vtable +0x04 (scalar deleting 0x0040b240), 0x0040b260 m_part deleted
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded with SimpleObject::Serialize)
};
VALIDATE_OFFSET(Scenery, m_part, 0x220);
VALIDATE_SIZE(Scenery, 0x224);
