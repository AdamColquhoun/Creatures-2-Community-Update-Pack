// Creatures2.exe organ (COrgan).
//
// One organ of a creature's biochemistry: the receptors, emitters and reactions of one organ gene group, with its own
// clock and life force. Each time its clock comes round it burns ATP, runs its genes and repairs itself; without ATP,
// or when injured, it loses life force, and an organ whose long-term life force runs out is dead. CBiochemistry
// (src/biochemistry.cpp) owns and runs the organs; the first organ is the CBody (src/organ_body.h).
//
// 0x1eb4 bytes. Members are in src/organ.cpp (the Emitter constructor in src/emitter.cpp); the DECLARE_SERIAL members
// are written out. Related: src/receptor.h, src/chemically_active.h, src/half_life.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"
#include "chemically_active.h"
#include "receptor.h"

class CBiochemistry;
class CGenome;

// an emitter gene: 12 bytes, the first eight are saved
struct Emitter {
    BYTE organ;          // +0x00  locus id: organ, tissue, locus
    BYTE tissue;         // +0x01
    BYTE locus;          // +0x02
    BYTE chemical;       // +0x03  the chemical emitted
    BYTE threshold;      // +0x04
    BYTE rate;           // +0x05  sampled every `rate` ticks
    BYTE gain;           // +0x06
    BYTE flags;          // +0x07  1 clear the locus after sampling, 2 emit the gain itself, 4 invert the locus
    BYTE* locusAddress;  // +0x08  set when the loci are resolved, not saved

    Emitter();           // 0x0041cc70 (the vector constructor of COrgan::m_emitters calls it)
};
VALIDATE_SIZE(Emitter, 0x0c);
VALIDATE_OFFSET(Emitter, locusAddress, 0x08);

// a reaction gene, 9 bytes, all saved: reactant1 + reactant2 -> product1 + product2 (amounts first)
struct Reaction {
    BYTE reactant1Amount;  // +0x00
    BYTE reactant1;        // +0x01
    BYTE reactant2Amount;  // +0x02
    BYTE reactant2;        // +0x03
    BYTE rate;             // +0x04
    BYTE product1Amount;   // +0x05
    BYTE product1;         // +0x06
    BYTE product2Amount;   // +0x07
    BYTE product2;         // +0x08
};
VALIDATE_SIZE(Reaction, 9);

// the receptors of one locus group; vtable 0x00465590 (inline constructor 0x00442c90: CObArray(), then that vtable)
typedef CTypedPtrArray<CObArray, CReceptor*> CReceptorArray;

// one row of the organ type table (0x00472ae8, NUM_ORGAN_TYPES rows): the genes that give an organ that type
struct OrganTypeRule {
    int kind;      // +0x00  0 an emitter, 1 a receptor, 2 a reaction, 3 nothing (never matches)
    BYTE first;    // +0x04  emitter / receptor: a chemical (or `second`); reaction: a reactant
    BYTE second;   // +0x05  emitter / receptor: the other chemical; reaction: a product
    BYTE range;    // +0x06  0: exact chemicals; else first .. first + range - 1 (and second .. second + range - 1)
};
VALIDATE_SIZE(OrganTypeRule, 8);
#define NUM_ORGAN_TYPES 21  // also the type of an organ that matched no row

// An organ: its genes, clock, life force and energy use.
class COrgan : public PersistentObject, public ChemicallyActive {  // vtables 0x0046555c and 0x00465554 (ChemicallyActive, at +0x04), CRuntimeClass 0x00472ad0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00442ac0
    static const CRuntimeClass classCOrgan;           // 0x00472ad0 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00442b20

