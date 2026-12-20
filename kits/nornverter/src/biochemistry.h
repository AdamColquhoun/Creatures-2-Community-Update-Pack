// NornVerter.exe's copy of the Creatures2.exe biochemistry of a creature: 256 chemicals
// (concentration, half-life) and up to 128 organs. 0x430 bytes like Creatures2.exe's, but in an older member order: the
// organ slots come first (+0x10), then the creature (+0x210) and the chemicals (+0x214); Creatures2.exe has the creature
// at +0x10, the chemicals at +0x14 and the organs at +0x214. NornVerter.exe links only what builds, saves, loads and
// frees a biochemistry and resolves its loci (no gene expression, no update). Members are in src/biochemistry.cpp (the
// Chemical constructor in src/chemical.cpp); the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

class COrgan;
class Creature;
class CBrain;
class ChemicallyActive;

struct Chemical {
    BYTE concentration;  // +0x00
    BYTE halfLife;       // +0x01

    Chemical();          // 0x0040d8f0 (the vector constructor of CBiochemistry::m_chemicals calls it)
};
VALIDATE_SIZE(Chemical, 2);

#define NUM_CHEMICALS 256
#define MAX_ORGANS 128

// 0x00408b60 (src/half_life.cpp): scales *value by the half-life step for halfLife >> 3 when the tick matches that step's
// mask; returns the new value
BYTE __cdecl ApplyHalfLife(BYTE* value, BYTE halfLife, UINT tick);

class CBiochemistry : public PersistentObject {  // vtable 0x004164b8, CRuntimeClass 0x0041abd8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040d840
    static const CRuntimeClass classCBiochemistry;    // 0x0041abd8 (schema 0x80000002; its _GetBaseClass, 0x00401090,
                                                      // returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040d8a0

    double m_energyCost;             // +0x08  the organs' energy cost, COrgan::CalculateEnergyCost adds to it
    COrgan* m_organs[MAX_ORGANS];    // +0x10  (Creatures2.exe +0x214)
    Creature* m_creature;            // +0x210 (Creatures2.exe +0x10)
    Chemical m_chemicals[NUM_CHEMICALS];  // +0x214 (Creatures2.exe +0x14)
    int m_organCount;                // +0x414
    CArray<int, int> m_type9Organs;  // +0x418 (vtable 0x004164cc) never filled in NornVerter.exe (not saved either)
    BYTE m_type9ClockRate;           // +0x42c  25 at first, saved

    static BYTE s_invalidLocus;      // 0x0041af68  what FindLocusAddress returns for a locus that does not exist

    CBiochemistry();                                  // 0x00401940
    virtual ~CBiochemistry();                         // vtable +0x04 (scalar deleting destructor 0x004019f0), 0x00401a40
    // vtable +0x08, 0x00401af0: the creature, the chemicals, the organs, the organ count and m_type9ClockRate; loading
    // schema 2 resolves each organ's loci, any other schema reads the first format (one organ's genes inline)
    virtual void Serialize(CArchive& ar);
    // vtable +0x0c / +0x10: CObject's AssertValid / Dump
    // 0x00402190: the locus of organ 0 (the creature's brain) or 1 (the creature); type 0 receptor, 1 emitter
    BYTE* FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus);
};
VALIDATE_SIZE(CBiochemistry, 0x430);
VALIDATE_OFFSET(CBiochemistry, m_energyCost, 0x08);
VALIDATE_OFFSET(CBiochemistry, m_organs, 0x10);
VALIDATE_OFFSET(CBiochemistry, m_creature, 0x210);
VALIDATE_OFFSET(CBiochemistry, m_chemicals, 0x214);
VALIDATE_OFFSET(CBiochemistry, m_organCount, 0x414);
VALIDATE_OFFSET(CBiochemistry, m_type9Organs, 0x418);
VALIDATE_OFFSET(CBiochemistry, m_type9ClockRate, 0x42c);
CArchive& __stdcall operator>>(CArchive& ar, CBiochemistry*& pOb);  // 0x0040d8d0 ReadObject(RUNTIME_CLASS(CBiochemistry))
