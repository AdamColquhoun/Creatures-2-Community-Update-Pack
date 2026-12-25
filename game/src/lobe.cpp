// Creatures2.exe: a lobe of the brain.
//
// A lobe is a grid of cells that all follow the same gene. This file builds a lobe from its gene (or from a built-in
// default), creates its cells and dendrites, connects the dendrites to a source lobe, and runs one tick of the lobe:
// every cell computes its output with the cell's SV rule, and every dendrite learns, gains or loses strength, and may
// die and move to a new source cell ("migration"). Declaration: src/brain.h; the brain (src/brain.cpp) calls these, and
// the migration helpers are in src/neuron.cpp.
//
// Technical notes: compiler-generated, not reconstructed as source: the eh vector constructor of the dendrite rules 0x00407130 (their SVRule constructors) and their destructor 0x00407210.
#include <windows.h>
#include <stdlib.h>
#include "brain.h"
#include "genome.h"
#include "biochemistry.h"

// RE_CLASS(Lobe)
// RE_HOOK(Lobe, 0x00407050)
// RE_HOOK(~Lobe, 0x00407220)
// RE_HOOK(FitGrid, 0x004072a0)
// RE_HOOK(Read, 0x004072f0)
// RE_HOOK(Default, 0x004073e0)
// RE_HOOK(Build, 0x004074f0)
// RE_HOOK(Wire, 0x004094d0)
// RE_HOOK(UpdateCells, 0x0040a160) (installed by hand: the batch kept Ghidra's register 9 = accumulator)
// (RECONSTRUCTION NOTE: UpdateCells was checked separately because an earlier automatic translation wrongly kept the
// rule's accumulator in register 9.)
// RE_HOOK(UpdateDendrites, 0x0040a5a0)

// An empty lobe: no cells, no dendrites, no rewiring candidate yet (99999).
// 0x00407050
Lobe::Lobe()
{
    m_value130 = 99999;
    m_value12c = 99999;
    m_cells = NULL;
    m_dendrites = NULL;
    m_cellOrder = NULL;
    m_orderCount = 0;
    m_cellCount = 0;
    m_dendriteCount = 0;
    m_perception = 0;
    m_value136 = 0;
    m_value135 = 0;
    m_value134 = 0;
    m_value13a = 0;
    m_value139 = 0;
    m_value138 = 0;
    m_value137 = 0;
    m_value13b = 0;
    m_value13c = 0;
}

// Frees the cells, the dendrites and the candidate list.
// 0x00407220
Lobe::~Lobe()
{
    delete[] m_cells;
    delete[] m_dendrites;
    delete[] m_cellOrder;
}

// Makes a grid big enough for `cells` cells by widening it (a height of 0 becomes 3 first). A grid of more than 1024
// cells is cut down to 32 x 32.
// LOGIC NOTE: the 32 x 32 cap can leave fewer cells than asked for; nothing checks that afterwards.
// 0x004072a0
void __cdecl Lobe::FitGrid(int* width, int* height, int cells)
{
    if (width == NULL || height == NULL) {
        return;
    }
    if (*height <= 0) {
        *height = 3;
    }
    if (*width < 0) {
        *width = 0;
    }
    while (*width * *height < cells) {
        (*width)++;
    }
    if (*width * *height > 0x400) {
        *height = 32;
        *width = 32;
    }
}

