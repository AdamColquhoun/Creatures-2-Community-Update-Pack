// Creatures2.exe stimulus queue: the 40 entry ring of stimuli waiting to be felt by creatures, and the functions that
// send a numbered stimulus using each receiving creature's own template (so each creature reacts according to its
// own genes). Declarations: src/creature.h, src/object.h. Free functions only. Related: src/stimulus.cpp.
#include <windows.h>
#include "creature.h"

// RE_HOOK(NextQueuedStimulus, 0x004310b0)
// RE_HOOK(CancelMessagesFor, 0x00431150)
// RE_HOOK(ApplyStimulus, 0x004311f0)
// RE_HOOK(ApplyStimulusInSight, 0x00431220)
// RE_HOOK(ApplyStimulusInView, 0x00431280)
// RE_HOOK(ApplyStimulusTouching, 0x004312e0)

// Takes the oldest queued stimulus off the ring, or returns NULL when the ring is empty. The slot stays valid until
// the ring wraps round to it again.
// 0x004310b0
Stimulus* __cdecl NextQueuedStimulus()
{
    if (g_stimulusHead == g_stimulusTail) {
        return NULL;
    }
    Stimulus* stimulus = g_stimulusTail;
    g_stimulusTail++;
    if (g_stimulusTail >= g_stimulusRing + 40) {
        g_stimulusTail = g_stimulusRing;
    }
    return stimulus;
}

// Called when an object is removed from the world. Drops every queued stimulus whose receiver is that object, and in
// the ones kept marks it as a hidden source with no position, so nothing later refers to the dead object.
// 0x00431150
void __cdecl CancelMessagesFor(Object* object)
{
    if (g_stimulusHead == g_stimulusTail) {
        return;
    }
    // from the newest stimulus back to the oldest; the ones kept are moved up towards the head
    Stimulus* from = g_stimulusHead - 1;
    if (from < g_stimulusRing) {
        from = g_stimulusRing + 39;
    }
    Stimulus* to = from;
    BOOL more = TRUE;
    do {
        if (from == g_stimulusTail) {
            more = FALSE;
        }
        if ((Object*)from->m_creature != object) {
            if (from->m_source.m_handle == object->m_handle) {
                from->m_source.m_hidden = 1;
                from->m_source.m_x = -1;
                from->m_source.m_y = -1;
            }
            if (to < g_stimulusRing) {
                to = g_stimulusRing + 39;
            }
            *to = *from;
            to--;
        }
        from--;
        if (from < g_stimulusRing) {
            from = g_stimulusRing + 39;
        }
    } while (more);
    // ORIGINAL BUG: not wrapped. With the head at g_stimulusRing and every queued stimulus for `object`, `to` stays
    // at g_stimulusRing + 39 and the tail becomes g_stimulusRing + 40, past the ring: NextQueuedStimulus then hands
    // out that slot, whose m_creature is the data after the ring (0 on XP). Observed on real hardware after hours of
    // play (validation session 45): TickPhase44e290 faulted at 0x0044e2d7 reading 0x1f5.
    g_stimulusTail = to + 1;
}

// the stimuli a creature holds (Creature::m_stimuli)
static const int kStimulusCount = 46;

// Sends stimulus number `stimulus` (0 .. 45) to one creature, using that creature's own template. Does nothing if
// `creature` is not a creature (classifier family 4).
// LOGIC NOTE: only the upper bound is checked; a negative number would index before m_stimuli. The callers in this
// program pass constants.
// 0x004311f0
void __cdecl ApplyStimulus(Object* source, Object* creature, int stimulus)
{
    if (stimulus < kStimulusCount && HIBYTE(creature->m_classifier.m_ids) == 4) {
        ((Creature*)creature)->m_stimuli[stimulus].Send(source, creature);
    }
}

// Sends stimulus number `stimulus` to every creature that can see the source, each with its own template.
// LOGIC NOTE: unlike Stimulus::SendInSight this does not leave out the source itself, so a creature source that can
// "see" itself would stimulate itself too.
// 0x00431220
void __cdecl ApplyStimulusInSight(Object* source, int stimulus)
{
    if (stimulus < 46) {
        for (int i = 0; i < g_creatures.GetSize(); i++) {
            Creature* creature = reinterpret_cast<Creature*>(g_creatures.GetAt(i));
            if (creature->CanSeeObject(source)) {
                creature->m_stimuli[stimulus].Send(source, creature);
            }
        }
    }
}

// Sends stimulus number `stimulus` to every creature that has the source in view (the source is not left out).
// 0x00431280
void __cdecl ApplyStimulusInView(Object* source, int stimulus)
{
    if (stimulus < 46) {
        for (int i = 0; i < g_creatures.GetSize(); i++) {
            Creature* creature = reinterpret_cast<Creature*>(g_creatures.GetAt(i));
            if (creature->CanSee(source, -1)) {
                creature->m_stimuli[stimulus].Send(source, creature);
            }
        }
    }
}

// Sends stimulus number `stimulus` to every creature that is touching the source (the source is not left out).
// 0x004312e0
void __cdecl ApplyStimulusTouching(Object* source, int stimulus)
{
    if (stimulus >= 46) {
        return;
    }
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = static_cast<Creature*>(g_creatures.GetAt(i));
        if (creature->IsTouching(source)) {
            creature->m_stimuli[stimulus].Send(source, creature);
        }
    }
}
