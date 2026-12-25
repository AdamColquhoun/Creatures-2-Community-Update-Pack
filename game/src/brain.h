// Creatures2.exe: the brain of a creature.
//
// The brain is a neural network that decides what a Norn, Grendel or Ettin does next. It is also an organ (COrgan), so
// it uses energy, takes damage and can fail like any other organ. The brain holds up to 16 lobes. Each lobe is a
// rectangular grid of neurons (cells), and each cell has two kinds ("types") of dendrites that connect it to cells
// in a source lobe. How the lobes behave is not hard-coded: each lobe gene in the genome supplies small programs
// (state-variable rules, SVRule) that compute a cell's output and how its dendrites learn.
//
// This header declares the gene parts (SVRule, CellRules, DendriteRules), the network parts (Neuron, Dendrite, Lobe)
// and the organ itself (CBrain). The code is in src/brain.cpp, lobe.cpp, neuron.cpp, dendrite.cpp, sv_rule.cpp,
// cell_rules.cpp and dendrite_rules.cpp (one source file in the original, several RE_CLASS sections here). Instincts
// (src/instinct.h) wire extra connections into a finished brain; the macro language reads it for the Brain Kit.
//
// Technical notes: the DECLARE_SERIAL members are written out by hand. Field names such as m_value134 are placeholders
// where the meaning is only partly known.
#pragma once
#include "organ.h"
#include "random.h"

class CGenome;
struct Lobe;
class CBrain;

// A state-variable rule: a tiny program of 12 opcodes and operands, read from the genome, that the brain runs for
// every cell or dendrite on every tick. 0x10 bytes.
struct SVRule {
    BYTE m_phase;            // +0x00 random when constructed; the rule sees it as operand register 24
    BYTE m_codes[12];        // +0x01 genome 0 .. 40: opcodes 0x1e .. 0x28, anything below 0x1e loads that register
    BYTE m_unused0d;         // +0x0d zeroed by constructor, Read, Clear and LoadRule
    BYTE m_registers[2];     // +0x0e zero after constructor, Read, Clear and LoadRule

    SVRule() {
        m_phase = (BYTE)RandomRange(256);
        m_unused0d = 0;
        m_registers[0] = 0;
        m_registers[1] = 0;
    }  // inline (the eh vector constructor 0x00407130 of DendriteRules)
    ~SVRule() {}                                     // inline (the shared empty function 0x00407210)
    void Read(CGenome* genome);                      // 0x00406da0
    void Clear();                                    // 0x00406de0
    // the rule's opcodes over the 41 operand registers, register 24 its phase (Lobe::UpdateDendrites inlines it at every
    // rule; 0x28 draws a new phase)
    inline BYTE Run(BYTE* registers);
};

