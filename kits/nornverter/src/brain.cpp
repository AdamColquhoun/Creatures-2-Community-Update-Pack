// NornVerter.exe's copy of the Creatures2.exe brain organ: lobes of neurons wired by dendrites. The converter only
// loads and saves it with the template creature. Class declaration: src/brain.h; the lobe, neuron and dendrite
// members are in src/lobe.cpp, neuron.cpp and dendrite.cpp (one source in the original). Expanded from
// IMPLEMENT_SERIAL(CBrain, CObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as
// source: the scalar deleting destructor 0x004028d0 and the class's AFX_CLASSINIT 0x00402690.
// NornVerter.exe has an older brain than Creatures2.exe (no rule phase bytes: see src/brain.h); of Creatures2's members
// it links only the ones that build, save, load and free a brain and expose its loci.
#include <windows.h>
#include "brain.h"
#include "biochemistry.h"

// RE_CLASS(CBrain)
// RE_HOOK(CreateObject, 0x004026b0)
// RE_HOOK(GetRuntimeClass, 0x00402710)
// RE_HOOK(operator>>, 0x00402740)
// RE_HOOK(CBrain, 0x00402850)
// RE_HOOK(~CBrain, 0x004028f0)
// RE_HOOK(Serialize, 0x00402960)
// RE_HOOK(GetLocusAddress, 0x00403c60)
// RE_HOOK(CalculateEnergyCost, 0x00403e20)
// RE_HOOK(Classify, 0x00403e60)

CBrain* g_brain;              // 0x0041af88
BYTE CBrain::s_invalidLocus;  // 0x0041af78

static const double CLOCK_RATE_SCALE = 255.0;  // an organ runs m_clockRate / 255 of the ticks
static const UINT BRAIN_SCHEMA = 2;            // archives of other schemas hold no COrgan part
enum {
    RECEPTOR_CELL_LOCI = 19,  // receptor loci 0 .. 18 are the lobe's parameters, then the cells' outputs
    EMITTER_CELL_LOCI = 3     // emitter loci 0 .. 2 are the lobe's bytes m_value134 .. 136, then the cells' states
};

static CRuntimeClass* __stdcall CBrain_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBrain::classCBrain = {
    "CBrain", sizeof(CBrain), 0x80000002, &CBrain::CreateObject, &CBrain_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBrain(RUNTIME_CLASS(CBrain));

// MFC factory: an empty brain for the loader.
// 0x004026b0
CObject* __stdcall CBrain::CreateObject()
{
    return new CBrain;
}

// Returns the CBrain runtime class.
// 0x00402710
CRuntimeClass* CBrain::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBrain::classCBrain;
}

// Loads a CBrain pointer from an archive (MFC's standard extraction operator).
// 0x00402740
CArchive& __stdcall operator>>(CArchive& ar, CBrain*& pOb)
{
    pOb = (CBrain*)ar.ReadObject(RUNTIME_CLASS(CBrain));
    return ar;
}

// An empty brain with no lobes in use. It also becomes g_brain, the most recently made brain.
// 0x00402850
CBrain::CBrain()
{
    m_lobeCount = 0;
    m_value32f8 = 0;
    g_brain = this;
}

// Nothing to do here: each Lobe's destructor frees its own cells and dendrites.
// 0x004028f0
CBrain::~CBrain()
{
}

