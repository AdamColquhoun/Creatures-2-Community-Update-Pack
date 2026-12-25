// Creatures2.exe biochemistry (CBiochemistry): a creature's 256 chemicals and its organs. Builds them from the
// genome, saves and loads them, and runs them every tick. Class declaration: src/biochemistry.h. Related:
// src/organ.cpp (the organs), src/half_life.cpp (chemical decay), src/genome.cpp (gene reading).
// Expanded from IMPLEMENT_SERIAL(CBiochemistry, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit), 0x00405ae0
// scalar deleting destructor, 0x00405b00 vector constructor helper (m_chemicals), 0x00406880 / 0x004068e0 the
// CArray<int, int> destructors, 0x00456e00 CArray<int, int>::SetSize, 0x00406350 CObArray::Add, 0x00406370
// CArchive::operator>>(BYTE&), 0x00405a10 a per-file static initializer.
#include <windows.h>
#include <stdio.h>
#include "biochemistry.h"
#include "organ.h"
#include "organ_body.h"
#include "creature.h"
#include "genome.h"

// RE_CLASS(CBiochemistry)
// RE_HOOK(CreateObject, 0x00444860)
// RE_HOOK(GetRuntimeClass, 0x004448c0)
// RE_HOOK(CBiochemistry, 0x00405a30)
// RE_HOOK(CBiochemistry, 0x00405b30)
// RE_HOOK(~CBiochemistry, 0x00405be0)
// RE_HOOK(Serialize, 0x00405c90)
// RE_HOOK(ExpressGenes, 0x004063b0)
// RE_HOOK(FindLocusAddress, 0x004066d0)
// RE_HOOK(Update, 0x00406770)
// RE_HOOK(FindType9Organs, 0x00406810)
// RE_HOOK(operator>>, 0x004448f0)

static CRuntimeClass* __stdcall CBiochemistry_GetBaseClass()  // 0x0044b0d0 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBiochemistry::classCBiochemistry = {
    "CBiochemistry", sizeof(CBiochemistry), 0x80000002, &CBiochemistry::CreateObject,
    &CBiochemistry_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBiochemistry(RUNTIME_CLASS(CBiochemistry));

BYTE CBiochemistry::s_invalidLocus;  // 0x004752a8

static const int kChemicalCount = 256;     // m_chemicals
static const int kMaxOrgans = 128;         // m_organs
static const UINT kCurrentSchema = 2;      // IMPLEMENT_SERIAL schema; older archives hold one organ inline
static const BYTE kInitialClockRate = 25;  // m_type9ClockRate before any type 9 organ is found

// MFC factory: an empty biochemistry for the loader.
// 0x00444860
CObject* __stdcall CBiochemistry::CreateObject()
{
    return new CBiochemistry;
}

// MFC run-time type information.
// 0x004448c0
CRuntimeClass* CBiochemistry::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBiochemistry::classCBiochemistry;
}

// An empty biochemistry with no creature and no organs (used when loading).
// 0x00405a30
CBiochemistry::CBiochemistry()
{
    m_energyCost = 0.0;
    m_creature = NULL;
    m_organCount = 0;
    for (int i = 0; i < kMaxOrgans; i++)
        m_organs[i] = NULL;
    m_type9ClockRate = kInitialClockRate;
}

// An empty biochemistry for the given creature; ExpressGenes fills it in.
// 0x00405b30
CBiochemistry::CBiochemistry(Creature* creature)
{
    m_creature = creature;
    m_energyCost = 0.0;
    m_organCount = 0;
    for (int i = 0; i < kMaxOrgans; i++)
        m_organs[i] = NULL;
    m_type9ClockRate = kInitialClockRate;
}

// Deletes the organs (each organ deletes its receptors).
// 0x00405be0
CBiochemistry::~CBiochemistry()
{
    // Compiler-generated, intentionally not written here: the CBiochemistry
    // vtable store on entry, the destruction of the m_type9Organs member
    // (vfptr store, conditional operator delete(m_pData), vfptr reset) and the
    // final base-class vfptr reset.
    int count = m_organCount <= kMaxOrgans ? m_organCount : kMaxOrgans;
    for (int i = 0; i < count; i++) {
        // delete through COrgan's virtual destructor (type taken from
        // biochemistry.h): (**(vtable + 4))(1)
        if (m_organs[i] != NULL)
            delete m_organs[i];
        m_organs[i] = NULL;
    }
}

