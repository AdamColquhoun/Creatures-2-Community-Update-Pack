// NornVerter.exe's copy of COrgan from Creatures 2: the receptors, emitters and reactions of one organ gene group,
// with its own clock and life force. 0x1eb4 bytes, every field where Creatures2.exe has it (the constructor 0x0040c310 is
// byte-identical), but an older, shorter vtable: GetRuntimeClass, the destructor, Serialize, AssertValid, Dump,
// FindLocusAddress (+0x14), CalculateEnergyCost (+0x18), Classify (+0x1c); Creatures2.exe's Update, Injure,
// ConsumeEnergy and Repair do not exist (NornVerter.exe never runs an organ over time). Members are in src/organ.cpp
// (the Emitter constructor in src/emitter.cpp); the DECLARE_SERIAL members are written out.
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

    Emitter();           // 0x004071b0 (the vector constructor of COrgan::m_emitters calls it)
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

// the receptors of one locus group; vtable 0x00416c54 (inline constructor 0x0040c430: CObArray(), then that vtable)
typedef CTypedPtrArray<CObArray, CReceptor*> CReceptorArray;

// one row of the organ type table (0x0041aaf8, NUM_ORGAN_TYPES rows): the genes that give an organ that type
struct OrganTypeRule {
    int kind;      // +0x00  0 an emitter, 1 a receptor, 2 a reaction, 3 nothing (never matches)
    BYTE first;    // +0x04  emitter / receptor: a chemical (or `second`); reaction: a reactant
    BYTE second;   // +0x05  emitter / receptor: the other chemical; reaction: a product
    BYTE range;    // +0x06  0: exact chemicals; else first .. first + range - 1 (and second .. second + range - 1)
};
VALIDATE_SIZE(OrganTypeRule, 8);
#define NUM_ORGAN_TYPES 21  // also the type of an organ that matched no row

// An organ: its genes, clock, life force and energy use.
class COrgan : public PersistentObject, public ChemicallyActive {  // vtables 0x00416c34 and 0x00416c30 (ChemicallyActive, at +0x04), CRuntimeClass 0x0041aae0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040c260
    static const CRuntimeClass classCOrgan;           // 0x0041aae0 (its _GetBaseClass, 0x00401090, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040c2c0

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
    CReceptorArray m_receptorGroups[255];  // +0xac4  the receptors, one array per locus; vtable 0x00416c54
    int m_receptorGroupCount;              // +0x1eb0

    static BYTE s_invalidLocus;            // 0x0041f5a0  what GetLocusAddress returns for a locus that does not exist

    COrgan();                                         // 0x0040c310
    virtual ~COrgan();                                // vtable +0x04 (scalar deleting destructor 0x0040c410), 0x0040c530
    // vtable +0x08, 0x0040c600: the organ's fields, its receptor groups (CObArray::Serialize), its emitters (8 saved bytes
    // each) and reactions (9 bytes each)
    virtual void Serialize(CArchive& ar);
    // vtable +0x0c / +0x10: CObject's AssertValid / Dump
    virtual BYTE* FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus);  // 0x0040cd80, vtable +0x14: organ 2 is this one
    virtual void CalculateEnergyCost();               // 0x0040d2d0, vtable +0x18
    virtual void Classify();                          // 0x0040d320, vtable +0x1c
    // 0x0040cdc0, ChemicallyActive vtable 0x00416c30 +0x00 (that one-slot vtable sits right before COrgan's)
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus);

    void ResolveLoci();                               // 0x0040c460: the locus addresses of the receptors and emitters
    BOOL ProcessGenes(BYTE tick);                     // 0x0040ce10: emitters, receptors, then reactions; TRUE if any ran
    BOOL React(int index, BYTE tick);                 // 0x0040d0f0: one reaction; TRUE if it ran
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

// IMPLEMENT_SERIAL's extraction operator, 0x0040c2f0 ReadObject(RUNTIME_CLASS(COrgan))
CArchive& __stdcall operator>>(CArchive& ar, COrgan*& pOb);