    CBiochemistry* m_biochemistry;         // +0x08  the owner
    int m_type;                            // +0x0c  row of the organ type table, NUM_ORGAN_TYPES when unclassified
    BYTE m_clockRate;                      // +0x10  locus 0 (receptor and emitter)
    BYTE m_clock;                          // +0x11  m_clockRate is added each update, the organ runs when it passes 254
    int m_ticks;                           // +0x14  runs so far
    BYTE m_lifeForce;                      // +0x18  short-term life force as 0..255 of the initial; emitter locus 2
    float m_initialLifeForce;              // +0x1c
    float m_shortTermLifeForce;            // +0x20
    float m_longTermLifeForce;             // +0x24  the organ is dead when it is 0.5 or less
    BYTE m_damageRate;                     // +0x28  how fast the long-term life force falls to the short-term one
    BYTE m_repairRate;                     // +0x29  locus 1 (receptor and emitter)
    BYTE m_injury;                         // +0x2a  receptor locus 2, applied (and cleared) by the next run
    int m_energyCost;                      // +0x2c  ATP used per run
    int m_atpDamage;                       // +0x30  injury per run without enough ATP
    BOOL m_hadEnergy;                      // +0x34  the last run had enough ATP
    int m_receptorCount;                   // +0x38
    int m_emitterCount;                    // +0x3c
    int m_reactionCount;                   // +0x40
    Emitter m_emitters[128];               // +0x44
    Reaction m_reactions[128];             // +0x644
    CReceptorArray m_receptorGroups[255];  // +0xac4  the receptors, one array per locus
    int m_receptorGroupCount;              // +0x1eb0

    static BYTE s_invalidLocus;            // 0x0047ff90  what GetLocusAddress returns for a locus that does not exist

    COrgan();                                         // 0x00442b70
    virtual ~COrgan();                                // 0x00442e00 (scalar deleting destructor 0x00442c70)
    virtual void Serialize(CArchive& ar);             // 0x00442ed0, vtable +0x08
    // vtable +0x0c / +0x10: CObject's AssertValid / Dump
    virtual BOOL Update();                            // 0x00443a80, vtable +0x14: one tick; FALSE when the organ is dead
    virtual void Injure(int amount);                  // 0x00443b50, vtable +0x18
    virtual BYTE* FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus);  // 0x00443cd0, vtable +0x1c: organ 2 is this one
    virtual void CalculateEnergyCost();               // 0x00444240, vtable +0x20
    virtual void Classify();                          // 0x00444290, vtable +0x24
    virtual BOOL ConsumeEnergy();                     // 0x00444570, vtable +0x28
    virtual BOOL Repair(BOOL hadEnergy);              // 0x00443c10, vtable +0x2c: TRUE when it repaired more than 0.5
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus);  // 0x00443d10, ChemicallyActive vtable +0x00

    void Init(BYTE clockRate, BYTE damageRate, BYTE lifeForce, BYTE clock, BYTE atpDamage);  // 0x00442cb0: the organ gene
    void ResolveLoci();                               // 0x00442d40: the locus addresses of the receptors and emitters
    void ReadGenes(CGenome* genome);                  // 0x00443660: the receptor, emitter and reaction genes of this organ
    void DecayLifeForce();                            // 0x00443bd0
    BOOL ProcessGenes(UINT tick);                     // 0x00443db0: emitters, receptors, then reactions; TRUE if any ran
    BOOL React(int index, UINT tick);                 // 0x00444080: one reaction; TRUE if it ran
};
VALIDATE_SIZE(COrgan, 0x1eb4);
VALIDATE_OFFSET(COrgan, m_biochemistry, 0x08);
VALIDATE_OFFSET(COrgan, m_type, 0x0c);
VALIDATE_OFFSET(COrgan, m_clockRate, 0x10);
VALIDATE_OFFSET(COrgan, m_ticks, 0x14);
VALIDATE_OFFSET(COrgan, m_lifeForce, 0x18);
VALIDATE_OFFSET(COrgan, m_initialLifeForce, 0x1c);
VALIDATE_OFFSET(COrgan, m_damageRate, 0x28);
VALIDATE_OFFSET(COrgan, m_energyCost, 0x2c);
VALIDATE_OFFSET(COrgan, m_receptorCount, 0x38);
VALIDATE_OFFSET(COrgan, m_emitters, 0x44);
VALIDATE_OFFSET(COrgan, m_reactions, 0x644);
VALIDATE_OFFSET(COrgan, m_receptorGroups, 0xac4);
VALIDATE_OFFSET(COrgan, m_receptorGroupCount, 0x1eb0);

// IMPLEMENT_SERIAL's extraction operator (0x00442b50)
CArchive& __stdcall operator>>(CArchive& ar, COrgan*& pOb);
