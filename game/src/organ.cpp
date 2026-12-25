// Creatures2.exe organ (COrgan): one organ of a creature's biochemistry. Reads its receptor, emitter and reaction genes,
// runs them on its own clock, burns ATP, takes injury and repairs itself, and works out which kind of organ it is from
// its genes (the organ type table). Class declaration: src/organ.h. Related: src/biochemistry.cpp (the owner),
// src/organ_body.cpp (the body organ), src/receptor.cpp, src/emitter.cpp, src/half_life.cpp.
// Expanded from IMPLEMENT_SERIAL(COrgan, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00442c70 scalar deleting destructor, 0x00442c90 CReceptorArray constructor (inline), 0x00449620 its scalar deleting
// destructor. Library code: 0x0045e9f6 / 0x0045ea78 (vector constructor / destructor helpers used for
// m_receptorGroups).
#include <windows.h>
#include <stdio.h>
#include "organ.h"
#include "biochemistry.h"
#include "creature.h"
#include "genome.h"

// RE_CLASS(COrgan)
// RE_HOOK(CreateObject, 0x00442ac0)
// RE_HOOK(GetRuntimeClass, 0x00442b20)
// RE_HOOK(COrgan, 0x00442b70)
// RE_HOOK(~COrgan, 0x00442e00)
// RE_HOOK(Serialize, 0x00442ed0)
// RE_HOOK(Injure, 0x00443b50)
// RE_HOOK(DecayLifeForce, 0x00443bd0)
// RE_HOOK(Repair, 0x00443c10)
// RE_HOOK(FindLocusAddress, 0x00443cd0)
// RE_HOOK(GetLocusAddress, 0x00443d10)
// RE_HOOK(CalculateEnergyCost, 0x00444240)
// RE_HOOK(Classify, 0x00444290)
// RE_HOOK(ConsumeEnergy, 0x00444570)
// RE_HOOK(ResolveLoci, 0x00442d40)
// RE_HOOK(Update, 0x00443a80)
// RE_HOOK(ProcessGenes, 0x00443db0)
// RE_HOOK(React, 0x00444080)
// RE_HOOK(Init, 0x00442cb0)
// RE_HOOK(ReadGenes, 0x00443660)
// RE_HOOK(operator>>, 0x00442b50)

extern const int g_organBaseEnergyCost = 2;  // 0x0046552c (read by CBrain::CalculateEnergyCost)

static CRuntimeClass* __stdcall COrgan_GetBaseClass()  // 0x0044b0d0 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass COrgan::classCOrgan = {  // schema: the original's (VERSIONABLE_SCHEMA | 1); was 1 (linking)
    "COrgan", sizeof(COrgan), 0x80000001, &COrgan::CreateObject, &COrgan_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_COrgan(RUNTIME_CLASS(COrgan));

// Loads a COrgan pointer from an archive (MFC's standard extraction operator).
// 0x00442b50
CArchive& __stdcall operator>>(CArchive& ar, COrgan*& pOb)
{
    pOb = (COrgan*)ar.ReadObject(RUNTIME_CLASS(COrgan));
    return ar;
}

BYTE COrgan::s_invalidLocus;  // 0x0047ff90

// 0x00472ae8: the organ types and the genes that give them
// Row t gives organ type t. Rows 0 and 1 never match (row 0 is the body's type). Some readable examples: row 8
// ATP (99) -> ADP (100), row 9 ADP -> ATP (ORGAN_TYPE_9), row 17 the antigens 248 .. 255 -> the antibodies
// 240 .. 247 (the immune organ that fights bacteria, src/bacterium.cpp).
static const OrganTypeRule g_organTypeRules[NUM_ORGAN_TYPES] = {
    {3, 0, 0, 0},     {3, 0, 0, 0},      {2, 18, 1, 17},  {0, 55, 0, 0},    {0, 56, 59, 0},   {0, 104, 112, 0},
    {1, 76, 0, 0},    {2, 117, 44, 0},   {2, 99, 100, 0}, {2, 100, 99, 0},  {2, 96, 95, 0},   {2, 113, 152, 0},
    {2, 78, 75, 0},   {2, 75, 78, 0},    {2, 73, 70, 0},  {2, 92, 4, 0},    {2, 14, 156, 0},  {2, 248, 240, 8},
    {2, 172, 4, 0},   {2, 113, 113, 0},  {2, 107, 0, 0},
};

// MFC factory: an empty organ for the loader.
// 0x00442ac0
CObject* __stdcall COrgan::CreateObject()
{
    return new COrgan;
}

// MFC run-time type information.
// 0x00442b20
CRuntimeClass* COrgan::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COrgan::classCOrgan;
}

static const UINT kClockPeriod = 255;  // an organ ticks when m_clock + m_clockRate reaches it

