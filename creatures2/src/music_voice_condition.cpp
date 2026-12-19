// MusicAleotoricLayer::Voice::Condition (the original's RTTI name): a voice condition, "Condition ( expression ,
// min , max )", which holds while the expression's value is within the range. Class declaration:
// src/music_aleotoric_layer.h.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "music_expression.h"
#include "music_aleotoric_layer.h"  // Condition is nested in MusicAleotoricLayer::Voice
#include "music_tokenizer.h"
#include "music_manager.h"
#include "music_track.h"
#include "music_layer.h"

// RE_CLASS(MusicAleotoricLayer::Voice::Condition)
// RE_HOOK(InRange, 0x004324d0)
// RE_HOOK(ParseRange, 0x00432400)

// 1 when min <= value <= max, else 0.
// 0x004324d0
int MusicAleotoricLayer::Voice::Condition::InRange()
{
    double value = Evaluate();
    if ((double)m_min <= value && !(value > (double)m_max)) {
        return 1;
    }
    return 0;
}

// Parses "Condition ( expression , min , max )"; the current token is the keyword. 0 on success, else 1.
// 0x00432400
int MusicAleotoricLayer::Voice::Condition::ParseRange(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenParen) {
        return 1;
    }
    tokenizer->Next();
    int result = MusicExpression::Parse(tokenizer, manager, track, layer);
    if (result != 0) {
        return result;
    }
    if (tokenizer->m_type != kTokenComma) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenNumber) {
        return 1;
    }
    m_min = tokenizer->m_value;
    tokenizer->Next();
    if (tokenizer->m_type != kTokenComma) {
        return 1;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenNumber) {
        return 1;
    }
    m_max = tokenizer->m_value;
    tokenizer->Next();
    if (tokenizer->m_type != kTokenCloseParen) {
        return 1;
    }
    tokenizer->Next();
    return 0;
}
