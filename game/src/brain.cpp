// Creatures2.exe: the brain organ of a creature (CBrain).
//
// Builds the brain from the genome's lobe genes (or built-in lobes when the genome has too few), runs every lobe once
// per tick in a fixed order, saves and loads the whole network, and gives the rest of the game ways in: the
// biochemistry reads and writes lobe values through GetLocusAddress, the creature code sets sense and decision cells,
// instincts wire concepts and decisions, and the macro language dumps cells as text for the Brain Kit.
//
// Class declaration: src/brain.h; the lobe, neuron, dendrite and gene-part members are in src/lobe.cpp, neuron.cpp,
// dendrite.cpp, sv_rule.cpp, cell_rules.cpp and dendrite_rules.cpp (one source in the original).
//
// Technical notes: expanded from IMPLEMENT_SERIAL(CBrain, CObject, VERSIONABLE_SCHEMA |
// 2) (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x004079d0 and
// the class's AFX_CLASSINIT 0x00406d70.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "brain.h"
#include "biochemistry.h"
#include "genome.h"

// RE_CLASS(CBrain)
// RE_HOOK(CreateObject, 0x00406cf0)
// RE_HOOK(GetRuntimeClass, 0x00406d50)
// RE_HOOK(CBrain, 0x00407950)
// RE_HOOK(~CBrain, 0x004079f0)
// RE_HOOK(CalculateEnergyCost, 0x004093d0)
// RE_HOOK(Classify, 0x00409410)
// RE_HOOK(Repair, 0x00409420)
// RE_HOOK(AddDefaultLobes, 0x00409390)
// RE_HOOK(HasTooFewLobes, 0x00409a10)
// RE_HOOK(Init, 0x00409010)
// RE_HOOK(Wire, 0x00409460)
// RE_HOOK(AddToOutput, 0x00409850)
// RE_HOOK(SetOutput, 0x004098a0)
// RE_HOOK(SetState, 0x004098e0)
// RE_HOOK(SetCellAt, 0x00409920)
// RE_HOOK(WireConcept, 0x0040c800)
// RE_HOOK(WireDecision, 0x0040c950)
// RE_HOOK(Serialize, 0x00407a60)
// RE_HOOK(GetLocusAddress, 0x00408d30)
// RE_HOOK(Update, 0x00409ff0)
// RE_HOOK(DumpFiring, 0x00409a20)
// RE_HOOK(DumpSources, 0x00409b40)
// RE_HOOK(DumpDendrites, 0x00409c50)
// RE_HOOK(DumpCells, 0x00409d10)
// RE_HOOK(DescribeCell, 0x00409f50)
// RE_HOOK(operator>>, 0x00406d80)

CBrain* g_brain;
BYTE CBrain::s_invalidLocus;  // 0x004754b8
static const int kMaxLobes = 16;            // m_lobes, m_updateOrder
static const int kDendriteRuleCount = 5;    // DendriteRules::m_rules
static const UINT kBrainSchemaWithOrgan = 2;  // older archives lack the COrgan part

static CRuntimeClass* __stdcall CBrain_GetBaseClass()  // 0x0044b0d0 (shared)
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBrain::classCBrain = {
    "CBrain", sizeof(CBrain), 0x80000002, &CBrain::CreateObject, &CBrain_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBrain(RUNTIME_CLASS(CBrain));

// Loads a brain object from an archive (part of IMPLEMENT_SERIAL).
// 0x00406d80
CArchive& __stdcall operator>>(CArchive& ar, CBrain*& pOb)
{
    pOb = (CBrain*)ar.ReadObject(RUNTIME_CLASS(CBrain));
    return ar;
}

// MFC's factory for loading a brain from a file.
// 0x00406cf0
CObject* __stdcall CBrain::CreateObject()
{
    return new CBrain;
}

// MFC run-time type information.
// 0x00406d50
CRuntimeClass* CBrain::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CBrain::classCBrain;
}

// An empty brain with no lobes in use. It also becomes g_brain, the most recently made brain.
// 0x00407950
CBrain::CBrain()
{
    m_lobeCount = 0;
    m_value32f8 = 0;
    g_brain = this;
}

// Nothing to do here: each Lobe's destructor frees its own cells and dendrites.
// 0x004079f0
CBrain::~CBrain()
{
}

// The brain's energy cost per tick grows with its size: the base organ cost plus 2 per lobe, scaled by how often the
// organ ticks, added to the creature's total.
// 0x004093d0
void CBrain::CalculateEnergyCost()
{
    if (m_biochemistry != NULL && m_energyCost != 0) {
        m_biochemistry->m_energyCost -= (double)m_energyCost * (double)m_clockRate / 255.0;
    }
    m_energyCost = g_organBaseEnergyCost + m_lobeCount * 2;
    if (m_biochemistry != NULL) {
        m_biochemistry->m_energyCost += (double)m_energyCost * (double)m_clockRate / 255.0;
    }
}

