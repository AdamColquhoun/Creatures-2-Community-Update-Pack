// NornVerter.exe's copy of the Creatures2.exe body part: one sprite of a creature's body, the base of Limb and Body,
// an Entity with two state values (the pose digit and the frame it turns into). Members are in
// src/body_part.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "entity.h"

class BodyPart : public Entity {  // vtable 0x00416620, CRuntimeClass 0x0041a738
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00407280
    static const CRuntimeClass classBodyPart;         // 0x0041a738 (its _GetBaseClass, 0x004072e0, returns RUNTIME_CLASS(Entity))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00407450

    int m_field20;      // +0x20  state value, saved
    int m_field24;      // +0x24  frame value derived from m_field20 by UpdateFrame, saved

    BodyPart();                                       // 0x00407840
    virtual ~BodyPart() {}                            // vtable +0x04 (scalar deleting Creatures2.exe 0x0041d990); the body, 0x00407880, is expanded in the
                                                      // derived destructors (vtable, then Entity::~Entity)
    virtual void Serialize(CArchive& ar);             // 0x00407890, vtable +0x08
    void UpdateFrame(int mode);                       // Creatures2.exe 0x0041da80
};
VALIDATE_SIZE(BodyPart, 0x28);
VALIDATE_OFFSET(BodyPart, m_field20, 0x20);
VALIDATE_OFFSET(BodyPart, m_field24, 0x24);
