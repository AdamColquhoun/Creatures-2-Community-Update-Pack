// NornVerter.exe's copy of COrgan (one organ of a creature's biochemistry) from Creatures 2. Class declaration:
// src/organ.h. NornVerter.exe's organ has Creatures2.exe's fields but an older vtable; of its members it links only the
// ones that build, save, load and free an organ, classify it and resolve its loci (ProcessGenes runs once, from
// ResolveLoci).
// Expanded from IMPLEMENT_SERIAL(COrgan, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// the scalar deleting destructor 0x0040c410, the CReceptorArray constructor 0x0040c430 (inline) and its scalar deleting
// destructor 0x0040e0f0. Library code: 0x00413716 / 0x00413798 (vector constructor / destructor helpers used for
// m_receptorGroups).
#include <windows.h>
#include "organ.h"
#include "biochemistry.h"
#include "creature.h"

// RE_CLASS(COrgan)
// RE_HOOK(CreateObject, 0x0040c260)
// RE_HOOK(GetRuntimeClass, 0x0040c2c0)
// RE_HOOK(operator>>, 0x0040c2f0)
// RE_HOOK(COrgan, 0x0040c310)
// RE_HOOK(~COrgan, 0x0040c530)
// RE_HOOK(Serialize, 0x0040c600)
// RE_HOOK(FindLocusAddress, 0x0040cd80)
// RE_HOOK(GetLocusAddress, 0x0040cdc0)
// RE_HOOK(CalculateEnergyCost, 0x0040d2d0)
// RE_HOOK(Classify, 0x0040d320)
// RE_HOOK(ResolveLoci, 0x0040c460)
// RE_HOOK(ProcessGenes, 0x0040ce10)
// RE_HOOK(React, 0x0040d0f0)

extern const int g_organBaseEnergyCost = 2;  // 0x00416c0c (read by CBrain::CalculateEnergyCost)

enum {
    RECEPTOR_LOCUS = 0,  // the locus types of FindLocusAddress / GetLocusAddress
    EMITTER_LOCUS = 1
};
enum {
    ORGAN_LOCUS_CLOCK_RATE = 0,  // an organ's own loci (organ 2)
    ORGAN_LOCUS_REPAIR_RATE = 1,
    ORGAN_LOCUS_INJURY_OR_LIFE_FORCE = 2  // receptor: m_injury; emitter: m_lifeForce
};
// CReceptor::m_settings
enum { RECEPTOR_ORGAN, RECEPTOR_TISSUE, RECEPTOR_LOCUS_ID, RECEPTOR_CHEMICAL, RECEPTOR_THRESHOLD, RECEPTOR_NOMINAL,
       RECEPTOR_GAIN, RECEPTOR_FLAGS, RECEPTOR_SETTINGS };
enum {
    RECEPTOR_INHIBITORY = 1,  // receptor flags: lowers the output instead of raising it
    RECEPTOR_DIGITAL = 2,     // any signal above the threshold counts as the full gain
    EMITTER_CLEAR_LOCUS = 1,  // emitter flags (Emitter::flags)
    EMITTER_DIGITAL = 2,
    EMITTER_INVERT = 4
};
static const int EMITTER_SAVED_BYTES = 8;   // organ .. flags (not the locus address)
static const int REACTION_SAVED_BYTES = sizeof(Reaction);
static const int MAX_LEVEL = 255;           // a chemical concentration or locus value

static CRuntimeClass* __stdcall COrgan_GetBaseClass()  // 0x00401090 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass COrgan::classCOrgan = {  // schema: the original's (VERSIONABLE_SCHEMA | 1); was 1 (linking)
    "COrgan", sizeof(COrgan), 0x80000001, &COrgan::CreateObject, &COrgan_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_COrgan(RUNTIME_CLASS(COrgan));


BYTE COrgan::s_invalidLocus;  // 0x0041f5a0