// Saves or loads the creature pointer, all 256 chemicals and all 128 organ slots (empty slots as NULL). After loading
// each organ is reconnected to this biochemistry and looks its loci up again. Archives of the first version (schema 1)
// held a single organ's genes inline; they are converted into one organ here.
// 0x00405c90
void CBiochemistry::Serialize(CArchive& ar)
{
    int i;
    if (ar.IsStoring()) {
        ar.WriteObject((CObject*)m_creature);
        for (i = 0; i < kChemicalCount; i++) {
            ar << m_chemicals[i].concentration;
            ar << m_chemicals[i].halfLife;
        }
        for (i = 0; i < kMaxOrgans; i++)
            ar.WriteObject(m_organs[i]);
        ar << m_organCount;
        ar << m_type9ClockRate;
        return;
    }
    if (ar.GetObjectSchema() == kCurrentSchema) {
        ar >> m_creature;
        for (i = 0; i < kChemicalCount; i++) {
            ar >> m_chemicals[i].concentration;
            ar >> m_chemicals[i].halfLife;
        }
        for (i = 0; i < kMaxOrgans; i++) {
            ar >> m_organs[i];
            if (m_organs[i] != NULL) {
                m_organs[i]->m_biochemistry = this;
                m_organs[i]->ResolveLoci();
            }
        }
        ar >> m_organCount;
        if (m_organCount < 0)
            m_organCount = 0;
        else if (m_organCount > kMaxOrgans)
            m_organCount = kMaxOrgans;
        ar >> m_type9ClockRate;
    } else {
        // the first version saved one organ's genes inline
        // LOGIC NOTE: that organ becomes a plain COrgan, not a CBody, so it gets a type from the organ type table
        // instead of type 0.
        m_organs[0] = new COrgan;
        m_organCount++;
        ar >> m_creature;
        ar >> m_organs[0]->m_emitterCount;
        ar >> m_organs[0]->m_receptorCount;
        ar >> m_organs[0]->m_reactionCount;
        for (i = 0; i < kChemicalCount; i++) {
            ar >> m_chemicals[i].concentration;
            ar >> m_chemicals[i].halfLife;
        }
        int emitterCount = m_organs[0]->m_emitterCount;
        if (m_organs[0]->m_emitterCount < 0)
            m_organs[0]->m_emitterCount = 0;
        else if (m_organs[0]->m_emitterCount > 128)
            m_organs[0]->m_emitterCount = 128;
        for (i = 0; i < emitterCount; i++) {
            Emitter dummy;
            Emitter* e = i < 128 ? &m_organs[0]->m_emitters[i] : &dummy;
            ar >> e->organ >> e->tissue >> e->locus >> e->chemical;
            ar >> e->threshold >> e->rate >> e->gain >> e->flags;
        }
        if (m_organs[0]->m_receptorCount < 0)
            m_organs[0]->m_receptorCount = 0;
        for (i = 0; i < m_organs[0]->m_receptorCount; i++) {
            CReceptor* receptor = new CReceptor;
            for (int k = 0; k < (int)sizeof(receptor->m_settings); k++)
                ar >> receptor->m_settings[k];
            // FIXED (was ORIGINAL BUG): group receptors by locus (matching COrgan::ReadGenes) and increment
            // m_receptorGroupCount so loaded schema-1 receptors resolve loci, run, serialize, and are deleted properly.
            int g = 0;
            while (g < m_organs[0]->m_receptorGroupCount) {
                if (m_organs[0]->m_receptorGroups[g].GetSize() > 0 && m_organs[0]->m_receptorGroups[g][0] != NULL) {
                    CReceptor* first = m_organs[0]->m_receptorGroups[g][0];
                    if (first->m_settings[0] == receptor->m_settings[0] &&
                        first->m_settings[1] == receptor->m_settings[1] &&
                        first->m_settings[2] == receptor->m_settings[2]) {
                        break;
                    }
                }
                g++;
            }
            if (g < 255) {
                m_organs[0]->m_receptorGroups[g].SetAtGrow(m_organs[0]->m_receptorGroups[g].GetSize(), receptor);
                if (g == m_organs[0]->m_receptorGroupCount) {
                    m_organs[0]->m_receptorGroupCount++;
                }
            } else {
                delete receptor;
            }
        }
        int reactionCount = m_organs[0]->m_reactionCount;
        if (m_organs[0]->m_reactionCount < 0)
            m_organs[0]->m_reactionCount = 0;
        else if (m_organs[0]->m_reactionCount > 128)
            m_organs[0]->m_reactionCount = 128;
        for (i = 0; i < reactionCount; i++) {
            Reaction dummy;
            Reaction* r = i < 128 ? &m_organs[0]->m_reactions[i] : &dummy;
            ar >> r->reactant1Amount >> r->reactant1 >> r->reactant2Amount >> r->reactant2 >> r->rate;
            ar >> r->product1Amount >> r->product1 >> r->product2Amount >> r->product2;
        }
        m_organs[0]->m_biochemistry = this;
        m_organs[0]->ResolveLoci();
        m_organs[0]->CalculateEnergyCost();
        m_organs[0]->Classify();
    }
    FindType9Organs();
}

