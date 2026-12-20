// EcologyKit.exe graph trace: the last 256 samples of one plotted value (here a plant population), kept in a ring
// buffer for the Growth page's graph (the same code as BreedersKit.exe's and ScienceKit.exe's, where it plots
// chemicals). Declarations: src/grapher.h (with CGrapher, whose code follows at 0x00406480). Compiler-generated, not
// reconstructed as source: the implicit destructor (ScienceKit.exe 0x00404120).
#include <windows.h>
#include "grapher.h"

// RE_CLASS(GraphTrace)
// RE_HOOK(GraphTrace, 0x00406340)
// RE_HOOK(Reset, 0x004063a0)
// RE_HOOK(Add, 0x004063c0)
// RE_HOOK(Get, 0x00406430)

static const int kTraceLength = sizeof(((GraphTrace*)0)->m_samples);  // 256 samples
static const int kNoSample = -1;

// Constructor: no name, no samples.
// 0x00406340
GraphTrace::GraphTrace()
{
    m_name.Empty();
    Reset();
}

// Forgets every sample.
// 0x004063a0
void GraphTrace::Reset()
{
    m_start = 0;
    m_count = 0;
    m_dropped = 0;
}

// Adds a sample.
// 0x004063c0: appends a sample; when the ring is full the oldest one is dropped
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

// Reads back a sample by its overall number.
// 0x00406430: sample number `index` counted from the first one ever added; kNoSample once dropped or not yet added
int GraphTrace::Get(int index) const
{
    if (index < m_dropped)
        return kNoSample;
    index -= m_dropped;
    if (index >= m_count)
        return kNoSample;
    return m_samples[(m_start + index) % kTraceLength];
}