// Emitter::flags
static const BYTE kEmitterClearLocus = 1;  // clear the locus after sampling
static const BYTE kEmitterEmitGain = 2;    // emit the gain itself, not gain * signal / 256
static const BYTE kEmitterInvert = 4;      // sample 255 - the locus
// CReceptor::m_settings (0 .. 2 are the locus: organ, tissue, locus)
static const int kReceptorChemical = 3;
static const int kReceptorThreshold = 4;
static const int kReceptorNominal = 5;
static const int kReceptorGain = 6;
static const int kReceptorFlags = 7;
static const BYTE kReceptorInhibit = 1;    // kReceptorFlags: the signal lowers the output
static const BYTE kReceptorDigital = 2;    // kReceptorFlags: any signal gives the gain itself

// An organ with default settings: unclassified, clock rate 128, life force 128 (half of the 0..255 scale, kept
// internally as 128 / 255 of a million), damage rate 10, no genes.
// 0x00442b70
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
// 0x00442e00
COrgan::~COrgan()
{
    int groupCount = m_receptorGroupCount < 255 ? m_receptorGroupCount : 255;
    if (0 < groupCount) {
        int i = 0;
        do {
            CReceptorArray& group = m_receptorGroups[i];
            if (group.GetSize() != 0) {
                do {
                    CReceptor* receptor = group[0];
                    group.RemoveAt(0, 1);
                    if (receptor != NULL) {
                        delete receptor;
                    }
                } while (group.GetSize() != 0);
            }
            i++;
        } while (i < groupCount);
    }
}

// Saves or loads the organ's state, its receptor groups (each as a CObArray of CReceptor objects), its emitters and
// its reactions. The locus pointers are not saved; CBiochemistry::Serialize calls ResolveLoci after loading.
// RECONSTRUCTION NOTE: the AR_STORE / AR_LOAD macros write CArchive's inline operators out longhand where the original
// compiler expanded them inline; the plain << and >> lines are where it called the out-of-line operators.
// 0x00442ed0
void COrgan::Serialize(CArchive& ar)
{
#define AR_STORE(T, v) \
    do { \
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(T)) ar.Flush(); \
        *(T*)ar.m_lpBufCur = (v); \
        ar.m_lpBufCur += sizeof(T); \
    } while (0)
#define AR_LOAD(T, v) \
    do { \
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(T)) \
            ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(T))); \
        (v) = *(T*)ar.m_lpBufCur; \
        ar.m_lpBufCur += sizeof(T); \
    } while (0)

    int i;

    if (ar.IsStoring()) {
        AR_STORE(int, m_type);
        AR_STORE(BYTE, m_clockRate);
        AR_STORE(BYTE, m_clock);
        ar << m_ticks;
        AR_STORE(BYTE, m_lifeForce);
        AR_STORE(float, m_initialLifeForce);
        AR_STORE(float, m_shortTermLifeForce);
        AR_STORE(float, m_longTermLifeForce);
        AR_STORE(BYTE, m_damageRate);
        AR_STORE(BYTE, m_repairRate);
        AR_STORE(BYTE, m_injury);
        ar << m_energyCost;
        ar << m_atpDamage;
        ar << m_hadEnergy;
        ar << m_receptorCount;
        ar << m_receptorGroupCount;

        for (i = 0; i < m_receptorGroupCount; i++) {
            CObArray* group = &m_receptorGroups[i];
            group->Serialize(ar);
        }

        ar << m_emitterCount;
        for (i = 0; i < m_emitterCount; i++) {
            Emitter* e = &m_emitters[i];
            AR_STORE(BYTE, e->organ);
            AR_STORE(BYTE, e->tissue);
            AR_STORE(BYTE, e->locus);
            AR_STORE(BYTE, e->chemical);
            AR_STORE(BYTE, e->threshold);
            AR_STORE(BYTE, e->rate);
            AR_STORE(BYTE, e->gain);
            AR_STORE(BYTE, e->flags);
        }

        ar << m_reactionCount;
        for (i = 0; i < m_reactionCount; i++) {
            Reaction* r = &m_reactions[i];
            AR_STORE(BYTE, r->reactant1Amount);
            AR_STORE(BYTE, r->reactant1);
            AR_STORE(BYTE, r->reactant2Amount);
            AR_STORE(BYTE, r->reactant2);
            AR_STORE(BYTE, r->rate);
            AR_STORE(BYTE, r->product1Amount);
            AR_STORE(BYTE, r->product1);
            AR_STORE(BYTE, r->product2Amount);
            AR_STORE(BYTE, r->product2);
        }
    } else {
        AR_LOAD(int, m_type);
        AR_LOAD(BYTE, m_clockRate);
        AR_LOAD(BYTE, m_clock);
        ar >> m_ticks;
        AR_LOAD(BYTE, m_lifeForce);
        AR_LOAD(float, m_initialLifeForce);
        AR_LOAD(float, m_shortTermLifeForce);
        AR_LOAD(float, m_longTermLifeForce);
        AR_LOAD(BYTE, m_damageRate);
        AR_LOAD(BYTE, m_repairRate);
        AR_LOAD(BYTE, m_injury);
        ar >> m_energyCost;
        ar >> m_atpDamage;
        ar >> m_hadEnergy;
        ar >> m_receptorCount;
        ar >> m_receptorGroupCount;

        int loadedGroups = m_receptorGroupCount;
        if (m_receptorGroupCount < 0) {
            m_receptorGroupCount = 0;
        } else if (m_receptorGroupCount > 255) {
            m_receptorGroupCount = 255;
        }
        for (i = 0; i < loadedGroups; i++) {
            if (i < 255) {
                CObArray* group = &m_receptorGroups[i];
                group->Serialize(ar);
            } else {
                CObArray discard;
                discard.Serialize(ar);
                for (int k = 0; k < discard.GetSize(); k++) {
                    delete discard[k];
                }
            }
        }

        ar >> m_emitterCount;
        int loadedEmitters = m_emitterCount;
        if (m_emitterCount < 0) {
            m_emitterCount = 0;
        } else if (m_emitterCount > 128) {
            m_emitterCount = 128;
        }
        for (i = 0; i < loadedEmitters; i++) {
            Emitter dummy;
            Emitter* e = i < 128 ? &m_emitters[i] : &dummy;
            ar >> e->organ >> e->tissue >> e->locus;
            ar >> e->chemical >> e->threshold >> e->rate >> e->gain >> e->flags;
        }

        ar >> m_reactionCount;
        int loadedReactions = m_reactionCount;
        if (m_reactionCount < 0) {
            m_reactionCount = 0;
        } else if (m_reactionCount > 128) {
            m_reactionCount = 128;
        }
        for (i = 0; i < loadedReactions; i++) {
            Reaction dummy;
            Reaction* r = i < 128 ? &m_reactions[i] : &dummy;
            ar >> r->reactant1Amount >> r->reactant1;
            ar >> r->reactant2Amount >> r->reactant2;
            ar >> r->rate;
            ar >> r->product1Amount >> r->product1;
            ar >> r->product2Amount >> r->product2;
        }
    }