// Marks this organ as a brain (organ type 1).
// 0x00409410
void CBrain::Classify()
{
    m_type = 1;
}

// The brain repairs itself at twice the rate it is damaged (at most 255), then repairs as any organ does.
// 0x00409420
BOOL CBrain::Repair(BOOL hadEnergy)
{
    if (m_damageRate < 0x80) {
        m_repairRate = (BYTE)(m_damageRate << 1);
    } else {
        m_repairRate = 0xff;
    }
    return COrgan::Repair(hadEnergy);
}

// Tops the brain up to 8 lobes with built-in ones, so the creature code always finds the lobes it expects.
// 0x00409390
void CBrain::AddDefaultLobes()
{
    while (m_lobeCount < 8) {
        m_lobes[m_lobeCount].Default(m_lobeCount);
        m_lobeCount++;
    }
}

// True when the genome gave fewer than the 8 lobes the game relies on.
// 0x00409a10
BOOL CBrain::HasTooFewLobes()
{
    return m_lobeCount < 8;
}

// Builds the brain from the genome when the creature is first made (stage 0 only). Reads the brain's organ gene
// (defaults when there is none), then every lobe gene in two passes, the genes whose PrevByte is 0 first (PrevByte is
// the gene header byte just read; its exact meaning is not known). A brain with fewer than 8 lobes is padded with
// built-in lobes and gets no long-term life force, so it soon fails. Then: each source lobe number is reduced modulo
// the lobe count, lobe 0 is sized to hold a copy of every perception lobe, every lobe is built, the update order is
// set, lobe 0's copies of type-2 perception lobes are grouped, and the dendrites are wired.
// 0x00409010
void CBrain::Init(CGenome* genome)
{
    if (genome == NULL) {
        return;
    }
    if (genome->m_stage == 0) {
        BYTE clockRate = 0xff;
        BYTE damageRate = 0x20;
        BYTE lifeForce = 0x80;
        BYTE clock = 0;
        BYTE atpDamage = 0x40;

        genome->Rewind();
        int i = 0;
        int found = genome->FindNextGene(0, 1, 2, 0, 5);
        // LOGIC NOTE: every brain organ gene is read, and the last one found wins.
        while (found != 0) {
            clockRate = (BYTE)genome->ReadRange(0, 0xff);
            damageRate = (BYTE)genome->ReadRange(0, 0xff);
            lifeForce = (BYTE)genome->ReadRange(0, 0xff);
            clock = (BYTE)genome->ReadRange(0, 0xff);
            atpDamage = (BYTE)genome->ReadRange(0, 0xff);
            found = genome->FindNextGene(0, 1, 2, 0, 5);
        }
        COrgan::Init(clockRate, damageRate, lifeForce, clock, atpDamage);

        // FIXED (was ORIGINAL BUG): stop reading lobe genes once m_lobeCount reaches kMaxLobes (16) so extra lobe
        // genes cannot overwrite m_updateOrder, m_lobeCount, or memory beyond CBrain.
        genome->Rewind();
        found = genome->FindNextGene(0, 0, 2, 2, 5);
        while (found != 0 && m_lobeCount < kMaxLobes) {
            if (genome->PrevByte() == 0) {
                m_lobes[m_lobeCount].Read(genome, m_lobeCount);
                m_lobeCount = m_lobeCount + 1;
            }
            found = genome->FindNextGene(0, 0, 2, 2, 5);
        }

        genome->Rewind();
        found = genome->FindNextGene(0, 0, 2, 2, 5);
        while (found != 0 && m_lobeCount < kMaxLobes) {
            if (genome->PrevByte() != 0) {
                m_lobes[m_lobeCount].Read(genome, m_lobeCount);
                m_lobeCount = m_lobeCount + 1;
            }
            found = genome->FindNextGene(0, 0, 2, 2, 5);
        }

        if (HasTooFewLobes()) {
            m_longTermLifeForce = 0;
            AddDefaultLobes();
        }

        if (0 < m_lobeCount) {
            do {
                int t = 2;
                do {
                    t = t - 1;
                    m_lobes[i].m_dendriteRules[2 - t - 1].m_sourceLobe %= m_lobeCount;
                } while (t != 0);
                i = i + 1;
            } while (i < m_lobeCount);
        }

        int cells = 0;
        if (1 < m_lobeCount) {
            int k = 1;
            do {
                if (m_lobes[k].m_perception != 0) {
                    cells += m_lobes[k].m_width * m_lobes[k].m_height;
                }
                k = k + 1;
            } while (k < m_lobeCount);
        }
        Lobe::FitGrid(&m_lobes[0].m_width, &m_lobes[0].m_height, cells);

        int b = 0;
        if (0 < m_lobeCount) {
            do {
                m_lobes[b].Build();
                b = b + 1;
            } while (b < m_lobeCount);
        }

        // The update order: lobes without dendrites (the inputs) first, then lobe 0, then perception lobes with
        // dendrites, then all the others. LOGIC NOTE: each lobe lands in exactly one of the three passes, so the order
        // never has more than m_lobeCount entries (the third pass keeps its own counter, w).
        int cell = 0;
        int n = 0;
        int p = 0;
        if (0 < m_lobeCount) {
            do {
                if (p != 0 && m_lobes[p].m_dendriteCount == 0 && n < kMaxLobes) {
                    m_updateOrder[n] = p;
                    n = n + 1;
                }
                p = p + 1;
            } while (p < m_lobeCount);
        }
        if (n < kMaxLobes) {
            m_updateOrder[n] = 0;
            n = n + 1;
        }

        p = 0;
        if (0 < m_lobeCount) {
            do {
                if (p != 0 && m_lobes[p].m_perception != 0 && 0 < m_lobes[p].m_dendriteCount && n < kMaxLobes) {
                    m_updateOrder[n] = p;
                    n = n + 1;
                }
                p = p + 1;
            } while (p < m_lobeCount);
        }

        p = 0;
        if (0 < m_lobeCount) {
            int w = n;
            do {
                if (p != 0 && m_lobes[p].m_perception == 0 && 0 < m_lobes[p].m_dendriteCount && w < kMaxLobes) {
                    m_updateOrder[w] = p;
                    w = w + 1;
                }
                p = p + 1;
            } while (p < m_lobeCount);
        }

        // Lobe 0 holds one cell for each cell of each perception lobe, in lobe order; the cells copied from a type-2
        // perception lobe are marked with that lobe's number, so Wire does not connect two of them to one cell.
        p = 1;
        if (1 < m_lobeCount) {
            do {
                int c = 0;
                if (m_lobes[p].m_perception != 0 && (c = 0, 0 < m_lobes[p].m_cellCount)) {
                    do {
                        if (cell < m_lobes[0].m_cellCount && m_lobes[p].m_perception == 2) {
                            m_lobes[0].m_cells[cell].m_group = (BYTE)p;
                        }
                        cell = cell + 1;
                        c = c + 1;
                    } while (c < m_lobes[p].m_cellCount);
                }
                p = p + 1;
            } while (p < m_lobeCount);
        }

        Wire();
        CalculateEnergyCost();
        Classify();
    }
}

