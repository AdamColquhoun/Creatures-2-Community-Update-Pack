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
// FIXED (was ORIGINAL BUG): range-check index and use strncpy + NUL terminator for m_word and m_spoken so long words
// cannot overrun into adjacent fields or entries.
// 0x00410b20
void Creature::SetWord(int index, CString word)
{
    if (index < 0 || index >= NUM_WORDS)
        return;
    strncpy(m_entries[index].m_word, word, sizeof(m_entries[index].m_word) - 1);
    m_entries[index].m_word[sizeof(m_entries[index].m_word) - 1] = '\0';
}

// Sets the spoken (as the creature pronounces it) form of vocabulary word `index`.
// 0x00410b70
void Creature::SetSpokenWord(int index, CString spoken)
{
    if (index < 0 || index >= NUM_WORDS)
        return;
    strncpy(m_entries[index].m_spoken, spoken, sizeof(m_entries[index].m_spoken) - 1);
    m_entries[index].m_spoken[sizeof(m_entries[index].m_spoken) - 1] = '\0';
}
