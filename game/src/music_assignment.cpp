// Music assignment: one "variable = expression" statement of a music script's Update or Initialise block. The
// statements of a block form a singly linked chain. Class declaration: src/music_updatable.h.
#include <windows.h>
#include "music_updatable.h"
#include "music_tokenizer.h"
#include "music_layer.h"
#include "music_track.h"
#include "music_manager.h"

// RE_CLASS(MusicAssignment)
// RE_HOOK(MusicAssignment, 0x00431440)
// RE_HOOK(~MusicAssignment, 0x00431460)
// RE_HOOK(Append, 0x004314c0)
// RE_HOOK(Load, 0x004314f0)
// RE_HOOK(Apply, 0x00431590)

// Creates an empty link; m_value is constructed by the compiler.
// 0x00431440
MusicAssignment::MusicAssignment()
{
    m_target = NULL;
    m_next = NULL;
}

// Deletes the rest of the chain (recursively, one link at a time).
// 0x00431460
MusicAssignment::~MusicAssignment()
{
    if (m_next != NULL) {
        delete m_next;
    }
}

// Adds `link` at the end of the chain.
// 0x004314c0
void MusicAssignment::Append(MusicAssignment* link)
{
    MusicAssignment* next = m_next;
    if (next == NULL) {
        m_next = link;
        return;
    }
    MusicAssignment* last;
    do {
        last = next;
        next = last->m_next;
    } while (next != NULL);
    last->m_next = link;
    return;
}

// Parses "name = expression". The target is looked up in the innermost scope only (the layer, else the track, else
// the manager), with forWriting set so read-only built-ins such as BarCount are refused.
// LOGIC NOTE: an expression can read variables of the enclosing track and manager, but inside a layer only the
// layer's own variables can be assigned.
// 0x004314f0
int MusicAssignment::Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    if (tokenizer->m_type != kTokenName) {
        return 1;
    }
    if (layer != NULL) {
        m_target = layer->GetVariable((const unsigned char*)tokenizer->m_token.m_pchData, 1);
    } else if (track != NULL) {
        m_target = track->GetVariable((const unsigned char*)tokenizer->m_token.m_pchData, 1);
    } else {
        m_target = manager->GetVariable((const unsigned char*)tokenizer->m_token.m_pchData, 1);
    }
    if (m_target == NULL) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenEquals) {
        return 1;
    }
    tokenizer->Next();
    return m_value.Parse(tokenizer, manager, track, layer);
}

// Evaluates every link of the chain in order and stores each result in its target variable.
// 0x00431590
void MusicAssignment::Apply()
{
    MusicAssignment* link = this;
    do {
        *(float*)link->m_target = (float)link->m_value.Evaluate();
        link = link->m_next;
    } while (link != NULL);
}