// Connects each lobe's two dendrite types to their source lobes.
// 0x00409460
void CBrain::Wire()
{
    int i = 0;
    if (0 < m_lobeCount) {
        do {
            int type = 0;
            do {
                int src = m_lobes[i].m_dendriteRules[type].m_sourceLobe;
                if (src >= 0 && src < m_lobeCount) {
                    m_lobes[i].Wire(type, &m_lobes[src]);
                }
                type++;
            } while (type < 2);
            i++;
        } while (i < m_lobeCount);
    }
}

// Raises a cell's output by `value`, at most 255 (used by the creature code, for example to boost attention).
// 0x00409850
void CBrain::AddToOutput(int lobe, int cell, BYTE value)
{
    if (lobe < 0 || lobe >= m_lobeCount || cell < 0 || cell >= m_lobes[lobe].m_cellCount || m_lobes[lobe].m_cells == NULL) {
        return;
    }
    Neuron& neuron = m_lobes[lobe].m_cells[cell];
    UINT output = neuron.m_output + value;
    if (output > 0xff) {
        output = 0xff;
    }
    neuron.m_output = (BYTE)output;
}

// Sets a cell's output, clamped to 0 .. 255. This is how the senses feed the brain.
// 0x004098a0
void CBrain::SetOutput(int lobe, int cell, int value)
{
    if (lobe < 0 || lobe >= m_lobeCount || cell < 0 || cell >= m_lobes[lobe].m_cellCount || m_lobes[lobe].m_cells == NULL) {
        return;
    }
    if (value > 0xff) {
        value = 0xff;
    } else if (value < 0) {
        value = 0;
    }
    m_lobes[lobe].m_cells[cell].m_output = (BYTE)value;
}

// Sets a cell's state and output together.
// 0x004098e0
void CBrain::SetState(int lobe, int cell, BYTE value)
{
    if (lobe < 0 || lobe >= m_lobeCount || cell < 0 || cell >= m_lobes[lobe].m_cellCount || m_lobes[lobe].m_cells == NULL) {
        return;
    }
    m_lobes[lobe].m_cells[cell].m_state = value;
    m_lobes[lobe].m_cells[cell].m_output = value;
}

