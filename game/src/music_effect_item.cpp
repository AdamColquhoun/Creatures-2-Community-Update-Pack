// Music effect item: one Stage of a music effect. Class declaration: src/music_effect.h.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "music_effect.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicEffectItem)
// RE_HOOK(MusicEffectItem, 0x00432960)
// RE_HOOK(~MusicEffectItem, 0x00432990)
// RE_HOOK(Generate, 0x00432d30)
// RE_HOOK(Append, 0x00432e10)
// RE_HOOK(Load, 0x004329b0)

static const double kRandScale = 3.0518509447574615e-05;  // (float)(1.0 / RAND_MAX) widened to double

// Defaults: full volume, centre pan, one-beat tempo-scaled delay, no random spread.
// 0x00432960
MusicEffectItem::MusicEffectItem()
{
    m_pan = 0.0f;
    m_panRange = 0.0f;
    m_volume = 1.0f;
    m_volumeRange = 0.0f;
    m_delay = 1.0f;
    m_delayRange = 0.0f;
    m_scaleDelay = 1;
    m_next = NULL;
}

// Deletes the rest of the chain.
// 0x00432990
MusicEffectItem::~MusicEffectItem()
{
    if (m_next != NULL) {
        delete m_next;
    }
}

// Produces this stage's volume, pan and delay, adding a random amount within each range; the delay is multiplied
// by `rate` for TempoDelay stages.
// 0x00432d30
void MusicEffectItem::Generate(float rate, float* volume, float* pan, float* delay)
{
    double random = 0.0;
    if (m_volumeRange < 0.0f || m_volumeRange > 0.0f) {
        random = (double)rand() * kRandScale * m_volumeRange;
    }
    *volume = (float)(random + m_volume);
    random = 0.0;
    if (m_panRange < 0.0f || m_panRange > 0.0f) {
        random = (double)rand() * kRandScale * m_panRange;
    }
    *pan = (float)(random + m_pan);
    random = 0.0;
    if (m_delayRange < 0.0f || m_delayRange > 0.0f) {
        random = (double)rand() * kRandScale * m_delayRange;
    }
    double value = random + m_delay;
    *delay = (float)value;
    if (m_scaleDelay != 0) {
        *delay = (float)(value * rate);
    }
}

// Adds `item` at the end of the chain.
// 0x00432e10
void MusicEffectItem::Append(MusicEffectItem* item)
{
    MusicEffectItem* next = m_next;
    if (m_next == NULL) {
        m_next = item;
        return;
    }
    MusicEffectItem* last;
    do {
        last = next;
        next = last->m_next;
    } while (next != NULL);
    last->m_next = item;
    return;
}

// Parses "Stage { Pan|Volume|Delay|TempoDelay ( number | Random ( a , b ) ) ... }". Delay is in seconds;
// TempoDelay is in beats (scaled by the track's beat length).
// 0x004329b0
int MusicEffectItem::Load(MusicTokenizer* tokenizer)
{
    static const char* const kFields[4] = {"Pan", "Volume", "Delay", "TempoDelay"};
    CString keyword(tokenizer->m_token.m_pchData);
    if (_mbscmp((const unsigned char*)keyword.m_pchData, (const unsigned char*)"Stage") != 0) return 1;
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenBrace) return 1;
    tokenizer->Next();
    while (tokenizer->m_type != kTokenCloseBrace) {
        if (tokenizer->m_type != kTokenName) return 1;
        CString field(tokenizer->m_token.m_pchData);
        int index = -1;
        for (int i = 0; i < 4 && index == -1; i++) {
            if (_mbscmp((const unsigned char*)field.m_pchData, (const unsigned char*)kFields[i]) == 0) index = i;
        }
        bool ok = false;
        if (index != -1) {
            tokenizer->Next();
            if (tokenizer->m_type == kTokenOpenParen) {
                tokenizer->Next();
                float value = 0.0f;
                float range = 0.0f;
                bool valueOk = false;
                if (tokenizer->m_type == kTokenNumber) {
                    value = tokenizer->m_value;
                    tokenizer->Next();
                    valueOk = true;
                } else if (tokenizer->m_type == kTokenName) {
                    CString word(tokenizer->m_token.m_pchData);
                    if (_mbscmp((const unsigned char*)word.m_pchData, (const unsigned char*)"Random") == 0) {
                        tokenizer->Next();
                        if (tokenizer->m_type == kTokenOpenParen) {
                            tokenizer->Next();
                            if (tokenizer->m_type == kTokenNumber) {
                                value = tokenizer->m_value;
                                tokenizer->Next();
                                if (tokenizer->m_type == kTokenComma) {
                                    tokenizer->Next();
                                    if (tokenizer->m_type == kTokenNumber) {
                                        range = (float)((double)tokenizer->m_value - (double)value);
                                        tokenizer->Next();
                                        if (tokenizer->m_type == kTokenCloseParen) {
                                            tokenizer->Next();
                                            valueOk = true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (valueOk && tokenizer->m_type == kTokenCloseParen) {
                    tokenizer->Next();
                    switch (index) {
                    case 0:
                        m_pan = value;
                        m_panRange = range;
                        break;
                    case 1:
                        m_volume = value;
                        m_volumeRange = range;
                        break;
                    case 2:
                        m_delay = value;
                        m_delayRange = range;
                        m_scaleDelay = 0;
                        break;
                    case 3:
                        m_delay = value;
                        m_delayRange = range;
                        m_scaleDelay = 1;
                        break;
                    }
                    ok = true;
                }
            }
        }
        if (!ok) return 1;
    }
    tokenizer->Next();
    return 0;
}
