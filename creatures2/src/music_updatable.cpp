// MusicUpdatable (the original's RTTI name): base of the music manager, tracks and layers; runs their Update and
// Initialise script blocks. Class declaration: src/music_updatable.h.
#include <windows.h>
#include <float.h>
#include "music_updatable.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicUpdatable)
// RE_HOOK(~MusicUpdatable, 0x00436cd0)

// Deletes the Update and Initialise blocks.
// 0x00436cd0
MusicUpdatable::~MusicUpdatable()
{
    if (m_itemA != NULL) {
        delete m_itemA;
    }
    if (m_itemB != NULL) {
        delete m_itemB;
    }
}

// RE_HOOK(SetTime, 0x00436d50)
// RE_HOOK(Tick, 0x00436d60)
// RE_HOOK(TriggerItemB, 0x00436f10)

// Restarts the Update timer at `time` (called when the owner starts playing).
// 0x00436d50
void MusicUpdatable::SetTime(float time)
{
    m_field2c = time;
    m_field1c = time;
}

// Runs the Update block: every tick when UpdateRate is 0 or less, otherwise when its due time is within 0.1 s.
// LOGIC NOTE: the due time advances by one interval per run, so after a stall it runs on every tick until it has
// caught up, rather than skipping the missed runs.
// 0x00436d60
void MusicUpdatable::Tick(float now)
{
    MusicSectionItem* item = m_itemA;
    m_field1c = FLT_MAX;
    if (item != NULL) {
        if (m_field28 <= 0.0) {
            item->Trigger();
        } else if (m_field2c <= (double)0.1f + now) {
            item->Trigger();
            m_field2c = m_field28 + m_field2c;
            return;
        }
    }
    return;
}

// Runs the Initialise block, if the script gave one.
// 0x00436f10
void MusicUpdatable::TriggerItemB()
{
    if (m_itemB == NULL) {
        return;
    }
    m_itemB->Trigger();
    return;
}

// RE_HOOK(LoadUpdate, 0x00436db0)
// RE_HOOK(LoadUpdateRate, 0x00436e50)
// RE_HOOK(LoadInitialise, 0x00436e70)

// Parses "Update { ... }" (the current token is the keyword), replacing any earlier Update block.
// 0x00436db0
int MusicUpdatable::LoadUpdate(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    if (m_itemA != NULL) {
        delete m_itemA;
    }
    m_itemA = NULL;
    tokenizer->Next();
    m_itemA = new MusicSectionItem;
    return m_itemA->Load(tokenizer, manager, track, layer);
}

// Parses "UpdateRate ( number )".
// 0x00436e50
int MusicUpdatable::LoadUpdateRate(MusicTokenizer* tokenizer)
{
    tokenizer->Next();
    return tokenizer->ParseNumberArg(&m_field28);
}

// Parses "Initialise { ... }", replacing any earlier Initialise block.
// 0x00436e70
int MusicUpdatable::LoadInitialise(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    if (m_itemB != NULL) {
        delete m_itemB;
    }
    m_itemB = NULL;
    tokenizer->Next();
    m_itemB = new MusicSectionItem;
    return m_itemB->Load(tokenizer, manager, track, layer);
}