// Runs the rule's program and returns the value left in the accumulator. An opcode below 0x1e loads that register into
// the accumulator; the others do arithmetic on it, all clamped to 0 .. 255. A zero code ends the program.
// FIXED (was ORIGINAL BUG): limit execution to the 12 bytes of m_codes (and bounds-check register indices < 41) so
// an opcode at the end of m_codes never reads m_unused0d as an operand or 13th opcode, and never indexes past the
// caller's 41-byte register array.
inline BYTE SVRule::Run(BYTE* registers)
{
    registers[24] = m_phase;
    BYTE acc = 0;
    const BYTE* code = m_codes;
    const BYTE* const end = m_codes + sizeof(m_codes);
    UINT value;
    while (code < end) {
        BYTE op = *code++;
        if (op == 0) {
            break;
        }
        if (op < 0x1e) {
            acc = registers[op];
        } else {
            switch (op) {
            case 0x1e:  // stop with 0 when zero
                if (acc == 0) {
                    return 0;
                }
                break;
            case 0x1f: {  // add
                BYTE reg = code < end ? *code++ : 0;
                value = (reg < 41 ? registers[reg] : 0) + acc;
                acc = (BYTE)(value > 0xff ? 0xff : value);
                break;
            }
            case 0x20: {  // subtract
                BYTE reg = code < end ? *code++ : 0;
                value = acc - (reg < 41 ? registers[reg] : 0);
                acc = (BYTE)((int)value < 0 ? 0 : value);
                break;
            }
            case 0x21: {  // times / 256
                BYTE reg = code < end ? *code++ : 0;
                acc = (BYTE)(((reg < 41 ? registers[reg] : 0) * acc) >> 8);
                break;
            }
            case 0x22:  // increment
                if (acc != 0xff) {
                    acc++;
                }
                break;
            case 0x23:  // decrement
                if (acc != 0) {
                    acc--;
                }
                break;
            case 0x24:  // stop with 0 when not zero
                if (acc != 0) {
                    return 0;
                }
                break;
            case 0x25: {  // multiply
                BYTE reg = code < end ? *code++ : 0;
                value = (reg < 41 ? registers[reg] : 0) * acc;
                acc = (BYTE)(value > 0xff ? 0xff : value);
                break;
            }
            case 0x26: {  // average
                BYTE reg = code < end ? *code++ : 0;
                acc = (BYTE)(((reg < 41 ? registers[reg] : 0) + acc) >> 1);
                break;
            }
            case 0x27: {  // move towards a by b / 256
                // LOGIC NOTE: when a is below acc the difference wraps round as unsigned, but the low byte of the
                // shifted product still comes out as the right (negative) step, so this moves down correctly.
                BYTE r0 = code < end ? *code++ : 0;
                BYTE r1 = code < end ? *code++ : 0;
                BYTE a = r0 < 41 ? registers[r0] : 0;
                BYTE b = r1 < 41 ? registers[r1] : 0;
                acc = (BYTE)(acc + (BYTE)(((UINT)(a - acc) * b) >> 8));
                break;
            }
            case 0x28: {  // a random phase between a and b, added
                BYTE r0 = code < end ? *code++ : 0;
                BYTE r1 = code < end ? *code++ : 0;
                int a = r0 < 41 ? registers[r0] : 0;
                int b = r1 < 41 ? registers[r1] : 0;
                if (b < a) {
                    int tmp = a;
                    a = b;
                    b = tmp;
                }
                m_phase = (BYTE)(RandomRange(b - a + 1) + a);
                registers[24] = m_phase;
                value = acc + registers[24];
                acc = (BYTE)(value > 0xff ? 0xff : value);
                break;
            }
            }
        }
    }
    return acc;
}

// The cell part of a lobe gene: how every cell of the lobe turns its inputs into an output. 0x18 bytes at Lobe +0x10.
struct CellRules {
    BYTE m_threshold;        // +0x00 genome 0 .. 255; a cell fires when its output is above this
    BYTE m_leakage;          // +0x01 how fast the output relaxes back to m_restState
    BYTE m_restState;        // +0x02
    BYTE m_inputGain;        // +0x03 scales the summed dendrite input (/ 256)
    SVRule m_rule;           // +0x04 the state rule
    BYTE m_flags;            // +0x14 read after the rule (the rule's spill byte); bit 0 = winner takes all
    BYTE m_pad15[3];

    void Read(CGenome* genome);                      // 0x00406e00
    void Clear();                                    // 0x00406e70
};

