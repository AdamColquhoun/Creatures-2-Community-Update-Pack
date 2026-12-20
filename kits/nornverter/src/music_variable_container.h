// Music variable container (Creatures2.exe declaration): a named list of owned MusicVariable objects, searched by
// name. Members are in src/music_variable_container.cpp of Creatures 2.
// Nothing in NornVerter's source includes this file: it is kept with the other Creatures 2 declarations for
// reference, and NornVerter.exe links none of its code (the addresses are Creatures2.exe's).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_named_item.h"
#include "music_variable.h"

class MusicVariableArray : public CPtrArray {  // typed pointer array, compiler generated: vtable Creatures2.exe 0x00464900
public:
};

class MusicTokenizer;

class MusicVariableContainer : public MusicNamedItem {  // vtable Creatures2.exe 0x004648e4
public:
    MusicVariableArray m_variables;  // +0x08: m_pData +0x0c, m_nSize +0x10, m_nMaxSize +0x14, m_nGrowBy +0x18

    MusicVariableContainer();                                // Creatures2.exe 0x00436f20
    virtual ~MusicVariableContainer();                       // vtable +0x04 (scalar deleting Creatures2.exe 0x00436f90), body Creatures2.exe 0x00436fb0
    // Creatures2.exe 0x00437150: the values (+0x08) of the first variable named `name`, or NULL
    // Creatures2.exe 0x00437040 a new MusicVariable loaded from the tokenizer, appended to m_variables (deleted when Load fails); Load's result
    int AddVariable(MusicTokenizer* tokenizer);
    virtual DWORD* FindVariable(const unsigned char* name, int unused);  // vtable +0x14; the second argument is not used
    void ResetValues();                                      // Creatures2.exe 0x004371a0 copies each variable's second value (+0x0c) into its first (+0x08) (not reconstructed yet)
};
VALIDATE_SIZE(MusicVariableContainer, 0x1c);
VALIDATE_OFFSET(MusicVariableContainer, m_variables, 0x08);
