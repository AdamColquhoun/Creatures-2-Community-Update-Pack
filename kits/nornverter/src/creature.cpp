// NornVerter.exe's copy of the Creatures2.exe creature. The converter loads a template creature from its resources,
// patches it with what it read from the Creatures 1 file, and saves it again. Class declaration: src/creature.h.
// Expanded from IMPLEMENT_SERIAL(Creature, Skeleton, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00406da0 and the class's
// AFX_CLASSINIT. NornVerter.exe links none of Creatures2.exe's behaviour members (creature.cpp of Creatures2: about 110);
// Serialize and GetLocusAddress are Creatures2.exe's logic on the older layout (src/creature.h).
#include <windows.h>
#include <string.h>
#include "creature.h"
#include "biochemistry.h"

// RE_CLASS(Creature)
// RE_HOOK(CreateObject, 0x00404bc0)
// RE_HOOK(GetRuntimeClass, 0x00404c20)
// RE_HOOK(Serialize, 0x00405a30)
// RE_HOOK(Init, 0x00406ad0)
// RE_HOOK(Creature, 0x00406cd0)
// RE_HOOK(~Creature, 0x00406e10)
// RE_HOOK(GetLocusAddress, 0x00406f00)
// operator>>(CArchive&, Creature*&) 0x00404c50 is a free function (no RE_HOOK line; the address map names it)
// CreatureSlot14() 0x00407190 and CreatureEntry38() 0x00405800 (the member constructors) are here too

static const BYTE kCreatureFamily = 4;     // the classifier family of creatures
static const int kCreatureFlag = 2;        // added to Object::m_flags
static const BYTE kNoAction = 0xff;        // m_value1a9e at first
static const BYTE kSenseFull = 0xff;
static const BYTE kSenseHalf = 0x7f;
static const int kDefaultRoomType = 1;     // the room type whose sense the creature starts with

// the senses with a value of their own at first, and the ranges GetLocusAddress maps (indices into m_senses)
enum {
    SENSE_2 = 2,
    SENSE_6 = 6,
    SENSE_ROOM_TYPE = 11,
    SENSE_12 = 12,
    SENSE_STAGE = 0x0e,          // receptor tissue 0: 7 loci
    SENSE_TISSUE1 = 0x15,        // receptor / emitter tissue 1: 8 loci
    SENSE_TISSUE2 = 0x1d,        // receptor tissue 2: 4 loci
    SENSE_1F = 0x1f,
    SENSE_20 = 0x20,
    SENSE_DIE = 0x21,            // receptor tissue 3
    SENSE_PAIRS = 0x22,          // receptor tissue 4: loci 0 .. 7 every other byte
    SENSE_TISSUE4_REST = 0x2a,   // receptor tissue 4: loci 8 .. 23 (index 0x2a + locus)
};
enum {
    STAGE_LOCI = 7,
    TISSUE1_LOCI = 8,
    TISSUE2_LOCI = 4,
    PAIR_LOCI = 8,
    TISSUE4_LOCI = 24,
    EMITTER_SENSE_LOCI = 2,      // emitter tissue 2: senses 0 / 1
    EMITTER_TISSUE4_SENSES = 10, // emitter tissue 4: loci 0 .. 9 are senses 2 .. 11
    EMITTER_LOCUS_1929 = 10,
    EMITTER_LOCUS_192A = 11,
    EMITTER_TISSUE4_LOCI = 14,   // loci 12 / 13 are senses 12 / 13
};
enum { LOCUS_RECEPTOR = 0 };
enum { TISSUE_0, TISSUE_1, TISSUE_2, TISSUE_3, TISSUE_4, TISSUE_DRIVES };

BYTE Creature::s_invalidLocus;  // 0x0041af98

static CRuntimeClass* __stdcall Creature_GetBaseClass()  // 0x0040e8a0 (folded with Skeleton::GetRuntimeClass)
{
    return RUNTIME_CLASS(Skeleton);
}

