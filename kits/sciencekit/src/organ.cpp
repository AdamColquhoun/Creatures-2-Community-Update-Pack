// ScienceKit.exe organ record (the same code as HealthKit.exe's): one organ's state as the game reports it, and whether
// it is working, injured, stopped or dead. Declaration: src/organ.h.
// Compiler-generated, not reconstructed as source: 0x0040b780 the implicit constructor (the three CArray constructors,
// called through the eh vector constructor iterator by OrganTable::Load's new[]), 0x0040b890 / 0x0040b8f0 / 0x0040b950
// the CArray destructors and 0x0040b9b0 / 0x0040b9d0 / 0x0040b9f0 their scalar deleting destructors.
#include <windows.h>
#include "organ.h"
#include "macro_reply.h"

// RE_CLASS(Organ)
// RE_HOOK(~Organ, 0x0040b350)
// RE_HOOK(Read, 0x0040b4a0)
// RE_HOOK(GetState, 0x0040b550)
// RE_HOOK(GetName, 0x0040b5a0)

static const UINT IDS_FIRST_ORGAN = 0x18d8;      // "Brain", "Heart", ... one string per organ type
static const UINT IDS_UNKNOWN_ORGAN = 0x190e;    // "<Unclassified>"
static const int kOrganTypes = 21;

static const BYTE kStoppedClockRate = 3;         // below it the organ counts as stopped
static const double kInjuredFraction = 0.05;     // of the initial life force
static const double kDeadLifeForce = 0.5;

// Deletes the (always empty) receptor, emitter and reaction lists.
// 0x0040b350
Organ::~Organ()
{
    int i;
    for (i = 0; i < m_receptors.GetSize(); i++)
        delete m_receptors[i];
    m_receptors.RemoveAll();
    // FIXED (was ORIGINAL BUG): reset the loop index to 0 before deleting m_emitters and m_reactions
    for (i = 0; i < m_emitters.GetSize(); i++)
        delete m_emitters[i];
    m_emitters.RemoveAll();
    for (i = 0; i < m_reactions.GetSize(); i++)
        delete m_reactions[i];
    m_reactions.RemoveAll();
}

// Reads one organ from the game's reply.
// 0x0040b4a0: the 16 fields of one organ, in the order "getb orgn" sends them
void Organ::Read(LPCSTR* reply)
{
    // FIXED (was ORIGINAL QUIRK): store the full int organ type instead of truncating to BYTE
    m_type = ReadReplyInt(reply);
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
// 0x0040b550: dead beats injured beats stopped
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

// The organ's display name from the string table (one string per organ type), or "unknown" for any other type.
// 0x0040b5a0
void Organ::GetName(CString& name) const
{
    if (m_type >= 0 && m_type < kOrganTypes)
        name.LoadString(IDS_FIRST_ORGAN + m_type);
    else
        name.LoadString(IDS_UNKNOWN_ORGAN);
}