#undef AR_STORE
#undef AR_LOAD
}

// Sets the organ up from its organ gene: clock rate, damage rate, life force (0 counts as 1), starting clock and the
// ATP damage (the injury per run without enough ATP, as a fraction of 255 of the initial life force).
// 0x00442cb0
void COrgan::Init(BYTE clockRate, BYTE damageRate, BYTE lifeForce, BYTE clock, BYTE atpDamage)
{
    m_clockRate = clockRate;
    m_clock = clock;
    if (lifeForce == 0) {
        lifeForce = 1;
    }
    m_lifeForce = lifeForce;

    const double scaledLifeForce = static_cast<double>(lifeForce) * 1000000.0f;
    m_damageRate = damageRate;
    const float initialLifeForce = static_cast<float>(scaledLifeForce * (1.0f / 255.0f));
    m_initialLifeForce = initialLifeForce;
    m_shortTermLifeForce = initialLifeForce;
    m_longTermLifeForce = m_initialLifeForce;

    if (atpDamage <= 1) {
        atpDamage = 1;
    }
    // The integer cast reproduces _ftol's truncation toward zero.
    m_atpDamage = static_cast<int>(
        static_cast<double>(atpDamage) * m_initialLifeForce * (1.0 / 255.0));
}

// Looks up the locus byte of every receptor and emitter. At birth (life stage 0) each receptor's locus starts at the
// receptor's nominal value.
// 0x00442d40
void COrgan::ResolveLoci()
{
    int g = 0;
    if (0 < m_receptorGroupCount) {
        do {
            CReceptorArray& group = m_receptorGroups[g];
            int count = group.GetSize();
            int i = 0;
            if (0 < count) {
                do {
                    CReceptor* receptor = group[i];
                    if (receptor != NULL) {
                        BYTE* locus = FindLocusAddress(0, receptor->m_settings[0], receptor->m_settings[1], receptor->m_settings[2]);
                        receptor->m_locusAddress = locus;
                        if (locus != NULL && m_biochemistry != NULL && m_biochemistry->m_creature != NULL &&
                            m_biochemistry->m_creature->m_lifeStage == 0) {
                            *locus = receptor->m_settings[5];  // kReceptorNominal
                        }
                    }
                    i++;
                } while (i < count);
            }
            g++;
        } while (g < m_receptorGroupCount);
    }
    int emitterCount = m_emitterCount;
    int e = 0;
    Emitter* emitter = m_emitters;
    if (0 < emitterCount) {
        do {
            emitter->locusAddress = FindLocusAddress(1, emitter->organ, emitter->tissue, emitter->locus);
            emitterCount = m_emitterCount;
            e++;
            emitter++;
        } while (e < emitterCount);
    }
    // LOGIC NOTE: the organ then runs its genes once with tick 0, outside its clock and without using ATP. This happens
    // every time the loci are resolved: at birth, at each new life stage and after every load.
    ProcessGenes(0);
}

