// MusicAleotoricLayer::Voice (the original's RTTI name): one choice of an aleatoric layer. It names a wave and can
// add an effect, an Interval and a Volume expression, conditions that must hold for it to be picked, and an Update
// block run each time it plays. Class declaration: src/music_aleotoric_layer.h.
// Compiler-generated, not written as source: the exception frame of Release.
#include <windows.h>
#include <string.h>
#include "music_aleotoric_layer.h"
#include "music_updatable.h"
#include "music_tokenizer.h"
#include "music_wave.h"

// RE_CLASS(MusicAleotoricLayer::Voice)
// RE_HOOK(Voice, 0x00431d60)
// RE_HOOK(Release, 0x00431da0)
// RE_HOOK(ConditionsMet, 0x00432380)
// RE_HOOK(GetPlayParams, 0x004323b0)
// RE_HOOK(Load, 0x00431e70)

// Creates an empty voice: no wave, no effect, no expressions.
// 0x00431d60
MusicAleotoricLayer::Voice::Voice()
{
    m_sound = -1;
    m_effect = -1;
    m_interval = NULL;
    m_volume = NULL;
    m_item = NULL;
}

// The voice's destructor body (voices are freed with plain operator delete): deletes everything it owns.
// 0x00431da0
void MusicAleotoricLayer::Voice::Release()
{
    if (m_item != NULL) {
        delete m_item;
    }
    if (m_interval != NULL) {
        delete m_interval;
    }
    if (m_volume != NULL) {
        delete m_volume;
    }
    int count = m_conditions.m_nSize;
    for (int i = 0; i < count; i++) {
        MusicExpression* condition = (MusicExpression*)m_conditions.m_pData[i];
        if (condition != NULL) {
            delete condition;
        }
    }
    m_conditions.SetSize(0, -1);
    // RECONSTRUCTION NOTE: explicit member destructor call, because the original runs it here rather than via delete
    m_conditions.CPtrArray::~CPtrArray();
}

// True when every condition is in range (or there are none).
// 0x00432380
bool MusicAleotoricLayer::Voice::ConditionsMet()
{
    int i = 0;
    int count = m_conditions.m_nSize;
    if (0 < count) {
        do {
            if (!((MusicAleotoricLayer::Voice::Condition*)m_conditions.m_pData[i])->InRange()) {
                return false;
            }
            i = i + 1;
        } while (i < count);
    }
    return true;
}

// Called when the voice is picked: runs its Update block and fills in its wave, and its effect, interval and volume
// where it overrides the layer's.
// 0x004323b0
void MusicAleotoricLayer::Voice::GetPlayParams(int* sound, int* effect, float* interval, float* volume)
{
    if (m_item != NULL) {
        m_item->Trigger();
    }
    *sound = m_sound;
    if (m_effect != -1) {
        *effect = m_effect;
    }
    if (m_interval != NULL) {
        *interval = (float)m_interval->Evaluate();
    }
    if (m_volume != NULL) {
        *volume = (float)m_volume->Evaluate();
    }
}

// Parses "Voice { ... }": Update, Effect, Interval, Volume, Wave and Condition entries; 0 on success.
// FIXED (was ORIGINAL BUG): delete any prior m_item, m_interval, or m_volume before overwriting on repeated entries.
// 0x00431e70
int MusicAleotoricLayer::Voice::Load(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    if (strcmp(tokenizer->m_token, "Voice") != 0) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenBrace) {
        return 1;
    }
    tokenizer->Next();
    while (tokenizer->m_type != kTokenCloseBrace) {
        if (tokenizer->m_type != kTokenName) {
            return 1;
        }
        bool found = false;

        if (strcmp(tokenizer->m_token, "Update") == 0) {
            tokenizer->Next();
            if (m_item != NULL) {
                delete m_item;
                m_item = NULL;
            }
            m_item = new MusicSectionItem;
            int result = m_item->Load(tokenizer, manager, track, layer);
            if (result != 0) {
                return result;
            }
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Effect") == 0) {
            tokenizer->Next();
            CString name;
            int result = tokenizer->ParseNameArg(&name);
            if (result != 0) {
                return result;
            }
            m_effect = FindPooledItem((const unsigned char*)name.m_pchData);
            if (m_effect == -1) {
                return 1;
            }
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Interval") == 0) {
            tokenizer->Next();
            if (tokenizer->m_type != kTokenOpenParen) {
                return 1;
            }
            tokenizer->Next();
            if (m_interval != NULL) {
                delete m_interval;
                m_interval = NULL;
            }
            m_interval = new MusicExpression;
            int result = m_interval->Parse(tokenizer, manager, track, layer);
            if (result != 0) {
                return result;
            }
            if (tokenizer->m_type != kTokenCloseParen) {
                return 1;
            }
            tokenizer->Next();
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Volume") == 0) {
            tokenizer->Next();
            if (tokenizer->m_type != kTokenOpenParen) {
                return 1;
            }
            tokenizer->Next();
            if (m_volume != NULL) {
                delete m_volume;
                m_volume = NULL;
            }
            m_volume = new MusicExpression;
            int result = m_volume->Parse(tokenizer, manager, track, layer);
            if (result != 0) {
                return result;
            }
            // FIXED (was ORIGINAL QUIRK): accept "Volume ( expr )" directly when already at ')', while still
            // allowing one trailing token before ')' for compatibility with scripts written for the original quirk.
            if (tokenizer->m_type != kTokenCloseParen) {
                tokenizer->Next();
            }
            if (tokenizer->m_type != kTokenCloseParen) {
                return 1;
            }
            tokenizer->Next();
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Wave") == 0) {
            tokenizer->Next();
            CString name;
            int result = tokenizer->ParseNameArg(&name);
            if (result != 0) {
                return result;
            }
            m_sound = FindOrAddWave((const unsigned char*)name.m_pchData);
            if (m_sound == -1) {  // ORIGINAL QUIRK: never true, FindOrAddWave always returns an index
                return 1;
            }
            found = true;
        }

        if (strcmp(tokenizer->m_token, "Condition") == 0) {
            MusicAleotoricLayer::Voice::Condition* condition = new MusicAleotoricLayer::Voice::Condition;
            int result = condition->ParseRange(tokenizer, manager, track, layer);
            if (result != 0) {
                delete condition;
                return result;
            }
            m_conditions.SetAtGrow(m_conditions.m_nSize, condition);
        } else if (!found) {
            return 1;
        }
    }
    tokenizer->Next();
    return 0;
}
