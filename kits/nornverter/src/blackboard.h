// NornVerter.exe's copy of the Creatures2.exe blackboard (the teaching board in the world): a CompoundObject that shows one of its 48 words. Members are in
// src/blackboard.cpp; the DECLARE_SERIAL members are written out. NornVerter.exe's words are 11 bytes (at most 10
// characters) against Creatures2.exe's 25, so the blackboard is 0x614 bytes (Creatures2.exe 0x8ac): words +0x334 (0x32c),
// ids +0x544 (0x7dc), colours +0x604 (0x89c), text position and editing flag +0x610 (0x8a8). NornVerter.exe has only the
// constructor and Init of it.
#pragma once
#include "compound_object.h"

class Blackboard : public CompoundObject {  // vtable 0x00416bc8, CRuntimeClass 0x0041aa20, size 0x614
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040a680 new Blackboard
    static const CRuntimeClass classBlackboard;       // 0x0041aa20 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // CompoundObject::GetRuntimeClass, 0x0040a770)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040a6e0

    char m_words[48][11];     // +0x334  the words (at most 10 characters)
    int m_wordIds[48];        // +0x544  each word's index in the word list
    DWORD m_paper;            // +0x604  the colours: the background,
    DWORD m_ink;              // +0x608  the text
    DWORD m_shade;            // +0x60c  and its shadow
    BYTE m_textX;             // +0x610  where the word is drawn on part 0's image
    BYTE m_textY;             // +0x611
    BYTE m_editing;           // +0x612  the word is being typed

    Blackboard();                                     // 0x0040b9f0 CompoundObject(), Init
    // the destructor is implicit (0x0040ba30: a jump to ~CompoundObject; scalar deleting 0x0040ba10)
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x0040b070 empty (folded)
    void Init();                                      // 0x0040b9a0 every word empty with id 0, the colours, position and flag 0
};
VALIDATE_OFFSET(Blackboard, m_words, 0x334);
VALIDATE_OFFSET(Blackboard, m_wordIds, 0x544);
VALIDATE_OFFSET(Blackboard, m_paper, 0x604);
VALIDATE_OFFSET(Blackboard, m_shade, 0x60c);
VALIDATE_OFFSET(Blackboard, m_textX, 0x610);
VALIDATE_OFFSET(Blackboard, m_editing, 0x612);
VALIDATE_SIZE(Blackboard, 0x614);