// Reads this organ's receptor, emitter and reaction genes: the ones between the genome cursor and the next organ gene
// that are expressed at the current life stage. Receptors on the same locus share a group. An emitter with the same
// locus and chemical as an existing one replaces its settings; receptors and reactions are always added. Then the
// energy cost and the organ type are worked out.
// 0x00443660
void COrgan::ReadGenes(CGenome* genome)
{
    if (genome == NULL) {
        return;
    }
    int found;

    genome->SaveCursor();
    try {
        for (;;) {
            found = genome->FindNextGene(1, 0, 5, 0, 3);  // receptor genes (biochemistry subtype 0), up to the next organ gene
            if (found == 0 || m_receptorCount == 128) {
                break;
            }
            CReceptor* receptor = new CReceptor;
            // FIXED (was ORIGINAL QUIRK): break instead of dead self-assignment if allocation ever returns NULL.
            if (receptor == NULL) {
                break;
            }
            m_receptorCount++;
            receptor->m_settings[0] = (BYTE)genome->ReadRange(0, 2);  // organ: 0 brain, 1 creature, 2 this organ
            receptor->m_settings[1] = (BYTE)genome->ReadRange(0, 255);
            receptor->m_settings[2] = (BYTE)genome->ReadRange(0, 255);
            receptor->m_settings[3] = (BYTE)genome->ReadRange(0, 255);
            receptor->m_settings[4] = (BYTE)genome->ReadRange(0, 255);
            receptor->m_settings[5] = (BYTE)genome->ReadRange(0, 255);
            receptor->m_settings[6] = (BYTE)genome->ReadRange(0, 255);
            receptor->m_settings[7] = (BYTE)genome->ReadRange(0, 255);
            // find the group for this locus, or g == m_receptorGroupCount for a new one
            int g = 0;
            while (g < m_receptorGroupCount) {
                if (m_receptorGroups[g].GetSize() > 0 && m_receptorGroups[g][0] != NULL) {
                    CReceptor* first = m_receptorGroups[g][0];
                    if (first->m_settings[0] == receptor->m_settings[0] &&
                        first->m_settings[1] == receptor->m_settings[1] &&
                        first->m_settings[2] == receptor->m_settings[2]) {
                        break;
                    }
                }
                g++;
            }
            if (g < 255) {
                m_receptorGroups[g].SetAtGrow(m_receptorGroups[g].GetSize(), receptor);
                if (g == m_receptorGroupCount) {
                    m_receptorGroupCount++;
                }
            } else {
                delete receptor;
                m_receptorCount--;
            }
        }
    } catch (CMemoryException* e) {
        // FIXED (was ORIGINAL BUG): delete the MFC exception object after reporting it so it does not leak.
        e->ReportError();
        e->Delete();
    }
    genome->RestoreCursor();

    found = genome->FindNextGene(1, 1, 5, 0, 3);  // emitter genes (subtype 1)
    for (;;) {
        if (found == 0 || m_emitterCount == 128) {
            genome->RestoreCursor();
            found = genome->FindNextGene(1, 2, 5, 0, 3);  // reaction genes (subtype 2)
            while (found != 0) {
                // FIXED (was ORIGINAL QUIRK): allow all 128 slots of m_reactions (matching receptors and emitters).
                if (m_reactionCount == 128) {
                    break;
                }
                Reaction* r = &m_reactions[m_reactionCount];
                m_reactionCount++;
                // gene order: amount, chemical for each of the four, then the rate (stored in a different order)
                r->reactant1Amount = (BYTE)genome->ReadRange(1, 16);
                r->reactant1 = (BYTE)genome->ReadRange(0, 255);
                r->reactant2Amount = (BYTE)genome->ReadRange(1, 16);
                r->reactant2 = (BYTE)genome->ReadRange(0, 255);
                r->product1Amount = (BYTE)genome->ReadRange(1, 16);
                r->product1 = (BYTE)genome->ReadRange(0, 255);
                r->product2Amount = (BYTE)genome->ReadRange(1, 16);
                r->product2 = (BYTE)genome->ReadRange(0, 255);
                r->rate = (BYTE)genome->ReadRange(0, 255);
                found = genome->FindNextGene(1, 2, 5, 0, 3);
            }
            genome->RestoreCursor();
            CalculateEnergyCost();
            Classify();
            return;
        }

        UINT organ = genome->ReadRange(0, 2);
        UINT tissue = genome->ReadRange(0, 255);
        UINT locus = genome->ReadRange(0, 255);
        UINT chemical = genome->ReadRange(0, 255);

        int count = m_emitterCount;
        int idx = 0;
        Emitter* e = NULL;
        if (0 < count) {
            do {
                Emitter* old = &m_emitters[idx];
                if (old->organ == organ) {
                    if (old->tissue == tissue) {
                        if (old->locus == locus) {
                            if (old->chemical == chemical) {
                                e = old;
                                break;
                            }
                        }
                    }
                }
                idx++;
            } while (idx < count);
        }
        if (count <= idx) {
            m_emitterCount = count + 1;
            e = &m_emitters[count];
            e->organ = (BYTE)organ;
            e->tissue = (BYTE)tissue;
            e->locus = (BYTE)locus;
            e->chemical = (BYTE)chemical;
        }
        e->threshold = (BYTE)genome->ReadRange(0, 255);
        e->rate = (BYTE)genome->ReadRange(1, 255);
        e->gain = (BYTE)genome->ReadRange(0, 255);
        e->flags = (BYTE)genome->ReadRange(0, 255);
        // FIXED (was ORIGINAL QUIRK): removed redundant re-writes of organ, tissue and locus (already matched or set).
        found = genome->FindNextGene(1, 1, 5, 0, 3);
    }
}