// Builds (or, at a later life stage, extends) the chemistry from the genome: the half-life genes, then at birth the
// initial concentration genes and the body organ, then one organ per organ gene. Each organ reads the receptor,
// emitter and reaction genes that follow its organ gene. At later life stages only the genes that switch on at that
// stage are read, and they are added to the organs that already exist, in the same order.
// 0x004063b0
void CBiochemistry::ExpressGenes(CGenome* genome)
{
    if (genome == NULL || m_creature == NULL) {
        return;
    }
    int i;
    genome->Rewind();
    while (genome->FindNextGene(1, 3, 5, 0, 5)) {  // biochemistry gene 3: the 256 half-lives
        for (i = 0; i < kChemicalCount; i++)
            m_chemicals[i].halfLife = (BYTE)genome->ReadRange(0, 255);
    }
    if (m_creature->m_lifeStage == 0) {
        genome->Rewind();
        while (genome->FindNextGene(1, 4, 5, 0, 5)) {  // biochemistry gene 4: a chemical and its starting amount
            UINT chemical = genome->ReadRange(0, 255);
            UINT amount = genome->ReadRange(0, 255);
            m_chemicals[chemical].concentration = (BYTE)amount;
        }
    }
    genome->Rewind();
    int body = 0;
    if (m_creature->m_lifeStage == 0 && m_organCount < kMaxOrgans) {
        body = m_organCount;
        m_organs[body] = new CBody;
        m_organs[body]->m_biochemistry = this;
        m_organCount++;
    }
    // the body reads the genes before the first organ gene (ReadGenes stops at an organ gene)
    // LOGIC NOTE: at a later life stage `body` stays 0 and this is the existing body organ.
    if (body < m_organCount && m_organs[body] != NULL) {
        m_organs[body]->ReadGenes(genome);
        m_organs[body]->ResolveLoci();
    }
    int next = body + 1;
    // LOGIC NOTE: PrevByte2 returns the byte at gene + 7, which is the organ gene's generation (see kGeneGeneration in
    // src/genome.cpp). So although the counter is called `organ`, this loop expresses the organ genes generation by
    // generation (0, then 1, ...) and stops at the first generation that has no organ gene.
    // RECONSTRUCTION NOTE: the name `organ` is a guess that predates this reading.
    UINT organ = 0;
    BOOL found;
    do {
        found = FALSE;
        genome->Rewind();
        while (genome->FindNextGene(3, 0, 1, 1, 5) && m_organCount < kMaxOrgans) {  // organ genes, any life stage
            if (genome->PrevByte2() != organ)
                continue;
            found = TRUE;
            if (m_creature->m_lifeStage == 0) {
                if (next >= kMaxOrgans) {
                    break;
                }
                BYTE clockRate = (BYTE)genome->ReadRange(0, 255);
                BYTE damageRate = (BYTE)genome->ReadRange(0, 255);
                BYTE lifeForce = (BYTE)genome->ReadRange(0, 255);
                BYTE clock = (BYTE)genome->ReadRange(0, 255);
                BYTE atpDamage = (BYTE)genome->ReadRange(0, 255);  // the organ gene's five data bytes, in gene order
                m_organs[next] = new COrgan;
                m_organs[next]->Init(clockRate, damageRate, lifeForce, clock, atpDamage);
                m_organs[next]->m_biochemistry = this;
                m_organs[next]->ReadGenes(genome);
                m_organs[next++]->ResolveLoci();
                m_organCount++;
            } else if (next < m_organCount && m_organs[next] != NULL) {
                m_organs[next]->ReadGenes(genome);
                m_organs[next++]->ResolveLoci();
            }
        }
        organ++;
    } while (found);
    FindType9Organs();
}

