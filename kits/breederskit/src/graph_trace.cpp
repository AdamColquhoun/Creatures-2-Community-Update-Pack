// BreedersKit.exe graph trace (shared with ScienceKit.exe): the sample ring buffer of one plotted chemical (the
// reproductive page's six hormone traces, shown by CGrapher). Declarations: src/grapher.h (with CGrapher, whose code
// follows at 0x00408190). Compiler-generated, not reconstructed as source: the implicit destructor (ScienceKit.exe
// 0x00404120, emitted there in CBiochemPage's unit).
#include <windows.h>
#include "grapher.h"

// RE_CLASS(GraphTrace)
// RE_HOOK(GraphTrace, 0x00408050)
// RE_HOOK(Reset, 0x004080b0)
// RE_HOOK(Add, 0x004080d0)
// RE_HOOK(Get, 0x00408140)

static const int kTraceLength = sizeof(((GraphTrace*)0)->m_samples);  // 256 samples
static const int kNoSample = -1;

// An empty trace with no name.
// 0x00408050
GraphTrace::GraphTrace()
{
    m_name.Empty();
    Reset();
}

// Forgets every sample (the name stays).
// 0x004080b0
void GraphTrace::Reset()
{
    m_start = 0;
    m_count = 0;
    m_dropped = 0;
}

// Adds the newest sample.
// 0x004080d0: appends a sample; when the ring is full the oldest one is dropped
void GraphTrace::Add(BYTE sample)
{
    m_samples[(m_start + m_count) % kTraceLength] = sample;
    if (m_count < kTraceLength)
    {
        m_count++;
    }
    else
    {
        m_start = (m_start + 1) % kTraceLength;
        m_dropped++;
    }
}

// Reads one sample by its overall number.
// 0x00408140: sample number `index` counted from the first one ever added; kNoSample once dropped or not yet added
int GraphTrace::Get(int index) const
{
    if (index < m_dropped)
        return kNoSample;
    index -= m_dropped;
    if (index >= m_count)
        return kNoSample;
    return m_samples[(m_start + index) % kTraceLength];
}

