// Creatures2.exe stimulus source: the record of which object caused a stimulus (its handle, its genus for the
// brain's attention, and where it was), kept inside each Stimulus so the creature can attend to the cause.
// Declaration: src/creature.h. Used by src/stimulus.cpp and src/stimulus_queue.cpp.
#include <windows.h>
#include "creature.h"

// RE_CLASS(StimulusSource)
// RE_HOOK(StimulusSource, 0x00430db0)
// RE_HOOK(StimulusSource, 0x00430dd0)

// An empty source: no object, no genus, hidden, no position.
// 0x00430db0
StimulusSource::StimulusSource()
{
    m_handle = 0;
    m_genus = -1;
    m_hidden = 1;
    m_x = -1;
    m_y = -1;
}

// Records the given object as the source.
// LOGIC NOTE: for a NULL object nothing at all is written, so the fields keep whatever was in memory (stack garbage
// for a temporary). The callers seen in this program pass a real object; static templates start zero-filled.
// 0x00430dd0
StimulusSource::StimulusSource(Object* object)
{
    if (object != NULL) {
        m_handle = object->m_handle;
        m_genus = object->GetGenusIndex();
        m_hidden = object->m_flags & 0x10;  // the object's flag 0x10: the creature attends to its place, not to it
        m_x = object->Slota0();
        m_y = object->Slota4();
    }
}
