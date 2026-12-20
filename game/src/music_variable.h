// Music variable: a named number used by the music scripts, declared by a "Variable ( name , number )" line.
// It keeps the current value and the initial value, so the variable can be reset. Members are in
// src/music_variable.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_named_item.h"

class MusicTokenizer;

class MusicVariable : public MusicNamedItem {  // vtable of the class: stores MusicNamedItem's first (0x0046470c)
public:
    DWORD m_value08;  // +0x08  current value (float bits), set from the script value
    DWORD m_value0c;  // +0x0c  initial value, copied back into m_value08 by MusicVariableContainer::ResetValues

    // 0x004371c0 "Variable ( name , number )" at the current token: sets m_name and both values; 0 when it parsed, else 1
    int Load(MusicTokenizer* tokenizer);

    virtual ~MusicVariable();  // vtable +0x04 (scalar deleting 0x004370e0), body 0x00437100
};
VALIDATE_SIZE(MusicVariable, 0x10);
VALIDATE_OFFSET(MusicVariable, m_value08, 0x08);
VALIDATE_OFFSET(MusicVariable, m_value0c, 0x0c);
