// Creatures2.exe: the cell part of a brain lobe gene (CellRules).
//
// Every cell of a lobe follows the same rules: a firing threshold, a leakage (how fast its output falls back to rest),
// a rest state, an input gain and one SV rule that computes the output. This file reads them from the genome or
// clears them for a built-in lobe. Declaration: src/brain.h; used by Lobe::Read and Lobe::Default (src/lobe.cpp).
#include <windows.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(CellRules)
// RE_HOOK(Read, 0x00406e00)
// RE_HOOK(Clear, 0x00406e70)

// Reads the cell rules from the lobe gene, in the gene's byte order.
// 0x00406e00
void CellRules::Read(CGenome* genome)
{
    m_threshold = (BYTE)genome->ReadRange(0, 255);
    m_leakage = (BYTE)genome->ReadRange(0, 255);
    m_restState = (BYTE)genome->ReadRange(0, 255);
    m_inputGain = (BYTE)genome->ReadRange(0, 255);
    m_rule.Read(genome);  // its stray write zeroes m_flags, which is read next
    m_flags = (BYTE)genome->ReadRange(0, 255);
}

// Sets every rule to 0, for a built-in lobe that has no gene.
// 0x00406e70
void CellRules::Clear()
{
    m_threshold = 0;
    m_leakage = 0;
    m_restState = 0;
    m_inputGain = 0;
    m_rule.Clear();
    m_flags = 0;
}
