// CompoundBubble: a multi-part object that displays several lines of text that fade in, such as an
// information panel or caption board built by a CAOS script.
//
// The object is a CompoundObject (several sprite parts). Up to ten text fields are painted straight
// into part 0's image. Each field has a place, a width (the text is word-wrapped to it) and an ink
// colour that fades a step each tick towards a target colour, so text fades in (or changes colour)
// smoothly. The text can be given directly or taken from a word list in the program's resources.
//
// Related files: compound_bubble.cpp (the members), compound_object.h (the base class), macro.cpp (the
// CAOS commands that build it: "bbtx", "bbt2", "bbfd"), word_list.h (the text lists), image.h (text
// drawing and pixel formats).
//
// Technical notes: Creatures2.exe class CompoundBubble; a CompoundObject whose part 0's image shows up
// to ten text fields (word-wrapped, each fading towards its target colour). Members are in
// src/compound_bubble.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "compound_object.h"
#include "word_list.h"

extern DWORD g_compoundBubblePaper;  // 0x0047ff8c the fields' background pixel (its low word)
extern int g_compoundBubbleMargin;   // 0x004728b4 (6) kept free at the image's right edge


// A compound object showing up to ten fading text fields (see the file header).
class CompoundBubble : public CompoundObject {  // vtable 0x00465420, CRuntimeClass 0x00472888, size 0x448
public:
    // One line or paragraph of text on part 0's image.
    struct TextField {           // 0x1c bytes
        int x;                   // +0x00 the field on part 0's image
        int y;                   // +0x04
        int w;                   // +0x08 its width (SetText: the wrapped text's)
        int h;                   // +0x0c its height (12 per line)
        CString text;            // +0x10
        BOOL used;               // +0x14
        WORD colour;             // +0x18 the ink pixel drawn now
        WORD target;             // +0x1a the ink pixel it fades to
        TextField();             // 0x00441330 all 0, the text empty, both colours the paper
    };

    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004379b0
    static const CRuntimeClass classCompoundBubble;   // 0x00472888 (schema 0x80000002; its _GetBaseClass is folded with
                                                      // CompoundObject::GetRuntimeClass, 0x00437a10)
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00437a20

    TextField m_fields[10];      // +0x32c
    int m_listBase;              // +0x444 SetTextFromList reads string resource 0x80f5 + this

    CompoundBubble();                                 // 0x004412c0 CompoundObject(), the fields, Init
    CompoundBubble(CGallery* gallery, int listBase);  // 0x004413a0 CompoundObject(gallery), the fields, Init, m_listBase
    // vtable +0x04 (scalar deleting 0x00441370), body 0x00441420: the fields are destroyed, then ~CompoundObject
    virtual ~CompoundBubble();
    // Saves or loads the panel with the world.
    // vtable +0x08, 0x004414b0 CompoundObject::Serialize, then each field (x y and w h as 8 bytes each, the text, used,
    // colour, target) and m_listBase
    virtual void Serialize(CArchive& ar);
    virtual void Kill();                              // +0x4c 0x004414a0 Object::Kill
    // The per-tick update: fades and redraws any field whose colour has not reached its target.
    // RECONSTRUCTION NOTE: the name UpdateSound is the base slot's; here the slot is the whole tick.
    // +0xd8 0x00441cd0 CompoundObject::UpdateSound; each used field not at its target colour fades a step (Fade), is
    // cleared and redrawn on part 0's image and its world rectangle is dirtied
    virtual void UpdateSound();
    void Init();                                      // 0x00441480 CompoundObject::Init, m_listBase 0
    // Script interface: place a field, set its text, set its colour (the fade then runs by itself).
    void SetField(int i, int x, int y, int w);        // 0x004416d0 the field's place and width, used, colour the paper
    void SetTextFromList(int i, int index);           // 0x00441730 SetText(i, item `index` of the field list)
    // 0x004417d0 the text, word-wrapped to the field's width (and the image's, less the margin): its area is cleared
    // first; w becomes the wrap width (the text's width for one line) and h 12 per line
    void SetText(int i, const char* text);
    void SetColour(int i, BYTE r, BYTE g, BYTE b);    // 0x00441c60 the target colour as a 555 / 565 pixel
    // 0x00441ea0 the field's colour moves a step (8, or 1 for green at 565) towards (r, g, b); returns the shadow pixel
    // (half way to the paper)
    WORD Fade(int i, BYTE r, BYTE g, BYTE b);
};
VALIDATE_OFFSET(CompoundBubble, m_fields, 0x32c);
VALIDATE_OFFSET(CompoundBubble, m_listBase, 0x444);
VALIDATE_SIZE(CompoundBubble, 0x448);
