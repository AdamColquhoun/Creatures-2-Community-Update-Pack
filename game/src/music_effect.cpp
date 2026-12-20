// Music effect: a named list of stages for playing a wave several times. Class declaration: src/music_effect.h.
// Compiler-generated, not written as source: 0x00432560 scalar deleting destructor.
#include <windows.h>
#include <string.h>
#include "music_effect.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicEffect)
// RE_HOOK(MusicEffect, 0x00432500)
// RE_HOOK(~MusicEffect, 0x00432580)
// RE_HOOK(Begin, 0x00432900)
// RE_HOOK(Next, 0x00432920)
// RE_HOOK(Load, 0x00432660)

// Creates an empty effect.
// 0x00432500
MusicEffect::MusicEffect()
{
    m_items = NULL;
    m_cursor = NULL;
    m_rate = 0.0f;
}

// Deletes the stage chain.
// 0x00432580
MusicEffect::~MusicEffect()
{
    if (m_items != NULL) {
        delete m_items;
    }
}

// Prepares to step through the stages at tempo `rate`; false if the effect has none.
// 0x00432900
bool MusicEffect::Begin(float rate)
{
    m_cursor = m_items;
    m_rate = rate;
    return m_items != NULL;
}

// Produces the next stage's volume, pan and delay; false after the last stage.
// 0x00432920
bool MusicEffect::Next(float* volume, float* pan, float* delay)
{
    if (m_cursor == NULL) {
        return false;
    }
    m_cursor->Generate(m_rate, volume, pan, delay);
    m_cursor = m_cursor->m_next;
    return true;
}

// Parses "Effect ( name ) { Stage { ... } ... }"; 0 on success, else 1 or the failing stage's result.
// 0x00432660
int MusicEffect::Load(MusicTokenizer* tokenizer)
{
    CString keyword(tokenizer->m_token.m_pchData);
    if (_mbscmp((const unsigned char*)keyword.m_pchData, (const unsigned char*)"Effect") != 0) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenParen) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenName) {
        return 1;
    }
    m_name = tokenizer->m_token.m_pchData;
    tokenizer->Next();
    if (tokenizer->m_type != kTokenCloseParen) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenBrace) {
        return 1;
    }
    tokenizer->Next();
    while (strcmp(tokenizer->m_token.m_pchData, "}") != 0) {
        MusicEffectItem* item = new MusicEffectItem;
        int result = item->Load(tokenizer);
        if (result != 0) {
            delete item;
            return result;
        }
        if (m_items == NULL) {
            m_items = item;
        } else {
            m_items->Append(item);
        }
    }
    tokenizer->Next();
    return 0;
}
