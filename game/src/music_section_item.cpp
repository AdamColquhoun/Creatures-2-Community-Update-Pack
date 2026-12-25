// Music section item: an Update / Initialise / Voice-update block of the music script, "{ assignment ... }", held as
// a chain of MusicAssignment links. Class declaration: src/music_updatable.h.
#include <windows.h>
#include "music_updatable.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicSectionItem)
// RE_HOOK(MusicSectionItem, 0x00431340)
// RE_HOOK(~MusicSectionItem, 0x00431350)
// RE_HOOK(Load, 0x00431370)
// RE_HOOK(Trigger, 0x00431430)

// Creates an empty block.
// 0x00431340
MusicSectionItem::MusicSectionItem()
{
    m_first = NULL;
}

// Deletes the block's assignment chain.
// 0x00431350
MusicSectionItem::~MusicSectionItem()
{
    if (m_first != NULL) {
        delete m_first;
    }
}

// Parses "{ assignment ... }"; 0 on success, 1 on a syntax error.
// 0x00431370
int MusicSectionItem::Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    if (tokenizer->m_type != kTokenOpenBrace) {
        return 1;
    }
    tokenizer->Next();
    while (tokenizer->m_type != kTokenCloseBrace) {
        MusicAssignment* link = new MusicAssignment;
        // FIXED (was ORIGINAL BUG): delete link if MusicAssignment::Load fails to prevent leaking it.
        if (link->Load(tokenizer, manager, track, layer) != 0) {
            delete link;
            return 1;
        }
        if (m_first == NULL) {
            m_first = link;
        } else {
            m_first->Append(link);
        }
    }
    tokenizer->Next();
    return 0;
}

// Runs the block's assignments, if there are any.
// 0x00431430
void MusicSectionItem::Trigger()
{
    if (m_first == NULL) {
        return;
    }
    m_first->Apply();
    return;
}
