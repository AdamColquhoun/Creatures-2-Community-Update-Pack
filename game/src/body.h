// Creatures2.exe body: the torso sprite of a creature, the part every limb chain hangs from.
//
// On top of BodyPart it holds the torso's six joints (where the head, the two legs, the two arms and the tail attach)
// for each of its 10 frames: two blocks of 6 rows of 10 bytes, the x offsets and the y offsets. The joints come from
// the body's .ATT file (LoadBodyJoints in src/skeleton.cpp); Skeleton::Layout places the limbs on them.
//
// Related files: src/body_part.h (the base), src/limb.h, src/skeleton.h.
// Members are in src/body.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "body_part.h"

// The creature's torso with its six attachment points.
class Body : public BodyPart {  // vtable 0x00463c88, CRuntimeClass 0x00471600
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0041ce00
    static const CRuntimeClass classBody;             // 0x00471600 (its _GetBaseClass, 0x0041cdd0, returns RUNTIME_CLASS(BodyPart))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0041ce80

    // [joint][frame]: joint i is where limb chain i (Skeleton::m_limbs[i]) attaches, relative to the body's top left
    BYTE m_rowsA[6][10];    // +0x28  saved byte by byte, the two blocks interleaved row by row; the joints' x offsets
    BYTE m_rowsB[6][10];    // +0x64  the joints' y offsets

    Body() {}                                         // inline: BodyPart(), then the Body vtable (expanded in CreateObject)
    Body(const BYTE* rows, CObject* owner, BYTE flag, DWORD field0c);  // 0x0041dd50, rows points at 120 bytes
    virtual ~Body();                                  // vtable +0x04 (scalar deleting 0x0041ce60), body 0x0041dd90
    virtual void Serialize(CArchive& ar);             // 0x0041ddf0, vtable +0x08
};
VALIDATE_SIZE(Body, 0xa0);
VALIDATE_OFFSET(Body, m_rowsA, 0x28);
VALIDATE_OFFSET(Body, m_rowsB, 0x64);

CArchive& __stdcall operator>>(CArchive& ar, Body*& pOb);  // 0x0041ceb0 ReadObject(RUNTIME_CLASS(Body))
