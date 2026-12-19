// Music expression: the right-hand side of a music-script assignment, either a single operand or "Op ( a , b )"
// (Add, Random, SineWave, Less, ...). Operands are pointers to floats: script variables, built-ins such as Mood or
// BarCount, or constants kept in a shared pool. Range conditions derive from it (src/music_aleotoric_layer.h).
// Members are in src/music_expression.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class MusicTokenizer;
class MusicManager;
class MusicTrack;
class MusicLayer;

extern int g_expressionCount;            // 0x0047fdf4 live expressions
extern CPtrArray g_expressionConstants;  // 0x0047fde0 (m_pData 0x0047fde4, m_nSize 0x0047fde8) the floats allocated for constant operands

class MusicExpression {  // no vtable
public:
    int m_op;        // +0x00 0 left, 1 add, 2 subtract, 3 multiply, 4 divide, 5 remainder, 6 floor of the quotient, 7 random between the
                     //       operands, 8 sine, 9 cosine (period right), 10 <, 11 <=, 12 >, 13 >=, 14 == (1.0 / 0.0); anything else 0.0
    float* m_left;   // +0x04
    float* m_right;  // +0x08

    MusicExpression();   // 0x00432eb0 clears m_op / m_left / m_right and counts the expression in g_expressionCount
    ~MusicExpression();  // 0x00432ed0 uncounts it; the last one frees every g_expressionConstants block and empties the array
    double Evaluate();  // 0x00433010 the value (x87: returned in ST0 at extended precision)
    // 0x00432f20 "operand" or "Op ( operand , operand )" at the tokenizer's current token: 0 when it parsed, else 1
    int Parse(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
    // 0x00433230 the m_op whose name (Add ... Equals) is the current token's text, else 0 (does not use this)
    int ParseOp(MusicTokenizer* tokenizer);
    // 0x004336a0 the float an operand token names (a variable of the layer, the track or the manager, or a
    // new constant); advances the tokenizer; NULL when the name is unknown (does not use this)
    float* ParseOperand(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
};
VALIDATE_SIZE(MusicExpression, 0x0c);

// (the range conditions, MusicAleotoricLayer::Voice::Condition, derive from MusicExpression: src/music_aleotoric_layer.h)

float* NewExpressionConstant(float value);        // 0x004338b0 a new float holding value, kept in g_expressionConstants
