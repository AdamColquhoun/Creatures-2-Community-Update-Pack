// NornVerter.exe's copy of the Creatures2.exe bacterium: a creature's disease, a 12 byte saved object of four attribute
// bytes and four random bytes. NornVerter.exe needs only enough of it to load and save a creature that carries one. Members are in src/bacterium.cpp; the DECLARE_SERIAL members are
// written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class Creature;
class CBiochemistry;


class CBacterium : public CObject {  // vtable Creatures2.exe 0x00463004, CRuntimeClass 0x0041a1f0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();    // Creatures2.exe 0x00401030
    static const CRuntimeClass classCBacterium;       // 0x0041a1f0 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x004010a0

    BYTE m_value4;      // +0x04 0 when constructed
    BYTE m_value5;      // +0x05 RandomRange(8) - 8 when constructed
    BYTE m_value6;      // +0x06 0xb4 when constructed
    BYTE m_value7;      // +0x07 0x50 when constructed
    BYTE m_values[4];   // +0x08 RandomRange(6) - 22 each when constructed

    CBacterium();                                // 0x004010d0
    void Copy(const CBacterium& source);         // Creatures2.exe 0x00401170
    virtual void Serialize(CArchive& ar);        // 0x0040b070 (NornVerter.exe: vtable 0x00416468 +0x08 is the empty `ret 4` SimpleObject::Serialize shares; Creatures2.exe 0x004011c0)

    // (class 156) the infection. m_value4 is the state (0 none, 1 incubating, 2 active), m_value5 the antigen chemical
    // (its antibody is m_value5 - 8), m_value6 / m_value7 the antibody levels that cure it / end the incubation,
    // m_values the toxin chemicals (0: none).
    void Infect(Creature* creature);             // Creatures2.exe 0x00401360 creature's bacterium (state < 2) becomes Reproduce's copy
    void Reproduce(CBacterium* child);           // Creatures2.exe 0x00401380 child = a copy, perhaps mutated, state 1
    void Affect(CBiochemistry* biochemistry);    // Creatures2.exe 0x00401490 the antibody cures / activates; antigen + 0x50, toxins + 0x1e
    void Spread(Creature* host);                 // Creatures2.exe 0x00401530 this is host's bacterium: to a creature it sees, or the room

};
VALIDATE_SIZE(CBacterium, 0xc);
VALIDATE_OFFSET(CBacterium, m_value4, 0x04);
VALIDATE_OFFSET(CBacterium, m_values, 0x08);
