// Creatures2.exe: the dendrite part of a brain lobe gene (DendriteRules).
//
// Each lobe has two dendrite types. For each, the gene says which lobe the dendrites come from, how many each cell gets,
// the starting weights and strength, how they learn (long- and short-term weights), how they gain and lose strength,
// and whether dead ones move elsewhere ("migration"). This file reads them from the genome or clears them for a
// built-in lobe. Declaration: src/brain.h; used by src/lobe.cpp.
#include <windows.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(DendriteRules)
// RE_HOOK(Read, 0x00406e90)
// RE_HOOK(Clear, 0x00406fe0)

// Reads one dendrite type from the lobe gene. Each maximum is read with its minimum as the lower bound, so a range is
// never upside down.
// 0x00406e90
void DendriteRules::Read(CGenome* genome)
{
    m_sourceLobe = genome->ReadRange(0, 255);
    m_minCount = (BYTE)genome->ReadRange(0, 255);
    m_maxCount = (BYTE)genome->ReadRange(m_minCount, 255);
    m_spread = (BYTE)genome->ReadRange(0, 3);
    m_fanout = (BYTE)genome->ReadRange(0, 8);
    m_minLTW = (BYTE)genome->ReadRange(0, 255);
    m_maxLTW = (BYTE)genome->ReadRange(m_minLTW, 255);
    m_minStrength = (BYTE)genome->ReadRange(0, 255);
    m_maxStrength = (BYTE)genome->ReadRange(m_minStrength, 255);
    m_migration = (BYTE)genome->ReadRange(0, 2);
    m_relaxSusceptibility = (BYTE)genome->ReadRange(0, 255);
    m_relaxSTW = (BYTE)genome->ReadRange(0, 255);
    m_LTWGainRate = (BYTE)genome->ReadRange(0, 255);
    m_strengthGain = (BYTE)genome->ReadRange(0, 255);
    m_strengthGainRule.Read(genome);
    m_strengthLoss = (BYTE)genome->ReadRange(0, 255);
    // LOGIC NOTE: each Read below also zeroes the next rule's random phase (see the ORIGINAL BUG in src/sv_rule.cpp).
    m_rules[0].Read(genome);
    m_rules[1].Read(genome);
    m_rules[2].Read(genome);
    m_rules[3].Read(genome);
    m_rules[4].Read(genome);
}

// Sets everything to 0: no dendrites, no learning, no migration. Used for the built-in lobes.
// 0x00406fe0
void DendriteRules::Clear()
{
    m_sourceLobe = 0;
    m_minCount = 0;
    m_maxCount = 0;
    m_spread = 0;
    m_fanout = 0;
    m_minLTW = 0;
    m_maxLTW = 0;
    m_minStrength = 0;
    m_maxStrength = 0;
    m_migration = 0;
    m_relaxSusceptibility = 0;
    m_relaxSTW = 0;
    m_LTWGainRate = 0;
    m_strengthGain = 0;
    m_strengthGainRule.Clear();
    m_strengthLoss = 0;
    m_rules[0].Clear();
    m_rules[1].Clear();
    m_rules[2].Clear();
    m_rules[3].Clear();
    m_rules[4].Clear();
}