// Saves or loads the whole brain: the organ part, each lobe's settings and gene rules, then every cell with its
// dendrites (pointers saved as array indices), the update order and m_value32f8.
// LOGIC NOTE: loading allocates fresh arrays without freeing any old ones, so it is only safe on a new, empty brain
// (which is how MFC uses it). m_lobeCount from the file is trusted as it is.
// 0x00402960
void CBrain::Serialize(CArchive& ar)
{
    int i, t, k, r;
    if (ar.IsStoring()) {
        COrgan::Serialize(ar);
        ar << m_lobeCount;
        for (i = 0; i < m_lobeCount; i++) {
            Lobe& lobe = m_lobes[i];
            ar << lobe.m_x;
            ar << lobe.m_y;
            ar << lobe.m_width;
            ar << lobe.m_height;
            ar << lobe.m_perception;
            ar << lobe.m_value134;
            ar << lobe.m_value137;
            ar << lobe.m_value138;
            ar << lobe.m_value139;
            ar << lobe.m_value13a;
            ar << lobe.m_value13b;
            ar << lobe.m_value13c;
            CellRules& cells = lobe.m_cellRules;
            ar << cells.m_threshold;
            ar << cells.m_leakage;
            ar << cells.m_restState;
            ar << cells.m_inputGain;
            for (k = 0; k < SVRule::LENGTH; k++) {
                ar << cells.m_rule.m_codes[k];
            }
            ar << cells.m_flags;
            for (t = 0; t < 2; t++) {
                DendriteRules& rules = lobe.m_dendriteRules[t];
                ar << rules.m_sourceLobe;
                ar << rules.m_minCount;
                ar << rules.m_maxCount;
                ar << rules.m_spread;
                ar << rules.m_fanout;
                ar << rules.m_minLTW;
                ar << rules.m_maxLTW;
                ar << rules.m_minStrength;
                ar << rules.m_maxStrength;
                ar << rules.m_migration;
                ar << rules.m_relaxSusceptibility;
                ar << rules.m_relaxSTW;
                ar << rules.m_LTWGainRate;
                ar << rules.m_strengthGain;
                ar << rules.m_strengthLoss;
                for (k = 0; k < SVRule::LENGTH; k++) {
                    ar << rules.m_strengthGainRule.m_codes[k];
                }
                for (r = 0; r < DendriteRules::RULES; r++) {
                    for (k = 0; k < SVRule::LENGTH; k++) {
                        ar << rules.m_rules[r].m_codes[k];
                    }
                }
            }
            ar << lobe.m_cellCount;
            ar << lobe.m_dendriteCount;
        }
        for (i = 0; i < m_lobeCount; i++) {
            Lobe& lobe = m_lobes[i];
            if (lobe.m_cells == NULL)
                continue;
            for (int c = 0; c < lobe.m_cellCount; c++) {
                Neuron& cell = lobe.m_cells[c];
                ar << cell.m_x;
                ar << cell.m_y;
                ar << cell.m_state;
                ar << cell.m_output;
                ar << cell.m_value0e;
                ar << cell.m_group;
                ar << cell.m_value10;
                ar << cell.m_value11;
                for (t = 0; t < 2; t++) {
                    int sourceLobeIdx = lobe.m_dendriteRules[t].m_sourceLobe;
                    Neuron* sourceCells = (sourceLobeIdx >= 0 && sourceLobeIdx < MAX_LOBES) ? m_lobes[sourceLobeIdx].m_cells : NULL;
                    ar << cell.m_dendriteCounts[t];
                    ar << ((cell.m_dendrites[t] != NULL && lobe.m_dendrites != NULL) ? (int)(cell.m_dendrites[t] - lobe.m_dendrites) : 0);
                    for (k = 0; k < cell.m_dendriteCounts[t]; k++) {
                        Dendrite& dendrite = cell.m_dendrites[t][k];
                        ar << ((dendrite.m_source != NULL && sourceCells != NULL) ? (int)(dendrite.m_source - sourceCells) : 0);
                        ar << dendrite.m_x;
                        ar << dendrite.m_y;
                        ar << dendrite.m_value6;
                        ar << dendrite.m_STW;
                        ar << dendrite.m_LTW;
                        ar << dendrite.m_strength;
                    }
                }
            }
        }
        for (k = 0; k < MAX_LOBES; k++) {
            ar << m_updateOrder[k];
        }
        ar << m_value32f8;
    } else {
        if (ar.GetObjectSchema() == BRAIN_SCHEMA) {
            COrgan::Serialize(ar);
        }
        ar >> m_lobeCount;
        if (m_lobeCount < 0)
            m_lobeCount = 0;
        else if (m_lobeCount > MAX_LOBES)
            m_lobeCount = MAX_LOBES;
        for (i = 0; i < m_lobeCount; i++) {
            Lobe& lobe = m_lobes[i];
            ar >> lobe.m_x;
            ar >> lobe.m_y;
            ar >> lobe.m_width;
            ar >> lobe.m_height;
            ar >> lobe.m_perception;
            ar >> lobe.m_value134;
            ar >> lobe.m_value137;
            ar >> lobe.m_value138;
            ar >> lobe.m_value139;
            ar >> lobe.m_value13a;
            ar >> lobe.m_value13b;
            ar >> lobe.m_value13c;
            CellRules& cells = lobe.m_cellRules;
            ar >> cells.m_threshold;
            ar >> cells.m_leakage;
            ar >> cells.m_restState;
            ar >> cells.m_inputGain;
            for (k = 0; k < SVRule::LENGTH; k++) {
                ar >> cells.m_rule.m_codes[k];
            }
            ar >> cells.m_flags;
            for (t = 0; t < 2; t++) {
                DendriteRules& rules = lobe.m_dendriteRules[t];
                ar >> rules.m_sourceLobe;
                ar >> rules.m_minCount >> rules.m_maxCount >> rules.m_spread >> rules.m_fanout
                   >> rules.m_minLTW >> rules.m_maxLTW >> rules.m_minStrength >> rules.m_maxStrength
                   >> rules.m_migration >> rules.m_relaxSusceptibility >> rules.m_relaxSTW
                   >> rules.m_LTWGainRate >> rules.m_strengthGain >> rules.m_strengthLoss;
                for (k = 0; k < SVRule::LENGTH; k++) {
                    ar >> rules.m_strengthGainRule.m_codes[k];
                }
                for (r = 0; r < DendriteRules::RULES; r++) {
                    for (k = 0; k < SVRule::LENGTH; k++) {
                        ar >> rules.m_rules[r].m_codes[k];
                    }
                }
            }
            ar >> lobe.m_cellCount;
            ar >> lobe.m_dendriteCount;
            if (lobe.m_cellCount < 0)
                lobe.m_cellCount = 0;
            if (lobe.m_dendriteCount < 0)
                lobe.m_dendriteCount = 0;
            operator delete(lobe.m_cells);
            operator delete(lobe.m_dendrites);
            operator delete(lobe.m_cellOrder);
            lobe.m_cells = NULL;
            lobe.m_dendrites = NULL;
            lobe.m_cellOrder = NULL;
            if (lobe.m_cellCount > 0) {
                lobe.m_cells = new Neuron[lobe.m_cellCount];
            }
            if (lobe.m_dendriteCount > 0) {
                lobe.m_dendrites = new Dendrite[lobe.m_dendriteCount];
            }
        }
        for (i = 0; i < m_lobeCount; i++) {
            Lobe& lobe = m_lobes[i];
            for (int c = 0; c < lobe.m_cellCount; c++) {
                Neuron& cell = lobe.m_cells[c];
                ar >> cell.m_x >> cell.m_y >> cell.m_state >> cell.m_output
                   >> cell.m_value0e >> cell.m_group;
                ar >> cell.m_value10 >> cell.m_value11;
                for (t = 0; t < 2; t++) {
                    int sourceLobeIdx = lobe.m_dendriteRules[t].m_sourceLobe;
                    Lobe* source = (sourceLobeIdx >= 0 && sourceLobeIdx < MAX_LOBES) ? &m_lobes[sourceLobeIdx] : NULL;
                    int baseIndex;
                    ar >> cell.m_dendriteCounts[t];
                    ar >> baseIndex;
                    if (lobe.m_dendrites != NULL && baseIndex >= 0 && baseIndex <= lobe.m_dendriteCount) {
                        cell.m_dendrites[t] = lobe.m_dendrites + baseIndex;
                    } else {
                        cell.m_dendrites[t] = NULL;
                    }
                    int validDendrites = 0;
                    for (k = 0; k < cell.m_dendriteCounts[t]; k++) {
                        Dendrite dummy;
                        Dendrite* target = &dummy;
                        if (cell.m_dendrites[t] != NULL && baseIndex + k < lobe.m_dendriteCount) {
                            target = &cell.m_dendrites[t][k];
                            validDendrites++;
                        }
                        int srcIndex;
                        ar >> srcIndex;
                        if (source != NULL && source->m_cells != NULL && srcIndex >= 0 && srcIndex < source->m_cellCount)
                            target->m_source = source->m_cells + srcIndex;
                        else
                            target->m_source = NULL;
                        ar >> target->m_x >> target->m_y >> target->m_value6
                           >> target->m_STW >> target->m_LTW >> target->m_strength;
                    }
                    cell.m_dendriteCounts[t] = (BYTE)validDendrites;
                }
            }
            if (lobe.m_cellCount > 0) {
                lobe.m_cellOrder = new Neuron*[lobe.m_cellCount];
            }
        }
        for (k = 0; k < MAX_LOBES; k++) {
            ar >> m_updateOrder[k];
        }
        ar >> m_value32f8;
    }
}

