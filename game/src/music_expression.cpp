// Music expression: parses and evaluates the expressions of the music script. Class declaration:
// src/music_expression.h.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "music_expression.h"
#include "music_tokenizer.h"
#include "music_manager.h"
#include "music_track.h"
#include "music_layer.h"

// RE_CLASS(MusicExpression)
// RE_HOOK(Evaluate, 0x00433010)
// RE_HOOK(MusicExpression, 0x00432eb0)
// RE_HOOK(~MusicExpression, 0x00432ed0)
// RE_HOOK(Parse, 0x00432f20)
// RE_HOOK(ParseOp, 0x00433230)
// RE_HOOK(NewExpressionConstant, 0x004338b0)
// RE_HOOK(ParseOperand, 0x004336a0)

// m_op values
enum {
    kOpValue = 0, kOpAdd = 1, kOpSubtract = 2, kOpMultiply = 3, kOpDivide = 4, kOpMod = 5, kOpDiv = 6, kOpRandom = 7,
    kOpSineWave = 8, kOpCosineWave = 9, kOpLess = 10, kOpLessEquals = 11, kOpGreater = 12, kOpGreaterEquals = 13,
    kOpEquals = 14
};
static const double kRandScale = 3.0518509447574615e-05;  // (float)(1.0 / RAND_MAX) widened to double
static const double kPi = 3.14159265359;

// Creates an empty expression and counts it, so the shared constant pool knows when it can be freed.
// 0x00432eb0
MusicExpression::MusicExpression()
{
    m_op = 0;
    m_right = NULL;
    m_left = NULL;
    g_expressionCount++;
}

// Uncounts the expression; when the last one goes, frees every pooled constant.
// LOGIC NOTE: constants are not owned by the expression that made them, so none is freed until no expression is left.
// 0x00432ed0
MusicExpression::~MusicExpression()
{
    g_expressionCount--;
    if (g_expressionCount == 0) {
        UINT count = g_expressionConstants.m_nSize;
        UINT i = 0;
        if (count != 0) {
            do {
                operator delete(g_expressionConstants.m_pData[i]);
                i++;
            } while (i < count);
        }
        g_expressionConstants.SetSize(0, -1);
    }
}

// Computes the expression's value. Divide, Mod, Div, SineWave and CosineWave give 0 when the right operand is 0;
// the comparisons give 1.0 or 0.0.
// 0x00433010
double MusicExpression::Evaluate()
{
    switch (m_op) {
    case kOpValue:
        return *m_left;
    case kOpAdd:
        return (double)*m_right + *m_left;
    case kOpSubtract:
        return (double)*m_left - *m_right;
    case kOpMultiply:
        return (double)*m_right * *m_left;
    case kOpDivide:
        if (*m_right < 0.0f || *m_right > 0.0f) {
            return (double)*m_left / *m_right;
        }
        break;
    case kOpMod:
        if (*m_right < 0.0f || *m_right > 0.0f) {
            double quotient = (double)*m_left / *m_right;
            float rounded = (float)quotient;
            return ((double)rounded - floor(quotient)) * *m_right;  // the fractional part of left/right, times right: the remainder (rounded to float first)
        }
        break;
    case kOpDiv:
        if (*m_right < 0.0f || *m_right > 0.0f) {
            return floor((double)*m_left / *m_right);
        }
        break;
    case kOpRandom:
    {
        int r = rand();
        return ((double)*m_right - *m_left) * r * kRandScale + *m_left;  // uniform between left and right, both included
    }
    case kOpSineWave:
        if (*m_right < 0.0f || *m_right > 0.0f) {
            double quotient = (double)*m_left / *m_right;
            return sin((quotient + quotient) * kPi);  // a sine wave with period `right`
        }
        break;
    case kOpCosineWave:
        if (*m_right < 0.0f || *m_right > 0.0f) {
            double quotient = (double)*m_left / *m_right;
            return cos((quotient + quotient) * kPi);
        }
        break;
    case kOpLess:
        if (!(*m_left >= *m_right)) {
            return 1.0;
        }
        break;
    case kOpLessEquals:
        if (!(*m_left > *m_right)) {
            return 1.0;
        }
        break;
    case kOpGreater:
        if (*m_left > *m_right) {
            return 1.0;
        }
        break;
    case kOpGreaterEquals:
        if (*m_left >= *m_right) {
            return 1.0;
        }
        break;
    case kOpEquals:
        if (!(*m_left < *m_right) && !(*m_left > *m_right)) {
            return 1.0;
        }
        break;
    }
    return 0.0;
}

