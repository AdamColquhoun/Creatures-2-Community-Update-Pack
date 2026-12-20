// NornVerter.exe's copy of the Creatures2.exe biochemistry: a creature's 256 chemicals and its organs. The converter
// loads it with the template creature and saves it again with the converted one. Class declaration: src/biochemistry.h.
// Expanded from IMPLEMENT_SERIAL(CBiochemistry, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit), 0x004019f0
// scalar deleting destructor, 0x00401a10 vector constructor helper (m_chemicals), 0x00402200 / 0x004023f0 the
// CArray<int, int> destructors, 0x00402170 CObArray::Add, 0x00402410 / 0x00402440 / 0x00402480 CArchive's
// operator<<(LONG) / operator>>(BYTE&) / operator>>(LONG&) out of line.
// NornVerter.exe has an older biochemistry than Creatures2.exe (member order: see src/biochemistry.h); of its members it
// links only the ones that build, save, load and free a biochemistry and find the loci outside the organs.
#include <windows.h>
#include "biochemistry.h"
#include "organ.h"
#include "brain.h"
#include "receptor.h"
#include "creature.h"

// RE_CLASS(CBiochemistry)
// RE_HOOK(CreateObject, 0x0040d840)
// RE_HOOK(GetRuntimeClass, 0x0040d8a0)
// RE_HOOK(operator>>, 0x0040d8d0)
// RE_HOOK(CBiochemistry, 0x00401940)
// RE_HOOK(~CBiochemistry, 0x00401a40)
// RE_HOOK(Serialize, 0x00401af0)
// RE_HOOK(FindLocusAddress, 0x00402190)

BYTE CBiochemistry::s_invalidLocus;  // 0x0041af68

static const BYTE INITIAL_TYPE9_CLOCK_RATE = 25;
static const UINT BIOCHEMISTRY_SCHEMA = 2;  // archives of other schemas hold the first format
enum {
    LOCUS_ORGAN_BRAIN = 0,    // FindLocusAddress's organ numbers (an organ's own loci are organ 2, COrgan's)
    LOCUS_ORGAN_CREATURE = 1
};
static const int EMITTER_SAVED_BYTES = 8;   // the first format: an emitter gene's saved bytes (organ .. flags)
static const int RECEPTOR_SAVED_BYTES = 8;  // a receptor's settings
static const int REACTION_SAVED_BYTES = 9;  // a reaction gene

static CRuntimeClass* __stdcall CBiochemistry_GetBaseClass()  // 0x00401090 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBiochemistry::classCBiochemistry = {
    "CBiochemistry", sizeof(CBiochemistry), 0x80000002, &CBiochemistry::CreateObject,
    &CBiochemistry_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBiochemistry(RUNTIME_CLASS(CBiochemistry));

// MFC factory: an empty biochemistry for the loader.
// 0x0040d840
CObject* __stdcall CBiochemistry::CreateObject()
{
    return new CBiochemistry;
}

// Returns the CBiochemistry runtime class.
// 0x0040d8a0
CRuntimeClass* CBiochemistry::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBiochemistry::classCBiochemistry;
}

// Loads a CBiochemistry pointer from an archive (MFC's standard extraction operator).
// 0x0040d8d0
CArchive& __stdcall operator>>(CArchive& ar, CBiochemistry*& pOb)
{
    pOb = (CBiochemistry*)ar.ReadObject(RUNTIME_CLASS(CBiochemistry));
    return ar;
}

// An empty biochemistry with no creature and no organs (used when loading).
// 0x00401940
CBiochemistry::CBiochemistry()
{
    m_energyCost = 0.0;
    m_creature = NULL;
    m_organCount = 0;
    for (int i = 0; i < MAX_ORGANS; i++)
        m_organs[i] = NULL;
    m_type9ClockRate = INITIAL_TYPE9_CLOCK_RATE;
}

