// Creatures2.exe limb: one segment of a creature's limb chain (the head, a thigh, shin or foot, an upper or lower arm,
// a piece of tail).
//
// A limb is a body part that knows the next segment down the chain (m_link) and, for each of its 10 frames, where
// it joins its parent (the start point) and where the next segment joins it (the end point). The points come from the
// part's .ATT file (LoadLimbJoints in src/skeleton.cpp). Skeleton::Layout lines the segments up end to start.
// The head is a chain of one limb and also shows the facial expression (SetFace).
//
// Related files: src/body_part.h (the base), src/body.h, src/skeleton.h.
// Members are in src/limb.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "body_part.h"

// One segment of a limb chain, with its joint points per frame.
class Limb : public BodyPart {  // vtable 0x00463ca0, CRuntimeClass 0x00471618
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0041ced0
    static const CRuntimeClass classLimb;             // 0x00471618 (its _GetBaseClass, 0x0041cdd0, returns RUNTIME_CLASS(BodyPart))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0041cf40

    Limb* m_link;           // +0x28  saved as an object; the next segment further from the body (NULL at the end of the chain)
    // [row][frame]: row 0 / 1 the start joint's x / y, row 2 / 3 the end joint's x / y, relative to the sprite's top left
    BYTE m_rows[4][10];     // +0x2c  saved byte by byte, the four rows interleaved

    Limb() {}                                         // inline: BodyPart(), then the Limb vtable (expanded in CreateObject)
    Limb(Limb* link, const BYTE* rows, CObject* owner, BYTE flag);  // 0x0041db10, rows points at 40 bytes
    virtual ~Limb();                                  // vtable +0x04 (scalar deleting 0x0041cf20), body 0x0041db60
    virtual void Serialize(CArchive& ar);             // 0x0041dbc0, vtable +0x08
    // 0x0041dae0 the head's frame (m_flag8): expression * 20 - eyes * 10 + m_field24 + the frame base + 10 (byte arithmetic)
    // The head's sprite file has 120 frames: 6 expressions of 20, each 10 with eyes value 1 then 10 with eyes value 0.
    void SetFace(char expression, char eyes);
};
VALIDATE_SIZE(Limb, 0x54);
VALIDATE_OFFSET(Limb, m_link, 0x28);
VALIDATE_OFFSET(Limb, m_rows, 0x2c);

CArchive& __stdcall operator>>(CArchive& ar, Limb*& pOb);  // 0x0041cf70 ReadObject(RUNTIME_CLASS(Limb))