const CRuntimeClass Creature::classCreature = {
    "Creature", sizeof(Creature), 0x80000002, &Creature::CreateObject, &Creature_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Creature(RUNTIME_CLASS(Creature));

// MFC factory used when a creature is read from an archive.
// 0x00404bc0
CObject* __stdcall Creature::CreateObject()
{
    return new Creature;
}

// Returns the Creature runtime class.
// 0x00404c20
CRuntimeClass* Creature::GetRuntimeClass() const
{
    return RUNTIME_CLASS(Creature);
}

// Loads a Creature pointer from an archive (MFC's standard extraction operator).
// 0x00404c50 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, Creature*& pOb)
{
    pOb = (Creature*)ar.ReadObject(RUNTIME_CLASS(Creature));
    return ar;
}

// Saves or loads the creature: vocabulary, attention, stimuli, brain, biochemistry, life state, senses and drives,
// instincts, associations, attachments, then its voice and register. Older files (schema not current) lack some parts.
// 0x00405a30
void Creature::Serialize(CArchive& ar)
{
    CString text;
    int i;
    int j;

    Skeleton::Serialize(ar);
    if (ar.IsLoading()) {
        for (i = 0; i < NUM_WORDS; i++) {
            CreatureEntry38& entry = m_entries[i];
            // FIXED (was ORIGINAL BUG): copy with strncpy and NUL-terminate so long strings from a damaged file
            // cannot overrun m_word or m_spoken.
            ar >> text;
            strncpy(entry.m_word, text, sizeof(entry.m_word) - 1);
            entry.m_word[sizeof(entry.m_word) - 1] = '\0';
            ar >> text;
            strncpy(entry.m_spoken, text, sizeof(entry.m_spoken) - 1);
            entry.m_spoken[sizeof(entry.m_spoken) - 1] = '\0';
            ar >> entry.m_strength;
        }
        for (i = 0; i < NUM_SLOTS; i++)
            ar >> m_slots[i].m_value08 >> m_slots[i].m_value0c;
        BOOL current = m_value1e0 == CURRENT_SCHEMA;
        int stimuli = current ? NUM_STIMULI : OLD_NUM_STIMULI;
        for (i = 0; i < stimuli; i++) {
            Stimulus& stimulus = m_stimuli[i];
            ar >> stimulus.m_significance >> stimulus.m_input >> stimulus.m_intensity >> stimulus.m_flags;
            for (j = 0; j < 4; j++)
                ar >> stimulus.m_chemicals[j] >> stimulus.m_amounts[j];
        }
        delete m_brain;
        m_brain = NULL;
        delete m_biochemistry;
        m_biochemistry = NULL;
        ar >> m_brain;
        ar >> m_biochemistry;
        if (m_brain != NULL) {
            m_brain->m_biochemistry = m_biochemistry;
            m_brain->ResolveLoci();
        }
        ar >> m_value44d9 >> m_lifeStage;
        ar >> m_value4428;
        ar >> m_value44dc >> m_value44e0;
        ar >> m_value44e4;
        ar >> m_value1a94;
        if (current) {
            for (i = 0; i < NUM_SENSES; i++)
                ar >> m_senses[i];
            for (i = 0; i < NUM_DRIVES; i++)
                ar >> m_drives[i];
        }
        // FIXED (was ORIGINAL BUG): bounds-check instinct count against MAX_OBJECTS (20) and delete any excess
        // instincts read from the archive so m_objects cannot be overrun while keeping the archive stream aligned.
        for (i = 0; i < m_objectCount && i < MAX_OBJECTS; i++) {
            delete m_objects[i];
            m_objects[i] = NULL;
        }
        int instinctCount;
        ar >> instinctCount >> m_value44d4;
        if (instinctCount < 0)
            instinctCount = 0;
        m_objectCount = instinctCount > MAX_OBJECTS ? MAX_OBJECTS : instinctCount;
        for (i = 0; i < instinctCount; i++) {
            CInstinct* instinct = NULL;
            ar >> instinct;
            if (i < MAX_OBJECTS)
                m_objects[i] = instinct;
            else
                delete instinct;
        }
        for (i = 0; i < NUM_SLOTS; i++)
            for (j = 0; j < NUM_ASSOCIATED_CHEMICALS; j++)
                ar >> m_associations[i][j];
        ar >> m_object440c;
        ar >> m_object4410;
        ar >> m_object4414;
        if (current)
            ar >> m_value4418 >> m_value441c;
        ar >> m_value1dc0;
    } else {
        for (i = 0; i < NUM_WORDS; i++) {
            const CreatureEntry38& entry = m_entries[i];
            ar << CString(entry.m_word) << CString(entry.m_spoken);
            ar << entry.m_strength;
        }
        for (i = 0; i < NUM_SLOTS; i++)
            ar << m_slots[i].m_value08 << m_slots[i].m_value0c;
        for (i = 0; i < NUM_STIMULI; i++) {
            const Stimulus& stimulus = m_stimuli[i];
            ar << stimulus.m_significance << stimulus.m_input << stimulus.m_intensity << stimulus.m_flags;
            for (j = 0; j < 4; j++)
                ar << stimulus.m_chemicals[j] << stimulus.m_amounts[j];
        }
        ar.WriteObject(m_brain);
        ar.WriteObject(m_biochemistry);
        ar << m_value44d9 << m_lifeStage;
        ar << m_value4428;
        ar << m_value44dc << m_value44e0;
        ar << m_value44e4;
        ar << m_value1a94;
        for (i = 0; i < NUM_SENSES; i++)
            ar << m_senses[i];
        for (i = 0; i < NUM_DRIVES; i++)
            ar << m_drives[i];
        ar << m_objectCount << m_value44d4;
        for (i = 0; i < m_objectCount; i++)
            ar.WriteObject(m_objects[i]);
        for (i = 0; i < NUM_SLOTS; i++)
            for (j = 0; j < NUM_ASSOCIATED_CHEMICALS; j++)
                ar << m_associations[i][j];
        ar.WriteObject(m_object440c);
        ar.WriteObject(m_object4410);
        ar.WriteObject(m_object4414);
        ar << m_value4418 << m_value441c;
        ar << m_value1dc0;
    }
    m_voice.Serialize(ar);
    m_register.Serialize(ar);
}

// Sets every field to its starting value: no brain or biochemistry yet, creature classifier, stimuli from the
// templates, starting senses, drives and associations cleared. `hatched` is not used.
// 0x00406ad0
void Creature::Init(BOOL hatched)
{
    int i;

    m_brain = NULL;
    m_biochemistry = NULL;
    m_object440c = NULL;
    m_object4410 = NULL;
    m_object4414 = NULL;
    m_value4418 = 0;
    m_value441c = 0;
    m_classifier.Assign(CClassifier(kCreatureFamily, 0, 0, 0));
    m_flags |= kCreatureFlag;
    m_value1a9d = 0;
    m_value1a9c = 0;
    m_value1a9e = kNoAction;
    m_pendingObject = NO_PENDING_OBJECT;
    m_pendingVerb = 0;
    m_pendingStrength = 0;
    m_pendingDelay = 0;
    for (i = 0; i < NUM_STIMULI; i++)
        m_stimuli[i] = *g_stimulusTemplates[i];

    memset(m_senses, 0, sizeof m_senses);
    m_senses[SENSE_2] = kSenseFull;
    m_senses[SENSE_6] = kSenseHalf;
    m_senses[SENSE_ROOM_TYPE] = g_roomTypeSenses[kDefaultRoomType];
    m_senses[SENSE_1F] = kSenseHalf;
    m_senses[SENSE_20] = kSenseHalf;
    memset(m_drives, 0, sizeof m_drives);
    m_value447f = 0;

    memset(m_objects, 0, sizeof m_objects);
    m_objectCount = 0;
    m_value44d4 = 0;
    m_value1dc0 = 0;
    m_lifeStage = 0;
    m_value44d9 = 0;
    m_value44e0 = 0;
    m_value44dc = 0;
    m_value4428 = 0;
    m_value44e4 = 0;
    m_value1a94 = 0;
    memset(m_associations, 0, sizeof m_associations);
    memset(m_bytes1a98, 0, sizeof m_bytes1a98);
}

// Builds an empty creature (members, then Init).
// 0x00406cd0
Creature::Creature()
{
    Init(FALSE);
}

// Deletes the brain, the biochemistry and the instincts.
// 0x00406e10
Creature::~Creature()
{
    delete m_brain;
    delete m_biochemistry;
    for (int i = 0; i < m_objectCount && i < MAX_OBJECTS; i++) {
        delete m_objects[i];
        m_objects[i] = NULL;
    }
}

// Gives the biochemistry the address of a creature "locus": a byte a receptor (type 0) writes or an emitter (type 1)
// reads. This is how chemicals drive the senses, drives, ageing and death. Unknown loci get a dummy byte.
// 0x00406f00
BYTE* Creature::GetLocusAddress(int type, BYTE tissue, BYTE locus)
{
    if (type == LOCUS_RECEPTOR) {
        switch (tissue) {
        case TISSUE_0:
            if (locus < STAGE_LOCI)
                return &m_senses[SENSE_STAGE + locus];
            break;
        case TISSUE_1:
            if (locus < TISSUE1_LOCI)
                return &m_senses[SENSE_TISSUE1 + locus];
            break;
        case TISSUE_2:
            if (locus < TISSUE2_LOCI)
                return &m_senses[SENSE_TISSUE2 + locus];
            break;
        case TISSUE_3:
            if (locus == 0)
                return &m_senses[SENSE_DIE];
            break;
        case TISSUE_4:
            if (locus < PAIR_LOCI)
                return &m_senses[SENSE_PAIRS + locus * 2];
            if (locus < TISSUE4_LOCI)
                return &m_senses[SENSE_TISSUE4_REST + locus];
            break;
        case TISSUE_DRIVES:
            if (locus < NUM_DRIVES)
                return &m_drives[locus];
            break;
        }
        return &s_invalidLocus;
    }
    switch (tissue) {
    case TISSUE_0:
        if (locus == 0)
            return &m_value1928;
        break;
    case TISSUE_1:
        if (locus < TISSUE1_LOCI)
            return &m_senses[SENSE_TISSUE1 + locus];
        break;
    case TISSUE_2:
        if (locus < EMITTER_SENSE_LOCI)
            return &m_senses[locus];
        break;
    case TISSUE_3:
        if (locus == 0)
            return &m_value44e4;
        break;
    case TISSUE_4:
        if (locus < EMITTER_TISSUE4_SENSES)
            return &m_senses[SENSE_2 + locus];
        if (locus == EMITTER_LOCUS_1929)
            return &m_value1929;
        if (locus == EMITTER_LOCUS_192A)
            return &m_value192a;
        if (locus < EMITTER_TISSUE4_LOCI)
            return &m_senses[locus];
        break;
    case TISSUE_DRIVES:
        if (locus < NUM_DRIVES)
            return &m_drives[locus];
        break;
    }
    return &s_invalidLocus;
}

// One attention slot at its starting values.
// 0x00407190
CreatureSlot14::CreatureSlot14()
{
    m_value00 = 0;
    m_value04 = 0xff;
    m_value05 = 0;
    m_value0c = -1;
    m_value08 = -1;
    m_value10 = 1;
    m_value11 = 0;
}

// An empty vocabulary word.
// 0x00405800
CreatureEntry38::CreatureEntry38()
{
    m_word[0] = 0;
    m_spoken[0] = 0;
    m_strength = 0;
}