// Finds a locus outside the organ itself: organ 0 is the creature's brain, organ 1 the creature itself (its own loci).
// Anything else gets a dummy byte so the gene does no harm.
// 0x004066d0
BYTE* CBiochemistry::FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus)
{
    if (m_creature == NULL)
        return &s_invalidLocus;
    if (organ == 0) {
        if (m_creature->m_brain == NULL)
            return &s_invalidLocus;
        return m_creature->m_brain->GetLocusAddress(type, tissue, locus);
    }
    if (organ == 1)
        return m_creature->LociBase()->GetLocusAddress(type, tissue, locus);
    // FIXED (was ORIGINAL QUIRK): removed unused sprintf formatting of an error message that was never shown or logged.
    return &s_invalidLocus;
}

// One biochemistry tick: every organ runs (dead organs return at once), every chemical decays by its half-life, and
// m_type9ClockRate becomes the average clock rate of the type 9 organs (the ADP -> ATP organs).
// 0x00406770
void CBiochemistry::Update(UINT tick)
{
    int i = 0;
    if (0 < m_organCount) {
        COrgan** organ = m_organs;
        do {
            if (*organ != NULL) {
                (*organ)->Update();  // the result (FALSE for a dead organ) is not used
            }
            i++;
            organ++;
        } while (i < m_organCount);
    }

    Chemical* chemical = m_chemicals;
    int remaining = 256;
    do {
        BYTE value = 0;  // an empty chemical stays 0; the store below is then a no-op
        if (chemical->concentration != 0) {
            value = ApplyHalfLife(&chemical->concentration, chemical->halfLife, tick);
        }
        chemical->concentration = value;
        chemical++;
        remaining--;
    } while (remaining != 0);

    int count = m_type9Organs.m_nSize;
    int sum = 0;
    int validCount = 0;
    if (0 < count && m_type9Organs.m_pData != NULL) {
        int* index = m_type9Organs.m_pData;
        int left = count;
        do {
            int organIndex = *index;
            index++;
            if (organIndex >= 0 && organIndex < m_organCount && m_organs[organIndex] != NULL) {
                sum += m_organs[organIndex]->m_clockRate;
                validCount++;
            }
            left--;
        } while (left != 0);
    }
    if (validCount != 0) {
        m_type9ClockRate = (BYTE)(sum / validCount);
    }
}

// Rebuilds the list of organ indices whose type is 9 (the ADP -> ATP organs).
// 0x00406810
void CBiochemistry::FindType9Organs()
{
    m_type9Organs.SetSize(0, -1);
    int i = 0;
    if (0 < m_organCount) {
        COrgan** organ = m_organs;
        do {
            if (*organ != NULL && (*organ)->m_type == ORGAN_TYPE_9) {
                int index = m_type9Organs.m_nSize;
                m_type9Organs.SetSize(index + 1, -1);
                m_type9Organs.m_pData[index] = i;
            }
            i++;
            organ++;
        } while (i < m_organCount);
    }
}

// Loads a CBiochemistry pointer from an archive (MFC's standard extraction operator).
// 0x004448f0 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CBiochemistry*& pOb)
{
    pOb = (CBiochemistry*)ar.ReadObject(RUNTIME_CLASS(CBiochemistry));
    return ar;
}
