// Creatures2.exe voice: turns a sentence a creature says into a string of short sound effects ("syllables").
//
// Each species and sex has a voice file (male.vce, female.vce, grendel.vce, ...; Creature loads it). A voice has 32
// syllable sounds, each with a length in ticks. To speak, the sentence is walked one letter at a time; each letter
// and its two neighbours pick one of the 32 syllables through three tables of bit masks (one per position). The
// syllables are split into four groups by where a word gap falls:
//   0 .. 3    the gap is the middle character (these four are always silent),
//   4 .. 10   the gap is before the letter (the start of a word),
//   11 .. 17  the gap is after the letter (the end of a word),
//   18 .. 31  inside a word.
// Creature::Say plays the sounds one after another with PlaySound.
//
// This is also a saved object: the tables travel with the creature in saved worlds and exported creatures.
// Members are in src/voice.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

// A creature's voice: syllable sounds and the letter-to-syllable tables.
class Voice : public PersistentObject {  // vtable 0x00466f58, CRuntimeClass 0x004750e8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0045c630
    static const CRuntimeClass classVoice;            // 0x004750e8 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0045c690

    DWORD m_block[3][27];   // +0x04  zero when constructed, saved: per letter (0..25, 26 a separator) a mask of the
                            //        syllables it may take in the first / second / third position
    // +0x148 the syllables' sounds (four-character sound file names; 0 = silent): zero when constructed, saved (the
    // first 4 are zeroed again when loaded)
    DWORD m_a[32];
    DWORD m_b[32];          // +0x1c8 the syllables' delays: 1 when constructed, saved
    CString m_name;         // +0x248 the sentence being said: empty (the literal at 0x0047528c) when constructed
    DWORD m_field24c;       // +0x24c the position in the sentence: 1 when constructed
    DWORD m_field250;       // +0x250 the sentence's ticks so far: 0 when constructed

    Voice();                                          // 0x0045c6c0
    // vtable +0x04 (scalar deleting 0x0045c760), body 0x00411590: inline in the header (MSVC emits it in creature.cpp's
    // code and inlines it into ~Creature, 0x00411676)
    virtual ~Voice() {}
    virtual void Serialize(CArchive& ar);             // 0x0045cc10, vtable +0x08
    // 0x0045cb50 the voice table from a .vce file: 32 (sound, delay) pairs (the first 4 sounds zeroed), then the 3 x 27 masks
    void LoadFile(const char* path);
    // 0x0045c920 the text to say: lower case, letters kept, runs of spaces made one (none at the start), between '.'s;
    // the position back to 1 and the ticks to 0; TRUE when anything is left to say
    BOOL SetSentence(const char* text);
    // 0x0045ca40 the next syllable with a sound: its sound and the ticks before it; the position moves one letter (two
    // when three letters follow in a row); FALSE at the end of the sentence
    BOOL NextSound(int* sound, int* delay);
    int GetDuration();                                // 0x0045cb40 the sentence's length in ticks
    // 0x0045c780 the syllable of the letters (0..25, 26 a separator): one of the bits set in all three masks (narrowed by
    // where the separators are), picked by (first + second + third) % their count; 32 when none
    int PickSyllable(int first, int second, int third);
    // 0x0045c830 the sound and delay of the syllable of three characters (' ' and '.' are separators); with no syllable a
    // fixed one by where the separator is
    void GetSyllable(char first, char second, char third, int* sound, int* delay);
};
VALIDATE_SIZE(Voice, 0x254);
VALIDATE_OFFSET(Voice, m_block, 0x04);
VALIDATE_OFFSET(Voice, m_a, 0x148);
VALIDATE_OFFSET(Voice, m_b, 0x1c8);
VALIDATE_OFFSET(Voice, m_name, 0x248);
VALIDATE_OFFSET(Voice, m_field24c, 0x24c);
VALIDATE_OFFSET(Voice, m_field250, 0x250);
