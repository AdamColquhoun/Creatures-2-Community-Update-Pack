// NornVerter.exe's copy of the Creatures2.exe limb: one segment of a creature's limb chain, a body part with a link
// to the next segment and 4 rows of 10 bytes (for each frame, where it joins its parent and where the next joins it). Members are in
// src/limb.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "body_part.h"

class Limb : public BodyPart {  // vtable 0x004165f8, CRuntimeClass 0x0041a768
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004073e0
    static const CRuntimeClass classLimb;             // 0x0041a768 (its _GetBaseClass, 0x00407450, returns RUNTIME_CLASS(BodyPart))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00407460

    Limb* m_link;           // +0x28  saved as an object
    BYTE m_rows[4][10];     // +0x2c  saved byte by byte, the four rows interleaved

    Limb() {}                                         // inline: BodyPart(), then the Limb vtable (expanded in CreateObject)
    Limb(Limb* link, const BYTE* rows, CObject* owner, BYTE flag);  // Creatures2.exe 0x0041db10, rows points at 40 bytes
    virtual ~Limb();                                  // vtable +0x04 (scalar deleting 0x00407430), body 0x00407950: Unregister (empty)
    virtual void Serialize(CArchive& ar);             // 0x00407970, vtable +0x08
    // Creatures2.exe 0x0041dae0 the head's frame (m_flag8): expression * 20 - eyes * 10 + m_field24 + the frame base + 10 (byte arithmetic)
    void SetFace(char expression, char eyes);
};
VALIDATE_SIZE(Limb, 0x54);
VALIDATE_OFFSET(Limb, m_link, 0x28);
VALIDATE_OFFSET(Limb, m_rows, 0x2c);

CArchive& __stdcall operator>>(CArchive& ar, Limb*& pOb);  // 0x00407490 ReadObject(RUNTIME_CLASS(Limb))