// Reads a lobe gene: place and size (kept inside the 64 x 64 brain map), then for lobes 1 .. 7 the size is grown to
// at least the number of cells the game's own code expects there (17, 40, 16, 40, 32, 16, 40), then the perception
// flag, the cell rules and both dendrite types.
// LOGIC NOTE: lobe 0 is not fitted here (CBrain::Init sizes it later), and lobes from 8 on keep the gene's size.
// RECONSTRUCTION NOTE: the gotos and labels copy the original's branch layout, so that lobes 2, 4 and 7 share one
// assignment as they do in the binary.
// 0x004072f0
void Lobe::Read(CGenome* genome, int index)
{
    int cells;

    m_x = genome->ReadRange(0, 0x3f);
    m_y = genome->ReadRange(0, 0x3f);
    m_width = genome->ReadRange(1, 0x3f);
    m_height = genome->ReadRange(1, 0x3f);
    if (0x3f < (int)(m_width + m_x)) {
        m_x = 0x40 - m_width;
    }
    if (0x3f < (int)(m_y + m_height)) {
        m_y = 0x40 - m_height;
    }
    if (index == 1) {
        cells = 0x11;
    } else if (index == 2) {
LAB_00407394:
        cells = 0x28;
    } else if (index == 3) {
        cells = 0x10;
    } else {
        if (index == 4) goto LAB_00407394;
        if (index == 5) {
            cells = 0x20;
        } else {
            if (index != 6) {
                if (index != 7) goto LAB_004073a0;
                goto LAB_00407394;
            }
            cells = 0x10;
        }
    }
    FitGrid(&m_width, &m_height, cells);
LAB_004073a0:
    m_perception = genome->ReadRange(0, 2);
    m_cellRules.Read(genome);
    DendriteRules* rules = m_dendriteRules;
    int remaining = 2;
    do {
        rules->Read(genome);
        rules++;
        remaining--;
    } while (remaining != 0);
}

// A built-in lobe, used when the genome has too few lobe genes: lobes 1 .. 7 sized as in Read and stacked down the
// brain map, lobe 1 a perception lobe; all rules empty, so the lobe has no dendrites and its cell rule always gives 0.
// 0x004073e0
void Lobe::Default(int index)
{
    m_x = 0;
    m_y = 0;
    m_width = 0;
    m_height = 0;
    m_perception = 0;
    if (index == 1) {
        FitGrid(&m_width, &m_height, 0x11);
        m_perception = 1;
        m_y = 2;
    } else if (index == 2) {
        FitGrid(&m_width, &m_height, 0x28);
        m_y = 5;
    } else if (index == 3) {
        FitGrid(&m_width, &m_height, 0x10);
        m_y = 10;
    } else if (index == 4) {
        FitGrid(&m_width, &m_height, 0x28);
        m_y = 0xf;
    } else if (index == 5) {
        FitGrid(&m_width, &m_height, 0x20);
        m_y = 0x14;
    } else if (index == 6) {
        FitGrid(&m_width, &m_height, 0x10);
        m_y = 0x19;
    } else if (index == 7) {
        FitGrid(&m_width, &m_height, 0x28);
        m_y = 0x1e;
    }
    m_cellRules.Clear();
    for (int i = 2; i != 0; i--) {
        m_dendriteRules[2 - i].Clear();
    }
}

// DendriteRules::m_spread: how the dendrite count of a cell is drawn from m_minCount .. m_maxCount
enum { kSpreadFlat = 0, kSpreadMiddle = 1, kSpreadLow = 2, kSpreadHigh = 3 };

