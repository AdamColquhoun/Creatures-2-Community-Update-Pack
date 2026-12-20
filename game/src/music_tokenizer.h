// Music script tokenizer: splits the text of the music script (decoded from Sounds\Music.mng) into names, numbers and
// punctuation for the music parsers. "//" starts a comment that runs to the end of the line. Members are in
// src/music_tokenizer.cpp; the parsers are in src/music_manager.cpp, src/music_track.cpp and the layer files.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

enum MusicTokenType {
    kTokenName = 0,           // letters and digits, starting with a letter
    kTokenQualifiedName = 1,  // name_name (one underscore, a letter after it)
    kTokenOpenParen = 2,      // (
    kTokenCloseParen = 3,     // )
    kTokenOpenBrace = 4,      // {
    kTokenCloseBrace = 5,     // }
    kTokenComma = 6,          // ,
    kTokenEquals = 7,         // =
    kTokenNumber = 8,         // [-]digits[.digits], value in m_value
    kTokenEnd = 9,            // end of the text
    kTokenError = 10          // anything else
};

class MusicTokenizer {  // no vtable, 0x14 bytes; the destructor is inlined by its owners
public:
    CString m_text;    // +0x00 the script
    char* m_cursor;    // +0x04 next unread character of m_text
    CString m_token;   // +0x08 text of the current token
    int m_type;        // +0x0c MusicTokenType of the current token
    float m_value;     // +0x10 its value when it is a number (0.0f otherwise)

    MusicTokenizer(const char* text);    // 0x00435a30 copies text (when not NULL), starts at its beginning and reads the first token
    void Reset();                        // 0x00435aa0 back to the beginning of m_text, reads the first token
    void Next();                         // 0x00435ac0 (thunk 0x00435ab0) reads the next token
    int ParseNumberArg(float* value);    // 0x00435e50 "( number )": 0 and *value set when the tokens match, else 1
    int ParseNameArg(CString* name);     // 0x00435eb0 "( name )": 0 and *name set when the tokens match, else 1
};