// Row t gives organ type t. Rows 0 and 1 never match (row 0 is the body's type). Some readable examples: row 8
// ATP (99) -> ADP (100), row 9 ADP -> ATP (ORGAN_TYPE_9), row 17 the antigens 248 .. 255 -> the antibodies
// 240 .. 247 (the immune organ that fights bacteria, src/bacterium.cpp).
// 0x0041aaf8: the organ types and the genes that give them
static const OrganTypeRule g_organTypeRules[NUM_ORGAN_TYPES] = {
    {3, 0, 0, 0},     {3, 0, 0, 0},      {2, 18, 1, 17},  {0, 55, 0, 0},    {0, 56, 59, 0},   {0, 104, 112, 0},
    {1, 76, 0, 0},    {2, 117, 44, 0},   {2, 99, 100, 0}, {2, 100, 99, 0},  {2, 96, 95, 0},   {2, 113, 152, 0},
    {2, 78, 75, 0},   {2, 75, 78, 0},    {2, 73, 70, 0},  {2, 92, 4, 0},    {2, 14, 156, 0},  {2, 248, 240, 8},
    {2, 172, 4, 0},   {2, 113, 113, 0},  {2, 107, 0, 0},
};

// MFC factory: an empty organ for the loader.
// 0x0040c260
CObject* __stdcall COrgan::CreateObject()
{
    return new COrgan;
}

// MFC run-time type information.
// 0x0040c2c0
CRuntimeClass* COrgan::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COrgan::classCOrgan;
}

// Reads an organ pointer from a saved file (MFC's typed extraction operator).
// 0x0040c2f0
CArchive& __stdcall operator>>(CArchive& ar, COrgan*& pOb)
{
    pOb = (COrgan*)ar.ReadObject(RUNTIME_CLASS(COrgan));
    return ar;
}

// An organ with default settings: unclassified, clock rate 128, life force 128 (half of the 0..255 scale, kept
// internally as 128 / 255 of a million), damage rate 10, no genes.
// 0x0040c310
COrgan::COrgan()
{
    m_hadEnergy = TRUE;
    m_biochemistry = NULL;
    m_type = NUM_ORGAN_TYPES;
    m_clockRate = 128;
    m_clock = 0;
    m_ticks = 0;
    m_lifeForce = 128;
    m_damageRate = 10;
    m_repairRate = 0;
    m_injury = 0;
    m_energyCost = 0;
    m_initialLifeForce = m_shortTermLifeForce = 1000000.0f * 128.0f * (1.0f / 255.0f);
    m_longTermLifeForce = m_initialLifeForce;
    m_atpDamage = (int)(m_initialLifeForce * (1.0 / 128.0));
    m_receptorCount = 0;
    m_emitterCount = 0;
    m_reactionCount = 0;
    m_receptorGroupCount = 0;
}

// Deletes every receptor of every counted receptor group.
// 0x0040c530
COrgan::~COrgan()
{
    for (int g = 0; g < m_receptorGroupCount; g++) {
        CReceptorArray& group = m_receptorGroups[g];
        while (group.GetSize() != 0) {
            CReceptor* receptor = group[0];
            group.RemoveAt(0);
            delete receptor;
        }
    }
}