// Macro-language access by position on the brain map: finds the first cell whose lobe position plus cell position is
// (x, y). A value up to 255 sets its output; a larger value damages the cell (Weaken by value - 255, at most 255).
// 0x00409920
void CBrain::SetCellAt(int x, int y, int value)
{
    if (m_lobeCount < 1) {
        return;
    }
    Lobe* lobe = m_lobes;
    int i = 0;
    do {
        int k = 0;
        if (0 < lobe->m_cellCount) {
            Neuron* neuron = lobe->m_cells;
            do {
                if (((int)neuron->m_x + lobe->m_x == x) && ((int)neuron->m_y + lobe->m_y == y)) {
                    if (value < 0x100) {
                        SetOutput(i, k, value);
                        return;
                    }
                    int amount = value - 0xff;
                    if (0xff < amount) {
                        amount = 0xff;
                    }
                    m_lobes[i].m_cells[k].Weaken((BYTE)amount);
                    return;
                }
                k++;
                neuron++;
            } while (k < lobe->m_cellCount);
        }
        lobe++;
        i++;
    } while (i < m_lobeCount);
}

// For an instinct: finds a concept cell (lobe 8) with exactly `count` type-0 dendrites, preferring the one whose
// strongest dendrite is weakest (so concepts already in use are left alone), and wires those dendrites to the given
// lobe 0 cells with every weight `weight`. Returns the concept cell's index, or -1 when there is none.
// 0x0040c800
int CBrain::WireConcept(int* cells, UINT count, BYTE weight)
{
    int level = 0;
    bool done = false;
    int found = -1;
    int index = -1;
    int k;
    UINT n;
    Dendrite* d;
    Lobe* concepts;

    // FIXED (was ORIGINAL QUIRK): require at least 9 lobes (m_lobeCount > 8) before accessing m_lobes[8].
    if (8 < m_lobeCount && m_lobes[8].m_cells != NULL && m_lobes[0].m_cells != NULL && (count == 0 || cells != NULL)) {
        concepts = &m_lobes[8];
        do {
            if (done) {
                goto wire;
            }
            index = 0;
            if (0 < concepts->m_cellCount) {
                do {
                    if (done) {
                        break;
                    }
                    n = concepts->m_cells[index].m_dendriteCounts[0];
                    if (n == count && (n == 0 || concepts->m_cells[index].m_dendrites[0] != NULL)) {
                        done = true;
                        if (n != 0) {
                            d = concepts->m_cells[index].m_dendrites[0];
                            do {
                                if (level < (int)d->m_strength) {
                                    done = false;
                                }
                                d++;
                                n--;
                            } while (n != 0);
                            if (!done) {
                                // FIXED (was ORIGINAL QUIRK): removed dead `matched` variable (was always false here).
                                goto next;
                            }
                        }
                        found = index;
                        done = true;
                    }
                next:
                    index++;
                } while (index < concepts->m_cellCount);
            }
            level++;
        } while (level < 0x100);

        if (!done) {
            return -1;
        }

    wire:
        if (0 < (int)count) {
            k = 0;
            do {
                int cellIdx = *cells;
                if (cellIdx >= 0 && cellIdx < m_lobes[0].m_cellCount) {
                    concepts->m_cells[found].m_dendrites[0][k].Set(&m_lobes[0].m_cells[cellIdx], weight, weight, weight);
                }
                cells++;
                k++;
                count--;
            } while (count != 0);
        }
        index = found;
    }
    return index;
}

// For an instinct: takes decision cell `decision` (lobe 6), picks its weakest dendrite of `type` (the first of equal
// strength) and connects it to concept cell `concept` (lobe 8) with every weight `weight`. False when the decision
// cell has no dendrites of that type.
// 0x0040c950
bool CBrain::WireDecision(int concept, int decision, int type, BYTE weight)
{
    if (m_lobeCount <= 8 || m_lobes[6].m_cells == NULL || m_lobes[8].m_cells == NULL ||
        decision < 0 || decision >= m_lobes[6].m_cellCount ||
        concept < 0 || concept >= m_lobes[8].m_cellCount || (type != 0 && type != 1)) {
        return false;
    }
    Neuron& cell = m_lobes[6].m_cells[decision];
    if (cell.m_dendrites[type] == NULL) {
        return false;
    }
    UINT level = 0;
    int index = -1;
    int found = -1;
    UINT count;
    Dendrite* dendrite;

    do {
        if (-1 < index) {
            goto wire;
        }
        count = cell.m_dendriteCounts[type];
        if (count != 0) {
            dendrite = cell.m_dendrites[type];
            index = 0;
            do {
                if (dendrite->m_strength == level) {
                    found = index;
                    goto next;
                }
                index = index + 1;
                dendrite = dendrite + 1;
            } while (index < (int)count);
            index = found;
        }
next:
        level = level + 1;
    } while ((int)level < 0x100);
    if (index < 0) {
        return false;
    }
wire:
    cell.m_dendrites[type][index].Set(&m_lobes[8].m_cells[concept], weight, weight, weight);
    return true;
}

