// NornVerter.exe's cut-down copy of SimpleObject from Creatures 2: a world object drawn by one Entity sprite (m_part),
// with a per-state table and two outline point arrays; toys, food and the hand derive from it. Members are in
// src/simple_object.cpp; the DECLARE_SERIAL members are written out. Every field lies 8 bytes later than in
// Creatures2.exe (0x24c bytes there), as NornVerter.exe's Object is 0x220 bytes. NornVerter.exe's SimpleObject saves
// nothing of its own (Serialize is empty) and has none of Creatures2.exe's movement, message or animation members.
#pragma once
#include "object.h"
#include "entity.h"
#include "room.h"

// A one-sprite world object (in Creatures 2: one that scripts can activate and the hand or creatures can carry).
class SimpleObject : public Object {  // vtable 0x00416af4, CRuntimeClass 0x0041a960, size 0x254
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a1f0 new SimpleObject
    static const CRuntimeClass classSimpleObject;     // 0x0041a960 (schema 0x80000002; its _GetBaseClass, 0x0040e890,
                                                      // returns RUNTIME_CLASS(Object))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a250

    Entity* m_part;           // +0x220  the sprite
    DWORD m_plane;            // +0x224  the plane
    BYTE m_bytes220[4];       // +0x228  per state (Creatures2.exe +0x220); Init: 0xff, 0xff, 0xff, 0
    CPointArray m_outlineA;   // +0x22c  (CArray<CPoint> vtable 0x00416b0c)
    CPointArray m_outlineB;   // +0x240

    SimpleObject();                                   // 0x0040b350 Object(), the outlines, Init(0)
    // vtable +0x04 (scalar deleting 0x0040b3e0), 0x0040b400 m_part deleted; the outline arrays free their data, then ~Object
    virtual ~SimpleObject();
    // vtable +0x08, 0x0040b070 empty (the same `ret 4` serves the Serialize slot of Scenery, PointerTool, CallButton, Bubble,
    // CompoundObject, Vehicle, Lift, Blackboard, CompoundBubble and CBacterium)
    virtual void Serialize(CArchive& ar);
    // 0x0040b2d0 no part, family 2 (classifier 2, 0, 0, 0), plane 0, the plane table 0xff, 0xff, 0xff, 0; the outline size
    // (Creatures2.exe's BuildOutline argument) is not used
    void Init(int outline);
};
VALIDATE_OFFSET(SimpleObject, m_part, 0x220);
VALIDATE_OFFSET(SimpleObject, m_plane, 0x224);
VALIDATE_OFFSET(SimpleObject, m_bytes220, 0x228);
VALIDATE_OFFSET(SimpleObject, m_outlineA, 0x22c);
VALIDATE_OFFSET(SimpleObject, m_outlineB, 0x240);
VALIDATE_SIZE(SimpleObject, 0x254);
CArchive& __stdcall operator>>(CArchive& ar, SimpleObject*& pOb);  // 0x0040a280 ReadObject(RUNTIME_CLASS(SimpleObject))