// One biochemistry tick for this organ. The clock rate is added to the clock; each time it passes 255 the organ runs:
// it pays its ATP cost (or takes ATP damage), runs its genes, repairs, takes any injury its injury locus asks for, and
// slowly ages. Returns FALSE (and does nothing) once the organ is dead.
// 0x00443a80
BOOL COrgan::Update()
{
    if (m_longTermLifeForce > 0.5f) {
        UINT clock = (UINT)m_clockRate + (UINT)m_clock;
        UINT changed = 0;
        m_clock = (BYTE)(clock % kClockPeriod);
        if (clock >= kClockPeriod) {
            m_hadEnergy = ConsumeEnergy();
            if (m_hadEnergy == 0) {
                Injure(m_atpDamage);
            } else {
                // ORIGINAL QUIRK: "| 1" makes `changed` always non-zero, so ProcessGenes' result does not matter and
                // the organ ages on every run that had energy.
                changed = ProcessGenes((UINT)m_ticks) | 1;
            }
            BOOL repaired = Repair(m_hadEnergy);
            if (m_injury != 0) {
                Injure((int)((double)m_injury * m_initialLifeForce * (1.0 / 255.0) * 0.1f));  // a tenth of injury / 255 of the initial life force
                m_injury = 0;
            }
            m_ticks++;
            if (changed != 0 || repaired != 0) {
                DecayLifeForce();
            }
        }
        return TRUE;
    }
    return FALSE;
}

// Takes `amount` off the short-term life force (not below 0), updates the 0..255 life force locus and adds the same
// damage, on the 0..255 scale, to the injury chemical.
// 0x00443b50
void COrgan::Injure(int amount)
{
    double lifeForce = (double)m_shortTermLifeForce - amount;
    if (lifeForce <= 0.0)
        lifeForce = 0.0;
    m_shortTermLifeForce = (float)lifeForce;
    if (m_initialLifeForce > 0.0f) {
        int scaled = (int)(lifeForce * 255.0f / m_initialLifeForce);
        if (scaled < 0)
            scaled = 0;
        else if (scaled > 255)
            scaled = 255;
        m_lifeForce = (BYTE)scaled;
        if (m_biochemistry != NULL && amount > 0) {
            int delta = (int)(amount * 255.0 / m_initialLifeForce);
            if (delta > 255)
                delta = 255;
            int injury = delta + m_biochemistry->m_chemicals[CHEM_INJURY].concentration;
            if (injury > 255)
                injury = 255;
            m_biochemistry->m_chemicals[CHEM_INJURY].concentration = (BYTE)injury;
        }
    } else {
        m_lifeForce = 0;
    }
}

// Ageing: both life forces lose a hundred-thousandth of themselves.
// 0x00443bd0
void COrgan::DecayLifeForce()
{
    m_shortTermLifeForce = (float)(m_shortTermLifeForce - 0.00001f * (double)m_shortTermLifeForce);
    m_longTermLifeForce = (float)(m_longTermLifeForce - 0.00001f * (double)m_longTermLifeForce);
    if (m_initialLifeForce > 0.0f) {
        int scaled = (int)((double)m_shortTermLifeForce * 255.0f / m_initialLifeForce);
        if (scaled < 0)
            scaled = 0;
        else if (scaled > 255)
            scaled = 255;
        m_lifeForce = (BYTE)scaled;
    } else {
        m_lifeForce = 0;
    }
}