// One dendrite type of a lobe gene: where the dendrites come from, how many there are, and the rules by which they
// learn, weaken, die and move. 0x74 bytes, two at Lobe +0x28.
struct DendriteRules {
    int m_sourceLobe;          // +0x00 genome 0 .. 255 (the lobe count's modulus after the brain is read)
    BYTE m_minCount;           // +0x04
    BYTE m_maxCount;           // +0x05 at least m_minCount
    BYTE m_spread;             // +0x06 0 .. 3 how the count is drawn from the range (see Lobe::Build)
    BYTE m_fanout;             // +0x07 0 .. 8 how far from the matching source cell extra dendrites may land
    BYTE m_minLTW;             // +0x08
    BYTE m_maxLTW;             // +0x09 at least m_minLTW
    BYTE m_minStrength;        // +0x0a
    BYTE m_maxStrength;        // +0x0b at least m_minStrength
    BYTE m_migration;          // +0x0c 0 .. 2: 0 none, 1 replace dead dendrites, 2 rewire a whole cell
    BYTE m_relaxSusceptibility;  // +0x0d half-life of the susceptibility
    BYTE m_relaxSTW;           // +0x0e how fast the STW returns to the LTW
    BYTE m_LTWGainRate;        // +0x0f the LTW steps once every this many ticks (0 never)
    BYTE m_strengthGain;       // +0x10 the strength gain rule runs every this many ticks (0 never)
    SVRule m_strengthGainRule;   // +0x11
    BYTE m_strengthLoss;       // +0x21 read after the rule (its spill byte); rule 0 runs every this many ticks
    SVRule m_rules[5];         // +0x22 strength loss, susceptibility, relax, back and forward propagation
    BYTE m_pad72[2];           // +0x72 (the last rule's spill byte, then padding)

    void Read(CGenome* genome);                      // 0x00406e90
    void Clear();                                    // 0x00406fe0
};

// A neuron (cell) of a lobe. Its dendrites live in the lobe's single dendrite array; the cell points at its first one
// of each type. 0x14 bytes.
struct Dendrite;
struct Neuron {
    BYTE m_x;                  // +0x00 its place in the lobe
    BYTE m_y;                  // +0x01
    BYTE m_state;              // +0x02 how far the output is above the threshold; non-zero means the cell is firing
    BYTE m_output;             // +0x03
    Dendrite* m_dendrites[2];  // +0x04 the first dendrite of each type
    BYTE m_dendriteCounts[2];  // +0x0c
    BYTE m_value0e;            // +0x0e non-zero keeps the cell out of a winner-takes-all contest (Creature sets it on lobe 6, the decisions it
                               // may not take now)
    BYTE m_group;              // +0x0f the lobe (WTA group) it belongs to when wired
    BYTE m_value10;            // +0x10 the back-propagated value (SV register 27), cleared each tick
    BYTE m_value11;            // +0x11 the forward-propagated value (SV register 28)

    Neuron();                                        // 0x00407840 all 0 but the place
    // 0x0040be50 a firing cell's first dead (strength 0) dendrite of `type` to a random candidate of its source lobe not
    // wired yet (Init); the lobe's rewires left of that type count down
    void ReplaceDeadDendrite(CBrain* brain, Lobe* lobe, int type);
    // 0x0040bf40 all dendrites of `type` to the first run of shuffled source candidates without two of one group whose
    // wiring no other candidate of the lobe has (DendriteHash); else the old sources back, unweighted
    void Rewire(CBrain* brain, Lobe* lobe, int type);
    void RewireBoth(CBrain* brain, Lobe* lobe);        // 0x0040c1a0 both types at once (DendriteHashBoth)
    UINT DendriteHash(int type);                      // 0x0040c5e0 sum << 16 | product & 0xffff of the source pointers
    UINT DendriteHashBoth();                          // 0x0040c620 the same over both types
    // 0x0040c680 each dendrite's strength, LTW and STW (both types) and both dendrite counts scaled by (255 - amount) / 255;
    // state and output 0
    void Weaken(char amount);
};

// A dendrite: one weighted connection from a source cell into a cell. 0x0c bytes.
struct Dendrite {
    Neuron* m_source;          // +0x00 the neuron it reads
    BYTE m_x;                  // +0x04 the source's place (set only by Lobe::Wire; Set zeroes it, Init leaves it)
    BYTE m_y;                  // +0x05
    BYTE m_value6;             // +0x06 the susceptibility (how ready it is to be reinforced; SV register 18)
    BYTE m_STW;                // +0x07 the short-term weight
    BYTE m_LTW;                // +0x08 the long-term weight
    BYTE m_strength;           // +0x09 0 means the dendrite is dead (a candidate for migration)
    BYTE m_pad0a[2];

