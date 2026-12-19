// Creatures2.exe score: the world's tally of hatchings, eggs, deaths, imports and exports. Class declaration:
// src/score.h.
// Expanded from IMPLEMENT_SERIAL(CScore, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0044b100 dynamic initializer (AFX_CLASSINIT -> AfxClassInit),
// 0x00445240 scalar deleting destructor (shared by several classes), 0x0044b160 destructor (shared).
#include <windows.h>
#include "score.h"

// RE_CLASS(CScore)
// RE_HOOK(CreateObject, 0x0044b070)
// RE_HOOK(GetRuntimeClass, 0x0044b0e0)
// RE_HOOK(CScore, 0x0044b110)
// RE_HOOK(Reset, 0x0044b170)
// RE_HOOK(GetCounter, 0x0044b180)
// RE_HOOK(IncrementStreak, 0x0044b190)
// RE_HOOK(Increment2, 0x0044b1a0)
// RE_HOOK(Increment3, 0x0044b1c0)
// RE_HOOK(Increment4, 0x0044b1d0)
// RE_HOOK(Increment0, 0x0044b1f0)
// RE_HOOK(Increment1, 0x0044b200)
// RE_HOOK(Serialize, 0x0044b210)

static CRuntimeClass* __stdcall CScore_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CScore::classCScore = {
    "CScore", sizeof(CScore), 1, &CScore::CreateObject, &CScore_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CScore(RUNTIME_CLASS(CScore));

// Creates an empty score; MFC calls this when it loads one from an archive.
// 0x0044b070
CObject* __stdcall CScore::CreateObject()
{
    return new CScore;
}

// Returns the class record (part of DECLARE_SERIAL).
// 0x0044b0e0
CRuntimeClass* CScore::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CScore::classCScore;
}

// A new score starts with every counter at 0.
// 0x0044b110
CScore::CScore()
{
    Reset();
}

// Sets all six counters to 0.
// 0x0044b170
void CScore::Reset()
{
    for (int i = 0; i < 6; i++) {
        m_counters[i] = 0;
    }
}

// Returns one counter, for the CAOS "scor" value.
// ORIGINAL BUG: the index comes straight from the script and is not checked, so "scor" with an index outside 0-5
// reads whatever lies beside the counters (and a large index can read outside the document altogether).
// 0x0044b180
int CScore::GetCounter(int index) const
{
    return m_counters[index];
}

// A norn has come to life (CAOS "live"): counter 5 goes up.
// 0x0044b190
void CScore::IncrementStreak()
{
    m_counters[5] = m_counters[5] + 1;
}

// A death (CAOS "died"): counter 2 goes up and counter 5 down, but not below 0.
// 0x0044b1a0
void CScore::Increment2()
{
    m_counters[2] = m_counters[2] + 1;
    if (0 < m_counters[5]) {
        m_counters[5] = m_counters[5] - 1;
    }
}

// A norn was imported (Creature::ReadGenomes): counter 3 and counter 5 go up.
// 0x0044b1c0
void CScore::Increment3()
{
    m_counters[3] = m_counters[3] + 1;
    m_counters[5] = m_counters[5] + 1;
}

// A norn was exported (Creature::WriteGenomes): counter 4 goes up and counter 5 down, but not below 0.
// 0x0044b1d0
void CScore::Increment4()
{
    m_counters[4]++;
    if (m_counters[5] > 0) {
        m_counters[5]--;
    }
}

// An egg hatched (CAOS "hatc"): counter 0 goes up.
// 0x0044b1f0
void CScore::Increment0()
{
    m_counters[0] = m_counters[0] + 1;
}

// A new egg (CAOS "negg"): counter 1 goes up.
// 0x0044b200
void CScore::Increment1()
{
    m_counters[1] = m_counters[1] + 1;
}

// Saves or loads the counters in the order 0, 1, 2, 5 (32 bits each), then 3 and 4 (16 bits each).
// ORIGINAL QUIRK: counters 3 and 4 are cut to 16 bits when saved, so more than 65535 imports or exports would
// load back wrong. No player would reach that.
// RECONSTRUCTION NOTE: the reads and writes are MFC's inline CArchive operators written out by hand, in the order
// the original's code performs them.
// 0x0044b210
void CScore::Serialize(CArchive& ar)
{
    if ((~ar.m_nMode & 1) == 0) {
        // loading (ar.IsLoading)
        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_counters[0] = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_counters[1] = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_counters[2] = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 4);
        }
        m_counters[5] = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
        }
        WORD w = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;
        m_counters[3] = (UINT)w;

        if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
        }
        w = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;
        m_counters[4] = (UINT)w;
        return;
    }

    // storing
    int value = m_counters[0];
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_counters[1];
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_counters[2];
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_counters[5];
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_counters[3];
    if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
        ar.Flush();
    }
    *(WORD*)ar.m_lpBufCur = (WORD)value;
    ar.m_lpBufCur += 2;

    value = m_counters[4];
    if (ar.m_lpBufMax < ar.m_lpBufCur + 2) {
        ar.Flush();
    }
    *(WORD*)ar.m_lpBufCur = (WORD)value;
    ar.m_lpBufCur += 2;
}