// Creates the lobe's cells (row by row), decides how many dendrites of each type each cell gets, and allocates one
// dendrite array for the whole lobe, giving each cell its slice. The dendrites are connected later by Wire.
// 0x004074f0
void Lobe::Build()
{
    delete[] m_cells;
    delete[] m_dendrites;
    delete[] m_cellOrder;
    m_cells = NULL;
    m_dendrites = NULL;
    m_cellOrder = NULL;
    m_orderCount = 0;
    m_dendriteCount = 0;

    if (m_width <= 0 || m_height <= 0) {
        m_cellCount = 0;
        return;
    }
    m_cellCount = m_width * m_height;
    m_cells = new Neuron[m_cellCount];
    m_cellOrder = new Neuron*[m_cellCount];

    Neuron* cell = m_cells;
    for (int y = 0; y < m_height; y++) {
        for (int x = 0; x < m_width; x++) {
            cell->m_x = (BYTE)x;
            cell->m_y = (BYTE)y;
            cell++;
        }
    }

    // both dendrite types optional: each cell draws one extra dendrite, given to the two types in turn
    bool alternate = m_dendriteRules[0].m_maxCount != 0 && m_dendriteRules[1].m_maxCount != 0 &&
                     m_dendriteRules[0].m_minCount == 0 && m_dendriteRules[1].m_minCount == 0;
    int extra = 0;

    m_dendriteCount = 0;
    for (int i = 0; i < m_cellCount; i++) {
        if (alternate) {
            extra = RandomRange(2);
        }
        for (int t = 0; t < 2; t++) {
            DendriteRules& rules = m_dendriteRules[t];
            int range = rules.m_maxCount - (rules.m_minCount + extra);
            if (range < 0) {
                range = 0;
            }
            int count = 0;
            // FIXED (was ORIGINAL QUIRK): use two independent random draws for spreads 1 .. 3 so the middle, low, and
            // high triangular distributions actually work as intended instead of reusing the second draw twice.
            int draw1, draw2;
            switch (rules.m_spread) {
            case kSpreadFlat:
                count = RandomRange(range + 1);
                break;
            case kSpreadMiddle:
                draw1 = RandomRange(range + 1);
                draw2 = RandomRange(range + 1);
                count = (draw1 + draw2) / 2;
                break;
            case kSpreadLow:
                draw1 = RandomRange(range + 1);
                draw2 = RandomRange(range + 1);
                count = abs(draw1 + draw2 - range);
                break;
            case kSpreadHigh:
                draw1 = RandomRange(range + 1);
                draw2 = RandomRange(range + 1);
                count = range - abs(draw1 + draw2 - range);
                break;
            }
            count += rules.m_minCount + extra;
            m_cells[i].m_dendriteCounts[t] = (BYTE)count;
            m_dendriteCount += count;
            if (alternate) {
                extra = 1 - extra;
            }
        }
    }

    if (m_dendriteCount != 0) {
        m_dendrites = new Dendrite[m_dendriteCount];
    }

    Dendrite* dendrite = m_dendrites;
    for (int i = 0; i < m_cellCount; i++) {
        for (int t = 0; t < 2; t++) {
            m_cells[i].m_dendrites[t] = dendrite;
            dendrite += m_cells[i].m_dendriteCounts[t];
        }
    }
}

// Connects every cell's dendrites of `type` to cells of `source`. The first goes to the source cell at the same relative
// position; the others land at random within m_fanout cells of it (wrapping round the edges). A choice is retried
// when the source cell, or another cell of its group, is already wired to this cell; after twice the dendrite count of
// retries the first unused source cell is taken instead.
// LOGIC NOTE: "the same relative position" is by cell index (row-major), not by x and y, so lobes of different shapes
// do not line up as grids.
// 0x004094d0
void Lobe::Wire(int type, Lobe* source)
{
    if ((type != 0 && type != 1) || source == NULL || source->m_cells == NULL ||
        source->m_width <= 0 || source->m_height <= 0 || source->m_cellCount <= 0 ||
        m_cells == NULL || m_width <= 0 || m_height <= 0) {
        return;
    }
    int fanout = m_dendriteRules[type].m_fanout;
    int total = m_height * m_width;
    int sourceWidth = source->m_width;
    int sourceHeight = source->m_height;
    if (0 < total) {
        int scaled = 0;
        int cellIndex = 0;
        int remaining = total;
        do {
            Neuron* cell = &m_cells[cellIndex];
            int base = scaled / total;  // cellIndex * source cells / cells: the matching source cell
            if (base >= source->m_cellCount) {
                base = source->m_cellCount - 1;
            }
            if (cell->m_dendriteCounts[type] != 0 && cell->m_dendrites[type] != NULL) {
                Dendrite* first = cell->m_dendrites[type];
                first->m_y = (BYTE)(base / sourceWidth);
                first->m_x = (BYTE)(base % sourceWidth);
                first->Init(&source->m_cells[base], source, this, type);
            }
            Dendrite* dendrite = cell->m_dendrites[type] != NULL ? cell->m_dendrites[type] + 1 : NULL;
            int retries = 0;
            int k = 1;
            if (1 < cell->m_dendriteCounts[type] && dendrite != NULL) {
                do {
                    int x = (RandomRange(fanout * 2 + 1) - fanout + base % sourceWidth) % sourceWidth;
                    if (x < 0) {
                        x += sourceWidth;
                    }
                    int y = (RandomRange(fanout * 2 + 1) - fanout + base / sourceWidth) % sourceHeight;
                    if (y < 0) {
                        y += sourceHeight;
                    }
                    dendrite->m_y = (BYTE)y;
                    int target = y * sourceWidth + x;
                    if (target >= source->m_cellCount) {
                        target = source->m_cellCount - 1;
                    }
                    dendrite->m_x = (BYTE)x;
                    int limit = cell->m_dendriteCounts[type] * 2;
                    bool clashed = false;
                    if (retries < limit) {
                        BYTE group = source->m_cells[target].m_group;
                        // LOGIC NOTE: only grouped source cells (lobe 0's copies of type-2 perception lobes) are checked,
                        // so two dendrites may still share an ungrouped source cell.
                        if (group != 0) {
                            Dendrite* wired = cell->m_dendrites[type];
                            int j = 0;
                            if (0 < k) {
                                do {
                                    if (wired->m_source == &source->m_cells[target]) {
                                        clashed = true;
                                        break;
                                    }
                                    if (wired->m_source != NULL && wired->m_source->m_group == group) {
                                        clashed = true;
                                        break;
                                    }
                                    j++;
                                    wired++;
                                } while (j < k);
                            }
                        }
                    }
                    if (clashed) {
                        dendrite--;
                        k--;
                        retries++;
                    } else {
                        int chosen = target;
                        if (retries == limit) {
                            // FIXED (was ORIGINAL BUG): break immediately on the first free source cell so `chosen` is
                            // that cell rather than c + 1 (which could point past the end of source->m_cells).
                            for (int c = 0; c < source->m_cellCount; c++) {
                                bool free = true;
                                Neuron* candidate = &source->m_cells[c];
                                BYTE group = candidate->m_group;
                                Dendrite* wired = cell->m_dendrites[type];
                                for (int j = 0; j < k; j++, wired++) {
                                    if (wired->m_source == candidate ||
                                        (group != 0 && wired->m_source != NULL && group == wired->m_source->m_group)) {
                                        free = false;
                                        break;
                                    }
                                }
                                if (free) {
                                    chosen = c;
                                    dendrite->m_x = (BYTE)(chosen % sourceWidth);
                                    dendrite->m_y = (BYTE)(chosen / sourceWidth);
                                    break;
                                }
                            }
                        }
                        dendrite->Init(&source->m_cells[chosen], source, this, type);
                        retries = 0;
                    }
                    k++;
                    dendrite++;
                } while (k < (int)cell->m_dendriteCounts[type]);
            }
            scaled += sourceWidth * sourceHeight;
            cellIndex++;
            remaining--;
        } while (remaining != 0);
    }
}