    Dendrite() {}                                    // 0x00407870 (empty, out of line for the vector new)
    // 0x00407880 from neuron `source`, the weights random in the lobe's dendrite type's LTW range and the strength in its
    // strength range (the source lobe is unused)
    void Init(Neuron* source, Lobe* sourceLobe, Lobe* lobe, int type);
    void Set(Neuron* source, BYTE strength, BYTE STW, BYTE LTW);  // 0x00407920 (m_value6 and the place 0)
};

// A lobe: a grid of cells with one cell rule and two dendrite types, built from one lobe gene. Lobes have no names in
// the code; by index the built-in layout is 0 the perception lobe that mirrors the senses, 6 decisions and 8 concepts
// (see CBrain::WireConcept / WireDecision). 0x140 bytes.
struct Lobe {
    int m_x;                   // +0x00 its place and size in cells (genome 0 .. 63, the size fitted by FitGrid)
    int m_y;                   // +0x04
    int m_width;               // +0x08
    int m_height;              // +0x0c
    CellRules m_cellRules;     // +0x10
    DendriteRules m_dendriteRules[2];  // +0x28
    Neuron* m_cells;           // +0x110 m_cellCount neurons
    Dendrite* m_dendrites;     // +0x114 m_dendriteCount dendrites
    int m_cellCount;           // +0x118 m_width * m_height
    int m_dendriteCount;       // +0x11c
    Neuron** m_cellOrder;      // +0x120 room for m_cellCount cells: the rewiring candidates (shuffled by Rewire)
    int m_orderCount;          // +0x124 the cells in m_cellOrder
    int m_perception;          // +0x128 genome 0 .. 2: non-zero copies the lobe into lobe 0; 2 also groups the copies
    int m_value12c;            // +0x12c 99999 at first; the last cell rewired by migration 2, type 0 (99999 none)
    int m_value130;            // +0x130 99999 at first; the same for type 1
    BYTE m_value134;           // +0x134 the share of cells firing (/ 256); emitter locus 0
    BYTE m_value135;           // +0x135 .. +0x137 rewires left: type 0, type 1 (Rewire, ReplaceDeadDendrite), both (RewireBoth)
    BYTE m_value136;           //   (+0x135 / +0x136 are emitter loci 1 / 2)
    BYTE m_value137;           // +0x137 .. +0x13c receptor loci 13 .. 18, seen by the SV rules as registers 5 .. 8, 25, 26
    BYTE m_value138;           //   (+0x137 is also RewireBoth's counter: see the LOGIC NOTE there)
    BYTE m_value139;
    BYTE m_value13a;
    BYTE m_value13b;
    BYTE m_value13c;           // +0x13c
    BYTE m_pad13d[3];

    Lobe();                                          // 0x00407050 no cells or dendrites, the counters 99999 / 0
    ~Lobe();                                         // 0x00407220 the cells, dendrites and order deleted
    // 0x004072a0 grows width (and height, 3 when it is 0) until width * height covers `cells`; above 1024 cells 32 x 32
    static void __cdecl FitGrid(int* width, int* height, int cells);
    void Read(CGenome* genome, int index);           // 0x004072f0 the lobe gene (lobe `index` fits its default cells)
    void Default(int index);                         // 0x004073e0 the built-in lobe `index` (0 .. 7)
    // 0x004074f0 the cells (placed row by row) and each cell's dendrite counts, random in each type's count range as its
    // m_spread distributes them (both types optional: a random extra dendrite of one type), then one dendrite array
    void Build();
    // 0x004094d0 each cell's dendrites of `type`: the first to the source cell at the same relative place, the others at
    // random within m_fanout of it, retried (twice the count) while their source cell or its group is wired already
    void Wire(int type, Lobe* source);
    // 0x0040a160 one tick of a lobe without dendrites: each cell's output from the cell rule (a small interpreter over 41
    // operand registers, 9 the last output), its state the output above the threshold (firing cells listed in
    // m_cellOrder), the output relaxed to the rest state (RelaxTowards); m_value134 the firing share (/ 256); with flag bit 0
    // the strongest firing cell (not marked +0x0e) keeps its state alone
    void UpdateCells(UINT tick);
    // 0x0040a5a0 one tick of a lobe with dendrites: per cell the type inputs (registers 12 + t / 14 + t), the cell rule as
    // UpdateCells, then per dendrite the susceptibility (rule 1), reinforcement (rule 2), STW relaxed to LTW, LTW drift,
    // strength gain / loss rules (loss to 0 kills it) and back / forward propagation (rules 3 / 4); then as UpdateCells
    // and the migration: rewires left (+0x135 / +0x136), ReplaceDeadDendrite (migration 1), Rewire / RewireBoth of the
    // cell found (migration 2, its index in m_value12c / 130, 99999 when none)
    void UpdateDendrites(CBrain* brain, UINT tick);
};

