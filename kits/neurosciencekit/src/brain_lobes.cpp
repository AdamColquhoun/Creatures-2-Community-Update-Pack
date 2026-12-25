// NeuroscienceKit.exe brain lobe table: reads the list of a creature's brain lobes sent by the game, names each lobe and
// finds the lobe under a grid cell. Both brain pages use it. Declaration: src/brain_lobes.h. Names ours.
// Object file 0x00405600..0x00405790 (after Lobe's, before CBrainLayoutPage's).
#include <windows.h>
#include "brain_lobes.h"
#include "macro_reply.h"

// RE_CLASS(BrainLobes)
// RE_HOOK(Read, 0x00405600)
// RE_HOOK(GetLobeName, 0x00405640)
// RE_HOOK(HitTest, 0x00405720)

// String table: the names of the game's ten fixed lobes, in lobe-number order, and the name of any other lobe.
static const UINT IDS_PERCEPTION_LOBE = 0xc8;  // "Perception lobe"
static const UINT IDS_DRIVES_LOBE = 0xc9;      // "Drives lobe"
static const UINT IDS_STIM_SOURCE_LOBE = 0xca; // "Stim source lobe"
static const UINT IDS_VERB_LOBE = 0xcb;        // "Verb lobe"
static const UINT IDS_NOUN_LOBE = 0xcc;        // "Noun lobe"
static const UINT IDS_SENSE_LOBE = 0xcd;       // "Sense lobe"
static const UINT IDS_DECISION_LOBE = 0xce;    // "Decision lobe"
static const UINT IDS_ATTENTION_LOBE = 0xcf;   // "Attention lobe"
static const UINT IDS_CONCEPT_LOBE = 0xd0;     // "Concept lobe"
static const UINT IDS_REGULATOR_LOBE = 0xd1;   // "Regulator"
static const UINT IDS_MUTANT_LOBE = 0xd2;      // "Mutant lobe"
static const int kNamedLobes = 10;

// Reads the game's "lobe" reply: the lobe count, then that many lobes.
// 0x00405600
void BrainLobes::Read(LPCSTR* cursor)
{
    int count = ReadReplyInt(cursor);
    if (count < 0)
        count = 0;
    // FIXED (was ORIGINAL BUG): clamp stored count to kMaxLobes and discard any excess lobes so malformed replies cannot write past m_lobes
    m_count = count < kMaxLobes ? count : kMaxLobes;
    for (int i = 0; i < count; i++) {
        if (i < kMaxLobes) {
            m_lobes[i].Read(cursor);
        } else {
            Lobe discard;
            discard.Read(cursor);
        }
    }
}

// The lobe's display name from the string table ("Mutant lobe" for any number past the ten standard lobes).
// 0x00405640
CString BrainLobes::GetLobeName(int lobe) const
{
    CString name;
    UINT names[kNamedLobes] = {IDS_PERCEPTION_LOBE, IDS_DRIVES_LOBE, IDS_STIM_SOURCE_LOBE, IDS_VERB_LOBE, IDS_NOUN_LOBE,
                               IDS_SENSE_LOBE, IDS_DECISION_LOBE, IDS_ATTENTION_LOBE, IDS_CONCEPT_LOBE, IDS_REGULATOR_LOBE};
    // FIXED (was ORIGINAL BUG): check both lower and upper bounds before indexing names[]
    name.LoadString(lobe >= 0 && lobe < kNamedLobes ? names[lobe] : IDS_MUTANT_LOBE);
    return CString(name);  // MSVC 5 has no NRVO: a copy (#535), then ~CString of name (#800)
}

// The first lobe whose rectangle holds grid cell (x, y), or -1; neuron (when not NULL) gets the cell's neuron number in
// that lobe (row by row).
// 0x00405720
int BrainLobes::HitTest(int x, int y, int* neuron) const
{
    for (int i = 0; i < m_count; i++) {
        const Lobe& lobe = m_lobes[i];
        if (x >= lobe.m_x && x < lobe.m_x + lobe.m_width && y >= lobe.m_y && y < lobe.m_y + lobe.m_height) {
            if (neuron != NULL)
                *neuron = (y - lobe.m_y) * lobe.m_width + x - lobe.m_x;
            return i;
        }
    }
    return -1;
}
