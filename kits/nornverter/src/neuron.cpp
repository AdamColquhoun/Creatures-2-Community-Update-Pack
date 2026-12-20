// NornVerter.exe's copy of the brain Neuron (one cell of a brain lobe) from Creatures 2. Declaration: src/brain.h.
// NornVerter.exe links only its constructor (CBrain::Serialize's vector new of a lobe's cells calls it); the rewiring
// members of Creatures2.exe are not in it.
#include <windows.h>
#include "brain.h"

// RE_CLASS(Neuron)
// RE_HOOK(Neuron, 0x00402810)

// A fresh cell: no dendrites, silent (loading then fills in the saved state).
// 0x00402810
Neuron::Neuron()
{
    m_dendrites[1] = NULL;
    m_dendrites[0] = NULL;
    m_dendriteCounts[1] = 0;
    m_dendriteCounts[0] = 0;
    m_group = 0;
    m_value0e = 0;
    m_value10 = 0;
    m_value11 = 0;
    m_output = 0;
    m_state = 0;
}