// The brain organ: owns the lobes, builds them from the genome, runs them once per tick and exposes their numbers to
// the biochemistry (receptors and emitters) and to the macro language.
class CBrain : public COrgan {  // vtables 0x00463828 and 0x00463820 (ChemicallyActive, at +0x04), size 0x32fc
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00406cf0
    static const CRuntimeClass classCBrain;           // 0x004708e8 (schema 0x80000002; its _GetBaseClass is
                                                      // 0x0044b0d0, RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00406d50

    Lobe m_lobes[16];          // +0x1eb4
    int m_updateOrder[16];     // +0x32b4 lobe indices: the lobes without dendrites, 0, then the others (with 16 lobes Init
                               // writes a 17th entry over m_lobeCount, sic; but see the note in CBrain::Init: the three
                               // passes appear to place each lobe exactly once, so at most 16 entries)
    int m_lobeCount;           // +0x32f4
    int m_value32f8;           // +0x32f8 passed to every lobe update as the tick (Creature counts it up)
    static BYTE s_invalidLocus;  // 0x004754b8 what GetLocusAddress returns for a locus that does not exist

    CBrain();                                         // 0x00407950 COrgan(), the lobes, no lobes used, g_brain = this
    virtual ~CBrain();                                // vtable +0x04 (scalar deleting 0x004079d0), body 0x004079f0
    // vtable +0x08, 0x00407a60 COrgan::Serialize (loading: at schema 2 only), the lobes (place, size, perception, the bytes
    // +0x134 / +0x137 .. +0x13c, the rules without their rules' phase bytes, the counts; loading allocates the cells and
    // dendrites), then every lobe's cells (their dendrites and sources as indices; loading allocates m_cellOrder), the
    // update order and m_value32f8
    virtual void Serialize(CArchive& ar);
    // vtable +0x14, 0x00409ff0 COrgan::Update (when it fails the biochemistry's locus (0, 1, 3, 0) is set to 1), else
    // each lobe in m_updateOrder (lobe 0 first takes the highest state of each perceptible lobe's cell it mirrors as its
    // output): UpdateCells without dendrites, else UpdateDendrites; alive while it had energy and the long-term life
    // force is above 0.5
    virtual BOOL Update();
    // vtable +0x20, 0x004093d0 the energy cost: g_organBaseEnergyCost + 2 per lobe, added to the biochemistry's as
    // COrgan's
    virtual void CalculateEnergyCost();
    virtual void Classify();                          // vtable +0x24, 0x00409410 m_type = 1
    // vtable +0x2c, 0x00409420 the repair rate is twice the damage rate (0xff from 0x80 on), then COrgan::Repair
    virtual BOOL Repair(BOOL hadEnergy);
    // ChemicallyActive vtable +0x00, 0x00408d30 the tissue picks the lobe (modulo the count; none: s_invalidLocus); type 0
    // (receptors): loci 0 .. 18 the lobe's parameters, 19 + i cell i's output; else (emitters) 0 .. 2 the bytes +0x134 ..
    // +0x136, 3 + i cell i's state (both one past the last cell, sic); otherwise an unused error text and s_invalidLocus
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus);
    // 0x00409010 at stage 0 only: the organ gene (COrgan::Init), the lobe genes (those whose PrevByte is 0 first), the
    // built-in lobes when too few (the long-term life force 0), the source lobes modulo the count, lobe 0 fitted to the
    // perceptible lobes' cells, every lobe built, the update order, lobe 0's cells grouped, Wire, the energy cost, Classify
    void Init(CGenome* genome);
    void Wire();                                      // 0x00409460 each lobe's two dendrite types to their source lobes
    void AddToOutput(int lobe, int cell, BYTE value); // 0x00409850 the cell's output plus value, at most 255
    void SetOutput(int lobe, int cell, int value);    // 0x004098a0 the cell's output, clamped to 0 .. 255
    void SetState(int lobe, int cell, BYTE value);    // 0x004098e0 the cell's state and output
    // 0x00409920 the first cell at world place (x, y) (a lobe's place plus the cell's): below 256 SetOutput, else
    // Weaken(value - 255, at most 255)
    void SetCellAt(int x, int y, int value);
    // 0x0040c800 lobe 8's (concept) first cell with `count` type-0 dendrites, the weakest first, wired (Dendrite::Set,
    // all three weights `weight`) to lobe 0's cells `cells`; its index, -1 (also below 8 lobes)
    int WireConcept(int* cells, UINT count, BYTE weight);
    // 0x0040c950 lobe 6's (decision) cell `decision`: its weakest dendrite of `type` (the first such) wired to lobe 8's cell
    // `concept`; false when it has none
    bool WireDecision(int concept, int decision, int type, BYTE weight);
    // text dumps (three characters per cell or dendrite: x, y and a value, each + '0'):
    // 0x00409a20 the firing cells (state / 4), each optionally with its firing sources of type 0 / 1; stops 6 short of
    // size; returns the length
    int DumpFiring(char* out, int size, BOOL withType0, BOOL withType1);
    // 0x00409b40 the count of the cell's firing sources of `type` (at most 8, + '0') and each (state / 4); stops 4 short
    int DumpSources(char* out, int size, Lobe* lobe, Neuron* cell, int type);
    int DumpDendrites(char* out, int lobe, int cell, int type);  // 0x00409c50 "count|source lobe|" and each (strength / 4)
    // 0x00409d10 per cell with a value (mode 0 state, 1 output, 2 highest susceptibility, 3 mean STW, 4 mean strength of
    // its dendrites of `type`; / 16), zero-terminated; returns the length with the zero (Ghidra: MacroTargetBody::Format:
    // the macro target's m_body is the creature's brain)
    int DumpCells(char* out, int mode, int type);
    // 0x00409f50 "state|output|count|" and the sums of the dendrites' susceptibility, STW, LTW, strength ("%d|" each)
    void DescribeCell(int lobe, int cell, int type, char* out);
    void AddDefaultLobes();                           // 0x00409390 the built-in lobes up to 8 (Lobe::Default)
    BOOL HasTooFewLobes();                            // 0x00409a10 fewer than 8 lobes
};
CArchive& __stdcall operator>>(CArchive& ar, CBrain*& pOb);  // 0x00406d80 ReadObject(RUNTIME_CLASS(CBrain))
extern CBrain* g_brain;                    // 0x004754c8 the brain constructed last
extern const int g_organBaseEnergyCost;    // 0x0046552c (2, organ.cpp's constant data)
VALIDATE_SIZE(SVRule, 0x10);
VALIDATE_SIZE(CellRules, 0x18);
VALIDATE_SIZE(DendriteRules, 0x74);
VALIDATE_OFFSET(DendriteRules, m_strengthLoss, 0x21);
VALIDATE_SIZE(Neuron, 0x14);
VALIDATE_SIZE(Dendrite, 0x0c);
VALIDATE_SIZE(Lobe, 0x140);
VALIDATE_OFFSET(Lobe, m_cells, 0x110);
VALIDATE_OFFSET(Lobe, m_perception, 0x128);
VALIDATE_OFFSET(CBrain, m_lobes, 0x1eb4);
VALIDATE_OFFSET(CBrain, m_lobeCount, 0x32f4);
VALIDATE_SIZE(CBrain, 0x32fc);