// an SV rule is saved without its phase: the codes and the three bytes after them
// (a loaded rule keeps the random phase its constructor gave it)
static void StoreRule(CArchive& ar, SVRule& rule)
{
    for (int k = 0; k < (int)sizeof(rule.m_codes); k++) {
        ar << rule.m_codes[k];
    }
    ar << rule.m_unused0d;
    ar << rule.m_registers[0];
    ar << rule.m_registers[1];
}

// reads back what StoreRule wrote
static void LoadRule(CArchive& ar, SVRule& rule)
{
    for (int k = 0; k < (int)sizeof(rule.m_codes); k++) {
        ar >> rule.m_codes[k];
    }
    ar >> rule.m_unused0d;
    ar >> rule.m_registers[0];
    ar >> rule.m_registers[1];
    rule.m_unused0d = 0;
    rule.m_registers[0] = 0;
    rule.m_registers[1] = 0;
}

// Saves or loads the whole brain: the organ part, each lobe's settings and gene rules, then every cell with its
// dendrites (pointers saved as array indices), the update order and the tick counter.
// LOGIC NOTE: loading allocates fresh arrays without freeing any old ones, so it is only safe on a new, empty brain
// (which is how MFC uses it). m_lobeCount from the file is trusted as it is.
// 0x00407a60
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
            StoreRule(ar, cells.m_rule);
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
                StoreRule(ar, rules.m_strengthGainRule);
                for (r = 0; r < kDendriteRuleCount; r++) {
                    StoreRule(ar, rules.m_rules[r]);
                }
            }
            ar << lobe.m_cellCount;
            ar << lobe.m_dendriteCount;
        }
        for (i = 0; i < m_lobeCount; i++) {
            Lobe& lobe = m_lobes[i];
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
                    Lobe& source = m_lobes[lobe.m_dendriteRules[t].m_sourceLobe];
                    ar << cell.m_dendriteCounts[t];
                    ar << (int)(cell.m_dendrites[t] - lobe.m_dendrites);
                    for (k = 0; k < cell.m_dendriteCounts[t]; k++) {
                        Dendrite& dendrite = cell.m_dendrites[t][k];
                        ar << (int)(dendrite.m_source - source.m_cells);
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
        for (k = 0; k < kMaxLobes; k++) {
            ar << m_updateOrder[k];
        }
        ar << m_value32f8;
    } else {
        if (ar.GetObjectSchema() == kBrainSchemaWithOrgan) {
            COrgan::Serialize(ar);
        }
        ar >> m_lobeCount;
        if (m_lobeCount < 0) {
            m_lobeCount = 0;
        } else if (m_lobeCount > kMaxLobes) {
            m_lobeCount = kMaxLobes;
        }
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
            LoadRule(ar, cells.m_rule);
            ar >> cells.m_flags;
            for (t = 0; t < 2; t++) {
                DendriteRules& rules = lobe.m_dendriteRules[t];
                ar >> rules.m_sourceLobe;
                ar >> rules.m_minCount;
                ar >> rules.m_maxCount >> rules.m_spread >> rules.m_fanout
                   >> rules.m_minLTW >> rules.m_maxLTW >> rules.m_minStrength
                   >> rules.m_maxStrength >> rules.m_migration
                   >> rules.m_relaxSusceptibility >> rules.m_relaxSTW
                   >> rules.m_LTWGainRate >> rules.m_strengthGain
                   >> rules.m_strengthLoss;
                LoadRule(ar, rules.m_strengthGainRule);
                for (r = 0; r < kDendriteRuleCount; r++) {
                    LoadRule(ar, rules.m_rules[r]);
                }
            }
            ar >> lobe.m_cellCount;
            ar >> lobe.m_dendriteCount;
            if (lobe.m_cellCount < 0) {
                lobe.m_cellCount = 0;
            }
            if (lobe.m_dendriteCount < 0) {
                lobe.m_dendriteCount = 0;
            }
            delete[] lobe.m_cells;
            delete[] lobe.m_dendrites;
            delete[] lobe.m_cellOrder;
            lobe.m_cells = lobe.m_cellCount > 0 ? new Neuron[lobe.m_cellCount] : NULL;
            lobe.m_dendrites = lobe.m_dendriteCount > 0 ? new Dendrite[lobe.m_dendriteCount] : NULL;
            lobe.m_cellOrder = NULL;
        }
        for (i = 0; i < m_lobeCount; i++) {
            Lobe& lobe = m_lobes[i];
            for (int c = 0; c < lobe.m_cellCount; c++) {
                Neuron& cell = lobe.m_cells[c];
                ar >> cell.m_x >> cell.m_y >> cell.m_state >> cell.m_output
                   >> cell.m_value0e >> cell.m_group;
                ar >> cell.m_value10 >> cell.m_value11;
                for (t = 0; t < 2; t++) {
                    int srcLobe = lobe.m_dendriteRules[t].m_sourceLobe;
                    if (srcLobe < 0 || srcLobe >= m_lobeCount) {
                        srcLobe = 0;
                        lobe.m_dendriteRules[t].m_sourceLobe = 0;
                    }
                    Lobe& source = m_lobes[srcLobe];
                    int index;
                    ar >> cell.m_dendriteCounts[t];
                    ar >> index;
                    if (lobe.m_dendrites != NULL && index >= 0 && index + (int)cell.m_dendriteCounts[t] <= lobe.m_dendriteCount) {
                        cell.m_dendrites[t] = lobe.m_dendrites + index;
                    } else {
                        cell.m_dendrites[t] = NULL;
                    }
                    for (k = 0; k < cell.m_dendriteCounts[t]; k++) {
                        Dendrite dummy;
                        Dendrite& dendrite = cell.m_dendrites[t] != NULL ? cell.m_dendrites[t][k] : dummy;
                        ar >> index;
                        if (source.m_cells != NULL && index >= 0 && index < source.m_cellCount) {
                            dendrite.m_source = source.m_cells + index;
                        } else {
                            dendrite.m_source = NULL;
                        }
                        ar >> dendrite.m_x >> dendrite.m_y >> dendrite.m_value6
                           >> dendrite.m_STW >> dendrite.m_LTW >> dendrite.m_strength;
                    }
                    if (cell.m_dendrites[t] == NULL) {
                        cell.m_dendriteCounts[t] = 0;
                    }
                }
            }
            lobe.m_cellOrder = lobe.m_cellCount > 0 ? new Neuron*[lobe.m_cellCount] : NULL;
        }
        for (k = 0; k < kMaxLobes; k++) {
            ar >> m_updateOrder[k];
        }
        ar >> m_value32f8;
    }
}

