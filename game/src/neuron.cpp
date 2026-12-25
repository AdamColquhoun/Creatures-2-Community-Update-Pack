// Creatures2.exe: a neuron (cell) of a brain lobe.
//
// Besides the constructor, this file holds the cell-level parts of dendrite migration: when dendrites die (their
// strength reaches 0) a cell can move one of them to a new source cell, or rewire all of them at once to a fresh set
// of currently firing source cells. It also has Weaken, which the macro language uses to damage a cell. Declaration:
// src/brain.h; called from Lobe::UpdateDendrites (src/lobe.cpp) and CBrain::SetCellAt (src/brain.cpp).
#include <windows.h>
#include "brain.h"

// RE_CLASS(Neuron)
// RE_HOOK(Neuron, 0x00407840)
// RE_HOOK(Weaken, 0x0040c680)
// RE_HOOK(ReplaceDeadDendrite, 0x0040be50)
// RE_HOOK(Rewire, 0x0040bf40)
// RE_HOOK(RewireBoth, 0x0040c1a0)
// RE_HOOK(DendriteHash, 0x0040c5e0)
// RE_HOOK(DendriteHashBoth, 0x0040c620)

// A fresh cell: no dendrites, silent. Its place is set by Lobe::Build.
// 0x00407840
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

// Damages the cell: every dendrite's strength and weights, and the dendrite counts themselves, are scaled by
// (255 - amount) / 255, and the cell is silenced.
// LOGIC NOTE: scaling the counts permanently drops the dendrites at the end of each type (they stay in the lobe's
// array but are never used again), so weakening a cell also cuts some of its connections.
// 0x0040c680
void Neuron::Weaken(char amount)
{
    UINT factor = (BYTE)(-amount - 1);  // 255 - amount, as a byte

    int i = 0;
    if (m_dendriteCounts[0] != 0 && m_dendrites[0] != NULL) {
        Dendrite* d = m_dendrites[0];
        do {
            d->m_strength = (BYTE)(d->m_strength * factor / 0xff);
            d->m_LTW = (BYTE)(d->m_LTW * factor / 0xff);
            i++;
            d->m_STW = (BYTE)(d->m_STW * factor / 0xff);
            d++;
        } while (i < (int)m_dendriteCounts[0]);
    }

    i = 0;
    if (m_dendriteCounts[1] != 0 && m_dendrites[1] != NULL) {
        Dendrite* d = m_dendrites[1];
        do {
            d->m_strength = (BYTE)(d->m_strength * factor / 0xff);
            d->m_LTW = (BYTE)(d->m_LTW * factor / 0xff);
            i++;
            d->m_STW = (BYTE)(d->m_STW * factor / 0xff);
            d++;
        } while (i < (int)m_dendriteCounts[1]);
    }

    m_output = 0;
    m_state = 0;
    m_dendriteCounts[0] = (BYTE)(m_dendriteCounts[0] * factor / 0xff);
    m_dendriteCounts[1] = (BYTE)(m_dendriteCounts[1] * factor / 0xff);
}

// Migration 1: if this cell is firing, its first dead dendrite of `type` is moved to a random firing cell of the
// source lobe, unless the cell is already wired to that source (then nothing happens this tick).
// 0x0040be50
void Neuron::ReplaceDeadDendrite(CBrain* brain, Lobe* lobe, int type)
{
    if (brain == NULL || lobe == NULL || (type != 0 && type != 1)) {
        return;
    }
    int srcLobe = lobe->m_dendriteRules[type].m_sourceLobe;
    if (srcLobe < 0 || srcLobe >= brain->m_lobeCount) {
        return;
    }
    Lobe* source = &brain->m_lobes[srcLobe];
    if (m_state != 0 && source->m_orderCount > 0 && source->m_cellOrder != NULL && m_dendrites[type] != NULL) {
        Dendrite* dead = m_dendrites[type];
        UINT count = m_dendriteCounts[type];
        int i = 0;
        if (count != 0) {
            do {
                if (dead->m_strength == 0) {
                    break;
                }
                i++;
                dead++;
            } while (i < (int)count);
        }
        if (i < (int)count) {
            // RandomRange(m_orderCount) written out by the original
            g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
            Dendrite* scan = m_dendrites[type];
            int pick = (int)(((UINT)(g_randomSeed >> 17) * (UINT)source->m_orderCount) >> 15);
            if (pick < 0) {
                pick = 0;
            } else if (pick >= source->m_orderCount) {
                pick = source->m_orderCount - 1;
            }
            Neuron* cell = source->m_cellOrder[pick];
            i = 0;
            if (m_dendriteCounts[type] != 0) {
                do {
                    if (scan->m_source == cell) {
                        return;
                    }
                    i++;
                    scan++;
                } while (i < (int)m_dendriteCounts[type]);
            }
            dead->Init(cell, source, lobe, type);
            if ((&lobe->m_value135)[type] != 0) {  // m_value135 for type 0, m_value136 for type 1
                (&lobe->m_value135)[type]--;
            }
        }
    }
}