// the 41 operand registers of the SV rules (SVRule::Run); the ones not named stay 0
enum {
    kRegOne = 2,                 // 1
    kRegQuarter = 3,             // 0x40
    kRegMax = 4,                 // 0xff
    kRegChemical0 = 5,           // 5 .. 8 the lobe's chemical loci 0 .. 3 (+0x137 .. +0x13a)
    kRegOutput = 9,              // the cell's last output
    kRegState = 10,
    kRegThreshold = 11,
    kRegTypeInput = 12,          // 12 + type: the gained input of the cell's dendrites of that type
    kRegTypeAllInput = 14,       // 14 + type: the same when every one of them fires, else 0
    kRegSourceState = 16,        // the dendrite's source cell's state
    kRegSusceptibility = 18,
    kRegSTW = 19,
    kRegLTW = 20,
    kRegStrength = 21,
    kRegEighth = 22,             // 0x20
    kRegHalf = 23,               // 0x80
    kRegChemical4 = 25,          // 25 .. 26 the lobe's chemical loci 4 .. 5 (+0x13b .. +0x13c)
    kRegBackProp = 27,           // the cell's back-propagated value (+0x10)
    kRegForwardProp = 28,        // the cell's forward-propagated value (+0x11)
    kRegSourceBackProp = 29,     // the source cell's back-propagated value
    kRegisterCount = 41
};
static const int kNoRewireCell = 99999;  // m_value12c / m_value130: no cell found for migration 2
static const BYTE kWinnerTakesAll = 1;   // CellRules::m_flags
static const BYTE kMigrateDead = 1;      // DendriteRules::m_migration: replace dead dendrites of firing cells
static const BYTE kMigrateRewire = 2;    // DendriteRules::m_migration: rewire one cell with dead dendrites