// Where the biochemistry's receptors and emitters connect to the brain. `tissue` picks the lobe. Receptors (type 0)
// can drive the lobe's gene parameters (loci 0 .. 12), its six chemical inputs (13 .. 18) or a cell's output (19 on).
// Emitters read the firing share, the rewire counters (0 .. 2) or a cell's state (3 on). An unknown locus gets a
// harmless dummy byte.
// 0x00408d30
BYTE* CBrain::GetLocusAddress(int type, BYTE tissue, BYTE locus)
{
    if (m_lobeCount == 0) {
        return &s_invalidLocus;
    }
    int index = (BYTE)(tissue % m_lobeCount);
    Lobe& lobe = m_lobes[index];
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
        // FIXED (was ORIGINAL BUG): use < instead of <= so locus m_cellCount + 19 does not index one cell past m_cells.
        if (locus > 18 && (int)locus < lobe.m_cellCount + 19 && lobe.m_cells != NULL) {
            return &lobe.m_cells[locus - 19].m_output;
        }
    } else {
        if (locus == 0) {
            return &lobe.m_value134;
        }
        if (locus == 1) {
            return &lobe.m_value135;
        }
        if (locus == 2) {
            return &lobe.m_value136;
        }
        // FIXED (was ORIGINAL BUG): use < instead of <= so locus m_cellCount + 3 does not index one cell past m_cells.
        if (locus > 2 && (int)locus < lobe.m_cellCount + 3 && lobe.m_cells != NULL) {
            return &lobe.m_cells[locus - 3].m_state;
        }
    }
    // FIXED (was ORIGINAL QUIRK): removed unused sprintf formatting of an error message that was never shown or logged.
    return &s_invalidLocus;
}

// One brain tick. If the organ itself fails (COrgan::Update), a biochemistry locus (0, 1, 3, 0) is set to 1 instead
// (it appears to signal the creature that its brain has failed). Otherwise every lobe runs in the update order, and
// lobe 0 first copies in the state of each perception lobe cell. Returns whether the brain is still alive.
// 0x00409ff0
BOOL CBrain::Update()
{
    if (!COrgan::Update()) {
        if (m_biochemistry != NULL) {
            *m_biochemistry->FindLocusAddress(0, 1, 3, 0) = 1;
        }
    } else {
        for (int i = 0; i < m_lobeCount; i++) {
            int index = m_updateOrder[i];
            if (index < 0 || index >= m_lobeCount) {
                continue;
            }
            Lobe* lobe = &m_lobes[index];
            if (index == 0 && m_lobes[0].m_cells != NULL) {
                // lobe 0 takes the strongest state of each perceptible lobe's cell it mirrors
                int cell = 0;
                for (int k = 1; k < m_lobeCount; k++) {
                    Lobe& source = m_lobes[k];
                    if (source.m_perception != 0 && source.m_cells != NULL) {
                        for (int j = 0; j < source.m_cellCount && cell < m_lobes[0].m_cellCount; j++) {
                            BYTE& output = m_lobes[0].m_cells[cell].m_output;
                            if (output < source.m_cells[j].m_state) {
                                output = source.m_cells[j].m_state;
                            }
                            cell++;
                        }
                    }
                }
            }
            if (lobe->m_dendriteCount == 0) {
                lobe->UpdateCells(m_value32f8);
            } else {
                lobe->UpdateDendrites(this, m_value32f8);
            }
        }
    }
    return m_hadEnergy && m_longTermLifeForce > 0.5f;
}