// Where the biochemistry's receptors and emitters connect to the brain. `tissue` picks the lobe. Receptors (type 0)
// can drive the lobe's gene parameters (loci 0 .. 12), its six chemical inputs (13 .. 18) or a cell's output (19 on).
// Emitters read the bytes m_value134 .. 136 (0 .. 2) or a cell's state (3 on). An unknown locus gets a dummy byte.
// 0x00403c60
BYTE* CBrain::GetLocusAddress(int type, BYTE tissue, BYTE locus)
{
    // FIXED (was ORIGINAL BUG): guard against m_lobeCount <= 0 to prevent division by zero.
    if (m_lobeCount <= 0) {
        return &s_invalidLocus;
    }
    Lobe& lobe = m_lobes[(BYTE)(tissue % m_lobeCount)];
    if (type == 0) {
        switch (locus) {
        case 0:
            return &lobe.m_cellRules.m_threshold;
        case 1:
            return &lobe.m_cellRules.m_leakage;
        case 2:
            return &lobe.m_cellRules.m_restState;
        case 3:
            return &lobe.m_dendriteRules[0].m_relaxSusceptibility;
        case 4:
            return &lobe.m_dendriteRules[0].m_relaxSTW;
        case 5:
            return &lobe.m_dendriteRules[0].m_LTWGainRate;
        case 6:
            return &lobe.m_dendriteRules[0].m_strengthGain;
        case 7:
            return &lobe.m_dendriteRules[0].m_strengthLoss;
        case 8:
            return &lobe.m_dendriteRules[1].m_relaxSusceptibility;
        case 9:
            return &lobe.m_dendriteRules[1].m_relaxSTW;
        case 10:
            return &lobe.m_dendriteRules[1].m_LTWGainRate;
        case 11:
            return &lobe.m_dendriteRules[1].m_strengthGain;
        case 12:
            return &lobe.m_dendriteRules[1].m_strengthLoss;
        case 13:
            return &lobe.m_value137;
        case 14:
            return &lobe.m_value138;
        case 15:
            return &lobe.m_value139;
        case 16:
            return &lobe.m_value13a;
        case 17:
            return &lobe.m_value13b;
        case 18:
            return &lobe.m_value13c;
        }
        // FIXED (was ORIGINAL BUG): use < instead of <= so locus m_cellCount + 19 does not address one past the end.
        if (locus >= RECEPTOR_CELL_LOCI && locus < lobe.m_cellCount + RECEPTOR_CELL_LOCI && lobe.m_cells != NULL) {
            return &lobe.m_cells[locus - RECEPTOR_CELL_LOCI].m_output;
        }
    } else {
        switch (locus) {
        case 0:
            return &lobe.m_value134;
        case 1:
            return &lobe.m_value135;
        case 2:
            return &lobe.m_value136;
        }
        // FIXED (was ORIGINAL BUG): use < instead of <= so locus m_cellCount + 3 does not address one past the end.
        if (locus >= EMITTER_CELL_LOCI && locus < lobe.m_cellCount + EMITTER_CELL_LOCI && lobe.m_cells != NULL) {
            return &lobe.m_cells[locus - EMITTER_CELL_LOCI].m_state;
        }
    }
    return &s_invalidLocus;
}

// The brain's energy cost per tick: the base organ cost plus 2 per lobe, scaled by how often the organ ticks, added
// to the creature's total.
// 0x00403e20
void CBrain::CalculateEnergyCost()
{
    if (m_biochemistry != NULL && m_energyCost != 0)
        m_biochemistry->m_energyCost -= (double)m_energyCost * (double)m_clockRate / CLOCK_RATE_SCALE;
    m_energyCost = g_organBaseEnergyCost + m_lobeCount * 2;
    if (m_biochemistry != NULL)
        m_biochemistry->m_energyCost += (double)m_energyCost * (double)m_clockRate / CLOCK_RATE_SCALE;
}

// Marks this organ as a brain (organ type 1).
// 0x00403e60
void CBrain::Classify()
{
    m_type = 1;
}
