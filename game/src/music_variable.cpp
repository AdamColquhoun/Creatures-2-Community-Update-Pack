// Music variable: a named number of the music scripts. Class declaration: src/music_variable.h.
// Compiler-generated, not written as source: 0x004370e0 scalar deleting destructor.
#include <windows.h>
#include <string.h>
#include "music_variable.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicVariable)
// RE_HOOK(~MusicVariable, 0x00437100)
// RE_HOOK(Load, 0x004371c0)

// Empty body; the base class frees the name.
// 0x00437100
MusicVariable::~MusicVariable()
{
}

// Parses "Variable ( name , number )" from the script; 0 on success, 1 on any syntax error.
// 0x004371c0
int MusicVariable::Load(MusicTokenizer* tokenizer)
{
    CString keyword(tokenizer->m_token.m_pchData);
    if (_mbscmp((const unsigned char*)keyword.m_pchData, (const unsigned char*)"Variable") == 0) {
        tokenizer->Next();
        if (tokenizer->m_type == kTokenOpenParen) {
            tokenizer->Next();
            if (tokenizer->m_type == kTokenName) {
                m_name = tokenizer->m_token.m_pchData;
                tokenizer->Next();
                if (tokenizer->m_type == kTokenComma) {
                    tokenizer->Next();
                    if (tokenizer->m_type == kTokenNumber) {
                        DWORD value;
                        memcpy(&value, &tokenizer->m_value, 4);  // the float's bits, stored unchanged
                        m_value08 = value;
                        m_value0c = value;
                        tokenizer->Next();
                        if (tokenizer->m_type == kTokenCloseParen) {
                            tokenizer->Next();
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