// For the Brain Kit (macro "lneu"): lists every firing cell as three characters (x, y, state / 4, each added to '0'),
// optionally followed by the firing cells feeding it. Stops before overrunning `size`; returns the length written.
// 0x00409a20
int CBrain::DumpFiring(char* out, int size, BOOL withType0, BOOL withType1)
{
    if (out == NULL || size <= 0) {
        return 0;
    }
    int length = 0;
    int i = 0;
    if (0 < m_lobeCount) {
        do {
            Lobe* lobe = &m_lobes[i];
            int k = 0;
            if (0 < lobe->m_cellCount && lobe->m_cells != NULL) {
                do {
                    Neuron* cell = &lobe->m_cells[k];
                    if (cell->m_state != 0) {
                        if (size - 6 <= length) {
                            return length;
                        }
                        length = length + 3;
                        out[0] = (char)(cell->m_x + lobe->m_x + '0');
                        out[1] = (char)(cell->m_y + lobe->m_y + '0');
                        out[2] = (char)((cell->m_state >> 2) + '0');
                        out = out + 3;
                        if (withType0 != 0) {
                            int n = DumpSources(out, size - length, lobe, cell, 0);
                            out = out + n;
                            length = length + n;
                        }
                        if (withType1 != 0) {
                            int n = DumpSources(out, size - length, lobe, cell, 1);
                            out = out + n;
                            length = length + n;
                        }
                    }
                    k = k + 1;
                } while (k < lobe->m_cellCount);
            }
            i = i + 1;
        } while (i < m_lobeCount);
    }
    return length;
}

// Helper for DumpFiring: the number of the cell's firing sources of `type` (at most 8) as one character, then each
// of those sources as three characters. Returns the length written.
// 0x00409b40
int CBrain::DumpSources(char* out, int size, Lobe* lobe, Neuron* cell, int type)
{
    if (out == NULL || size < 2 || lobe == NULL || cell == NULL || (type != 0 && type != 1)) {
        return 0;
    }
    int srcLobe = lobe->m_dendriteRules[type].m_sourceLobe;
    if (srcLobe < 0 || srcLobe >= m_lobeCount) {
        *out = '0';
        return 1;
    }
    Lobe* source = &m_lobes[srcLobe];
    Dendrite* dendrite = cell->m_dendrites[type];
    int firing = 0;
    UINT remaining = cell->m_dendriteCounts[type];
    if (remaining != 0 && dendrite != NULL) {
        do {
            if (dendrite->m_source != NULL && dendrite->m_source->m_state != 0) {
                firing++;
            }
            dendrite++;
            remaining--;
        } while (remaining != 0);
        if (8 < firing) {
            firing = 8;
        }
    }
    int length = 1;
    int written = 0;
    *out = (char)(firing + '0');
    char* p = out + 1;
    dendrite = cell->m_dendrites[type];
    int k = 0;
    if (cell->m_dendriteCounts[type] != 0 && dendrite != NULL) {
        do {
            if (firing == 0) {
                return length;
            }
            Neuron* from = dendrite->m_source;
            if (from != NULL && from->m_state != 0) {
                if (size - 4 <= length) {
                    *out = (char)(written + '0');
                    return length;
                }
                firing--;
                written++;
                p[0] = (char)(from->m_x + source->m_x + '0');
                p[1] = (char)(from->m_y + source->m_y + '0');
                p[2] = (char)((from->m_state >> 2) + '0');
                p += 3;
                length += 3;
            }
            dendrite++;
            k++;
        } while (k < (int)cell->m_dendriteCounts[type]);
    }
    return length;
}

// For the Brain Kit (a macro request, src/macro.cpp): "count|source lobe|" then three characters per dendrite (its
// source's place and strength / 4).
// FIXED (was ORIGINAL QUIRK): read the current source neuron's (m_x, m_y) instead of the stale wiring-time coordinates
// on Dendrite, so migrated and instinct-wired dendrites report their real source positions.
// 0x00409c50
int CBrain::DumpDendrites(char* out, int lobe, int cell, int type)
{
    if (out == NULL) {
        return 0;
    }
    if (lobe < 0 || lobe >= m_lobeCount || (type != 0 && type != 1) ||
        cell < 0 || cell >= m_lobes[lobe].m_cellCount || m_lobes[lobe].m_cells == NULL) {
        lstrcpynA(out, "0|0|", 8);
        return 4;
    }
    Neuron* neuron = &m_lobes[lobe].m_cells[cell];
    UINT count = neuron->m_dendriteCounts[type];
    if (neuron->m_dendrites[type] == NULL) {
        count = 0;
    }
    int head = _snprintf(out, 64, "%u|%d|", count, m_lobes[lobe].m_dendriteRules[type].m_sourceLobe);
    if (head < 0 || head >= 64) {
        out[63] = '\0';
        head = (int)strlen(out);
    }
    char* text = out + head;
    if (count == 0) {
        return head;
    }
    int length = (int)count * 3;
    Dendrite* dendrite = neuron->m_dendrites[type];
    do {
        BYTE x = dendrite->m_source != NULL ? dendrite->m_source->m_x : dendrite->m_x;
        BYTE y = dendrite->m_source != NULL ? dendrite->m_source->m_y : dendrite->m_y;
        text[0] = (char)(x + '0');
        text[1] = (char)(y + '0');
        text[2] = (char)((dendrite->m_strength >> 2) + '0');
        text += 3;
        dendrite++;
    } while (--count != 0);
    *text = '\0';
    return head + length;
}

