// NornVerter.exe: the converter's record of the Creatures 1 creature being converted (genes, register details, words).
// Declaration: src/c1_creature_data.h. Its constructor and destructor are the main dialog's (inline, in the dialog's
// constructor 0x004092a0 / destructor 0x004090a0, with the vector constructor iterator for the words and pigments).
#include <windows.h>
#include <string.h>
#include "c1_creature_data.h"

// RE_CLASS(C1CreatureData)
// RE_HOOK(Reset, 0x00412950)

enum { PIGMENT_GROW_BY = 8 };

// Clears the record before the next file. In a batch (keepFileList true) the list of converted files and the source
// path are kept so the final message can name them all.
// LOGIC NOTE: only the first eight of the 16 gaits, and none of the word strengths, are cleared. The vocabulary reader
// sets every strength again; gaits 8-15 keep the previous file's values unless the next gait table sets them.
// 0x00412950
void C1CreatureData::Reset(bool keepFileList)
{
    memset(m_appearance, 0, sizeof(m_appearance));
    memset(m_poses, 0, sizeof(m_poses));
    memset(m_gaits, 0, NUM_C1_GAITS * GAIT_LENGTH);  // (the first eight gaits only)
    memset(m_chemicals, 0, sizeof(m_chemicals));
    m_genus = 0;
    m_mother = 0;
    m_father = 0;
    m_moniker = 0;
    m_name.Empty();
    for (int i = 0; i < NUM_REGISTER_TEXTS; ++i)
        m_registerTexts[i].Empty();
    m_expression = 0;
    m_eyesOpen = 0;
    m_value115 = 0;
    m_sex = FEMALE;
    m_lifeStage = 0;
    m_tick = 0;
    m_ageTicks = 0;
    m_pose.Empty();
    for (int i = 0; i < NUM_WORDS; ++i) {
        m_words[i].m_word.Empty();
        m_words[i].m_spoken.Empty();
    }
    m_messages.Empty();
    if (!keepFileList) {
        m_converted.Empty();
        m_sourcePath.Empty();
    }
    for (int i = 0; i < NUM_PIGMENTS; ++i)
        m_pigments[i].SetSize(0, PIGMENT_GROW_BY);
}
