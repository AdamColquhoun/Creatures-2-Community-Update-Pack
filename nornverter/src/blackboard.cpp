// NornVerter.exe's copy of the Creatures2.exe blackboard (the board that teaches creatures words); only construction,
// Init and the serialization plumbing are linked. Class declaration: src/blackboard.h.
// Expanded from IMPLEMENT_SERIAL(Blackboard, CompoundObject, VERSIONABLE_SCHEMA | 2) (MFC 4.2, _AFXDLL). Compiler-generated,
// not reconstructed as source: the scalar deleting destructor 0x0040ba10 with the implicit ~Blackboard 0x0040ba30 (a jump
// to ~CompoundObject) and the class's AFX_CLASSINIT.
#include <windows.h>
#include "blackboard.h"

// RE_CLASS(Blackboard)
// RE_HOOK(CreateObject, 0x0040a680)
// RE_HOOK(GetRuntimeClass, 0x0040a6e0)
// RE_HOOK(Init, 0x0040b9a0)
// Also here, without an RE_HOOK line (constructor): Blackboard() 0x0040b9f0; Serialize is folded into SimpleObject::Serialize 0x0040b070

static CRuntimeClass* __stdcall Blackboard_GetBaseClass()  // 0x0040a770 (folded with CompoundObject::GetRuntimeClass)
{
    return RUNTIME_CLASS(CompoundObject);
}

const CRuntimeClass Blackboard::classBlackboard = {
    "Blackboard", sizeof(Blackboard), 0x80000002, &Blackboard::CreateObject, &Blackboard_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Blackboard(RUNTIME_CLASS(Blackboard));

// MFC factory used when a blackboard is read from an archive.
// 0x0040a680
CObject* __stdcall Blackboard::CreateObject()
{
    return new Blackboard;
}

// Returns the Blackboard runtime class.
// 0x0040a6e0
CRuntimeClass* Blackboard::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Blackboard::classBlackboard;
}

// Every word empty with id 0; colours, text position and editing flag 0.
// 0x0040b9a0
void Blackboard::Init()
{
    for (int i = 0; i < 48; i++) {
        m_words[i][0] = '\0';
        m_wordIds[i] = 0;
    }
    m_editing = 0;
    m_shade = 0;
    m_ink = 0;
    m_paper = 0;
    m_textY = 0;
    m_textX = 0;
}

// Sets the defaults (Init).
// 0x0040b9f0
Blackboard::Blackboard()
{
    Init();
}

// folded into SimpleObject::Serialize (0x0040b070)
void Blackboard::Serialize(CArchive& ar)
{
}
