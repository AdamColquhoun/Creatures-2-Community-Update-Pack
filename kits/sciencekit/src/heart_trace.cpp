// ScienceKit.exe heartbeat trace (the same code as HealthKit.exe's): the scrolling heartbeat line of the physical page.
// Declarations: src/heart_trace.h.
#include <windows.h>
#include "heart_trace.h"
#include "dib.h"

// RE_CLASS(HeartTrace)
// RE_HOOK(HeartTrace, 0x004063a0)
// RE_HOOK(~HeartTrace, 0x004063c0)
// RE_HOOK(SetSize, 0x004063d0)
// RE_HOOK(Draw, 0x00406420)
// RE_HOOK(Step, 0x004064f0)

static const int kBeatLength = 16;  // steps of one beat; after them the line stays flat
static const int kIdlePhase = 100;  // m_phase of a new trace: no beat yet
static const BYTE kBrightGreen = 0xff;
static const BYTE kDimGreen = 0;

// 0x0041b34c (.data): the beat's shape, in half heights; a damped oscillation. Step reads entries 1..15 (it moves the
// phase on before it reads), so the first entry is never used.
static float s_beatShape[kBeatLength] = {1.0f, 0.0f, -1.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f,
                                         0.25f, 0.0f, -0.25f, 0.0f, 0.125f, 0.0f, -0.125f, 0.0f};

// An empty, flat trace; no beat yet.
// 0x004063a0
HeartTrace::HeartTrace()
{
    m_width = 0;
    m_height = 0;
    m_samples = NULL;
    m_newest = 0;
    m_phase = kIdlePhase;
    m_dimGreen = kDimGreen;
    m_brightGreen = kBrightGreen;
}

// Frees the samples.
// 0x004063c0
HeartTrace::~HeartTrace()
{
    if (m_samples != NULL)
        delete[] m_samples;
}

// Sets the trace's size and clears it to a flat line.
// 0x004063d0
void HeartTrace::SetSize(int width, int height)
{
    // FIXED (was ORIGINAL BUG): free any previous sample buffer and reset m_newest so a second call does not leak or read past the end
    if (m_samples != NULL)
    {
        delete[] m_samples;
        m_samples = NULL;
    }
    m_width = width;
    m_height = height;
    m_newest = 0;
    if (width > 0)
    {
        m_samples = new int[width];
        for (int i = 0; i < m_width; i++)
            m_samples[i] = 0;
    }
}

// Draws the trace into a picture at (x, y).
// 0x00406420: one column per sample, faded from m_brightGreen (newest) towards m_dimGreen (oldest). A sample that differs
// from the one on its left is joined to it by a line; the others are single pixels.
void HeartTrace::Draw(Dib* dib, int x, int y)
{
    if (m_samples == NULL || m_width <= 0 || dib == NULL || !dib->IsValid())
        return;
    int dibWidth = dib->info->bmiHeader.biWidth;
    int dibHeight = abs(dib->info->bmiHeader.biHeight);
    for (int i = 0; i < m_width; i++)
    {
        int age = m_newest - i;
        if (age < 0)
            age += m_width;
        BYTE green = (BYTE)(m_brightGreen - (m_brightGreen - m_dimGreen) * age / m_width);
        int middle = m_height / 2;
        if (i != 0 && m_samples[i - 1] != m_samples[i])
        {
            dib->DrawLine(x + i - 1, y + middle + m_samples[i - 1], x + i, y + middle + m_samples[i], RGB(0, green, 0));
        }
        else
        {
            int px = x + i;
            int py = y + middle + m_samples[i];
            if (px >= 0 && px < dibWidth && py >= 0 && py < dibHeight)
            {
                // FIXED (was ORIGINAL QUIRK): write the pixel in the Dib's actual format (24-bit BGR, RGB565, or RGB555)
                BYTE* pixel = dib->origin + py * dib->pitch + px * dib->bytesPerPixel;
                if (dib->format == 6)
                {
                    pixel[0] = 0;
                    pixel[1] = green;
                    pixel[2] = 0;
                }
                else if (dib->format == 5)
                {
                    *(WORD*)pixel = (WORD)((green & 0xfc) << 3);
                }
                else if (dib->format == 4)
                {
                    *(WORD*)pixel = (WORD)((green & 0xf8) << 2);
                }
            }
        }
    }
}

// Moves the trace on one sample, following the beat's shape after a heartbeat.
// 0x004064f0: scrolls the trace by one sample
void HeartTrace::Step()
{
    if (m_samples == NULL || m_width <= 0)
        return;
    if (m_phase < kBeatLength)
        m_phase++;
    m_newest = (m_newest + 1) % m_width;
    if (m_phase >= 0 && m_phase < kBeatLength)
        m_samples[m_newest] = (int)(m_height / 2 * s_beatShape[m_phase]);
    else
        m_samples[m_newest] = 0;
}
