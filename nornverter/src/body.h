// NornVerter.exe's copy of the Creatures2.exe body: the creature's torso, a body part with two blocks of 6 rows of
// 10 bytes (the x and y offsets of the six limb joints for each of its 10 frames). Members are in src/body.cpp;
// the DECLARE_SERIAL members are written out.
#pragma once
#include "body_part.h"

class Body : public BodyPart {  // vtable 0x004165e4, CRuntimeClass 0x0041a750
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00407310
    static const CRuntimeClass classBody;             // 0x0041a750 (its _GetBaseClass, 0x00407450, returns RUNTIME_CLASS(BodyPart))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00407390

    BYTE m_rowsA[6][10];    // +0x28  saved byte by byte, the two blocks interleaved row by row
    BYTE m_rowsB[6][10];    // +0x64

    Body() {}                                         // inline: BodyPart(), then the Body vtable (expanded in CreateObject)
    Body(const BYTE* rows, CObject* owner, BYTE flag, DWORD field0c);  // Creatures2.exe 0x0041dd50, rows points at 120 bytes
    virtual ~Body();                                  // vtable +0x04 (scalar deleting 0x00407370), body 0x00407b00: Unregister (empty)
    virtual void Serialize(CArchive& ar);             // 0x00407b20, vtable +0x08
};
VALIDATE_SIZE(Body, 0xa0);
VALIDATE_OFFSET(Body, m_rowsA, 0x28);
VALIDATE_OFFSET(Body, m_rowsB, 0x64);

CArchive& __stdcall operator>>(CArchive& ar, Body*& pOb);  // 0x004073c0 ReadObject(RUNTIME_CLASS(Body))
