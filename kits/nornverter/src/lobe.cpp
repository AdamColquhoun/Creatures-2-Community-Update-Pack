// NornVerter.exe's copy of the Creatures2.exe brain lobe: a group of neurons with their dendrites. Declaration: src/brain.h. NornVerter.exe links only the lobe's
// constructor and destructor (the brain's vector of lobes); the genome readers, wiring and updates of Creatures2.exe are
// not in it. Its lobe has no rule phase bytes, so nothing random happens on construction.
#include <windows.h>
#include "brain.h"

// RE_CLASS(Lobe)
// RE_HOOK(Lobe, 0x00402760)
// RE_HOOK(~Lobe, 0x004027e0)

// Starts a lobe with no cells or dendrites and every parameter 0; CBrain::Serialize fills it in.
// 0x00402760
Lobe::Lobe()
{
    m_cells = NULL;
    m_dendrites = NULL;
    m_cellOrder = NULL;
    m_orderCount = 0;
    m_cellCount = 0;
    m_dendriteCount = 0;
    m_value130 = NO_CELL;
    m_value12c = NO_CELL;
    m_perception = 0;
    m_value134 = 0;
    m_value135 = 0;
    m_value136 = 0;
    m_value137 = 0;
    m_value138 = 0;
    m_value139 = 0;
    m_value13a = 0;
    m_value13b = 0;
    m_value13c = 0;
}

// Frees the cell, dendrite and update-order arrays.
// 0x004027e0
Lobe::~Lobe()
{
    // RECONSTRUCTION NOTE: MSVC 5 calls operator delete for these POD arrays without a null check; a clang delete-expression skips NULL,
    // which changes the import call sequence (as Creatures2's ~Lobe, seen on XP: m_dendrites NULL)
    operator delete(m_cells);
    operator delete(m_dendrites);
    operator delete(m_cellOrder);
}
