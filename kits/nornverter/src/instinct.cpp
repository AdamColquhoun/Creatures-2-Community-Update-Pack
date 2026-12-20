// NornVerter.exe's copy of the Creatures2.exe instinct (an inborn piece of learning wired into a creature's brain at
// birth); only the serialization members are linked. Class declaration: src/instinct.h.
// Expanded from IMPLEMENT_SERIAL(CInstinct, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x0040d9e0 scalar deleting destructor (shared by several classes), 0x00401550 destructor (shared).
// The vtable also holds two empty virtuals: Creatures2.exe 0x00407210 (ret) and Creatures2.exe 0x00401140 (ret 4).
#include <windows.h>
#include "instinct.h"
#include "brain.h"

// RE_CLASS(CInstinct)
// RE_HOOK(CreateObject, 0x00404b50)
// RE_HOOK(GetRuntimeClass, 0x00404b70)
// (not linked into NornVerter.exe: CInstinct, Creatures2.exe 0x0040f560)
// RE_HOOK(Serialize, 0x00405810)
// RE_HOOK(operator>>, 0x00404ba0)
// (not linked into NornVerter.exe: Process, Creatures2.exe 0x0040f840)

static CRuntimeClass* __stdcall CInstinct_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CInstinct::classCInstinct = {
    "CInstinct", sizeof(CInstinct), 1, &CInstinct::CreateObject, &CInstinct_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CInstinct(RUNTIME_CLASS(CInstinct));

// MFC factory used when an instinct is read from an archive.
// 0x00404b50
CObject* __stdcall CInstinct::CreateObject()
{
    return new CInstinct;
}

// Returns the CInstinct runtime class.
// 0x00404b70
CRuntimeClass* CInstinct::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CInstinct::classCInstinct;
}

// Saves or loads the three lobe/cell pairs (lobe then cell), the level, the two values and the state, as DWORDs.
// RECONSTRUCTION NOTE: the loop walks m_cells and reaches m_lobes as cell[-3], as the original compiler laid it out.
// 0x00405810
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

// Loads a CInstinct pointer from an archive (MFC's standard extraction operator).
// 0x00404ba0 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CInstinct*& pOb)
{
    pOb = (CInstinct*)ar.ReadObject(RUNTIME_CLASS(CInstinct));
    return ar;
}

