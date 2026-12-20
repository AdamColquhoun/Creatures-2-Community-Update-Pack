// Music variable container: a named object that owns a list of MusicVariable objects, searched by name. It is the
// base of MusicUpdatable, so the manager, tracks and layers each have their own variables. Members are in
// src/music_variable_container.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "music_named_item.h"
#include "music_variable.h"

class MusicVariable;
typedef CTypedPtrArray<CPtrArray, MusicVariable*> MusicVariableArray;  // the original's instantiation (RTTI), vtable 0x00464900

class MusicTokenizer;

class MusicVariableContainer : public MusicNamedItem {  // vtable 0x004648e4
public:
    MusicVariableArray m_variables;  // +0x08: m_pData +0x0c, m_nSize +0x10, m_nMaxSize +0x14, m_nGrowBy +0x18

    MusicVariableContainer();                                // 0x00436f20
    virtual ~MusicVariableContainer();                       // vtable +0x04 (scalar deleting 0x00436f90), body 0x00436fb0
    // 0x00437040 a new MusicVariable loaded from the tokenizer, appended to m_variables (deleted when Load fails); Load's result
    int AddVariable(MusicTokenizer* tokenizer);
    // 0x00437150: the values (+0x08) of the first variable named `name`, or NULL
    virtual DWORD* FindVariable(const unsigned char* name, int unused);  // vtable +0x14; the second argument is not used
    void ResetValues();                                      // 0x004371a0 copies each variable's second value (+0x0c) into its first (+0x08)
};
VALIDATE_SIZE(MusicVariableContainer, 0x1c);
VALIDATE_OFFSET(MusicVariableContainer, m_variables, 0x08);
