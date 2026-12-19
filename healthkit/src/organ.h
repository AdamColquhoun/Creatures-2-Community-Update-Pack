// HealthKit.exe organ records (the same code as ScienceKit.exe's; members 0x0040bc80..0x0040c0c0 in src/organ.cpp (Organ)
// and src/organ_table.cpp (OrganTable)). Organ: one organ of the selected creature as the game reports it
// ("inst dde: getb orgn,endm": the organ count, then 16 '|'-separated fields per organ, the brain first; Creatures 2's
// COrgan), plus three display fields that only ScienceKit.exe's COrganList uses. OrganTable: the creature's organs,
// held by the fitness pages (CNewFitnessPage +0xdc, the unused CFitnessPage +0xe0; ScienceKit.exe's CPhysicalPage +0x44c).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class GameLink;

// Organ::GetState
enum OrganState {
    ORGAN_WORKING = 0,
    ORGAN_DEAD = 1,      // long-term life force below 0.5
    ORGAN_INJURED = 2,   // short-term life force more than 5% of the initial below the long-term one
    ORGAN_STOPPED = 3,   // clock rate below 3
};

// The element types of Organ's three lists (Creatures 2's receptors, emitters and reactions of an organ). ScienceKit
// never creates any: the lists stay empty, only ~Organ deletes their (non-existent) elements.
struct OrganReceptor {};
struct OrganEmitter {};
struct OrganReaction {};

struct Organ {  // 0x80 bytes, no vtable
    int m_type;                  // +0x00 organ type (name: string 0x18d8 + type); kHeartOrgan beats the page's trace
    BYTE m_clockRate;            // +0x04 0..255
    BYTE m_clock;                // +0x05
    int m_ticks;                 // +0x08
    BYTE m_lifeForce;            // +0x0c
    float m_initialLifeForce;    // +0x10
    float m_shortTermLifeForce;  // +0x14
    float m_longTermLifeForce;   // +0x18
    int m_damageRate;            // +0x1c
    BYTE m_repairRate;           // +0x20
    BYTE m_injury;               // +0x21
    int m_energyCost;            // +0x24
    float m_atpDamage;           // +0x28
    int m_receptorCount;         // +0x2c
    int m_emitterCount;          // +0x30
    int m_reactionCount;         // +0x34
    int m_ledDelay;              // +0x38 COrganList: animation steps until the LED flashes again
    int m_ledFrame;              // +0x3c COrganList: step in the flash sequence, -1 = not flashing
    BOOL m_slowClock;            // +0x40 COrganList: clock rate below 5 at the last step (never read)
    CArray<OrganReceptor*, OrganReceptor*> m_receptors;  // +0x44 vtable 0x00411c3c (never filled)
    CArray<OrganEmitter*, OrganEmitter*> m_emitters;     // +0x58 vtable 0x00411c50 (never filled)
    CArray<OrganReaction*, OrganReaction*> m_reactions;  // +0x6c vtable 0x00411c64 (never filled)

    // Organ() is implicit (0x0040c080: the three CArray constructors inline; new[] in OrganTable::Load)
    ~Organ();                         // 0x0040bc80
    void Read(LPCSTR* reply);         // 0x0040bdd0 the 16 fields from the reply cursor
    int GetState() const;             // 0x0040be80 OrganState
    void GetName(CString& name) const;  // ScienceKit.exe 0x0040b5a0 string 0x18d8 + m_type, 0x190e for an unknown type
};
VALIDATE_SIZE(Organ, 0x80);
VALIDATE_OFFSET(Organ, m_clockRate, 0x04);
VALIDATE_OFFSET(Organ, m_initialLifeForce, 0x10);
VALIDATE_OFFSET(Organ, m_shortTermLifeForce, 0x14);
VALIDATE_OFFSET(Organ, m_longTermLifeForce, 0x18);
VALIDATE_OFFSET(Organ, m_energyCost, 0x24);
VALIDATE_OFFSET(Organ, m_receptorCount, 0x2c);
VALIDATE_OFFSET(Organ, m_emitterCount, 0x30);
VALIDATE_OFFSET(Organ, m_reactionCount, 0x34);
VALIDATE_OFFSET(Organ, m_ledDelay, 0x38);
VALIDATE_OFFSET(Organ, m_ledFrame, 0x3c);
VALIDATE_OFFSET(Organ, m_slowClock, 0x40);
VALIDATE_OFFSET(Organ, m_receptors, 0x44);
VALIDATE_OFFSET(Organ, m_emitters, 0x58);
VALIDATE_OFFSET(Organ, m_reactions, 0x6c);

class OrganTable {  // 8 bytes, no vtable
public:
    Organ* m_organs;  // +0x00 new[]-allocated, m_count of them
    int m_count;      // +0x04

    OrganTable();                  // 0x0040bed0
    ~OrganTable();                 // 0x0040bee0 (a jump to Clear)
    void Clear();                  // 0x0040bef0
    void Load(GameLink* game);     // 0x0040bf30 asks the game for every organ (CKitException when out of memory)
    void Update(GameLink* game);   // 0x0040c0c0 rereads them (Load when the count changed; nothing on an error reply)
};
VALIDATE_SIZE(OrganTable, 0x8);
VALIDATE_OFFSET(OrganTable, m_count, 0x4);