static const int kMaxDendrites = 256;  // a cell's dendrite count of one type is a BYTE

// the candidates of the source lobe shuffled in place (each swapped with a random one)
static void ShuffleCellOrder(Lobe* source)
{
    if (source == NULL || source->m_cellOrder == NULL || source->m_orderCount <= 1) {
        return;
    }
    for (int i = 0; i < source->m_orderCount; i++) {
        int j = RandomRange(source->m_orderCount);
        Neuron* swap = source->m_cellOrder[i];
        source->m_cellOrder[i] = source->m_cellOrder[j];
        source->m_cellOrder[j] = swap;
    }
}

// two of the `count` cells belong to the same WTA group (group 0: none)
static BOOL GroupsClash(Neuron* const* cells, int count)
{
    for (int i = 0; i < count; i++) {
        BYTE group = cells[i]->m_group;
        if (group == 0) {
            continue;
        }
        for (int j = i + 1; j < count; j++) {
            if (cells[j]->m_group == group) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// no run fitted: the dendrites get their old sources back, unweighted
static void RestoreSources(Dendrite* dendrites, Neuron* const* saved, int count)
{
    for (int k = 0; k < count; k++) {
        Dendrite& d = dendrites[k];
        d.m_STW = 0;
        d.m_source = saved[k];
        d.m_LTW = 0;
        d.m_strength = 0;
    }
}

// Migration 2 for one type: moves all of the cell's dendrites of `type` to a run of firing source cells taken from a
// shuffled list, skipping runs with two cells of one group and runs that would give the cell exactly the same wiring
// as another firing cell of this lobe. If no run qualifies, the dendrites go back to their old sources, dead.
// FIXED (was ORIGINAL BUG): skip `other == this` in the uniqueness scan so a cell that fired this tick does not reject
// its own candidate wiring.
// 0x0040bf40
void Neuron::Rewire(CBrain* brain, Lobe* lobe, int type)
{
    if (brain == NULL || lobe == NULL || (type != 0 && type != 1)) {
        return;
    }
    int srcLobe = lobe->m_dendriteRules[type].m_sourceLobe;
    if (srcLobe < 0 || srcLobe >= brain->m_lobeCount) {
        return;
    }
    Lobe* source = &brain->m_lobes[srcLobe];
    BYTE& rewiresLeft = type == 0 ? lobe->m_value135 : lobe->m_value136;
    int count = m_dendriteCounts[type];
    if (count == 0 || m_dendrites[type] == NULL || source->m_cellOrder == NULL || count > source->m_orderCount) {
        return;
    }
    Neuron* saved[kMaxDendrites];
    int k;
    for (k = 0; k < count; k++) {
        saved[k] = m_dendrites[type][k].m_source;
    }
    ShuffleCellOrder(source);
    for (int start = 0; start <= source->m_orderCount - count; start++) {
        if (GroupsClash(&source->m_cellOrder[start], count)) {
            continue;
        }
        for (k = 0; k < count; k++) {
            m_dendrites[type][k].Init(source->m_cellOrder[start + k], source, lobe, type);
        }
        // done unless another candidate of the lobe has the same wiring
        UINT hash = DendriteHash(type);
        int n;
        for (n = 0; n < lobe->m_orderCount; n++) {
            Neuron* other = lobe->m_cellOrder[n];
            if (other != this && other->m_dendriteCounts[type] == count && other->DendriteHash(type) == hash) {
                break;
            }
        }
        if (n >= lobe->m_orderCount) {
            if (rewiresLeft != 0) {
                rewiresLeft--;
            }
            return;
        }
    }
    RestoreSources(m_dendrites[type], saved, count);
}

// Migration 2 when both types use it: as Rewire, but both types are rewired together and the uniqueness check covers
// both. Tries every type-0 run against every type-1 run.
// FIXED (was ORIGINAL BUG): skip `other == this` in the uniqueness scan so a cell that fired this tick does not reject
// its own candidate wiring.
// LOGIC NOTE: the counter it counts down is m_value137, which is also receptor locus 13 and SV register 5 (a
// chemical input to the lobe), so a successful rewire nudges that input down by one until the receptor writes it again.
// 0x0040c1a0
void Neuron::RewireBoth(CBrain* brain, Lobe* lobe)
{
    if (brain == NULL || lobe == NULL) {
        return;
    }
    int t;
    for (t = 0; t < 2; t++) {
        int srcLobe = lobe->m_dendriteRules[t].m_sourceLobe;
        if (srcLobe < 0 || srcLobe >= brain->m_lobeCount) {
            return;
        }
        Lobe* source = &brain->m_lobes[srcLobe];
        if (source->m_orderCount < m_dendriteCounts[t]) {
            return;
        }
        if (m_dendriteCounts[t] != 0 && (m_dendrites[t] == NULL || source->m_cellOrder == NULL)) {
            return;
        }
    }

    Neuron* saved[2][kMaxDendrites];
    for (t = 0; t < 2; t++) {
        Lobe* source = &brain->m_lobes[lobe->m_dendriteRules[t].m_sourceLobe];
        if (m_dendriteCounts[t] != 0) {
            ShuffleCellOrder(source);
        }
        for (int k = 0; k < m_dendriteCounts[t]; k++) {
            saved[t][k] = m_dendrites[t][k].m_source;
        }
    }

    Lobe* source0 = &brain->m_lobes[lobe->m_dendriteRules[0].m_sourceLobe];
    for (int start0 = 0; start0 <= source0->m_orderCount - m_dendriteCounts[0]; start0++) {
        if (GroupsClash(&source0->m_cellOrder[start0], m_dendriteCounts[0])) {
            continue;
        }
        int k;
        for (k = 0; k < m_dendriteCounts[0]; k++) {
            m_dendrites[0][k].Init(source0->m_cellOrder[start0 + k], source0, lobe, 0);
        }

        Lobe* source1 = &brain->m_lobes[lobe->m_dendriteRules[1].m_sourceLobe];
        for (int start1 = 0; start1 <= source1->m_orderCount - m_dendriteCounts[1]; start1++) {
            if (GroupsClash(&source1->m_cellOrder[start1], m_dendriteCounts[1])) {
                continue;
            }
            for (k = 0; k < m_dendriteCounts[1]; k++) {
                m_dendrites[1][k].Init(source1->m_cellOrder[start1 + k], source1, lobe, 1);
            }
            // done unless another candidate of the lobe has the same wiring of both types
            UINT hash = DendriteHashBoth();
            int n;
            for (n = 0; n < lobe->m_orderCount; n++) {
                Neuron* other = lobe->m_cellOrder[n];
                if (other != this &&
                    other->m_dendriteCounts[0] == m_dendriteCounts[0] &&
                    other->m_dendriteCounts[1] == m_dendriteCounts[1] &&
                    other->DendriteHashBoth() == hash) {
                    break;
                }
            }
            if (n >= lobe->m_orderCount) {
                if (lobe->m_value137 != 0) {  // the rewires left for both types
                    lobe->m_value137--;
                }
                return;
            }
        }
    }

    for (t = 0; t < 2; t++) {
        RestoreSources(m_dendrites[t], saved[t], m_dendriteCounts[t]);
    }
}

// A quick fingerprint of which source cells the dendrites of `type` read: the sum of the source pointers in the top
// 16 bits and the low 16 bits of their product. Order does not matter.
// LOGIC NOTE: different wirings can collide, which only makes a rewire attempt fail needlessly.
// 0x0040c5e0
UINT Neuron::DendriteHash(int type)
{
    if (type != 0 && type != 1) {
        return 0;
    }
    UINT sum = 0;
    UINT product = 1;
    Dendrite* d = m_dendrites[type];
    if (d == NULL) {
        return 0;
    }
    for (int k = m_dendriteCounts[type]; k != 0; k--, d++) {
        UINT source = (UINT)(DWORD_PTR)d->m_source;
        sum += source;
        product *= source;
    }
    return sum << 16 | (product & 0xffff);
}

// The same fingerprint over the dendrites of both types together.
// 0x0040c620
UINT Neuron::DendriteHashBoth()
{
    UINT sum = 0;
    UINT product = 1;
    for (int t = 0; t < 2; t++) {
        Dendrite* d = m_dendrites[t];
        if (d == NULL) {
            continue;
        }
        for (int k = m_dendriteCounts[t]; k != 0; k--, d++) {
            UINT source = (UINT)(DWORD_PTR)d->m_source;
            sum += source;
            product *= source;
        }
    }
    return sum << 16 | (product & 0xffff);
}
