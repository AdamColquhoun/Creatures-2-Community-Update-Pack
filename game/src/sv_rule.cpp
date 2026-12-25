// Creatures2.exe: a state-variable rule (SVRule) of a brain lobe gene.
//
// An SV rule is a 12-code program, read from the genome, that the brain runs for each cell or dendrite every tick to
// work out a new value (a cell's output, a dendrite's susceptibility, and so on). This file only loads and clears the
// codes; SVRule::Run, the interpreter, is inline in src/brain.h. Used by src/cell_rules.cpp and dendrite_rules.cpp.
//
// Technical notes: in the original these members are part of the brain's source (0x00406da0 .. 0x00406fe0); here
// there is one file per RE_CLASS.
#include <windows.h>
#include <string.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(SVRule)
// RE_HOOK(Read, 0x00406da0)
// RE_HOOK(Clear, 0x00406de0)

// Reads the rule's 12 codes from the genome (each folded into 0 .. 0x28) and zeroes the trailing bytes.
// FIXED (was ORIGINAL BUG): zero m_unused0d and m_registers[0..1] instead of writing out of bounds to m_registers[2]
// (which previously clobbered the next rule's random m_phase byte in DendriteRules).
// 0x00406da0
void SVRule::Read(CGenome* genome)
{
    for (int i = 0; i < 12; i++) {
        m_codes[i] = (BYTE)genome->ReadRange(0, 0x28);
    }
    m_unused0d = 0;
    m_registers[0] = 0;
    m_registers[1] = 0;
}

// Empties the rule (every code 0, so Run returns 0 at once) and zeroes the trailing bytes.
// FIXED (was ORIGINAL QUIRK): zero m_unused0d and m_registers[0..1] instead of writing out of bounds to m_registers[2].
// 0x00406de0
void SVRule::Clear()
{
    memset(m_codes, 0, sizeof(m_codes));
    m_unused0d = 0;
    m_registers[0] = 0;
    m_registers[1] = 0;
}
