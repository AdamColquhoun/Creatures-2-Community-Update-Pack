// Creatures2.exe body part: the common base of a creature's body (Body) and its limbs (Limb).
//
// A creature is drawn as a set of separate sprites, one per body part (head, body, thighs, shins, feet, arms, tail).
// Each part is an Entity (a sprite with a position, a plane and a frame) plus two numbers: the pose digit it was given
// and the sprite frame that digit turns into for the direction the creature faces. Skeleton (src/skeleton.cpp) owns
// the parts and poses them.
//
// Related files: src/entity.h (the base), src/body.h, src/limb.h, src/skeleton.h.
// Members are in src/body_part.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "entity.h"

// A single sprite of a creature's body, with its current pose digit and the frame that digit gives.
class BodyPart : public Entity {  // vtable 0x00463cd0, CRuntimeClass 0x004715e8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0041cd70
    static const CRuntimeClass classBodyPart;         // 0x004715e8 (its _GetBaseClass, 0x0041cd20, returns RUNTIME_CLASS(Entity))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0041cdd0

    int m_field20;      // +0x20  state value, saved: the part's digit from the pose string (Skeleton::SetPose)
    int m_field24;      // +0x24  frame value derived from m_field20 by UpdateFrame, saved (0 .. 9, an offset from the frame base)

    BodyPart();                                       // 0x0041d970
    virtual ~BodyPart() {}                            // vtable +0x04 (scalar deleting 0x0041d990); the body, 0x0041d9b0, is expanded in the
                                                      // derived destructors (vtable, then Entity::~Entity)
    virtual void Serialize(CArchive& ar);             // 0x0041d9c0, vtable +0x08
    // Turns the pose digit into a frame for the direction the creature faces (mode is Skeleton::m_bodyPlane)
    // and shows that frame.
    void UpdateFrame(int mode);                       // 0x0041da80
};
VALIDATE_SIZE(BodyPart, 0x28);
VALIDATE_OFFSET(BodyPart, m_field20, 0x20);
VALIDATE_OFFSET(BodyPart, m_field24, 0x24);