// Saves or loads the organ's state, its receptor groups (each as a CObArray of CReceptor objects), its emitters and
// its reactions. The locus pointers are not saved; CBiochemistry::Serialize calls ResolveLoci after loading.
// RECONSTRUCTION NOTE: the AR_STORE / AR_LOAD macros write CArchive's inline operators out longhand where the original
// compiler expanded them inline; the plain << and >> lines are where it called the out-of-line operators.
// 0x0040c600
void COrgan::Serialize(CArchive& ar)
{
    int i, k;
    if (ar.IsStoring()) {
        ar << m_type;
        ar << m_clockRate << m_clock;
        ar << m_ticks;
        ar << m_lifeForce;
        ar << m_initialLifeForce << m_shortTermLifeForce << m_longTermLifeForce;
        ar << m_damageRate << m_repairRate << m_injury;
        ar << m_energyCost << m_atpDamage << m_hadEnergy;
        ar << m_receptorCount << m_receptorGroupCount;
        for (i = 0; i < m_receptorGroupCount; i++)
            m_receptorGroups[i].Serialize(ar);
        ar << m_emitterCount;
        for (i = 0; i < m_emitterCount; i++) {
            const BYTE* gene = &m_emitters[i].organ;
            for (k = 0; k < EMITTER_SAVED_BYTES; k++)
                ar << gene[k];
        }
        ar << m_reactionCount;
        for (i = 0; i < m_reactionCount; i++) {
            const BYTE* gene = &m_reactions[i].reactant1Amount;
            for (k = 0; k < REACTION_SAVED_BYTES; k++)
                ar << gene[k];
        }
        return;
    }

    ar >> m_type;
    ar >> m_clockRate >> m_clock;
    ar >> m_ticks;
    ar >> m_lifeForce;
    ar >> m_initialLifeForce >> m_shortTermLifeForce >> m_longTermLifeForce;
    ar >> m_damageRate >> m_repairRate >> m_injury;
    ar >> m_energyCost >> m_atpDamage >> m_hadEnergy;
    int receptorGroupCount, emitterCount, reactionCount;
    ar >> m_receptorCount >> receptorGroupCount;
    if (receptorGroupCount < 0)
        receptorGroupCount = 0;
    m_receptorGroupCount = receptorGroupCount > 255 ? 255 : receptorGroupCount;
    for (i = 0; i < receptorGroupCount; i++) {
        if (i < 255) {
            m_receptorGroups[i].Serialize(ar);
        } else {
            CReceptorArray discarded;
            discarded.Serialize(ar);
            for (k = 0; k < discarded.GetSize(); k++)
                delete discarded[k];
        }
    }
    ar >> emitterCount;
    if (emitterCount < 0)
        emitterCount = 0;
    m_emitterCount = emitterCount > 128 ? 128 : emitterCount;
    for (i = 0; i < emitterCount; i++) {
        BYTE dummy[EMITTER_SAVED_BYTES];
        BYTE* gene = (i < 128) ? &m_emitters[i].organ : dummy;
        for (k = 0; k < EMITTER_SAVED_BYTES; k++)
            ar >> gene[k];
    }
    ar >> reactionCount;
    if (reactionCount < 0)
        reactionCount = 0;
    m_reactionCount = reactionCount > 128 ? 128 : reactionCount;
    for (i = 0; i < reactionCount; i++) {
        BYTE dummy[REACTION_SAVED_BYTES];
        BYTE* gene = (i < 128) ? &m_reactions[i].reactant1Amount : dummy;
        for (k = 0; k < REACTION_SAVED_BYTES; k++)
            ar >> gene[k];
    }
}

// Looks up the locus byte of every receptor and emitter, then runs the genes once (tick 0). At birth (life stage 0)
// each receptor's locus starts at the receptor's nominal value.
// 0x0040c460
void COrgan::ResolveLoci()
{
    int g, i;
    for (g = 0; g < m_receptorGroupCount && g < 255; g++) {
        CReceptorArray& group = m_receptorGroups[g];
        int count = group.GetSize();
        for (i = 0; i < count; i++) {
            CReceptor* receptor = group[i];
            if (receptor == NULL)
                continue;
            const BYTE* settings = receptor->m_settings;
            receptor->m_locusAddress = FindLocusAddress(RECEPTOR_LOCUS, settings[RECEPTOR_ORGAN], settings[RECEPTOR_TISSUE],
                                                        settings[RECEPTOR_LOCUS_ID]);
            // a newborn's receptor loci start at their nominal values
            if (m_biochemistry != NULL && m_biochemistry->m_creature != NULL &&
                m_biochemistry->m_creature->m_lifeStage == 0 && receptor->m_locusAddress != NULL)
                *receptor->m_locusAddress = settings[RECEPTOR_NOMINAL];
        }
    }
    for (i = 0; i < m_emitterCount && i < 128; i++) {
        Emitter& emitter = m_emitters[i];
        emitter.locusAddress = FindLocusAddress(EMITTER_LOCUS, emitter.organ, emitter.tissue, emitter.locus);
    }
    ProcessGenes(0);
}

// Finds a locus for one of this organ's genes: organ 2 is this organ, anything else is passed to the biochemistry.
// 0x0040cd80
BYTE* COrgan::FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus)
{
    if (organ == 2) {
        return GetLocusAddress(type, tissue, locus);
    }
    if (m_biochemistry == NULL)
        return &s_invalidLocus;
    return m_biochemistry->FindLocusAddress(type, organ, tissue, locus);
}

// This organ's own loci. Receptors (type 0) can drive 0 the clock rate, 1 the repair rate and 2 the injury; emitters
// (type 1) can read 0 the clock rate, 1 the repair rate and 2 the life force. The tissue number is ignored. Anything
// else gets a dummy byte.
// RECONSTRUCTION NOTE: the gotos reproduce the original's shared return paths.
// 0x0040cdc0
// (Creatures2.exe also formats an unused "does not exist" message for an unknown locus)
BYTE* COrgan::GetLocusAddress(int type, BYTE tissue, BYTE locus)
{
    switch (locus) {
    case ORGAN_LOCUS_CLOCK_RATE:
        return &m_clockRate;
    case ORGAN_LOCUS_REPAIR_RATE:
        return &m_repairRate;
    case ORGAN_LOCUS_INJURY_OR_LIFE_FORCE:
        return type == RECEPTOR_LOCUS ? &m_injury : &m_lifeForce;
    default:
        return &s_invalidLocus;
    }
}