// Deletes the organs (each organ deletes its receptors).
// 0x00401a40
CBiochemistry::~CBiochemistry()
{
    for (int i = 0; i < m_organCount; i++) {
        delete m_organs[i];
        m_organs[i] = NULL;
    }
}

// Saves or loads the creature pointer, all 256 chemicals and all 128 organ slots (empty slots as NULL). After loading
// each organ is reconnected to this biochemistry and looks its loci up again. Archives of the first version held a
// single organ's genes inline; they are converted into one organ here.
// 0x00401af0
void CBiochemistry::Serialize(CArchive& ar)
{
    int i, k;
    if (ar.IsStoring()) {
        ar << (CObject*)m_creature;
        for (i = 0; i < NUM_CHEMICALS; i++)
            ar << m_chemicals[i].concentration << m_chemicals[i].halfLife;
        for (i = 0; i < MAX_ORGANS; i++)
            ar << (CObject*)m_organs[i];
        ar << m_organCount;
        ar << m_type9ClockRate;
        return;
    }

    if (ar.GetObjectSchema() == BIOCHEMISTRY_SCHEMA) {
        ar >> m_creature;
        for (i = 0; i < NUM_CHEMICALS; i++)
            ar >> m_chemicals[i].concentration >> m_chemicals[i].halfLife;
        for (i = 0; i < MAX_ORGANS; i++) {
            ar >> m_organs[i];
            if (m_organs[i] != NULL) {
                m_organs[i]->m_biochemistry = this;
                m_organs[i]->ResolveLoci();
            }
        }
        ar >> m_organCount;
        ar >> m_type9ClockRate;
        return;
    }

    // the first format: one organ, its gene counts and genes saved inline around the chemicals
    m_organs[0] = new COrgan;
    m_organCount++;
    ar >> m_creature;
    COrgan* organ = m_organs[0];
    // ORIGINAL BUG: the three counts come from the file unchecked; a count above 128 overruns m_emitters or
    // m_reactions (128 entries each).
    ar >> organ->m_emitterCount >> organ->m_receptorCount >> organ->m_reactionCount;
    for (i = 0; i < NUM_CHEMICALS; i++)
        ar >> m_chemicals[i].concentration >> m_chemicals[i].halfLife;
    for (i = 0; i < organ->m_emitterCount; i++) {
        BYTE* gene = &organ->m_emitters[i].organ;
        for (k = 0; k < EMITTER_SAVED_BYTES; k++)
            ar >> gene[k];
    }
    for (i = 0; i < organ->m_receptorCount; i++) {
        CReceptor* receptor = new CReceptor;
        for (k = 0; k < RECEPTOR_SAVED_BYTES; k++)
            ar >> receptor->m_settings[k];
        // ORIGINAL BUG: the receptors all go into group 0, but m_receptorGroupCount stays 0. Every organ loop stops
        // at that count, so these receptors never get a locus, are not saved again and are never deleted (a leak).
        organ->m_receptorGroups[0].Add(receptor);
    }
    for (i = 0; i < organ->m_reactionCount; i++) {
        BYTE* gene = &organ->m_reactions[i].reactant1Amount;
        for (k = 0; k < REACTION_SAVED_BYTES; k++)
            ar >> gene[k];
    }
    organ->m_biochemistry = this;
    organ->ResolveLoci();
    organ->CalculateEnergyCost();
    organ->Classify();
}

// Finds a locus outside the organ itself: organ 0 is the creature's brain, organ 1 the creature itself. Anything else
// gets a dummy byte so the gene does no harm.
// 0x00402190
BYTE* CBiochemistry::FindLocusAddress(int type, BYTE organ, BYTE tissue, BYTE locus)
{
    switch (organ) {
    case LOCUS_ORGAN_BRAIN:
        return static_cast<ChemicallyActive*>(m_creature->m_brain)->GetLocusAddress(type, tissue, locus);
    case LOCUS_ORGAN_CREATURE:
        return static_cast<ChemicallyActive*>(m_creature)->GetLocusAddress(type, tissue, locus);
    default:
        return &s_invalidLocus;
    }
}
