// Creatures2.exe biochemistry of a creature (CBiochemistry).
//
// The simulated body chemistry: 256 chemicals (concentration, half-life) and up to 128 organs, the first of them the
// CBody. Each tick the organs run their receptors, emitters and reactions (src/organ.cpp), then every chemical decays
// by its half-life (src/half_life.cpp). The genome builds it (ExpressGenes); the creature's brain and body expose loci
// that organs read and write through FindLocusAddress.
//
// 0x430 bytes. Members are in src/biochemistry.cpp (the Chemical constructor in src/chemical.cpp); the DECLARE_SERIAL
// members are written out. Related: src/organ.h, src/receptor.h, src/genome.h, src/bacterium.h.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

class COrgan;
class Creature;
class CGenome;

// One chemical slot: how much of it the creature has (0..255) and how quickly it decays.
struct Chemical {
    BYTE concentration;  // +0x00
    BYTE halfLife;       // +0x01

    Chemical();          // 0x00444910 (the vector constructor of CBiochemistry::m_chemicals calls it)
};

// chemicals the organs use directly
#define CHEM_INJURY 31        // COrgan::Injure adds the damage to it
#define CHEM_REPAIR 48        // COrgan::Repair adds the repaired life force to it
#define CHEM_ATP 99           // COrgan::ConsumeEnergy turns m_energyCost ATP into ADP
#define CHEM_ADP 100
#define ORGAN_TYPE_9 9        // the organ type CBiochemistry::m_type9Organs lists (organ type table row 9: ADP -> ATP)

// 0x004307e0 (src/half_life.cpp): scales *value by the half-life step for halfLife >> 3 when the tick matches that step's
// mask; returns the new value
BYTE __cdecl ApplyHalfLife(BYTE* value, BYTE halfLife, UINT tick);
// 0x00430830 (src/half_life.cpp): *value moved towards `rest` by the half-life step for rate >> 3 when the tick matches
// its mask (the distance scaled); returns it (*value is not written)
BYTE __cdecl RelaxTowards(BYTE* value, BYTE rate, BYTE rest, UINT tick);

// A creature's chemicals and organs.
class CBiochemistry : public PersistentObject {  // vtable 0x00463688, CRuntimeClass 0x00472c20
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00444860
    static const CRuntimeClass classCBiochemistry;    // 0x00472c20 (schema 0x80000002; its _GetBaseClass,
                                                      // 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004448c0

    double m_energyCost;           // +0x08  (after 4 bytes of alignment) the organs' energy cost, COrgan::CalculateEnergyCost adds to it
    Creature* m_creature;          // +0x10
    Chemical m_chemicals[256];     // +0x14
    COrgan* m_organs[128];         // +0x214  m_organs[0] is the CBody
    int m_organCount;              // +0x414
    CArray<int, int> m_type9Organs;  // +0x418 (vtable 0x004636a0) indices of the organs of type ORGAN_TYPE_9
    BYTE m_type9ClockRate;         // +0x42c  their average clock rate, 25 at first

    static BYTE s_invalidLocus;    // 0x004752a8  what FindLocusAddress returns for a locus that does not exist

    CBiochemistry();                                  // 0x00405a30
    CBiochemistry(Creature* creature);                // 0x00405b30
    virtual ~CBiochemistry();                         // 0x00405be0 (scalar deleting destructor 0x00405ae0)
    virtual void Serialize(CArchive& ar);             // 0x00405c90, vtable +0x08
    void ExpressGenes(CGenome* genome);               // 0x004063b0: half-lives, initial concentrations and the organs
    // 0x004066d0: the locus of organ 0 (the creature's brain) or 1 (the creature); type 0 receptor, 1 emitter
    BYTE* FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus);
    void Update(UINT tick);                           // 0x00406770: the organs, the chemical half-lives, m_type9ClockRate
    void FindType9Organs();                           // 0x00406810: rebuilds m_type9Organs
};
VALIDATE_SIZE(CBiochemistry, 0x430);
VALIDATE_OFFSET(CBiochemistry, m_energyCost, 0x08);
VALIDATE_OFFSET(CBiochemistry, m_creature, 0x10);
VALIDATE_OFFSET(CBiochemistry, m_chemicals, 0x14);
VALIDATE_OFFSET(CBiochemistry, m_organs, 0x214);
VALIDATE_OFFSET(CBiochemistry, m_organCount, 0x414);
VALIDATE_OFFSET(CBiochemistry, m_type9Organs, 0x418);
VALIDATE_OFFSET(CBiochemistry, m_type9ClockRate, 0x42c);
CArchive& __stdcall operator>>(CArchive& ar, CBiochemistry*& pOb);  // 0x004448f0 ReadObject(RUNTIME_CLASS(CBiochemistry)) 
