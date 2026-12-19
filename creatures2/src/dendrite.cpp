// Creatures2.exe: a dendrite of a brain neuron.
//
// A dendrite is one weighted link from a source cell into a cell. It has a short-term weight (STW) that reacts
// quickly to reinforcement, a long-term weight (LTW) that the STW relaxes back to, and a strength; a dendrite whose
// strength reaches 0 is dead and may be moved to a new source. Declaration: src/brain.h; wired by src/lobe.cpp,
// neuron.cpp and brain.cpp.
//
// Technical notes: the empty constructor 0x00407870 is the header's inline one.
#include <windows.h>
#include "brain.h"

// RE_CLASS(Dendrite)
// RE_HOOK(Init, 0x00407880)
// RE_HOOK(Set, 0x00407920)

// Connects the dendrite to `source` with starting weights and strength drawn at random from the ranges in the lobe's
// gene for this dendrite type. STW and LTW start equal and the susceptibility starts at 0.
// LOGIC NOTE: the place (m_x, m_y) is not updated, so after migration it still names the old source cell.
// 0x00407880
void Dendrite::Init(Neuron* source, Lobe* sourceLobe, Lobe* lobe, int type)
{
    m_source = source;
    DendriteRules& rules = lobe->m_dendriteRules[type];
    BYTE weight = (BYTE)(RandomRange(rules.m_maxLTW - rules.m_minLTW + 1) + rules.m_minLTW);
    m_LTW = weight;
    m_STW = weight;
    BYTE strength = (BYTE)(RandomRange(rules.m_maxStrength - rules.m_minStrength + 1) + rules.m_minStrength);
    m_value6 = 0;
    m_strength = strength;
}

// Connects the dendrite to `source` with the given strength and weights. Used when an instinct wires a concept or a
// decision (CBrain::WireConcept / WireDecision). The recorded place is set to (0, 0), not the source's real place.
// 0x00407920
void Dendrite::Set(Neuron* source, BYTE strength, BYTE STW, BYTE LTW)
{
    m_strength = strength;
    m_STW = STW;
    m_LTW = LTW;
    m_value6 = 0;
    m_x = 0;
    m_y = 0;
    m_source = source;
}
