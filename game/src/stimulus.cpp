// Creatures2.exe stimulus: a "something happened to you" message for a creature, such as being patted, hit, seeing
// food or hearing a word. It tells the brain what the creature is attending to and which sensory cell fires, and it
// releases chemicals (reward, punishment, drive changes) into the biochemistry. Each creature has 46 stimulus
// templates (Creature::m_stimuli); sending one stamps in the source and receiver and queues a copy in a 40 entry ring
// that the creatures process later (src/stimulus_queue.cpp). Declaration: src/creature.h.
// Compiler-generated, not reconstructed as source: 0x00430e30 the dynamic initializer of g_stimulusRing (StimulusSource()
// in each entry); the 46 template initializers that call the constructor below are part of the start-up code.
#include <windows.h>
#include "creature.h"

// RE_CLASS(Stimulus)
// RE_HOOK(Stimulus, 0x00430e50)
// RE_HOOK(Send, 0x00430f00)
// RE_HOOK(SendInSight, 0x00430f80)
// RE_HOOK(SendInView, 0x00430fd0)
// RE_HOOK(SendTouching, 0x00431020)
// RE_HOOK(operator=, 0x004310e0)

// Builds one of the start-up stimulus templates.
// 0x00430e50
Stimulus::Stimulus(Object* source, Creature* creature, BYTE significance, BYTE input, BYTE intensity, BYTE flags,
                   BYTE chemical0, BYTE amount0, BYTE chemical1, BYTE amount1, BYTE chemical2, BYTE amount2,
                   BYTE chemical3, BYTE amount3)
    : m_source(source)
{
    // ORIGINAL QUIRK: m_source(source) above has already done exactly this; the original fills it in twice.
    if (source != NULL) {  // the source is filled in a second time
        m_source.m_handle = source->m_handle;
        m_source.m_genus = source->GetGenusIndex();
        m_source.m_hidden = source->m_flags & 0x10;
        m_source.m_x = source->Slota0();
        m_source.m_y = source->Slota4();
    }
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

// Queues this stimulus for `receiver`, which must be a creature (classifier). The source and receiver are
// stamped into this stimulus, then a copy goes into the ring. When the ring is full the stimulus is silently dropped.
// LOGIC NOTE: the stamping changes this object itself (usually the creature's template), so the template keeps the
// last source and receiver it was sent with; this happens only when the ring has room.
// 0x00430f00
void Stimulus::Send(Object* source, Object* receiver)
{
    if (receiver == NULL || HIBYTE(receiver->m_classifier.m_ids) != 4) {
        return;
    }
    Stimulus* next = g_stimulusHead + 1;
    if (next >= g_stimulusRing + 40) {
        next = g_stimulusRing;
    }
    if (next == g_stimulusTail) {  // full: one slot is always left free so that head == tail means empty
        return;
    }
    m_source = StimulusSource(source);
    m_creature = (Creature*)receiver;
    *g_stimulusHead = *this;
    g_stimulusHead = next;
}

// Sends this stimulus to every creature, other than the source, that can see the source.
// 0x00430f80
void Stimulus::SendInSight(Object* source)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures.GetAt(i);
        if ((Object*)creature != source && creature->CanSeeObject(source)) {
            Send(source, creature);
        }
    }
}

// Sends this stimulus to every creature, other than the source, that has the source in view (CanSee).
// 0x00430fd0
void Stimulus::SendInView(Object* source)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Object* creature = (Object*)g_creatures.GetAt(i);
        if (creature != source && creature->CanSee(source, -1)) {
            Send(source, creature);
        }
    }
}

// Sends this stimulus to every creature, other than the source, that touches it: their bounding rectangles overlap,
// or the source is being carried (flag 8) by that creature.
// 0x00431020
void Stimulus::SendTouching(Object* source)
{
    RECT bound;
    source->GetBound(&bound);
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Object* creature = (Object*)g_creatures.GetAt(i);
        if (creature == source) {
            continue;
        }
        if (!((source->m_flags & 8) && creature->m_value2c == source)) {  // m_value2c appears to be what the creature carries
            RECT other;
            RECT overlap;
            creature->GetBound(&other);
            if (!IntersectRect(&overlap, &bound, &other)) {
                continue;
            }
        }
        Send(source, creature);
    }
}

// Copies a stimulus field by field (nothing to do when copying onto itself).
// 0x004310e0
Stimulus& Stimulus::operator=(const Stimulus& other)
{
    if (this != &other) {
        m_source = other.m_source;
        m_creature = other.m_creature;
        m_significance = other.m_significance;
        m_input = other.m_input;
        m_intensity = other.m_intensity;
        m_flags = other.m_flags;
        for (int k = 0; k < (int)sizeof(m_chemicals); k++) {
            m_chemicals[k] = other.m_chemicals[k];
        }
        for (int k = 0; k < (int)sizeof(m_amounts); k++) {
            m_amounts[k] = other.m_amounts[k];
        }
    }
    return *this;
}
