// Music variable (Creatures2.exe declaration): a named pair of values (current and initial) used by the music scripts,
// declared by a "Variable" block. Members are in src/music_variable.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_named_item.h"

class MusicTokenizer;

class MusicVariable : public MusicNamedItem {  // vtable of the class: stores MusicNamedItem's first (Creatures2.exe 0x0046470c)
public:
    DWORD m_value08;  // +0x08  set from the script value (with m_value0c)
    DWORD m_value0c;  // +0x0c

    // Creatures2.exe 0x004371c0 "Variable ( name , number )" at the current token: sets m_name and both values; 0 when it parsed, else 1
    int Load(MusicTokenizer* tokenizer);

    virtual ~MusicVariable();  // vtable +0x04 (scalar deleting Creatures2.exe 0x004370e0), body Creatures2.exe 0x00437100
};
VALIDATE_SIZE(MusicVariable, 0x10);
VALIDATE_OFFSET(MusicVariable, m_value08, 0x08);
VALIDATE_OFFSET(MusicVariable, m_value0c, 0x0c);
