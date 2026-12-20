// NornVerter.exe's copy of the Creatures2.exe brain of a creature: an organ holding up to 16 lobes of neurons, each lobe with two dendrite types that
// wire it to source lobes. NornVerter only builds, saves, loads and frees brains (and exposes their loci): the genome
// readers, wiring and the per-tick update of Creatures2.exe are not linked. Members: CBrain in src/brain.cpp, Lobe in
// src/lobe.cpp, Neuron in src/neuron.cpp, Dendrite in src/dendrite.cpp; the DECLARE_SERIAL members are written out.
//
// Layouts (from the NornVerter constructors, destructors, Serialize 0x00402960 and GetLocusAddress
// 0x00403c60): OLDER than Creatures2.exe's. A state-variable rule has no phase byte (0x0f bytes, C2 0x10), so CellRules
// is 0x14 (C2 0x18), DendriteRules 0x6c (C2 0x74) and Lobe 0x12c (C2 0x140): every Lobe field from m_cells on is at its
// Creatures2 offset - 0x14, and CBrain is 0x31bc (C2 0x32fc). Field names are Creatures2's (m_valueNNN names keep the
// Creatures2 offset); the comments give the NornVerter offsets.
#pragma once
#include "organ.h"

class CBrain;

// a state-variable rule as the genome gives it: 0x0f bytes, all saved (Creatures2.exe has a random phase byte in
// front; there the first 12 bytes are opcodes / operands, then an unused byte and two scratch registers)
struct SVRule {
    enum { LENGTH = 15 };
    BYTE m_codes[LENGTH];      // +0x00
};

// a lobe gene's cell part: 0x14 bytes at Lobe +0x10
struct CellRules {
    BYTE m_threshold;          // +0x00 receptor locus 0
    BYTE m_leakage;            // +0x01 receptor locus 1
    BYTE m_restState;          // +0x02 receptor locus 2
    BYTE m_inputGain;          // +0x03
    SVRule m_rule;             // +0x04 the state rule
    BYTE m_flags;              // +0x13
};

// a lobe gene's dendrite type: 0x6c bytes, two at Lobe +0x24
struct DendriteRules {
    enum { RULES = 5 };
    int m_sourceLobe;          // +0x00 index into the brain's lobes
    BYTE m_minCount;           // +0x04
    BYTE m_maxCount;           // +0x05
    BYTE m_spread;             // +0x06
    BYTE m_fanout;             // +0x07
    BYTE m_minLTW;             // +0x08
    BYTE m_maxLTW;             // +0x09
    BYTE m_minStrength;        // +0x0a
    BYTE m_maxStrength;        // +0x0b
    BYTE m_migration;          // +0x0c
    BYTE m_relaxSusceptibility;  // +0x0d receptor locus 3 / 8
    BYTE m_relaxSTW;           // +0x0e receptor locus 4 / 9
    BYTE m_LTWGainRate;        // +0x0f receptor locus 5 / 10
    BYTE m_strengthGain;       // +0x10 receptor locus 6 / 11
    SVRule m_strengthGainRule;   // +0x11
    BYTE m_strengthLoss;       // +0x20 receptor locus 7 / 12
    SVRule m_rules[RULES];     // +0x21 strength loss, susceptibility, relax, back and forward propagation
};

// a neuron: 0x14 bytes (as in Creatures2.exe)
struct Dendrite;
struct Neuron {
    BYTE m_x;                  // +0x00 its place in the lobe
    BYTE m_y;                  // +0x01
    BYTE m_state;              // +0x02 emitter locus 3 + i
    BYTE m_output;             // +0x03 receptor locus 19 + i
    Dendrite* m_dendrites[2];  // +0x04 the first dendrite of each type (in the lobe's m_dendrites)
    BYTE m_dendriteCounts[2];  // +0x0c
    BYTE m_value0e;            // +0x0e
    BYTE m_group;              // +0x0f
    BYTE m_value10;            // +0x10
    BYTE m_value11;            // +0x11

    Neuron();                                        // 0x00402810 all 0 but the place
};

// a dendrite: 0x0c bytes (as in Creatures2.exe)
struct Dendrite {
    Neuron* m_source;          // +0x00 the neuron it reads (a cell of the type's source lobe)
    BYTE m_x;                  // +0x04 the source's place
    BYTE m_y;                  // +0x05
    BYTE m_value6;             // +0x06
    BYTE m_STW;                // +0x07 the short-term weight
    BYTE m_LTW;                // +0x08 the long-term weight
    BYTE m_strength;           // +0x09
    BYTE m_pad0a[2];

    Dendrite();                                      // 0x00402840 (empty, out of line for the vector new)
};

// a lobe: 0x12c bytes
struct Lobe {
    int m_x;                   // +0x00 its place and size in cells
    int m_y;                   // +0x04
    int m_width;               // +0x08
    int m_height;              // +0x0c
    CellRules m_cellRules;     // +0x10
    DendriteRules m_dendriteRules[2];  // +0x24
    Neuron* m_cells;           // +0xfc  m_cellCount neurons (C2 +0x110)
    Dendrite* m_dendrites;     // +0x100 m_dendriteCount dendrites
    int m_cellCount;           // +0x104
    int m_dendriteCount;       // +0x108
    Neuron** m_cellOrder;      // +0x10c room for m_cellCount cells
    int m_orderCount;          // +0x110
    int m_perception;          // +0x114
    int m_value12c;            // +0x118 NO_CELL at first
    int m_value130;            // +0x11c NO_CELL at first
    BYTE m_value134;           // +0x120 emitter loci 0 .. 2: +0x120 .. +0x122
    BYTE m_value135;           // +0x121
    BYTE m_value136;           // +0x122
    BYTE m_value137;           // +0x123 receptor loci 13 .. 18: +0x123 .. +0x128
    BYTE m_value138;
    BYTE m_value139;
    BYTE m_value13a;
    BYTE m_value13b;
    BYTE m_value13c;           // +0x128
    BYTE m_pad129[3];