// the chemical level after adding / removing `amount` (clamped to 0 .. MAX_LEVEL); chemical 0 is none
static void AddChemical(CBiochemistry* biochemistry, BYTE chemical, BYTE amount)
{
    if (chemical == 0)
        return;
    int level = biochemistry->m_chemicals[chemical].concentration + amount;
    biochemistry->m_chemicals[chemical].concentration = (BYTE)(level > MAX_LEVEL ? MAX_LEVEL : level);
}

static void RemoveChemical(CBiochemistry* biochemistry, BYTE chemical, BYTE amount)
{
    if (chemical == 0)
        return;
    int level = biochemistry->m_chemicals[chemical].concentration - amount;
    biochemistry->m_chemicals[chemical].concentration = (BYTE)(level < 0 ? 0 : level);
}

// Runs the organ's genes once. Emitters: when their locus is above the threshold, on ticks that are a multiple of the
// rate, add chemical (gain scaled by the signal, or the gain itself). Receptor groups: average the nominal values,
// add the average excitation and subtract the average inhibition, and write the result to the group's locus.
// Reactions: see React. Returns TRUE if anything was active.
// LOGIC NOTE: the whole body is wrapped in catch (...). The Visual C++ of the time also caught hardware exceptions
// (access violations, division by zero) that way, so any fault here silently ends this run of the organ.
// 0x0040ce10
BOOL COrgan::ProcessGenes(BYTE tick)
{
    if (m_biochemistry == NULL)
        return FALSE;
    BOOL changed = FALSE;
    // the receptor whose locus gets a group's output: the group's last one (an empty group writes through the previous
    // group's last receptor, as the original does)
    CReceptor* receptor = NULL;
    int i, g;

    try {
        for (i = 0; i < m_emitterCount && i < 128; i++) {
            Emitter& emitter = m_emitters[i];
            if (emitter.locusAddress == NULL || emitter.rate == 0)
                continue;
            int value = *emitter.locusAddress;
            if (emitter.flags & EMITTER_INVERT)
                value = MAX_LEVEL - value;
            if (value == 0 || tick % emitter.rate != 0)
                continue;
            int signal = value - emitter.threshold;
            if (signal <= 0)
                continue;
            BYTE amount = (emitter.flags & EMITTER_DIGITAL) ? emitter.gain : (BYTE)((emitter.gain * signal) >> 8);
            AddChemical(m_biochemistry, emitter.chemical, amount);
            if (emitter.flags & EMITTER_CLEAR_LOCUS)
                *emitter.locusAddress = 0;
            changed = TRUE;
        }

        for (g = 0; g < m_receptorGroupCount && g < 255; g++) {
            CReceptorArray& group = m_receptorGroups[g];
            if (group.GetSize() <= 0)
                continue;
            receptor = NULL;
            int excitation = 0, inhibition = 0, excitators = 0, inhibitors = 0, nominal = 0;
            for (i = 0; i < group.GetSize(); i++) {
                CReceptor* current = group[i];
                if (current == NULL)
                    continue;
                receptor = current;
                const BYTE* settings = receptor->m_settings;
                if (settings[RECEPTOR_CHEMICAL] == 0)
                    continue;
                int signal = m_biochemistry->m_chemicals[settings[RECEPTOR_CHEMICAL]].concentration - settings[RECEPTOR_THRESHOLD];
                if (signal < 0)
                    signal = 0;
                else if (signal > 0)
                    signal = (settings[RECEPTOR_FLAGS] & RECEPTOR_DIGITAL) ? settings[RECEPTOR_GAIN]
                                                                           : (settings[RECEPTOR_GAIN] * signal) >> 8;
                if (settings[RECEPTOR_FLAGS] & RECEPTOR_INHIBITORY) {
                    inhibition += signal;
                    inhibitors++;
                } else {
                    excitation += signal;
                    excitators++;
                }
                nominal += settings[RECEPTOR_NOMINAL];
                changed = TRUE;
            }
            // the receptors' average nominal value, raised by the average excitation, lowered by the average inhibition
            BYTE output = 0;
            if (excitators + inhibitors > 0)
                output = (BYTE)(nominal / (excitators + inhibitors));
            if (excitators != 0) {
                int raised = output + (BYTE)(excitation / excitators);
                output = (BYTE)(raised > MAX_LEVEL ? MAX_LEVEL : raised);
            }
            if (inhibitors != 0) {
                int lowered = output - (BYTE)(inhibition / inhibitors);
                output = (BYTE)(lowered < 0 ? 0 : lowered);
            }
            // FIXED (was ORIGINAL BUG): skip empty receptor groups and verify receptor and its locusAddress before writing.
            if (receptor != NULL && receptor->m_locusAddress != NULL)
                *receptor->m_locusAddress = output;
        }

        for (i = 0; i < m_reactionCount; i++)
            changed |= React(i, tick);
    } catch (...) {
        // whatever a gene raised ends the run; what ran so far counts
    }
    return changed;
}

