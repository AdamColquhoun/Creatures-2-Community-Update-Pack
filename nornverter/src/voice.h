// NornVerter.exe's copy of Voice from Creatures 2: turns a sentence a creature says into a string of short sound
// effects ("syllables"). A voice has 32 syllable sounds, each with a length in ticks; each letter of the sentence and
// its two neighbours pick a syllable through three tables of bit masks (one per position). The tables travel with the
// creature in saved worlds and exported creatures, which is why NornVerter.exe needs the class.
// A saved object of 3 rows of 27 masks and two tables of 32 values, with the current sentence. NornVerter.exe links
// only the factory, the constructor and Serialize; the speaking members are Creatures2.exe's, declared only.
// Members are in src/voice.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

// A creature's voice: syllable sounds and the letter-to-syllable tables.
class Voice : public PersistentObject {  // vtable 0x004170c0, CRuntimeClass 0x0041aee8
public:
    enum { NUM_POSITIONS = 3, NUM_LETTERS = 27, NUM_SYLLABLES = 32 };  // 26 letters and the separator
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00412a90
    static const CRuntimeClass classVoice;            // 0x0041aee8 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00412af0

    DWORD m_block[NUM_POSITIONS][NUM_LETTERS];  // +0x04  zero when constructed, saved: per letter (0..25, 26 a separator) a mask of the
                            //        syllables it may take in the first / second / third position
    DWORD m_a[NUM_SYLLABLES];   // +0x148 the syllables' sounds: zero when constructed, saved (Creatures2.exe zeroes the first 4 again when loading; NornVerter.exe does not)
    DWORD m_b[NUM_SYLLABLES];   // +0x1c8 the syllables' delays: 1 when constructed, saved
    CString m_name;         // +0x248 the sentence being said: empty (the literal at 0x0041f548) when constructed
    DWORD m_field24c;       // +0x24c the position in the sentence: 1 when constructed
    DWORD m_field250;       // +0x250 the sentence's ticks so far: 0 when constructed

    Voice();                                          // 0x00412b20
    virtual ~Voice();                                 // 0x00406dc0 (the shared body; vtable +0x04 is the scalar deleting 0x00412bc0)
    virtual void Serialize(CArchive& ar);             // 0x00412be0, vtable +0x08
    // Creatures2.exe 0x0045cb50 the voice table from a .vce file: 32 (sound, delay) pairs (the first 4 sounds zeroed), then the 3 x 27 masks
    void LoadFile(const char* path);
    // Creatures2.exe 0x0045c920 the text to say: lower case, letters kept, runs of spaces made one (none at the start), between '.'s;
    // the position back to 1 and the ticks to 0; TRUE when anything is left to say
    BOOL SetSentence(const char* text);
    // Creatures2.exe 0x0045ca40 the next syllable with a sound: its sound and the ticks before it; the position moves one letter (two
    // when three letters follow in a row); FALSE at the end of the sentence
    BOOL NextSound(int* sound, int* delay);
    int GetDuration();                                // Creatures2.exe 0x0045cb40 the sentence's length in ticks
    // Creatures2.exe 0x0045c780 the syllable of the letters (0..25, 26 a separator): one of the bits set in all three masks (narrowed by
    // where the separators are), picked by (first + second + third) % their count; 32 when none
    int PickSyllable(int first, int second, int third);
    // Creatures2.exe 0x0045c830 the sound and delay of the syllable of three characters (' ' and '.' are separators); with no syllable a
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
