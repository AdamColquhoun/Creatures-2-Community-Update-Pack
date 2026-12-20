// Blackboard: the teaching machine (the "learning computer") that shows creatures a word.
//
// The blackboard is a CompoundObject (an object made of several sprite parts) that holds up to 48 words
// taken from the world's vocabulary list. Object variable 0 (m_vars[0]) picks which word is current;
// the word is drawn straight into the pixels of part 0's image. When the blackboard "speaks" or "shows"
// a word, creatures that hear or see it are told (message 7) so they can learn it. The player can also
// type a new word into it with the keyboard.
//
// Related files: blackboard.cpp (the members), compound_object.h (the base class), macro.cpp (the CAOS
// commands that fill and drive it), creature.cpp (word learning), file_path.cpp (keyboard typing),
// image.h (pixel colours and text drawing).
//
// Technical notes: Creatures2.exe class Blackboard; a CompoundObject that shows one of its 48 words (from
// the document's word list) on part 0's image; m_vars[0] picks the word. Typing edits it. Members are in
// src/blackboard.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "compound_object.h"

// A compound object that displays and teaches words (see the file header).
class Blackboard : public CompoundObject {  // vtable 0x00465328, CRuntimeClass 0x00472870, size 0x8ac
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00437920
    static const CRuntimeClass classBlackboard;       // 0x00472870 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // CompoundObject::GetRuntimeClass, 0x00437a10)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00437980

    char m_words[48][25];     // +0x32c  the words (at most 24 characters)
    int m_wordIds[48];        // +0x7dc  each word's index in the word list
    DWORD m_paper;            // +0x89c  the colours (0x00bbggrr): the background,
    DWORD m_ink;              // +0x8a0  the text
    DWORD m_shade;            // +0x8a4  and its shadow
    BYTE m_textX;             // +0x8a8  where the word is drawn on part 0's image (a 60 x 12 field)
    BYTE m_textY;             // +0x8a9
    BYTE m_editing;           // +0x8aa  the word is being typed (drawn with a cursor)

    Blackboard();                                     // 0x004405d0 CompoundObject(), Init
    // 0x00440620 CompoundObject(gallery), Init, the colours and the text position
    Blackboard(CGallery* gallery, DWORD paper, DWORD ink, DWORD shade, BYTE textX, BYTE textY);
    // Saves or loads the blackboard with the world.
    // vtable +0x08, 0x00439220 CompoundObject::Serialize, then the colours (ints; schema 1 loads them as bytes), the text
    // position and each word (its id and its first 11 characters: a word that fills them is looked up again, SetWord);
    // schema 1 has 16 words
    virtual void Serialize(CArchive& ar);
    void Init();                                      // 0x00440580 no words, ids 0, the colours, position and editing 0
    // Fills a run of slots from the vocabulary list (CAOS "vocb").
    // 0x00440680 the words from the word list ('|' separated) from word `start` on go to the slots from `first` on
    // (count of them, up to slot 47; longer words are cut at 24 characters)
    void SetWords(int first, int start, int count);
    // Fills one slot from the vocabulary list (CAOS "vcb1").
    void SetWord(int slot, int index);                // 0x004407b0 word `index` of the word list goes to the slot
    // Paints the current word onto the blackboard's screen.
    // 0x00440890 part 0's image (locked) gets the text field filled with the paper colour and, with text, the current
    // word (cut at 10 characters, or 9 and the cursor '_' while editing) drawn in it; then the parts redraw
    void Draw(BOOL text);
    // Teaches the current word to nearby creatures (CAOS "emit").
    // 0x00440c60 a current word: said aloud (creatures in sight get message 7, a bubble) or shown (creatures that see it
    // get message 7)
    void Speak(BOOL aloud);
    int GetWordId();                                  // 0x00440cd0 the current word's id
    // Starts or stops keyboard entry of a new word.
    // 0x00440ce0 typing starts (the help target, editing, the word emptied) or stops (the help target cleared); Draw(TRUE)
    void SetEditing(BOOL editing);
    // Keyboard handling for the blackboard: stop typing when the player scrolls away, finish on Return,
    // and show each key as it is typed.
    virtual void Slotdc();                            // +0xdc 0x00440dc0 editing out of earshot (GetAudibility 0) stops
    virtual void SayTyped(const char* text);          // +0xe0 0x00440d40 TypeText(text), SetEditing(FALSE), Draw(TRUE)
    virtual void TypeText(const char* text);          // +0xe4 0x00440d70 the current word becomes text; Draw(TRUE)
};
VALIDATE_OFFSET(Blackboard, m_words, 0x32c);
VALIDATE_OFFSET(Blackboard, m_wordIds, 0x7dc);
VALIDATE_OFFSET(Blackboard, m_paper, 0x89c);
VALIDATE_OFFSET(Blackboard, m_textX, 0x8a8);
VALIDATE_OFFSET(Blackboard, m_editing, 0x8aa);
