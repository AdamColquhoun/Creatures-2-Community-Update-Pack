// ScienceKit.exe heartbeat trace (the same code as HealthKit.exe's): the scrolling ECG-style line of the physical page.
// CPhysicalPage's member at +0x400: a trace m_width samples wide, drawn into the page's Dib (+0x3e0) in green, the
// newest sample brightest. The page sets m_phase to 0 on its heartbeat message (0x0040d3f0) and on every tick of its
// timer (0x0040d2b0) steps the trace three times and draws it at (0, 0); SetSize is called with the size of the
// trace's frame (0x0040cf38). Code range 0x004063a0..0x004069e0 is shared with GenomeFile (src/genome_file.h).
// No vtable; 0x18 bytes. Definitions are in src/heart_trace.cpp.
#pragma once
#include <windows.h>
#include "layout_check.h"

struct Dib;

class HeartTrace {
public:
    int m_width;          // +0x00 samples = pixels across (SetSize; the constructor leaves it unset)
    int m_height;         // +0x04 pixels; the samples are offsets from the middle row
    int* m_samples;       // +0x08 ring buffer of m_width y offsets
    int m_newest;         // +0x0c index of the newest sample
    int m_phase;          // +0x10 steps since the last beat; from kBeatLength on the line is flat (100 when constructed)
    BYTE m_brightGreen;   // +0x14 green of the newest sample (0xff)
    BYTE m_dimGreen;      // +0x15 green the oldest sample fades to (0)

    HeartTrace();                          // 0x004063a0
    ~HeartTrace();                         // 0x004063c0
    void SetSize(int width, int height);   // 0x004063d0
    void Draw(Dib* dib, int x, int y);     // 0x00406420
    void Step();                           // 0x004064f0
};
VALIDATE_SIZE(HeartTrace, 0x18);
VALIDATE_OFFSET(HeartTrace, m_width, 0x00);
VALIDATE_OFFSET(HeartTrace, m_height, 0x04);
VALIDATE_OFFSET(HeartTrace, m_samples, 0x08);
VALIDATE_OFFSET(HeartTrace, m_newest, 0x0c);
VALIDATE_OFFSET(HeartTrace, m_phase, 0x10);
VALIDATE_OFFSET(HeartTrace, m_brightGreen, 0x14);
VALIDATE_OFFSET(HeartTrace, m_dimGreen, 0x15);