// Fills the register file the SV rules read: everything 0, then the constants and the lobe's six chemical inputs.
static void LoadConstantRegisters(const Lobe& lobe, BYTE* registers)
{
    memset(registers, 0, kRegisterCount);
    registers[kRegOne] = 1;
    registers[kRegQuarter] = 0x40;
    registers[kRegMax] = 0xff;
    registers[kRegChemical0 + 0] = lobe.m_value137;
    registers[kRegChemical0 + 1] = lobe.m_value138;
    registers[kRegChemical0 + 2] = lobe.m_value139;
    registers[kRegChemical0 + 3] = lobe.m_value13a;
    registers[kRegEighth] = 0x20;
    registers[kRegHalf] = 0x80;
    registers[kRegChemical4 + 0] = lobe.m_value13b;
    registers[kRegChemical4 + 1] = lobe.m_value13c;
}

// the cell rule's result: the output, the state above the threshold (a firing cell joins m_cellOrder), then the output
// relaxed towards the rest state
static void SetCellOutput(Lobe& lobe, Neuron* cell, BYTE output, UINT tick, int& firing)
{
    cell->m_output = output;
    if ((int)(output - lobe.m_cellRules.m_threshold) < 1) {
        cell->m_state = 0;
    } else {
        cell->m_state = (BYTE)(output - lobe.m_cellRules.m_threshold);
        firing++;
        if (lobe.m_cellOrder != NULL && lobe.m_orderCount < lobe.m_cellCount) {
            lobe.m_cellOrder[lobe.m_orderCount++] = cell;
        }
    }
    output = cell->m_output;
    if (output != lobe.m_cellRules.m_restState) {
        output = RelaxTowards(&output, lobe.m_cellRules.m_leakage, lobe.m_cellRules.m_restState, tick);
    }
    cell->m_output = output;
}

// the firing share (/ 256) and, with winner takes all, the strongest firing cell (not marked +0x0e) keeps its state alone
static void FinishTick(Lobe& lobe, int firing)
{
    if (lobe.m_cellCount <= 0 || lobe.m_cells == NULL) {
        lobe.m_value134 = 0;
        return;
    }
    int activity = (firing << 8) / lobe.m_cellCount;
    if (activity > 0xff) {
        activity = 0xff;
    }
    lobe.m_value134 = (BYTE)activity;
    if (lobe.m_orderCount != 0 && (lobe.m_cellRules.m_flags & kWinnerTakesAll)) {
        Neuron* winner = lobe.m_cells;
        BYTE best = 0;
        Neuron* cell = lobe.m_cells;
        for (int i = 0; i < lobe.m_cellCount; i++, cell++) {
            if (cell->m_value0e == 0 && best < cell->m_state) {
                winner = cell;
                best = cell->m_state;
            }
            cell->m_state = 0;
        }
        if (best != 0) {
            winner->m_state = best;
        }
    }
}

// One tick of a lobe that has no dendrites (for example a sense lobe the game writes into directly): each cell's rule
// turns its current output and state into a new output, which decides whether the cell fires.
// 0x0040a160
void Lobe::UpdateCells(UINT tick)
{
    if (m_cells == NULL || m_cellCount <= 0) {
        m_orderCount = 0;
        m_value134 = 0;
        return;
    }
    BYTE registers[kRegisterCount];
    LoadConstantRegisters(*this, registers);
    int firing = 0;
    m_orderCount = 0;
    Neuron* cell = m_cells;
    for (int i = 0; i < m_cellCount; i++, cell++) {
        registers[kRegOutput] = cell->m_output;
        registers[kRegState] = cell->m_state;
        registers[kRegThreshold] = m_cellRules.m_threshold;
        registers[kRegTypeAllInput + 1] = 0;
        registers[kRegBackProp] = cell->m_value10;
        registers[kRegForwardProp] = cell->m_value11;
        registers[kRegSourceBackProp] = 0;
        SetCellOutput(*this, cell, m_cellRules.m_rule.Run(registers), tick, firing);
        cell->m_value10 = 0;
        cell->m_value11 = 0;
    }
    FinishTick(*this, firing);
}