// Lets the long-term life force fall towards the short-term one (at the damage rate), and, if the organ had energy,
// heals the short-term life force towards the long-term one (at the repair rate), adding the amount healed to the
// repair chemical. Returns TRUE when more than 0.5 of damage was outstanding and the organ had energy.
// FIXED (was ORIGINAL BUG): clamp negative damage (in case a loaded save already overshot), recompute the remaining
// gap after moving m_longTermLifeForce so m_shortTermLifeForce never overshoots it when m_damageRate + m_repairRate
// > 255, and clamp the repair chemical delta without casting a negative value to BYTE.
// 0x00443c10
BOOL COrgan::Repair(BOOL hadEnergy)
{
    double damage = (double)m_longTermLifeForce - m_shortTermLifeForce;
    if (damage < 0.0) {
        m_shortTermLifeForce = m_longTermLifeForce;
        damage = 0.0;
    }
    m_longTermLifeForce = (float)(m_longTermLifeForce - m_damageRate * damage * (1.0f / 255.0f));
    if (hadEnergy) {
        double remaining = (double)m_longTermLifeForce - m_shortTermLifeForce;
        if (remaining > 0.0) {
            double repair = m_repairRate * remaining * (1.0 / 255.0);
            m_shortTermLifeForce = (float)(repair + m_shortTermLifeForce);
            if (m_initialLifeForce > 0.0f && m_biochemistry != NULL) {
                int delta = (int)(repair * 255.0 / m_initialLifeForce);
                if (delta > 0) {
                    int repaired = delta + m_biochemistry->m_chemicals[CHEM_REPAIR].concentration;
                    if (repaired > 255)
                        repaired = 255;
                    m_biochemistry->m_chemicals[CHEM_REPAIR].concentration = (BYTE)repaired;
                }
            }
        }
    }
    if (m_initialLifeForce > 0.0f) {
        int scaled = (int)((double)m_shortTermLifeForce * 255.0f / m_initialLifeForce);
        if (scaled < 0)
            scaled = 0;
        else if (scaled > 255)
            scaled = 255;
        m_lifeForce = (BYTE)scaled;
    } else {
        m_lifeForce = 0;
    }
    return damage > 0.5 && hadEnergy;
}

// Finds a locus for one of this organ's genes: organ 2 is this organ, anything else is passed to the biochemistry.
// 0x00443cd0
BYTE* COrgan::FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus)
{
    if (organ == 2) {
        return GetLocusAddress(type, tissue, locus);
    }
    if (m_biochemistry == NULL) {
        return &s_invalidLocus;
    }
    return m_biochemistry->FindLocusAddress(type, organ, tissue, locus);
}

// This organ's own loci. Receptors (type 0) can drive 0 the clock rate, 1 the repair rate and 2 the injury; emitters
// (type 1) can read 0 the clock rate, 1 the repair rate and 2 the life force. The tissue number is ignored. Anything
// else gets a dummy byte.
// RECONSTRUCTION NOTE: the gotos reproduce the original's shared return paths.
// 0x00443d10
BYTE* COrgan::GetLocusAddress(int type, BYTE tissue, BYTE locus)
{
    if (type == 0) {
        if (locus == 0) {
LocusClockRate:
            return &m_clockRate;
        }
        if (locus == 1) {
LocusRepairRate:
            return &m_repairRate;
        }
        if (locus == 2) {
            return &m_injury;
        }
    } else {
        if (locus == 0) {
            goto LocusClockRate;
        }
        if (locus == 1) {
            goto LocusRepairRate;
        }
        if (locus == 2) {
            return &m_lifeForce;
        }
    }
    // FIXED (was ORIGINAL QUIRK): removed unused sprintf formatting of an error message that was never shown or logged.
    return &s_invalidLocus;
}

