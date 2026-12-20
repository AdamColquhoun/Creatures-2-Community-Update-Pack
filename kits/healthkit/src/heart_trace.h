// HealthKit.exe heartbeat trace 0x004088e0..0x00408a30 (the same code as ScienceKit.exe's): a scrolling ECG-style line,
// m_width samples wide, drawn into a Dib in green with the newest sample brightest. In ScienceKit.exe it is
// CPhysicalPage's member +0x400 (heartbeat message ScienceKit.exe 0x0040d3f0 sets m_phase 0, its timer
// ScienceKit.exe 0x0040d2b0 steps three times and draws). HealthKit.exe has two owners: CFitnessPage +0x144
// (src/fitness_page.h; the unused page: Animate steps it four times per tick, the first organ light's flash sets m_phase 0)
// and CNewFitnessPage +0x128 (src/new_fitness_page.h; the sheet's fitness tab: Animate steps it four times per tick and
// draws it over fitness.s16 image 15, the heart part's flash sets m_phase 0; OnInitDialog sizes it to its 0x5d x 0x3c
// rectangle with m_dimGreen 0x60).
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

    HeartTrace();                          // 0x004088e0
    ~HeartTrace();                         // 0x00408900
    void SetSize(int width, int height);   // 0x00408910
    void Draw(Dib* dib, int x, int y);     // 0x00408960
    void Step();                           // 0x00408a30
};
VALIDATE_SIZE(HeartTrace, 0x18);
VALIDATE_OFFSET(HeartTrace, m_width, 0x00);
VALIDATE_OFFSET(HeartTrace, m_height, 0x04);
VALIDATE_OFFSET(HeartTrace, m_samples, 0x08);
VALIDATE_OFFSET(HeartTrace, m_newest, 0x0c);
VALIDATE_OFFSET(HeartTrace, m_phase, 0x10);
VALIDATE_OFFSET(HeartTrace, m_brightGreen, 0x14);
VALIDATE_OFFSET(HeartTrace, m_dimGreen, 0x15);