// One reaction gene. The amount that can react is the smallest of (reactant concentration / amount needed); a
// half-life step at the reaction's rate decides how much of that reacts this time. The reactants are reduced and the
// products increased by their amounts times that. Returns FALSE when nothing reacted.
// FIXED (was ORIGINAL BUG): combine m_ticks's upper bits with tick so reactions with rate >= 128 (mask >= 0x1ff)
// can match, guard against zero reactant amounts, and return FALSE when nothing reacted.
// 0x0040d0f0
BOOL COrgan::React(int index, BYTE tick)
{
    if (m_biochemistry == NULL || index < 0 || index >= m_reactionCount || index >= 128)
        return FALSE;
    const Reaction& reaction = m_reactions[index];
    const Chemical* chemicals = m_biochemistry->m_chemicals;
    // how many times the reactants allow the reaction (a missing reactant does not limit it)
    BYTE ratio1 = MAX_LEVEL, ratio2 = MAX_LEVEL;
    if (reaction.reactant1 != 0) {
        if (reaction.reactant1Amount == 0)
            return FALSE;
        ratio1 = (BYTE)(chemicals[reaction.reactant1].concentration / reaction.reactant1Amount);
    }
    if (reaction.reactant2 != 0) {
        if (reaction.reactant2Amount == 0)
            return FALSE;
        ratio2 = (BYTE)(chemicals[reaction.reactant2].concentration / reaction.reactant2Amount);
    }
    BYTE possible = ratio1 < ratio2 ? ratio1 : ratio2;
    if (possible == 0)
        return FALSE;

    // the share that reacts this tick: what the reaction rate's half-life takes off
    UINT fullTick = ((UINT)m_ticks & ~0xffu) | (UINT)tick;
    BYTE remaining = possible;
    BYTE reacted = (BYTE)(possible - ApplyHalfLife(&remaining, reaction.rate, fullTick));
    if (reacted == 0)
        return FALSE;
    RemoveChemical(m_biochemistry, reaction.reactant1, (BYTE)(reaction.reactant1Amount * reacted));
    RemoveChemical(m_biochemistry, reaction.reactant2, (BYTE)(reaction.reactant2Amount * reacted));
    AddChemical(m_biochemistry, reaction.product1, (BYTE)(reaction.product1Amount * reacted));
    AddChemical(m_biochemistry, reaction.product2, (BYTE)(reaction.product2Amount * reacted));
    return TRUE;
}

// The organ's ATP cost per run: 2 plus one for every ten genes. Its share per tick (cost * clock rate / 255) is added
// to the biochemistry's total.
// FIXED (was ORIGINAL QUIRK): subtract this organ's previous share before adding the updated one (and multiply by
// m_clockRate / 255.0 so m_clockRate == 0 cannot divide by zero).
// 0x0040d2d0
void COrgan::CalculateEnergyCost()
{
    if (m_biochemistry != NULL && m_energyCost != 0)
        m_biochemistry->m_energyCost -= (double)m_energyCost * (double)m_clockRate / 255.0;
    m_energyCost = (m_reactionCount + m_emitterCount + m_receptorCount) / 10 + 2;
    if (m_biochemistry != NULL)
        m_biochemistry->m_energyCost += (double)m_energyCost * (double)m_clockRate / 255.0;
}

