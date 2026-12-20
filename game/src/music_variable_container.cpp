// Music variable container: owns and looks up a list of named music variables. Class declaration:
// src/music_variable_container.h. Compiler-generated, not written as source: 0x00436f90 scalar deleting destructor.
#include <windows.h>
#include <string.h>
#include "music_variable_container.h"
#include "music_tokenizer.h"

// RE_CLASS(MusicVariableContainer)
// RE_HOOK(MusicVariableContainer, 0x00436f20)
// RE_HOOK(~MusicVariableContainer, 0x00436fb0)
// RE_HOOK(FindVariable, 0x00437150)

// Empty-list constructor; all the work is compiler-generated.
// 0x00436f20
MusicVariableContainer::MusicVariableContainer()
{
    // Compiler-generated, in order: PersistentObject vptr (0x0046324c), CString m_name (+4),
    // MusicNamedItem vptr (0x0046470c), CPtrArray m_variables (+8) with its vptr 0x00464900,
    // then MusicVariableContainer vptr (0x004648e4); SEH state 0/1 is the unwind of base/member.
}

// Deletes every owned variable (the array itself is freed by its own destructor).
// 0x00436fb0
MusicVariableContainer::~MusicVariableContainer()
{
    UINT count = m_variables.m_nSize;  // read once, before the loop
    for (UINT i = 0; i < count; i++) {
        MusicVariable* variable = (MusicVariable*)m_variables.m_pData[i];
        if (variable != NULL) {
            delete variable;
        }
    }
}

// Returns a pointer to the current value of the first variable called `name`, or NULL if there is none.
// 0x00437150
DWORD* MusicVariableContainer::FindVariable(const unsigned char* name, int unused)
{
    UINT count = m_variables.m_nSize;
    UINT i = 0;
    if (count != 0) {
        do {
            MusicVariable* variable = (MusicVariable*)m_variables.m_pData[i];
            if (_mbscmp((const unsigned char*)(LPCSTR)variable->m_name, name) == 0) {
                return &variable->m_value08;
            }
            i++;
        } while (i < count);
    }
    return NULL;
}

// RE_HOOK(ResetValues, 0x004371a0)
// RE_HOOK(AddVariable, 0x00437040)

// Puts every variable back to its initial value.
// 0x004371a0
void MusicVariableContainer::ResetValues()
{
    UINT count = m_variables.m_nSize;
    UINT i = 0;
    if (count != 0) {
        do {
            MusicVariable* variable = (MusicVariable*)m_variables.m_pData[i];
            i++;
            variable->m_value08 = variable->m_value0c;
        } while (i < count);
    }
}

// Parses one "Variable" line and keeps the new variable if it parsed; returns the parse result (0 = success).
// 0x00437040
int MusicVariableContainer::AddVariable(MusicTokenizer* tokenizer)
{
    MusicVariable* variable = new MusicVariable;
    int result = variable->Load(tokenizer);
    if (result == 0) {
        m_variables.SetAtGrow(m_variables.m_nSize, variable);
    } else if (variable != NULL) {  // always true: operator new does not return NULL here
        delete variable;
    }
    return result;
}