// Runs the organ's genes once. Emitters: when their locus is above the threshold, on ticks that are a multiple of the
// rate, add chemical (gain scaled by the signal, or the gain itself). Receptor groups: average the nominal values,
// add the average excitation and subtract the average inhibition, and write the result to the group's locus.
// Reactions: see React. Returns TRUE if anything was active.
// LOGIC NOTE: the whole body is wrapped in catch (...). The Visual C++ of the time also caught hardware exceptions
// (access violations, division by zero) that way, so any fault here silently ends this run of the organ.
// 0x00443db0
BOOL COrgan::ProcessGenes(UINT tick)
{
    if (m_biochemistry == NULL) {
        return FALSE;
    }
    BOOL changed = FALSE;
    CReceptor* receptor = NULL;
    int i, g;

    try {
        for (i = 0; i < m_emitterCount; i++) {
            Emitter& e = m_emitters[i];
            if (e.locusAddress == NULL) {
                continue;
            }
            int value;
            if ((e.flags & kEmitterInvert) == 0) {
                value = *e.locusAddress;
            } else {
                value = 255 - *e.locusAddress;
            }
            if (value != 0) {
                if (e.rate != 0 && tick % e.rate == 0) {
                    int signal = value - e.threshold;
                    if (signal > 0) {
                        if ((e.flags & kEmitterEmitGain) == 0) {
                            if (e.chemical != 0) {
                                int amount = (BYTE)((e.gain * signal) >> 8) +
                                             m_biochemistry->m_chemicals[e.chemical].concentration;
                                BYTE stored = (BYTE)amount;
                                if (amount > 255) {
                                    stored = 255;
                                }
                                m_biochemistry->m_chemicals[e.chemical].concentration = stored;
                            }
                        } else {
                            if (e.chemical != 0) {
                                int amount = m_biochemistry->m_chemicals[e.chemical].concentration;
                                amount = e.gain + amount;
                                BYTE stored = (BYTE)amount;
                                if (amount > 255) {
                                    stored = 255;
                                }
                                m_biochemistry->m_chemicals[e.chemical].concentration = stored;
                            }
                        }
                        if ((e.flags & kEmitterClearLocus) != 0) {
                            *e.locusAddress = 0;
                        }
                        changed |= 1;
                    }
                }
            }
        }

        for (g = 0; g < m_receptorGroupCount; g++) {
            CReceptorArray& group = m_receptorGroups[g];
            if (group.GetSize() <= 0) {
                continue;
            }
            int excitation = 0, inhibition = 0, excitators = 0, inhibitors = 0, nominal = 0;
            receptor = NULL;
            for (i = 0; i < group.GetSize(); i++) {
                CReceptor* cur = group[i];
                if (cur == NULL) {
                    continue;
                }
                receptor = cur;
                BYTE chemical = receptor->m_settings[kReceptorChemical];
                if (chemical != 0) {
                    int signal = m_biochemistry->m_chemicals[chemical].concentration - receptor->m_settings[kReceptorThreshold];
                    if (signal < 0) {
                        signal = 0;
                    } else {
                        if (signal != 0) {
                            if ((receptor->m_settings[kReceptorFlags] & kReceptorDigital) == 0) {
                                signal = (receptor->m_settings[kReceptorGain] * signal) >> 8;
                            } else {
                                signal = receptor->m_settings[kReceptorGain];
                            }
                        }
                    }
                    if ((receptor->m_settings[kReceptorFlags] & kReceptorInhibit) == 0) {
                        excitation += signal;
                        excitators++;
                    } else {
                        inhibition += signal;
                        inhibitors++;
                    }
                    nominal += receptor->m_settings[kReceptorNominal];
                    changed |= 1;
                }
            }
            BYTE output = 0;
            if (excitators + inhibitors > 0) {
                output = (BYTE)(nominal / (excitators + inhibitors));
            }
            if (excitators != 0) {
                int sum = output + (BYTE)(excitation / excitators);
                if (sum > 255) {
                    sum = 255;
                }
                output = (BYTE)sum;
            }
            if (inhibitors != 0) {
                int difference = output - (BYTE)(inhibition / inhibitors);
                if (difference < 0) {
                    output = 0;
                } else {
                    output = (BYTE)difference;
                }
            }
            // FIXED (was ORIGINAL BUG): skip empty receptor groups above and check `receptor != NULL` so we never write
            // through a stale or uninitialised pointer.
            if (receptor != NULL && receptor->m_locusAddress != NULL) {
                *receptor->m_locusAddress = output;
            }
        }

        for (i = 0; i < m_reactionCount; i++) {
            changed |= React(i, tick);
        }
    } catch (...) {
    }
    return changed;
}