// Works out the organ's type from the organ type table: the first reaction, then emitter, then receptor gene that
// matches a table row gives the type (rows are tried in order). An organ that matches nothing keeps NUM_ORGAN_TYPES.
// LOGIC NOTE: nothing happens once the organ has a type, so genes added at later life stages never change it.
// 0x0040d320
void COrgan::Classify()
{
    int idx;
    int t;
    const OrganTypeRule* rule;
    const OrganTypeRule* const ruleEnd = g_organTypeRules + NUM_ORGAN_TYPES;

    if (0 < m_reactionCount) {
        const Reaction* r = m_reactions;
        idx = 0;
        do {
            if (m_type != NUM_ORGAN_TYPES) {
                break;
            }
            t = 0;
            rule = g_organTypeRules;
            do {
                if (rule->kind == 2) {
                    BYTE range = rule->range;
                    if (range == 0) {
                        if (((r->reactant1 != 0 && r->reactant1 == rule->first) ||
                             (r->reactant2 != 0 && r->reactant2 == rule->first)) &&
                            ((r->product1 != 0 && r->product1 == rule->second) ||
                             (r->product2 != 0 && r->product2 == rule->second))) {
                            m_type = t;
                            break;
                        }
                    } else {
                        BYTE b = r->reactant1;
                        if ((b != 0 && rule->first <= b &&
                             (int)b <= ((rule->first - 1) + (int)range)) ||
                            ((b = r->reactant2, b != 0) && rule->first <= b &&
                             (int)b <= ((rule->first - 1) + (int)range))) {
                            b = r->product1;
                            if ((b != 0 && rule->second <= b &&
                                 (int)b <= ((rule->second - 1) + (int)range)) ||
                                ((b = r->product2, b != 0) && rule->second <= b &&
                                 (int)b <= ((rule->second - 1) + (int)range))) {
                                m_type = t;
                                break;
                            }
                        }
                    }
                }
                rule++;
                t++;
            } while (rule < ruleEnd);
            idx++;
            r++;
        } while (idx < m_reactionCount);
    }

    int e = 0;
    if (0 < m_emitterCount) {
        const Emitter* em = m_emitters;
        do {
            if (m_type != NUM_ORGAN_TYPES) {
                break;
            }
            t = 0;
            rule = g_organTypeRules;
            do {
                if (rule->kind == 0) {
                    BYTE chemical = em->chemical;
                    if (rule->range == 0) {
                        // FIXED (was ORIGINAL BUG): require chemical != 0 for both rule->first and rule->second so an
                        // emitter with chemical 0 ("none") cannot match a rule whose second chemical is 0.
                        if (chemical != 0 && (chemical == rule->first || chemical == rule->second)) {
                            m_type = t;
                            break;
                        }
                    } else if ((chemical != 0 && rule->first <= chemical) &&
                               ((int)chemical <= (((int)rule->range - 1) + (int)rule->first))) {
                        m_type = t;
                        break;
                    }
                }
                rule++;
                t++;
            } while (rule < ruleEnd);
            e++;
            em++;
        } while (e < m_emitterCount);
    }

    int g = 0;
    if (0 < m_receptorGroupCount) {
        CReceptorArray* group = m_receptorGroups;
        do {
            if (m_type != NUM_ORGAN_TYPES) {
                return;
            }
            int i = 0;
            int count = group->GetSize();
            if (0 < count) {
                do {
                    if (m_type != NUM_ORGAN_TYPES) {
                        break;
                    }
                    CReceptor* rec = (*group)[i];
                    if (rec == NULL) {
                        i++;
                        continue;
                    }
                    int u = 0;
                    rule = g_organTypeRules;
                    do {
                        if (rule->kind == 1) {
                            BYTE chemical = rec->m_settings[3];
                            if (rule->range == 0) {
                                // FIXED (was ORIGINAL BUG): require chemical != 0 for both rule->first and rule->second
                                // so a receptor with chemical 0 ("none") cannot match a rule whose second chemical is 0.
                                if (chemical != 0 && (chemical == rule->first || chemical == rule->second)) {
                                    m_type = u;
                                    break;
                                }
                            } else if ((chemical != 0 && rule->first <= chemical) &&
                                       ((int)chemical <= (((int)rule->range - 1) + (int)rule->first))) {
                                m_type = u;
                                break;
                            }
                        }
                        rule++;
                        u++;
                    } while (rule < ruleEnd);
                    i++;
                } while (i < count);
            }
            g++;
            group++;
        } while (g < m_receptorGroupCount);
    }
}