// One tick of a lobe with dendrites. For each cell: sum the weighted input of each dendrite type, run the cell rule,
// then for each dendrite update its susceptibility, reinforce its short-term weight, relax the STW towards the LTW and
// let the LTW drift towards the STW, gain or lose strength (losing it all kills the dendrite), and pass values back
// and forward. Then winner-takes-all, then migration: dead dendrites of firing cells are replaced (migration 1), or one
// cell with dead dendrites is rewired completely (migration 2).
// 0x0040a5a0
void Lobe::UpdateDendrites(CBrain* brain, UINT tick)
{
    if (m_cells == NULL || m_cellCount <= 0) {
        m_orderCount = 0;
        m_value134 = 0;
        return;
    }
    int candidate[2] = {-1, -1};  // per type: the cell with dead dendrites to rewire (migration 2)
    BYTE registers[kRegisterCount];
    LoadConstantRegisters(*this, registers);

    int firing = 0;
    m_orderCount = 0;
    m_value136 = 0;
    m_value135 = 0;
    if (m_dendriteRules[0].m_migration == kMigrateDead) {
        m_value135 = 0xff;
    }
    if (m_dendriteRules[1].m_migration == kMigrateDead) {
        m_value136 = 0xff;
    }

    int t, i;
    Neuron* cell = m_cells;
    for (i = 0; i < m_cellCount; i++, cell++) {
        registers[kRegSourceBackProp] = 0;
        registers[kRegOutput] = cell->m_output;
        registers[kRegState] = cell->m_state;
        registers[kRegThreshold] = m_cellRules.m_threshold;
        registers[kRegBackProp] = cell->m_value10;
        registers[kRegForwardProp] = cell->m_value11;

        for (t = 0; t < 2; t++) {
            int input = 0;
            BYTE all = 0xff;
            if (cell->m_dendriteCounts[t] == 0) {
                input = 0xff;  // LOGIC NOTE: a cell with no dendrites of this type sees full input, not none
            }
            Dendrite* dendrite = cell->m_dendrites[t];
            if (dendrite != NULL) {
                for (int k = cell->m_dendriteCounts[t]; k != 0; k--, dendrite++) {
                    if (dendrite->m_source == NULL || dendrite->m_source->m_state == 0) {
                        all = 0;
                    } else {
                        input += (dendrite->m_STW * dendrite->m_source->m_state) >> 8;
                    }
                }
            }
            if (input > 0xff) {
                input = 0xff;
            } else if (input < 0) {
                input = 0;
            }
            BYTE gained = (BYTE)((m_cellRules.m_inputGain * input) >> 8);
            registers[kRegTypeInput + t] = gained;
            registers[kRegTypeAllInput + t] = all & gained;
        }

        BYTE output = m_cellRules.m_rule.Run(registers);
        registers[kRegOutput] = output;
        SetCellOutput(*this, cell, output, tick, firing);

        for (t = 0; t < 2; t++) {
            DendriteRules& rules = m_dendriteRules[t];
            int dead = 0;
            Dendrite* dendrite = cell->m_dendrites[t];
            for (int k = 0; dendrite != NULL && k < cell->m_dendriteCounts[t]; k++, dendrite++) {
                if (dendrite->m_source == NULL) {
                    continue;
                }
                registers[kRegSusceptibility] = dendrite->m_value6;
                registers[kRegSourceState] = dendrite->m_source->m_state;
                registers[kRegLTW] = dendrite->m_LTW;
                registers[kRegSTW] = dendrite->m_STW;
                registers[kRegStrength] = dendrite->m_strength;
                registers[kRegSourceBackProp] = dendrite->m_source->m_value10;
                if (dendrite->m_strength == 0) {
                    dead++;
                }

                // susceptibility: rule 1, else it decays
                BYTE susceptibility = rules.m_rules[1].Run(registers);
                if (susceptibility <= dendrite->m_value6) {
                    if (dendrite->m_value6 == 0) {
                        susceptibility = 0;
                    } else {
                        susceptibility = ApplyHalfLife(&dendrite->m_value6, rules.m_relaxSusceptibility, tick);
                    }
                }
                dendrite->m_value6 = susceptibility;

                // reinforcement: rule 2, lifts the STW up to LTW + reinforcement
                if (susceptibility != 0) {
                    BYTE r2 = rules.m_rules[2].Run(registers);
                    UINT reinforcement = (r2 * susceptibility) >> 8;
                    if (reinforcement != 0) {
                        BYTE stw = dendrite->m_STW;
                        if ((int)(stw - dendrite->m_LTW) < (int)reinforcement) {
                            BYTE lift = (BYTE)((BYTE)reinforcement - (BYTE)(stw - dendrite->m_LTW));
                            UINT weight = lift + stw;
                            if (weight > 0xff) {
                                weight = 0xff;
                            }
                            dendrite->m_STW = (BYTE)weight;
                        }
                    }
                }

                // the STW relaxes to the LTW, the LTW drifts towards the STW
                BYTE stw = dendrite->m_STW;
                if (stw != dendrite->m_LTW) {
                    stw = RelaxTowards(&stw, rules.m_relaxSTW, dendrite->m_LTW, tick);
                }
                dendrite->m_STW = stw;
                if (stw != dendrite->m_LTW && rules.m_LTWGainRate != 0 && tick % rules.m_LTWGainRate == 0) {
                    if (dendrite->m_LTW < dendrite->m_STW) {
                        dendrite->m_LTW++;
                    } else {
                        dendrite->m_LTW--;
                    }
                }

                if (rules.m_strengthGain != 0 && dendrite->m_strength != 0xff && tick % rules.m_strengthGain == 0) {
                    BYTE gain = rules.m_strengthGainRule.Run(registers);
                    if (dendrite->m_strength < gain) {
                        dendrite->m_strength = gain;
                    }
                }

                // strength loss: rule 0; a dendrite losing all its strength dies and resets its cell
                if (rules.m_strengthLoss != 0 && dendrite->m_strength != 0 && tick % rules.m_strengthLoss == 0) {
                    BYTE loss = rules.m_rules[0].Run(registers);
                    if (loss != 0) {
                        int strength = dendrite->m_strength - loss;
                        dendrite->m_strength = (BYTE)(strength < 0 ? 0 : strength);
                        if (dendrite->m_strength == 0) {
                            dendrite->m_value6 = 0;
                            dendrite->m_STW = 0;
                            dendrite->m_LTW = 0;
                            cell->m_state = 0;
                            cell->m_output = 0;
                            dead++;
                        }
                    }
                }

                dendrite->m_source->m_value10 = rules.m_rules[3].Run(registers);  // back propagation
                cell->m_value11 = rules.m_rules[4].Run(registers);                // forward propagation
            }

            BYTE& rewires = t == 0 ? m_value135 : m_value136;
            int& rewireCell = t == 0 ? m_value12c : m_value130;
            // LOGIC NOTE: with migration 1 the counter ends as the smallest number of dead dendrites of any cell, so
            // it is 0 as soon as one cell has none. With migration 0 or 2 it counts the cells with dead dendrites.
            if (rules.m_migration == kMigrateDead) {
                if (dead < rewires) {
                    rewires = (BYTE)dead;
                }
            } else if (dead != 0) {
                if (rewires != 0xff) {
                    rewires++;
                }
                // LOGIC NOTE: the candidate is the last cell with dead dendrites below the one rewired last tick, so
                // successive ticks work down the lobe; after cell 0 (or when none is found) it starts again at the top.
                if (i < rewireCell) {
                    candidate[t] = i;
                }
            }
        }
        cell->m_value10 = 0;
    }

    FinishTick(*this, firing);

    for (t = 0; t < 2; t++) {
        if (m_dendriteRules[t].m_migration == kMigrateDead) {
            cell = m_cells;
            for (i = 0; i < m_cellCount; i++, cell++) {
                if (cell->m_state != 0) {
                    cell->ReplaceDeadDendrite(brain, this, t);
                }
            }
        }
    }

    for (t = 0; t < 2; t++) {
        int& rewireCell = t == 0 ? m_value12c : m_value130;
        if (m_dendriteRules[t].m_migration == kMigrateRewire) {
            if (candidate[t] == -1) {
                rewireCell = kNoRewireCell;
            } else {
                // LOGIC NOTE: when both types use migration 2, RewireBoth may run twice in one tick (once per type,
                // possibly on two different cells).
                if (m_dendriteRules[1 - t].m_migration == kMigrateRewire) {
                    m_cells[candidate[t]].RewireBoth(brain, this);
                } else {
                    m_cells[candidate[t]].Rewire(brain, this, t);
                }
                rewireCell = candidate[t];
            }
        }
    }
}