// One reaction gene. The amount that can react is the smallest of (reactant concentration / amount needed); a
// half-life step at the reaction's rate decides how much of that reacts this time. The reactants are reduced and the
// products increased by their amounts times that. Returns FALSE only when nothing was available to react.
// FIXED (was ORIGINAL BUG): accept the full 32-bit UINT tick (instead of a truncated BYTE) so reactions with half-life
// rates of 128 and above (whose ApplyHalfLife masks are 0x1ff and up) actually run.
// 0x00444080
BOOL COrgan::React(int index, UINT tick)
{
    if (index < 0 || index >= m_reactionCount || m_biochemistry == NULL) {
        return FALSE;
    }
    Reaction& r = m_reactions[index];
    BYTE ratio = 255;
    BYTE ratio2 = 255;
    if (r.reactant1 != 0) {
        if (r.reactant1Amount == 0) {
            return FALSE;
        }
        ratio = (BYTE)(m_biochemistry->m_chemicals[r.reactant1].concentration / r.reactant1Amount);
    }
    if (r.reactant2 != 0) {
        if (r.reactant2Amount == 0) {
            return FALSE;
        }
        ratio2 = (BYTE)(m_biochemistry->m_chemicals[r.reactant2].concentration / r.reactant2Amount);
    }
    if (ratio2 < ratio) {
        ratio = ratio2;
    }
    if (ratio == 0) {
        return FALSE;
    }
    BYTE remaining = ratio;
    BYTE reacted = (BYTE)(ratio - ApplyHalfLife(&remaining, r.rate, tick));  // the part the half-life step removed
    int value;
    UINT sum;
    if (r.reactant1 != 0) {
        value = m_biochemistry->m_chemicals[r.reactant1].concentration - (int)r.reactant1Amount * reacted;
        m_biochemistry->m_chemicals[r.reactant1].concentration = value < 0 ? 0 : (BYTE)value;
    }
    if (r.reactant2 != 0) {
        value = m_biochemistry->m_chemicals[r.reactant2].concentration - (int)r.reactant2Amount * reacted;
        m_biochemistry->m_chemicals[r.reactant2].concentration = value < 0 ? 0 : (BYTE)value;
    }
    // FIXED (was ORIGINAL BUG): compute productAmount * reacted in full UINT width before clamping to 255 so large
    // yields saturate instead of wrapping mod 256.
    if (r.product1 != 0) {
        sum = (UINT)r.product1Amount * reacted + m_biochemistry->m_chemicals[r.product1].concentration;
        if (0xff < sum) {
            sum = 0xff;
        }
        m_biochemistry->m_chemicals[r.product1].concentration = (BYTE)sum;
    }
    if (r.product2 != 0) {
        sum = (UINT)r.product2Amount * reacted + m_biochemistry->m_chemicals[r.product2].concentration;
        if (0xff < sum) {
            sum = 0xff;
        }
        m_biochemistry->m_chemicals[r.product2].concentration = (BYTE)sum;
    }
    return TRUE;
}

// The organ's ATP cost per run: 2 plus one for every ten genes. Its share per tick (cost * clock rate / 255) is added
// to the biochemistry's total.
// FIXED (was ORIGINAL QUIRK): subtract this organ's previous energy share before adding the updated one so repeated
// calls across life stages do not double-count it (and avoid dividing by zero when m_clockRate is 0).
// 0x00444240
void COrgan::CalculateEnergyCost()
{
    if (m_biochemistry != NULL && m_energyCost != 0) {
        m_biochemistry->m_energyCost -= (double)m_energyCost * (double)m_clockRate / 255.0;
    }
    m_energyCost = (m_reactionCount + m_emitterCount + m_receptorCount) / 10 + 2;
    if (m_biochemistry != NULL) {
        m_biochemistry->m_energyCost += (double)m_energyCost * (double)m_clockRate / 255.0;
    }
}

// Works out the organ's type from the organ type table: the first reaction, then emitter, then receptor gene that
// matches a table row gives the type (rows are tried in order). An organ that matches nothing keeps NUM_ORGAN_TYPES.
// LOGIC NOTE: nothing happens once the organ has a type, so genes added at later life stages never change it.
// 0x00444290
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
                        // FIXED (was ORIGINAL BUG): exclude chemical 0 ("none") for rule->second as well, so an emitter
                        // with chemical 0 does not match rows whose second chemical is 0 (row 3).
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
                    if ((*group)[i] == NULL) {
                        i++;
                        continue;
                    }
                    int u = 0;
                    rule = g_organTypeRules;
                    do {
                        if (rule->kind == 1) {
                            BYTE chemical = (*group)[i]->m_settings[3];
                            if (rule->range == 0) {
                                // FIXED (was ORIGINAL BUG): exclude chemical 0 ("none") for rule->second as well, so a
                                // receptor with chemical 0 does not match rows whose second chemical is 0 (row 6).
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

// Pays for one run: if there is enough ATP, turns m_energyCost of it into ADP and returns TRUE; otherwise uses
// nothing and returns FALSE (the organ is then injured by its ATP damage).
// 0x00444570
BOOL COrgan::ConsumeEnergy()
{
    if (m_biochemistry == NULL) {
        return FALSE;
    }
    BYTE atp = m_biochemistry->m_chemicals[CHEM_ATP].concentration;
    if (m_energyCost > (int)atp) {
        return FALSE;
    }
    int left = atp - (BYTE)m_energyCost;
    // ORIGINAL QUIRK: left cannot be negative after the test above
    m_biochemistry->m_chemicals[CHEM_ATP].concentration = left < 0 ? 0 : (BYTE)left;
    int adp = m_biochemistry->m_chemicals[CHEM_ADP].concentration + (BYTE)m_energyCost;
    if (adp > 255) {
        adp = 255;
    }
    m_biochemistry->m_chemicals[CHEM_ADP].concentration = (BYTE)adp;
    return TRUE;
}
