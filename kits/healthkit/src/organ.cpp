// HealthKit.exe organ record (the same code as ScienceKit.exe's): one organ's state as the game reports it, and whether
// it is working, injured, stopped or dead. Declaration: src/organ.h.
// Compiler-generated, not reconstructed as source: 0x0040c080 the implicit constructor (the three CArray constructors,
// called through the eh vector constructor iterator by OrganTable::Load's new[]), 0x0040c190 / 0x0040c1f0 / 0x0040c250
// the CArray destructors and 0x0040c2b0 / 0x0040c2d0 / 0x0040c2f0 their scalar deleting destructors.
#include <windows.h>
#include "organ.h"
#include "macro_reply.h"

// RE_CLASS(Organ)
// RE_HOOK(~Organ, 0x0040bc80)
// RE_HOOK(Read, 0x0040bdd0)
// RE_HOOK(GetState, 0x0040be80)
// (not paired in HealthKit.exe: GetName, ScienceKit.exe 0x0040b5a0)

static const UINT IDS_FIRST_ORGAN = 0x18d8;      // "Brain", "Heart", ... one string per organ type
static const UINT IDS_UNKNOWN_ORGAN = 0x190e;    // "<Unclassified>"
static const int kOrganTypes = 21;

static const BYTE kStoppedClockRate = 3;         // below it the organ counts as stopped
static const double kInjuredFraction = 0.05;     // of the initial life force
static const double kDeadLifeForce = 0.5;

// Deletes the (always empty) receptor, emitter and reaction lists.
// 0x0040bc80
Organ::~Organ()
{
    int i;
    for (i = 0; i < m_receptors.GetSize(); i++)
        delete m_receptors[i];
    m_receptors.RemoveAll();
    // ORIGINAL BUG: the index is not reset, so the first emitters and reactions are never deleted (leak)
    for (; i < m_emitters.GetSize(); i++)
        delete m_emitters[i];
    m_emitters.RemoveAll();
    for (; i < m_reactions.GetSize(); i++)
        delete m_reactions[i];
    m_reactions.RemoveAll();
}

// Reads one organ from the game's reply.
// 0x0040bdd0: the 16 fields of one organ, in the order "getb orgn" sends them
void Organ::Read(LPCSTR* reply)
{
    // ORIGINAL QUIRK: the type is cut to a byte before it is stored in the int field
    m_type = (BYTE)ReadReplyInt(reply);
    m_clockRate = (BYTE)ReadReplyInt(reply);
    m_clock = (BYTE)ReadReplyInt(reply);
    m_ticks = ReadReplyInt(reply);
    m_lifeForce = (BYTE)ReadReplyInt(reply);
    m_initialLifeForce = ReadReplyFloat(reply);
    m_shortTermLifeForce = ReadReplyFloat(reply);
    m_longTermLifeForce = ReadReplyFloat(reply);
    m_damageRate = ReadReplyInt(reply);
    m_repairRate = (BYTE)ReadReplyInt(reply);
    m_injury = (BYTE)ReadReplyInt(reply);
    m_energyCost = ReadReplyInt(reply);
    m_atpDamage = ReadReplyFloat(reply);
    m_receptorCount = ReadReplyInt(reply);
    m_emitterCount = ReadReplyInt(reply);
    m_reactionCount = ReadReplyInt(reply);
}

// Works out whether the organ is working, stopped, injured or dead.
// 0x0040be80: dead beats injured beats stopped
int Organ::GetState() const
{
    int state = ORGAN_WORKING;
    if (m_clockRate < kStoppedClockRate)
        state = ORGAN_STOPPED;
    if (m_initialLifeForce * kInjuredFraction < m_longTermLifeForce - m_shortTermLifeForce)
        state = ORGAN_INJURED;
    if (m_longTermLifeForce < kDeadLifeForce)
        return ORGAN_DEAD;
    return state;
}

