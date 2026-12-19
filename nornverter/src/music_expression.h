// Music expression (Creatures2.exe declaration): an operator applied to two float operands (pointers to music
// variables or constants), the right-hand side of a music-script assignment; its range is used by the aleatoric
// layer's conditions. Members are in src/music_expression.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class MusicTokenizer;
class MusicManager;
class MusicTrack;
class MusicLayer;

extern int g_expressionCount;            // Creatures2.exe 0x0047fdf4 live expressions
extern CPtrArray g_expressionConstants;  // Creatures2.exe 0x0047fde0 (m_pData Creatures2.exe 0x0047fde4, m_nSize Creatures2.exe 0x0047fde8) the floats allocated for constant operands

class MusicExpression {  // no vtable
public:
    int m_op;        // +0x00 0 left, 1 add, 2 subtract, 3 multiply, 4 divide, 5 remainder, 6 floor of the quotient, 7 random between the
                     //       operands, 8 sine, 9 cosine (period right), 10 <, 11 <=, 12 >, 13 >=, 14 == (1.0 / 0.0); anything else 0.0
    float* m_left;   // +0x04
    float* m_right;  // +0x08

    MusicExpression();   // Creatures2.exe 0x00432eb0 clears m_op / m_left / m_right and counts the expression in g_expressionCount
    ~MusicExpression();  // Creatures2.exe 0x00432ed0 uncounts it; the last one frees every g_expressionConstants block and empties the array
    double Evaluate();  // Creatures2.exe 0x00433010 the value (x87: returned in ST0 at extended precision)
    // Creatures2.exe 0x00432f20 "operand" or "Op ( operand , operand )" at the tokenizer's current token: 0 when it parsed, else 1
    int Parse(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
    // Creatures2.exe 0x00433230 the m_op whose name (Add ... Equals) is the current token's text, else 0 (does not use this)
    int ParseOp(MusicTokenizer* tokenizer);
    // Creatures2.exe 0x004336a0 (not reconstructed yet) the float an operand token names (a variable of the layer, the track or the manager, or a
    // new constant); advances the tokenizer; NULL when the name is unknown (does not use this)
    float* ParseOperand(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
};
VALIDATE_SIZE(MusicExpression, 0x0c);

// a condition: an expression with a range (new(0x14) for the aleatoric entries' Condition entries; the plain expressions are 0xc)
class MusicRangeExpression : public MusicExpression {  // no vtable
public:
    float m_min;     // +0x0c InRange lower bound
    float m_max;     // +0x10 InRange upper bound

    int InRange();      // Creatures2.exe 0x004324d0 1 when m_min <= Evaluate() <= m_max, else 0
    // Creatures2.exe 0x00432400 "keyword ( expression , min , max )": skips the current token; 0 when it parsed, else 1
    int ParseRange(MusicTokenizer* tokenizer, MusicManager* manager, MusicTrack* track, MusicLayer* layer);
};
VALIDATE_SIZE(MusicRangeExpression, 0x14);
VALIDATE_OFFSET(MusicRangeExpression, m_min, 0x0c);

float* NewExpressionConstant(float value);        // Creatures2.exe 0x004338b0 a new float holding value, kept in g_expressionConstants
