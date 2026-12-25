// Creatures2.exe: an instinct, an inborn link from a situation to a decision, wired into a new creature's brain.
// Reads the instinct gene, saves and loads it, and wires it (Process). Class declaration: src/instinct.h.
//
// Technical notes: expanded from IMPLEMENT_SERIAL(CInstinct, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00445240 scalar deleting destructor (shared by several classes), 0x0044b160 destructor (shared).
// The vtable also holds two empty virtuals: 0x00407210 (ret) and 0x00401140 (ret 4).
#include <windows.h>
#include "instinct.h"
#include "brain.h"

// RE_CLASS(CInstinct)
// RE_HOOK(CreateObject, 0x0040e820)
// RE_HOOK(GetRuntimeClass, 0x0040e840)
// RE_HOOK(CInstinct, 0x0040f560)
// RE_HOOK(Serialize, 0x0040f620)
// RE_HOOK(operator>>, 0x0040e870)
// RE_HOOK(Process, 0x0040f840)

static CRuntimeClass* __stdcall CInstinct_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CInstinct::classCInstinct = {
    "CInstinct", sizeof(CInstinct), 1, &CInstinct::CreateObject, &CInstinct_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CInstinct(RUNTIME_CLASS(CInstinct));

// MFC's factory for loading an instinct from a file. The fields are left unset until Serialize fills them.
// 0x0040e820
CObject* __stdcall CInstinct::CreateObject()
{
    return new CInstinct;
}

// MFC run-time type information.
// 0x0040e840
CRuntimeClass* CInstinct::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CInstinct::classCInstinct;
}

// Reads one instinct gene: three lobe / cell pairs (each cell number limited to that lobe's size), the decision, the
// chemical-like value and the weight.
// RECONSTRUCTION NOTE: `brain` is the CBrain passed as raw bytes; +0x1fcc + lobe * 0x140 is m_lobes[lobe].m_cellCount.
// LOGIC NOTE: a lobe with no cells gives ReadRange(0, -1); what that returns depends on CGenome::ReadRange.
// 0x0040f560
CInstinct::CInstinct(CGeneReader* genes, const BYTE* brain)
{
    for (int i = 0; i < 3; i++) {
        m_lobes[i] = genes->ReadRange(0, 7);
        int cellCount = *(const int*)(brain + m_lobes[i] * 0x140 + 0x1fcc);
        m_cells[i] = genes->ReadRange(0, cellCount > 0 ? cellCount - 1 : 0);
    }
    m_level = genes->ReadRange(0, 15);
    m_value1 = genes->ReadRange(0, 255);
    m_value2 = genes->ReadRange(0, 255);
    m_state = 0;
}