// DumpCells modes
enum { kDumpState = 0, kDumpOutput = 1, kDumpSusceptibility = 2, kDumpSTW = 3, kDumpStrength = 4 };

// For the Brain Kit (through the macro target, see brain.h): every cell with a non-zero value as three characters (place and value / 16), zero-terminated.
// The value is chosen by `mode`. Returns the length including the zero.
// 0x00409d10
int CBrain::DumpCells(char* out, int mode, int type)
{
    if (out == NULL) {
        return 0;
    }
    char* text = out;
    Lobe* lobe = m_lobes;
    for (int i = 0; i < m_lobeCount; i++, lobe++) {
        Neuron* cell = lobe->m_cells;
        if (cell == NULL) {
            continue;
        }
        for (int k = 0; k < lobe->m_cellCount; k++, cell++) {
            UINT value = 0;
            switch (mode) {
            case kDumpState:
                value = cell->m_state;
                break;
            case kDumpOutput:
                value = cell->m_output;
                break;
            case kDumpSusceptibility: {  // the highest of the type's dendrites
                if (type == 0 || type == 1) {
                    Dendrite* dendrite = cell->m_dendrites[type];
                    if (dendrite != NULL) {
                        for (UINT j = 0; j < cell->m_dendriteCounts[type]; j++, dendrite++) {
                            if (value < dendrite->m_value6) {
                                value = dendrite->m_value6;
                            }
                        }
                    }
                }
                break;
            }
            case kDumpSTW:  // the mean of the type's dendrites
            case kDumpStrength: {
                if (type == 0 || type == 1) {
                    BYTE count = cell->m_dendriteCounts[type];
                    Dendrite* dendrite = cell->m_dendrites[type];
                    if (count != 0 && dendrite != NULL) {
                        int sum = 0;
                        for (UINT j = 0; j < count; j++, dendrite++) {
                            sum += mode == kDumpSTW ? dendrite->m_STW : dendrite->m_strength;
                        }
                        value = sum / (int)count;
                    }
                }
                break;
            }
            }
            if (value != 0) {  // the cell's place and the value / 16, as characters from '0'
                text[0] = (char)(lobe->m_x + cell->m_x + '0');
                text[1] = (char)(cell->m_y + lobe->m_y + '0');
                text[2] = (char)(((int)value >> 4) + '0');
                text += 3;
            }
        }
    }
    *text = '\0';
    return (int)(text + 1 - out);
}

// For the Brain Kit (macro "cell"): one cell's state, output and dendrite count of `type`, and the sums of its
// dendrites' susceptibility, STW, LTW and strength, as "%d|" fields.
// 0x00409f50
void CBrain::DescribeCell(int lobe, int cell, int type, char* out)
{
    if (out == NULL) {
        return;
    }
    if (lobe < 0 || lobe >= m_lobeCount || (type != 0 && type != 1) ||
        cell < 0 || cell >= m_lobes[lobe].m_cellCount || m_lobes[lobe].m_cells == NULL) {
        lstrcpynA(out, "0|0|0|0|0|0|0|", 32);
        return;
    }
    Neuron* neuron = &m_lobes[lobe].m_cells[cell];
    int susceptibility = 0;
    int stw = 0;
    int ltw = 0;
    int strength = 0;
    UINT count = neuron->m_dendriteCounts[type];
    if (count != 0 && neuron->m_dendrites[type] != NULL) {
        Dendrite* dendrite = neuron->m_dendrites[type];
        int remaining = count;
        do {
            susceptibility += dendrite->m_value6;
            stw += dendrite->m_STW;
            ltw += dendrite->m_LTW;
            strength += dendrite->m_strength;
            remaining--;
            dendrite++;
        } while (remaining != 0);
    } else {
        count = 0;
    }
    _snprintf(out, 128, "%d|%d|%u|%d|%d|%d|%d|", neuron->m_state, neuron->m_output, count, susceptibility, stw, ltw, strength);
    out[127] = '\0';
}