// Parses a single operand, or "Op ( operand , operand )"; 0 on success, 1 on a syntax error or unknown variable.
// 0x00432f20
int MusicExpression::Parse(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    m_op = ParseOp(tokenizer);
    if (m_op == 0) {
        m_left = ParseOperand(tokenizer, manager, track, layer);
        if (m_left == NULL) {
            return 1;
        }
        return 0;
    }
    tokenizer->Next();
    if (tokenizer->m_type != kTokenOpenParen) {
        return 1;
    }
    tokenizer->Next();
    m_left = ParseOperand(tokenizer, manager, track, layer);
    if (m_left == NULL) {
        return 1;
    }
    if (tokenizer->m_type != kTokenComma) {
        return 1;
    }
    tokenizer->Next();
    m_right = ParseOperand(tokenizer, manager, track, layer);
    if (m_right == NULL) {
        return 1;
    }
    if (tokenizer->m_type != kTokenCloseParen) {
        return 1;
    }
    tokenizer->Next();
    return 0;
}

// Returns the operator code for the current token's name, or kOpValue (0) when it is not an operator name.
// LOGIC NOTE: operator names are checked first, so a variable called "Add" (etc.) cannot be used as an operand.
// 0x00433230
int MusicExpression::ParseOp(MusicTokenizer* tokenizer)
{
    struct OpEntry { int op; char name[32]; };
    OpEntry kOps[14] = {
        {kOpAdd, "Add"}, {kOpSubtract, "Subtract"}, {kOpMultiply, "Multiply"}, {kOpDivide, "Divide"},
        {kOpMod, "Mod"}, {kOpDiv, "Div"}, {kOpRandom, "Random"}, {kOpSineWave, "SineWave"},
        {kOpCosineWave, "CosineWave"}, {kOpLess, "Less"}, {kOpLessEquals, "LessEquals"}, {kOpGreater, "Greater"},
        {kOpGreaterEquals, "GreaterEquals"}, {kOpEquals, "Equals"}};

    CString name(tokenizer->m_token.m_pchData);
    for (int i = 0; i < (int)(sizeof(kOps) / sizeof(kOps[0])); i++) {
        if (_mbscmp((const unsigned char*)name.m_pchData, (const unsigned char*)kOps[i].name) == 0) {
            return kOps[i].op;
        }
    }
    return kOpValue;
}

// Allocates a float holding `value` and adds it to the shared constant pool.
// 0x004338b0
float* NewExpressionConstant(float value)
{
    float* constant = new float;
    *constant = value;
    g_expressionConstants.SetAtGrow(g_expressionConstants.m_nSize, constant);
    return constant;
}

// Resolves one operand and advances past it. "Layer_Var" names a variable of a layer in the current track; a plain
// name is looked up in the layer, then the track, then the manager; anything else becomes a pooled constant.
// 0x004336a0
float* MusicExpression::ParseOperand(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer)
{
    if (tokenizer->m_type == kTokenQualifiedName) {
        CString layerName;
        CString variableName;
        CString* part = &layerName;
        const char* p = tokenizer->m_token.m_pchData;
        while (*p != '\0') {
            if (*p == '_') {
                part = &variableName;
            } else {
                *part += *p;
            }
            p++;
        }
        tokenizer->Next();
        // FIXED (was ORIGINAL BUG): check track != NULL before calling FindItem so "Layer_Var" in manager-level blocks fails cleanly instead of crashing.
        if (track == NULL) {
            return NULL;
        }
        MusicLayer* found = track->FindItem((const unsigned char*)layerName.m_pchData);
        if (found == NULL) {
            return NULL;
        }
        return (float*)found->GetVariable((const unsigned char*)variableName.m_pchData, 0);
    }
    // FIXED (was ORIGINAL QUIRK): only accept kTokenNumber as a numeric constant; reject punctuation/EOF/errors.
    if (tokenizer->m_type == kTokenNumber) {
        float value = tokenizer->m_value;
        tokenizer->Next();
        return NewExpressionConstant(value);
    }
    if (tokenizer->m_type != kTokenName) {
        return NULL;
    }
    CString name(tokenizer->m_token.m_pchData);
    tokenizer->Next();
    if (layer != NULL) {
        float* variable = (float*)layer->GetVariable((const unsigned char*)name.m_pchData, 0);
        if (variable != NULL) {
            return variable;
        }
    }
    if (track != NULL) {
        float* variable = (float*)track->GetVariable((const unsigned char*)name.m_pchData, 0);
        if (variable != NULL) {
            return variable;
        }
    }
    if (manager == NULL) {
        return NULL;
    }
    return (float*)manager->GetVariable((const unsigned char*)name.m_pchData, 0);
}