    enum { NO_CELL = 99999 };  // m_value12c / m_value130 when no cell is meant
    Lobe();                                          // 0x00402760 no cells or dendrites, the counters NO_CELL / 0
    ~Lobe();                                         // 0x004027e0 the cells, dendrites and order deleted
};

class CBrain : public COrgan {  // vtables 0x00416534 and 0x00416530 (ChemicallyActive, at +0x04), size 0x31bc
public:
    enum { MAX_LOBES = 16 };
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004026b0
    static const CRuntimeClass classCBrain;           // 0x0041a310 (schema 0x80000002; its _GetBaseClass returns
                                                      // RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00402710

    Lobe m_lobes[MAX_LOBES];   // +0x1eb4
    int m_updateOrder[MAX_LOBES];  // +0x3174 (C2 +0x32b4)
    int m_lobeCount;           // +0x31b4 (C2 +0x32f4)
    int m_value32f8;           // +0x31b8
    static BYTE s_invalidLocus;  // 0x0041af78 what GetLocusAddress returns for a locus that does not exist

    CBrain();                                         // 0x00402850 COrgan(), the lobes, no lobes used, g_brain = this
    virtual ~CBrain();                                // vtable +0x04 (scalar deleting 0x004028d0), body 0x004028f0
    // vtable +0x08, 0x00402960 COrgan::Serialize (loading: at schema 2 only), the lobes (place, size, perception, the
    // bytes m_value134 / m_value137 .. 13c, the rules, the counts; loading allocates the cells and dendrites), then every
    // lobe's cells (their dendrites and sources as indices; loading allocates m_cellOrder), the update order and
    // m_value32f8
    virtual void Serialize(CArchive& ar);
    // vtable +0x18 (NornVerter's COrgan vtable), 0x00403e20 the energy cost: g_organBaseEnergyCost + 2 per lobe, added to
    // the biochemistry's as COrgan's
    virtual void CalculateEnergyCost();
    virtual void Classify();                          // vtable +0x1c, 0x00403e60 m_type = 1
    // ChemicallyActive vtable +0x00, 0x00403c60 the tissue picks the lobe (modulo the count, which must not be 0); type 0
    // (receptors): loci 0 .. 18 the lobe's parameters, 19 + i cell i's output; else (emitters) 0 .. 2 the bytes
    // m_value134 .. 136, 3 + i cell i's state (both one past the last cell, sic); otherwise s_invalidLocus
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus);
};
CArchive& __stdcall operator>>(CArchive& ar, CBrain*& pOb);  // 0x00402740 ReadObject(RUNTIME_CLASS(CBrain))
extern CBrain* g_brain;                    // 0x0041af88 the brain constructed last
extern const int g_organBaseEnergyCost;    // 0x00416c0c (2, organ.cpp's constant data)
VALIDATE_SIZE(SVRule, 0x0f);
VALIDATE_SIZE(CellRules, 0x14);
VALIDATE_OFFSET(CellRules, m_rule, 0x04);
VALIDATE_OFFSET(CellRules, m_flags, 0x13);
VALIDATE_SIZE(DendriteRules, 0x6c);
VALIDATE_OFFSET(DendriteRules, m_strengthGain, 0x10);
VALIDATE_OFFSET(DendriteRules, m_strengthGainRule, 0x11);
VALIDATE_OFFSET(DendriteRules, m_strengthLoss, 0x20);
VALIDATE_OFFSET(DendriteRules, m_rules, 0x21);
VALIDATE_SIZE(Neuron, 0x14);
VALIDATE_OFFSET(Neuron, m_dendrites, 0x04);
VALIDATE_OFFSET(Neuron, m_dendriteCounts, 0x0c);
VALIDATE_SIZE(Dendrite, 0x0c);
VALIDATE_SIZE(Lobe, 0x12c);
VALIDATE_OFFSET(Lobe, m_cellRules, 0x10);
VALIDATE_OFFSET(Lobe, m_dendriteRules, 0x24);
VALIDATE_OFFSET(Lobe, m_cells, 0xfc);
VALIDATE_OFFSET(Lobe, m_cellCount, 0x104);
VALIDATE_OFFSET(Lobe, m_cellOrder, 0x10c);
VALIDATE_OFFSET(Lobe, m_perception, 0x114);
VALIDATE_OFFSET(Lobe, m_value12c, 0x118);
VALIDATE_OFFSET(Lobe, m_value134, 0x120);
VALIDATE_OFFSET(Lobe, m_value13c, 0x128);
VALIDATE_OFFSET(CBrain, m_lobes, 0x1eb4);
VALIDATE_OFFSET(CBrain, m_updateOrder, 0x3174);
VALIDATE_OFFSET(CBrain, m_lobeCount, 0x31b4);
VALIDATE_OFFSET(CBrain, m_value32f8, 0x31b8);
VALIDATE_SIZE(CBrain, 0x31bc);
