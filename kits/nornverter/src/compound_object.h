// NornVerter.exe's copy of the Creatures2.exe compound object: an Object made of up to 10 sprites (part 0 is the main one, the
// others at offsets from it), with 6 hotspot rectangles and 6 functions that tie a hotspot to an activate message.
// Vehicle, Lift, Blackboard and CompoundBubble derive from it. Members are in src/compound_object.cpp; the
// DECLARE_SERIAL members are written out. Every field lies 8 bytes later than in Creatures2.exe (0x32c bytes there);
// NornVerter.exe has only the constructor, destructor and Init of it (its Serialize is empty).
#pragma once
#include "object.h"
#include "entity.h"

struct CompoundPart {     // 12 bytes
    Entity* entity;       // +0x00  NULL when unused
    int x;                // +0x04  the offset from part 0
    int y;                // +0x08
};

class CompoundObject : public Object {  // vtable 0x00416b80, CRuntimeClass 0x0041a9d8, size 0x334
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a4e0 new CompoundObject
    static const CRuntimeClass classCompoundObject;   // 0x0041a9d8 (schema 0x80000002; its _GetBaseClass, 0x0040e890,
                                                      // is folded with Object::GetRuntimeClass)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a770

    int m_partCount;                // +0x220
    CompoundPart m_parts[10];       // +0x224
    RECT m_hotspots[6];             // +0x29c  relative to part 0's position (left -1: unused)
    int m_functionHotspot[6];       // +0x2fc  the hotspot of each function (-1: none)
    int m_functionMessage[6];       // +0x314  the activate message of each function (0, 1, 2, 0, 1, 2 at first)
    BYTE m_functionFlags[6];        // +0x32c  1: creatures may use it, 2: the pointer may (1, 1, 1, 2, 2, 2 at first)
    BYTE m_padding332[2];           // +0x332  MSVC's tail padding, explicit so derived classes start at 0x334 on every ABI

    CompoundObject();                                 // 0x0040b820 Object(), Init
    virtual ~CompoundObject();                        // vtable +0x04 (scalar deleting 0x0040b870), 0x0040b890 empty
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded with SimpleObject::Serialize)
    // 0x0040b740 the classifier (3, 0, 0, 0), no parts, hotspots and functions unused, the default messages and flags
    void Init();
};
VALIDATE_OFFSET(CompoundObject, m_partCount, 0x220);
VALIDATE_OFFSET(CompoundObject, m_parts, 0x224);
VALIDATE_OFFSET(CompoundObject, m_hotspots, 0x29c);
VALIDATE_OFFSET(CompoundObject, m_functionHotspot, 0x2fc);
VALIDATE_OFFSET(CompoundObject, m_functionMessage, 0x314);
VALIDATE_OFFSET(CompoundObject, m_functionFlags, 0x32c);
VALIDATE_SIZE(CompoundObject, 0x334);
