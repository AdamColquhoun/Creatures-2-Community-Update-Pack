// NornVerter.exe's copy of Stimulus from Creatures 2: a packet of sensation sent to a creature (what caused it, how
// significant, which brain input, intensity and up to four chemicals to inject). Declaration: src/creature.h.
// Compiler-generated, not reconstructed as source: the 46 dynamic initializers 0x00404c80 .. 0x004057d0 (each constructs one
// template below through the constructor, reached through its thunk 0x00404c70 ..). NornVerter.exe links no Send* members.
#include <windows.h>
#include "creature.h"

// RE_CLASS(Stimulus)
// RE_HOOK(Stimulus, 0x00408c60)
// RE_HOOK(operator=, 0x00408cd0)

// The start-up templates a new creature copies (globals 0x0041b3d8 down to 0x0041afa0, in this order): the source, the
// creature, significance, input, intensity, flags, then the (chemical, amount) pairs
static Stimulus s_stimulus0(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus1(0, NULL, 32, 0, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus2(0, NULL, 80, 0, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus3(0, NULL, 32, 1, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus4(0, NULL, 120, 1, 255, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus5(0, NULL, 90, 10, 255, 1, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus6(0, NULL, 30, 11, 255, 1, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus7(0, NULL, 0, 2, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus8(0, NULL, 255, 255, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus9(0, NULL, 0, 8, 128, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus10(0, NULL, 0, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus11(0, NULL, 0, 255, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus12(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus13(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus14(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus15(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus16(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus17(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus18(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus19(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus20(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus21(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus22(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus23(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus24(0, NULL, 0, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus25(0, NULL, 0, 21, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus26(0, NULL, 64, 255, 0, 0, 35, 8, 43, 16, 42, 8, 40, 8);
static Stimulus s_stimulus27(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus28(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus29(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus30(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus31(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus32(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus33(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus34(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus35(0, NULL, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus36(0, NULL, 0, 28, 255, 1, 27, 255, 0, 0, 45, 64, 36, 64);
static Stimulus s_stimulus37(0, NULL, 0, 29, 255, 1, 44, 255, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus38(0, NULL, 0, 30, 255, 1, 27, 127, 36, 64, 45, 255, 172, 255);
static Stimulus s_stimulus39(0, NULL, 0, 31, 255, 1, 18, 255, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus40(0, NULL, 64, 5, 255, 0, 36, 64, 42, 64, 52, 32, 0, 0);
static Stimulus s_stimulus41(0, NULL, 64, 6, 255, 0, 36, 64, 42, 64, 52, 32, 0, 0);
static Stimulus s_stimulus42(0, NULL, 64, 5, 255, 0, 19, 64, 42, 16, 53, 32, 0, 0);
static Stimulus s_stimulus43(0, NULL, 64, 6, 255, 0, 19, 64, 42, 16, 29, 32, 53, 32);
static Stimulus s_stimulus44(0, NULL, 0, 255, 0, 0, 18, 16, 46, 64, 51, 64, 0, 0);
static Stimulus s_stimulus45(0, NULL, 0, 255, 0, 0, 47, 128, 36, 128, 26, 32, 22, 32);

// The table of the 46 templates above, indexed by stimulus number.
// 0x0041a3f0
Stimulus* g_stimulusTemplates[Creature::NUM_STIMULI] = {
    &s_stimulus0, &s_stimulus1, &s_stimulus2, &s_stimulus3, &s_stimulus4, &s_stimulus5,
    &s_stimulus6, &s_stimulus7, &s_stimulus8, &s_stimulus9, &s_stimulus10, &s_stimulus11,
    &s_stimulus12, &s_stimulus13, &s_stimulus14, &s_stimulus15, &s_stimulus16, &s_stimulus17,
    &s_stimulus18, &s_stimulus19, &s_stimulus20, &s_stimulus21, &s_stimulus22, &s_stimulus23,
    &s_stimulus24, &s_stimulus25, &s_stimulus26, &s_stimulus27, &s_stimulus28, &s_stimulus29,
    &s_stimulus30, &s_stimulus31, &s_stimulus32, &s_stimulus33, &s_stimulus34, &s_stimulus35,
    &s_stimulus36, &s_stimulus37, &s_stimulus38, &s_stimulus39, &s_stimulus40, &s_stimulus41,
    &s_stimulus42, &s_stimulus43, &s_stimulus44, &s_stimulus45,
};

// Builds a stimulus from its fields (used for the templates above).
// 0x00408c60
Stimulus::Stimulus(DWORD source, Creature* creature, BYTE significance, BYTE input, BYTE intensity, BYTE flags,
                   BYTE chemical0, BYTE amount0, BYTE chemical1, BYTE amount1, BYTE chemical2, BYTE amount2,
                   BYTE chemical3, BYTE amount3)
{
    m_source = source;
    m_creature = creature;
    m_significance = significance;
    m_input = input;
    m_intensity = intensity;
    m_flags = flags;
    m_chemicals[0] = chemical0;
    m_amounts[0] = amount0;
    m_chemicals[1] = chemical1;
    m_amounts[1] = amount1;
    m_chemicals[2] = chemical2;
    m_amounts[2] = amount2;
    m_chemicals[3] = chemical3;
    m_amounts[3] = amount3;
}

// Copies a stimulus field by field (nothing to do when copying onto itself).
// 0x00408cd0
Stimulus& Stimulus::operator=(const Stimulus& other)
{
    if (this != &other) {
        m_source = other.m_source;
        m_creature = other.m_creature;
        m_significance = other.m_significance;
        m_input = other.m_input;
        m_intensity = other.m_intensity;
        m_flags = other.m_flags;
        for (int i = 0; i < NUM_PAIRS; i++) {
            m_chemicals[i] = other.m_chemicals[i];
        }
        for (int i = 0; i < NUM_PAIRS; i++) {
            m_amounts[i] = other.m_amounts[i];
        }
    }
    return *this;
}
