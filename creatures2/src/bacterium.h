// Creatures2.exe bacterium (CBacterium).
//
// One strain of the world's disease bacteria. Each room keeps 100 of them (CRoom::m_bacteria, src/room.h) and each
// creature carries one (Creature::m_bacterium). An infected creature's bacterium pumps its antigen and up to four
// toxin chemicals into the creature's biochemistry until the creature's antibody level cures it, and it spreads to
// other creatures and back into the room. New strains appear by mutation when a bacterium reproduces.
//
// A 12 byte saved object of four attribute bytes and four random bytes (the "colour" of a bacterium of the world).
// Members are in src/bacterium.cpp; the DECLARE_SERIAL members are written out. The field names are placeholders;
// their meanings are given below.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class Creature;
class CBiochemistry;


class CBacterium : public CObject {  // vtable 0x00463004, CRuntimeClass 0x004702a0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();    // 0x00401030
    static const CRuntimeClass classCBacterium;       // 0x004702a0 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x004010a0

    BYTE m_value4;      // +0x04 0 when constructed. Infection state: 0 none, 1 incubating, 2 active
    BYTE m_value5;      // +0x05 RandomRange(8) - 8 when constructed. Antigen chemical, 248 .. 255
    BYTE m_value6;      // +0x06 0xb4 when constructed. Antibody level above which the infection is cured
    BYTE m_value7;      // +0x07 0x50 when constructed. Antibody level below which incubation turns active
    BYTE m_values[4];   // +0x08 RandomRange(6) - 22 each when constructed. Toxin chemicals, 234 .. 239 (0: none)

    CBacterium();                                // 0x004010d0
    void Copy(const CBacterium& source);         // 0x00401170
    virtual void Serialize(CArchive& ar);        // 0x004011c0, vtable +0x08

    // (class 156) the infection. m_value4 is the state (0 none, 1 incubating, 2 active), m_value5 the antigen chemical
    // (its antibody is m_value5 - 8), m_value6 / m_value7 the antibody levels that cure it / end the incubation,
    // m_values the toxin chemicals (0: none).
    void Infect(Creature* creature);             // 0x00401360 creature's bacterium (state < 2) becomes Reproduce's copy
    void Reproduce(CBacterium* child);           // 0x00401380 child = a copy, perhaps mutated, state 1
    void Affect(CBiochemistry* biochemistry);    // 0x00401490 the antibody cures / activates; antigen + 0x50, toxins + 0x1e
    void Spread(Creature* host);                 // 0x00401530 this is host's bacterium: to a creature it sees, or the room

};
VALIDATE_SIZE(CBacterium, 0xc);
VALIDATE_OFFSET(CBacterium, m_value4, 0x04);
VALIDATE_OFFSET(CBacterium, m_values, 0x08);
