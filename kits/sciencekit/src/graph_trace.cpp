// ScienceKit.exe graph trace (shared with BreedersKit.exe / EcologyKit.exe): the sample ring buffer of one plotted
// chemical (CBiochemPage's m_traces, shown by CGrapher). Declarations: src/grapher.h (with CGrapher, whose code
// follows at 0x00409a80). Compiler-generated, not reconstructed as source: 0x00404120 (the implicit destructor,
// emitted in CBiochemPage's unit).
#include <windows.h>
#include "grapher.h"

// RE_CLASS(GraphTrace)
// RE_HOOK(GraphTrace, 0x00409940)
// RE_HOOK(Reset, 0x004099a0)
// RE_HOOK(Add, 0x004099c0)
// RE_HOOK(Get, 0x00409a30)

static const int kTraceLength = sizeof(((GraphTrace*)0)->m_samples);  // 256 samples
static const int kNoSample = -1;

// An empty trace with no name.
// 0x00409940
GraphTrace::GraphTrace()
{
    m_name.Empty();
    Reset();
}

// Forgets every sample (the name stays).
// 0x004099a0
void GraphTrace::Reset()
{
    m_start = 0;
    m_count = 0;
    m_dropped = 0;
}

// Adds the newest sample.
// 0x004099c0: appends a sample; when the ring is full the oldest one is dropped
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
// 0x00409a30: sample number `index` counted from the first one ever added; kNoSample once dropped or not yet added
int GraphTrace::Get(int index) const
{
    if (index < m_dropped)
        return kNoSample;
    index -= m_dropped;
    if (index >= m_count)
        return kNoSample;
    return m_samples[(m_start + index) % kTraceLength];
}
