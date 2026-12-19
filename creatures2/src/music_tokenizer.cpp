// Music script tokenizer: turns the music script text into tokens. Class declaration: src/music_tokenizer.h.
#include <windows.h>
#include "music_tokenizer.h"

// RE_CLASS(MusicTokenizer)
// RE_HOOK(MusicTokenizer, 0x00435a30)
// RE_HOOK(Reset, 0x00435aa0)
// RE_HOOK(Next, 0x00435ac0)
// RE_HOOK(ParseNumberArg, 0x00435e50)
// RE_HOOK(ParseNameArg, 0x00435eb0)

static bool IsLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
static bool IsDigit(char c) { return c >= '0' && c <= '9'; }

// Takes a copy of the script and reads its first token.
// 0x00435a30
MusicTokenizer::MusicTokenizer(const char* text)
{
    if (text != NULL) {
        m_text = text;
    }
    m_cursor = m_text.m_pchData;
    Next();
}

// Rewinds to the start of the script for a second parsing pass.
// 0x00435aa0
void MusicTokenizer::Reset()
{
    m_cursor = m_text.m_pchData;
    Next();
}

// Reads the next token into m_token / m_type / m_value, skipping spaces, tabs, line breaks and "//" comments.
// LOGIC NOTE: only a CR LF pair ends a comment. A lone LF does not, so in a file with Unix line endings a comment
// swallows text up to the next CR LF (or the end). A lone CR is not whitespace and gives an error token.
// 0x00435ac0
void MusicTokenizer::Next()
{
    m_token = "";
    m_type = kTokenError;
    m_value = 0.0f;
    for (;;) {
        while (m_cursor[0] == '\r' && m_cursor[1] == '\n')
            m_cursor += 2;
        if (*m_cursor == ' ' || *m_cursor == '\n' || *m_cursor == '\t') {
            m_cursor++;
            continue;
        }
        if (m_cursor[0] != '/' || m_cursor[1] != '/')
            break;
        m_cursor += 2;
        for (;;) {
            if (*m_cursor == '\0') {
                m_type = kTokenEnd;
                return;
            }
            if (m_cursor[0] == '\r' && m_cursor[1] == '\n')
                break;
            m_cursor++;
        }
        m_cursor += 2;
    }
    if (*m_cursor == '\0') {
        m_token = "";
        m_type = kTokenEnd;
        return;
    }
    if (IsLetter(*m_cursor)) {
        while (IsLetter(*m_cursor) || IsDigit(*m_cursor))
            m_token += *m_cursor++;
        if (*m_cursor != '_') {
            m_type = kTokenName;
            return;
        }
        m_token += *m_cursor++;
        if (!IsLetter(*m_cursor)) {
            m_type = kTokenError;
            return;
        }
        while (IsLetter(*m_cursor) || IsDigit(*m_cursor))
            m_token += *m_cursor++;
        m_type = kTokenQualifiedName;
        return;
    }
    bool negative = *m_cursor == '-';  // a '-' is only valid directly before a digit
    if (negative)
        m_token += *m_cursor++;
    if (!IsDigit(*m_cursor)) {
        if (negative) {
            m_type = kTokenError;
            return;
        }
        switch (*m_cursor) {
        case '(': m_type = kTokenOpenParen; break;
        case ')': m_type = kTokenCloseParen; break;
        case '{': m_type = kTokenOpenBrace; break;
        case '}': m_type = kTokenCloseBrace; break;
        case ',': m_type = kTokenComma; break;
        case '=': m_type = kTokenEquals; break;
        default: m_type = kTokenError; break;
        }
        m_token += *m_cursor++;
        return;
    }
    bool endsWithPoint = false;
    bool fraction = false;
    float scale = 0.1f;
    while (IsDigit(*m_cursor) || *m_cursor == '.') {
        if (*m_cursor == '.') {
            if (fraction) {
                m_type = kTokenError;
                return;
            }
            fraction = true;
            endsWithPoint = true;
        } else {
            endsWithPoint = false;
            int digit = *m_cursor - '0';
            if (fraction) {
                m_value = (float)((double)digit * (double)scale + (double)m_value);
                scale = (float)((double)scale * (double)0.1f);
            } else {
                double shifted = (double)m_value * 10.0;
                m_value = (float)shifted;  // RECONSTRUCTION NOTE: redundant store, kept to match the original's code
                m_value = (float)((double)digit + shifted);
            }
        }
        m_token += *m_cursor++;
    }
    if (endsWithPoint) {  // "5." is rejected; ".5" never gets here (a leading '.' is an error token)
        m_type = kTokenError;
        return;
    }
    m_type = kTokenNumber;
    if (negative)
        m_value = -m_value;
}

// Parses "( number )" at the current token; 0 and *value set on success, else 1.
// 0x00435e50
int MusicTokenizer::ParseNumberArg(float* value)
{
    if (m_type != kTokenOpenParen)
        return 1;
    Next();
    if (m_type != kTokenNumber)
        return 1;
    *value = m_value;
    Next();
    if (m_type != kTokenCloseParen)
        return 1;
    Next();
    return 0;
}

// Parses "( name )" at the current token; 0 and *name set on success, else 1.
// 0x00435eb0
int MusicTokenizer::ParseNameArg(CString* name)
{
    if (m_type != kTokenOpenParen)
        return 1;
    Next();
    if (m_type != kTokenName)
        return 1;
    *name = m_token.m_pchData;
    Next();
    if (m_type != kTokenCloseParen)
        return 1;
    Next();
    return 0;
}
