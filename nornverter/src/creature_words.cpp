// NornVerter.exe: the vocabulary setters the converter uses to copy a Creatures 1 norn's learnt words onto its
// Creatures 2 template creature. They sit in the converter's module (between CNornConverter::WriteC2Export and the
// converter's helpers); declared in src/creature.h. Related: src/norn_converter.cpp.
#include <windows.h>
#include <string.h>
#include "creature.h"

// RE_CLASS(Creature)
// RE_HOOK(SetWord, 0x00410b20)
// RE_HOOK(SetSpokenWord, 0x00410b70)

// Sets the written form of vocabulary word `index`.
// ORIGINAL BUG: strcpy has no length check. The entry holds 24 characters (m_word[0x19]), but the converter passes
// words read with a length byte (up to 255) and, for the name word, the creature's register name; a longer word runs
// into m_spoken and the next entry. SetSpokenWord has the same flaw (26 characters).
// 0x00410b20
void Creature::SetWord(int index, CString word)
{
    strcpy(m_entries[index].m_word, word);
}

// Sets the spoken (as the creature pronounces it) form of vocabulary word `index`.
// 0x00410b70
void Creature::SetSpokenWord(int index, CString spoken)
{
    strcpy(m_entries[index].m_spoken, spoken);
}