// Saves or loads the instinct: the three lobe / cell pairs interleaved, then the decision, the two values and the state.
// RECONSTRUCTION NOTE: cell[-3] is the matching m_lobes entry (the arrays are adjacent); the original walks one pointer
// over both, and inlines MFC's CArchive operators, so they are written out on the buffer.
// 0x0040f620
void CInstinct::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        UINT* cell = m_cells;
        int remaining = 3;
        UINT value;
        do {
            value = cell[-3];
            if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
                ar.Flush();
            }
            *(UINT*)ar.m_lpBufCur = value;
            ar.m_lpBufCur += 4;

            value = *cell;
            if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
                ar.Flush();
            }
            cell++;
            *(UINT*)ar.m_lpBufCur = value;
            remaining--;
            ar.m_lpBufCur += 4;
        } while (remaining != 0);

        value = m_level;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(UINT*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;

        value = m_value1;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(UINT*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;

        value = m_value2;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(UINT*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;

        value = m_state;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.Flush();
        }
        *(UINT*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;
        return;
    }

    UINT* cell = m_cells;
    int remaining = 3;
    do {
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        cell[-3] = *(UINT*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        *cell = *(UINT*)ar.m_lpBufCur;
        cell++;
        remaining--;
        ar.m_lpBufCur += 4;
    } while (remaining != 0);

    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
    }
    m_level = *(UINT*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
    }
    m_value1 = *(UINT*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
    }
    m_value2 = *(UINT*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
    }
    m_state = *(UINT*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;
}

// Loads an instinct object from an archive (part of IMPLEMENT_SERIAL).
// 0x0040e870 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CInstinct*& pOb)
{
    pOb = (CInstinct*)ar.ReadObject(RUNTIME_CLASS(CInstinct));
    return ar;
}

// Wires the instinct into the brain. Returns 1 when the creature can drop it from its queue, 0 to try again later.
// First each input lobe that is not a perception lobe is replaced by the perception lobe of the same size that copies
// it, because concepts can only read lobe 0, which mirrors the perception lobes. Then the cell numbers are turned into
// lobe 0 cell numbers, a concept cell is wired to them, and the decision cell is wired to the concept.
// `biochemistry` and `count` are not used.
// 0x0040f840
UINT CInstinct::Process(CBrain* brain, CBiochemistry* biochemistry, int count)
{
    int wired[3];
    for (int i = 0; i < 3; i++) {
        UINT lobe = m_lobes[i];
        if (lobe >= (UINT)brain->m_lobeCount) {
            lobe = 0;
        } else if (lobe != 0 && brain->m_lobes[lobe].m_perception == 0) {
            // not a perception lobe: the perception lobe of its size that is fed from it stands in
            int source;
            for (source = 1; source < brain->m_lobeCount; source++) {
                const Lobe& candidate = brain->m_lobes[source];
                if (candidate.m_cellCount == brain->m_lobes[lobe].m_cellCount &&
                    ((candidate.m_dendriteRules[0].m_maxCount != 0 && candidate.m_dendriteRules[0].m_sourceLobe == (int)lobe) ||
                     (candidate.m_dendriteRules[1].m_maxCount != 0 && candidate.m_dendriteRules[1].m_sourceLobe == (int)lobe))) {
                    break;
                }
            }
            lobe = source < brain->m_lobeCount ? source : 0;  // 0: no stand-in, so this input is dropped
        }
        wired[i] = lobe;
    }
    m_lobes[0] = wired[0];
    m_lobes[1] = wired[1];
    m_lobes[2] = wired[2];
    UINT used = 0;
    int* cell = wired;
    for (int i = 0; i < 3; i++) {
        int lobe = (int)m_lobes[i];
        // FIXED (was ORIGINAL QUIRK): drop the instinct (return 1) rather than stalling the queue (return 0) if a
        // lobe index is ever out of range.
        if (lobe < 0 || lobe >= brain->m_lobeCount) {
            return 1;
        }
        if (lobe != 0) {
            int first = 0;
            for (int before = 0; before < lobe; before++) {
                if (brain->m_lobes[before].m_perception != 0) {
                    first += brain->m_lobes[before].m_cellCount;
                }
            }
            used++;
            *cell++ = m_cells[i] + first;
        }
    }
    int dendriteType = m_value1 == 0x35 ? 1 : 0;
    // FIXED (was ORIGINAL BUG): if decision cell m_level has no dendrites of the chosen type (so WireDecision can
    // never succeed), give up on the instinct (return 1) before wiring a concept cell so the instinct queue does not
    // jam forever and repeatedly rewire concept cells.
    if (brain->m_lobeCount <= 6 || m_level >= (UINT)brain->m_lobes[6].m_cellCount ||
        brain->m_lobes[6].m_cells[m_level].m_dendriteCounts[dendriteType] == 0) {
        return 1;
    }
    int concept = brain->WireConcept(wired, used, (BYTE)m_value2);
    if (concept < 0) {
        return 1;  // no concept cell with the right number of dendrites: the instinct is given up
    }
    brain->WireDecision(concept, m_level, dendriteType, (BYTE)m_value2);
    return 1;
}
