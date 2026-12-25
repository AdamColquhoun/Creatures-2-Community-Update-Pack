// Creature: a living norn, grendel or ettin (Creatures2.exe). Class declaration: src/creature.h.
//
// This file holds the creature's "mind and senses" side: hearing and learning words, speaking, reacting to
// stimuli, choosing what to look at and what to do, sleeping, fainting, growing up, dying, breeding, and saving
// itself. The body (limbs, poses, walking) is the Skeleton base class (src/skeleton.cpp); the brain is CBrain
// (src/brain.cpp) and the blood chemistry CBiochemistry (src/biochemistry.cpp). The game ticks creatures through
// SFCDoc (src/sfc_doc.cpp), which calls the Step... functions here.
//
// Field names such as m_value44e4 are offsets in the original object; their meaning, as far as the code shows it:
//   m_value44e4  dead (0xff) / alive (0)          m_value352  asleep           m_value354  unconscious
//   m_value44d4  instincts still to process        m_value1a9c current action    m_value1a9e current involuntary action
//   m_value44dc  fertile (holds its own moniker)   m_value44e0 pregnant (the child genome's moniker)
//   m_value218   the creature's moniker (genome)   m_value21c / m_value220  mother's / father's moniker
//   m_carried    the object the creature is attending to ("it"), by handle; not necessarily held
//   m_slots      one attention slot per genus index (0 .. 39): the object or place of that kind it knows about
// The 17 drives (m_drives) are numbered as in the game's drive list. The code here itself shows: 2 hunger (Hear08
// suggests "get" + object word 6), 6 sleepiness (Blink), 7 loneliness ("approach" + own kind), 8 crowding
// ("retreat" from own kind), 9 fear ("retreat"), 11 anger (the threat level), 15 thirst ("get" + object word 7).
// Other drive names in comments are best guesses.
#include <windows.h>
#include <mbstring.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "creature.h"
#include "blackboard.h"
#include "pointer_tool.h"
#include "random.h"
#include "file_path.h"
#include "map_data.h"
#include "world_geometry.h"
#include "room.h"
#include "game_log.h"
#include "word_list.h"
#include "genome.h"
#include "instinct.h"
#include "simple_object.h"
#include "macro.h"
#include "biochemistry.h"
#include "score.h"

// Appends src to dst without exceeding dstSize bytes (always NUL-terminated).
static void AppendStr(char* dst, size_t dstSize, const char* src)
{
    if (dst == NULL || dstSize == 0 || src == NULL) {
        return;
    }
    size_t len = strlen(dst);
    if (len + 1 >= dstSize) {
        return;
    }
    lstrcpynA(dst + len, src, (int)(dstSize - len));
}

// Appends a creature's spoken name and a space to a bounded buffer.
static void AppendSpokenName(char* dst, size_t dstSize, const char* spoken)
{
    AppendStr(dst, dstSize, spoken);
    AppendStr(dst, dstSize, " ");
}

// Appends a random "very" adjective (entries 77 .. 81) and a trailing space when non-empty.
static void AppendVeryWord(char* dst, size_t dstSize, const CreatureEntry38* entries)
{
    const char* adj = entries[77 + RandomRange(5)].m_spoken;
    if (adj[0] != '\0') {
        AppendStr(dst, dstSize, adj);
        AppendStr(dst, dstSize, " ");
    }
}

// RE_CLASS(Creature)
// RE_HOOK(AgeUp, 0x00418190)
// RE_HOOK(SetInstantGoal, 0x00415980)
// RE_HOOK(ClearDecision, 0x00410fd0)
// RE_HOOK(ChooseGait, 0x00410f80)
// RE_HOOK(SendToKit, 0x00418270)
// RE_HOOK(ForgetObject, 0x00415d90)
// RE_HOOK(ClearBrainStates, 0x004159d0)
// RE_HOOK(Notice, 0x004167d0)
// RE_HOOK(SayWord, 0x004153b0)
// RE_HOOK(Mate, 0x00416e40)
// RE_HOOK(PerformAction, 0x00415500)
// RE_HOOK(Step416810, 0x00416810)
// RE_HOOK(Step416fc0, 0x00416fc0)
// RE_HOOK(Step415a20, 0x00415a20)
// RE_HOOK(Step416010, 0x00416010)
// RE_HOOK(AppendStatus, 0x004184c0)
// RE_HOOK(Conceive, 0x00416f40)
// RE_HOOK(Step412620, 0x00412620)
// RE_HOOK(Step412770, 0x00412770)
// RE_HOOK(Step4126c0, 0x004126c0)
// RE_HOOK(Step415d00, 0x00415d00)
// RE_HOOK(GetProximity, 0x00412dd0)
// RE_HOOK(IsTouching, 0x00412e90)
// RE_HOOK(AttendDropped, 0x004166f0)
// RE_HOOK(SetUnconscious, 0x004179a0)
// RE_HOOK(SetAsleep, 0x00417810)
// RE_HOOK(Step415e30, 0x00415e30)
// RE_HOOK(SetName, 0x00410db0)
// RE_HOOK(SetRecord, 0x00410e80)
// RE_HOOK(LearnAllWords, 0x00413e20)
// RE_HOOK(DropAll, 0x00410ff0)
// RE_HOOK(Handle14, 0x00412f20)
// RE_HOOK(Handle18, 0x00412f60)
// RE_HOOK(Handle1c, 0x00412fa0)
// RE_HOOK(Handle28, 0x00412fe0)
// RE_HOOK(Handle2c, 0x004135e0)
// RE_HOOK(Handle30, 0x00413650)
// RE_HOOK(Handle34, 0x004136d0)
// RE_HOOK(Handle38, 0x00413700)
// RE_HOOK(LearnWord, 0x00413980)
// RE_HOOK(BabyTalk, 0x00413b40)
// RE_HOOK(Pronounce, 0x00413cd0)
// RE_HOOK(Say, 0x00415480)
// RE_HOOK(Drop, 0x004177f0)
// RE_HOOK(Kill, 0x00418b30)
// RE_HOOK(RefersTo, 0x00418470)
// RE_HOOK(Forget, 0x00418bd0)
// RE_HOOK(UpdateLimits, 0x00418e40)
// RE_HOOK(Slotf4, 0x00411530)
// RE_HOOK(IsNorn, 0x00418c30)
// RE_HOOK(IsUnborn, 0x00418c70)
// RE_HOOK(GetMusicMood, 0x00418ca0)
// RE_HOOK(GetMusicThreat, 0x00418d20)
// RE_HOOK(GetChemical72, 0x00418e30)
// RE_HOOK(Unregister, 0x00410d30)
// RE_HOOK(AttachToPointer, 0x00413390)
// RE_HOOK(FollowPointerPosition, 0x00413560)
// RE_HOOK(Handle20, 0x00413020)
// RE_HOOK(Handle24, 0x00413240)
// RE_HOOK(Slot5c, 0x004133d0)
// RE_HOOK(FindFloorTop, 0x004134a0)
// RE_HOOK(Hear, 0x00414090)
// RE_HOOK(Stimulate, 0x004156c0)
// RE_HOOK(StimulateGenus, 0x00415720)
// RE_HOOK(React, 0x00415760)
// RE_HOOK(Instruct, 0x00414480)
// RE_HOOK(Hear4b, 0x00414550)
// RE_HOOK(Attend, 0x00416740)
// RE_HOOK(AppendName, 0x00414770)
// RE_HOOK(SayTimed, 0x004153f0)
// RE_HOOK(Hear4c, 0x004147d0)
// RE_HOOK(Hear08, 0x00414a00)
// RE_HOOK(Slot98, 0x004129a0)
// RE_HOOK(Slot9c, 0x00412b30)
// RE_HOOK(CanSee, 0x00412c90)
// RE_HOOK(Blink, 0x00412830)
// RE_HOOK(UpdateExpression, 0x004128a0)
// RE_HOOK(ChooseExpression, 0x004128e0)
// RE_HOOK(CanSeeObject, 0x00412bb0)
// RE_HOOK(UpdateSound, 0x00411f70)
// RE_HOOK(UpdateSenses, 0x00416aa0)
// RE_HOOK(Slotdc, 0x004123f0)
// RE_HOOK(Die, 0x00417b60)
// RE_HOOK(ReleaseAttachments, 0x00417ca0)
// RE_HOOK(Develop, 0x004176d0)
// RE_HOOK(ExpressGenes, 0x00411850)
// RE_HOOK(Slot8c, 0x00417f10)
// RE_HOOK(Init, 0x004110d0)
// RE_HOOK(Register, 0x00410d10)
// RE_HOOK(GetLocusAddress, 0x00411bc0)
// RE_HOOK(WriteGenomes, 0x004180a0)
// RE_HOOK(ReadGenomes, 0x00417d10)
// RE_HOOK(CountGenes, 0x004182c0)
// RE_HOOK(CreateObject, 0x0040e890)
// RE_HOOK(GetRuntimeClass, 0x0040e8f0)
// RE_HOOK(~Creature, 0x004115e0)
// RE_HOOK(Creature, 0x004112e0)
// RE_HOOK(SetWord, 0x0040f4e0)
// RE_HOOK(InitRegister, 0x004116d0)
// RE_HOOK(InitVocabulary, 0x00413730)
// RE_HOOK(Creature, 0x00417390)
// RE_HOOK(Serialize, 0x0040f9c0)

// Message 0 (activate 1): the creature's event 1 script runs, with the sender as its source. Ignored when dead.
// (Object::Dispatch in src/object.h maps message numbers to these handlers.)
// 0x00412f20
void Creature::Handle14(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    if (m_value44e4 == 0) {
        Object* from = FindByHandle(m[0]);
        if (from != NULL) {
            SendEvent(1, from, TRUE, 0, 0);
        }
    }
}

// Message 1 (activate 2): the creature's event 2 script runs. Ignored when dead.
// 0x00412f60
void Creature::Handle18(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    if (m_value44e4 == 0) {
        Object* from = FindByHandle(m[0]);
        if (from != NULL) {
            SendEvent(2, from, TRUE, 0, 0);
        }
    }
}

// Message 2 (deactivate): the creature's event 0 script runs. Ignored when dead.
// 0x00412fa0
void Creature::Handle1c(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    if ((BYTE)m_value44e4 == 0) {
        Object* from = FindByHandle(m[0]);
        if (from != NULL) {
            SendEvent(0, from, TRUE, 0, 0);
        }
    }
}

// Message 3 (hit): the creature's event 3 script runs. Ignored when dead.
// 0x00412fe0
void Creature::Handle28(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    // RECONSTRUCTION NOTE: m_value44e4 (+0x44e4, the dead flag) is read as a single byte here and in Handle1c, as
    // the original does; the other handlers compare the whole field.
    if ((BYTE)m_value44e4 == 0) {
        Object* from = FindByHandle(m[0]);
        if (from != NULL) {
            SendEvent(3, from, TRUE, 0, 0);
        }
    }
}

// Message 6 ("hear this"): the creature listens to what the sender said. From the hand it is the line the
// player typed; from another creature it is one of that creature's vocabulary words (message[3] is the entry).
// 0x004135e0
void Creature::Handle2c(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    if (m_value44e4 == 0) {
        Object* from = FindByHandle(m[0]);
        if (from != NULL) {
            if (from == g_pointer) {
                Hear(from, static_cast<PointerTool*>(g_pointer)->m_text);
                return;
            }
            // LOGIC NOTE: a creature is heard saying the word as it was taught (m_word), not its own baby-talk
            // pronunciation, so creatures pass on correct words to each other.
            if (HIBYTE(from->m_classifier.m_ids) == 4 && m[3] < 86) {  // family 4: a creature
                Hear(from, (const char*)&static_cast<Creature*>(from)->m_entries[m[3]]);
            }
        }
    }
}

// Message 7 ("learn this word"): from a blackboard, its current word; from another creature, one of its
// vocabulary entries. Either way LearnWord does the teaching.
// 0x00413650
void Creature::Handle30(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    if (m_value44e4 == 0) {
        Object* from = FindByHandle(m[0]);
        if (from != NULL) {
            if (from->m_classifier.m_ids == 0x0303) {  // a blackboard (family 3, genus 3)
                Blackboard* board = static_cast<Blackboard*>(from);
                int current = board->m_vars[0];
                if (current >= 0 && current < 48) {
                    LearnWord(board->m_words[current], board->GetWordId(), from);
                }
                return;
            }
            if (HIBYTE(from->m_classifier.m_ids) == 4 && m[3] < 86) {
                LearnWord((const char*)&static_cast<Creature*>(from)->m_entries[m[3]], (int)m[3], from);
            }
        }
    }
}

// Message 10: the creature's event 10 script runs. Unlike the others this works even for a dead creature.
// 0x004136d0
void Creature::Handle34(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from != NULL) {
        SendEvent(10, from, TRUE, 0, 0);
    }
}

// Message 11: the creature's event 11 script runs, also for a dead creature.
// 0x00413700
void Creature::Handle38(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from != NULL) {
        SendEvent(11, from, TRUE, 0, 0);
    }
}

// 0x00470ef8 / 0x00470f04 the vowels and the consonants BabyTalk splits words with
static const char g_vowels[] = "aeiouAEIOU";
static const char g_consonants[] = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
// 0x00470f30 Pronounce's sound changes: a spelling and what a young creature says instead
const char g_soundChanges[18][2][4] = {{"ph", "f"}, {"ss", "s"}, {"sh", "th"}, {"s", "th"}, {"th", "d"}, {"j", "d"},
                                       {"r", "w"}, {"ion", "un"}, {"in", "im"}, {"nn", "n"}, {"rr", "r"}, {"ea", "ee"},
                                       {"ai", "ay"}, {"v", "w"}, {"ck", "k"}, {"ng", "nk"}, {"oa", "ow"}, {"or", "aw"}};

// Teaches the creature a word for vocabulary entry `id`. Hearing the word it already has makes it stronger (and
// clearer to say); hearing a different word weakens the old one until the new word replaces it in baby talk.
// The creature then repeats the word aloud when it changed, when taught by the hand, or 1 time in 6.
// 0x00413980
void Creature::LearnWord(const char* word, int id, Object* from)
{
    if (m_value352 != 0 || m_value354 != 0 || m_value44e4 != 0 || word == NULL || id < 0 || id >= 86) {
        return;
    }
    CreatureEntry38& entry = m_entries[id];
    int before = entry.m_strength;
    if (_mbsicmp((const unsigned char*)word, (const unsigned char*)entry.m_word) == 0) {
        // the same word again: known better; from 80 the pronunciation improves, from 160 it is said correctly
        UINT strength = (BYTE)entry.m_strength + 60;
        if (strength > 0xff) {
            strength = 0xff;
        }
        entry.m_strength = strength & 0xff;
        if ((strength & 0xff) > 0x4f) {
            Pronounce(id);
        }
        if (entry.m_strength > 0x9f) {
            lstrcpynA(entry.m_spoken, entry.m_word, sizeof(entry.m_spoken));
        }
    } else {
        // a different word for the same thing: the old one fades by 45 (not below 0)
        UINT strength = (BYTE)entry.m_strength - 0x2d;
        entry.m_strength = strength & ((int)strength < 0 ? 0 : 0xffffffff) & 0xff;  // branch-free clamp at 0
    }
    if (entry.m_strength < 1) {
        // the old word is forgotten: the new one takes its place, in baby talk, at strength 60
        // FIXED (was ORIGINAL BUG): bound the copy to sizeof(entry.m_word) (25 bytes) so long typed words cannot
        // overrun into m_spoken.
        lstrcpynA(entry.m_word, word, sizeof(entry.m_word));
        BabyTalk(id);
        entry.m_strength = 60;
    }
    if (from == g_pointer || before != entry.m_strength || RandomRange(6) == 0) {
        Say(entry.m_spoken);
    }
    if (from == g_pointer && id >= 16 && id < 56 && m_brain != NULL) {
        m_brain->AddToOutput(2, id - 16, 30);  // taught by the hand: the object's attention cell (object words are 16 +)
    }
}

// Makes the baby-talk version of vocabulary entry `id`: the start of the word up to its first vowel sound,
// doubled when short ("ball" -> "baba"). Falls back to Pronounce when nothing is left.
// 0x00413b40
void Creature::BabyTalk(int id)
{
    if (id < 0 || id >= 86) {
        return;
    }
    char* word = m_entries[id].m_word;
    char* spoken = m_entries[id].m_spoken;

    if (*word == '\0') {
        spoken[0] = '\0';
        return;
    }

    // Find the cut: a word starting with consonants is kept up to and including its first vowel; a word starting
    // with vowels is kept up to the end of that vowel group plus one consonant.
    // FIXED (was ORIGINAL BUG): check *cut != '\0' before calling _mbschr (since _mbschr matches the terminating
    // NUL), so all-vowel or no-vowel words never scan past the end of m_word.
    const unsigned char* cut = (const unsigned char*)word;
    if (_mbschr((const unsigned char*)g_vowels, *cut) == NULL) {
        while (*cut != '\0' && _mbschr((const unsigned char*)g_vowels, *cut) == NULL) {
            cut = _mbsinc(cut);
        }
        if (*cut != '\0') {
            cut = _mbsinc(cut);
        }
    } else {
        while (*cut != '\0' && _mbschr((const unsigned char*)g_vowels, *cut) != NULL) {
            cut = _mbsinc(cut);
        }
        if (*cut != '\0' && _mbschr((const unsigned char*)g_consonants, *cut) != NULL) {
            cut = _mbsinc(cut);
        }
    }

    // FIXED (was ORIGINAL BUG): copy each character before advancing the pointers so the first character of m_spoken
    // is written properly rather than keeping whatever old character was there before.
    const unsigned char* src = (const unsigned char*)word;
    unsigned char* dst = (unsigned char*)spoken;
    unsigned char* dstEnd = dst + sizeof(m_entries[id].m_spoken) - 1;
    while (src < cut && *src != '\0' && dst < dstEnd) {
        const unsigned char* next = _mbsinc(src);
        size_t charLen = (size_t)(next - src);
        if (dst + charLen > dstEnd) {
            break;
        }
        memcpy(dst, src, charLen);
        dst += charLen;
        src = next;
    }
    *dst = '\0';

    // double it when short: up to 2 characters for a word under 6 letters, up to 4 for a longer word
    size_t wordLen = strlen(word);
    size_t spokenLen = strlen(spoken);
    if ((wordLen < 6 && spokenLen <= 2) || (wordLen >= 6 && spokenLen <= 4)) {
        char local_c[12];
        lstrcpynA(local_c, spoken, sizeof(local_c));
        AppendStr(spoken, sizeof(m_entries[id].m_spoken), local_c);
    }
    if (*spoken == '\0') {  // nothing usable: fall back to the simple sound changes
        Pronounce(id);
    }
}

// Makes the young-creature pronunciation of entry `id`: the word with the first matching sound change from
// g_soundChanges ("sh" -> "th", "r" -> "w", ...).
// 0x00413cd0
void Creature::Pronounce(int id)
{
    if (id < 0 || id >= 86) {
        return;
    }
    const int kSoundChanges = sizeof(g_soundChanges) / sizeof(g_soundChanges[0]);
    // LOGIC NOTE: the table is tried in order, so "ss" and "sh" are checked before the single "s".
    char* spoken = m_entries[id].m_spoken;
    lstrcpynA(spoken, m_entries[id].m_word, sizeof(m_entries[id].m_spoken));
    // only the first sound change found in the word applies
    for (int i = 0; i < kSoundChanges; i++) {
        const char* spelling = g_soundChanges[i][0];
        unsigned char* at = _mbsstr((const unsigned char*)spoken, (const unsigned char*)spelling);
        if (at == NULL) {
            continue;
        }
        char result[32];
        size_t prefixLen = (size_t)((const char*)at - spoken);
        if (prefixLen >= sizeof(result)) {
            prefixLen = sizeof(result) - 1;
        }
        memcpy(result, spoken, prefixLen);
        result[prefixLen] = '\0';
        AppendStr(result, sizeof(result), g_soundChanges[i][1]);
        AppendStr(result, sizeof(result), (const char*)at + strlen(spelling));
        lstrcpynA(spoken, result, sizeof(m_entries[id].m_spoken));
        break;
    }
}

// The creature says the text: its voice plays the syllables (when sound is on) and a speech bubble shows it.
// 0x00415480
void Creature::Say(const char* text)
{
    if (text == NULL) {
        return;
    }
    if (*reinterpret_cast<int*>(g_app + 0xc4) != 0 && m_voice.SetSentence(text)) {  // g_app + 0xc4: sound on
        int sound;
        int delay;
        while (m_voice.NextSound(&sound, &delay)) {
            PlaySound((unsigned int)sound, delay);
        }
    }
    MakeBubble(text, 0x14, FALSE, 0, 0x238c);  // shown for 20 ticks (two seconds)
}

extern unsigned char* g_doc;  // 0x00481e04 the SFCDoc

// Called when the creature is let go of: the normal drop, then an immediate position update and a redraw.
// 0x004177f0
void Creature::Drop()
{
    Object::Drop();
    Update(FALSE);
    g_mainView->Redraw();
}

// Removes the creature from the world: its queued messages are dropped, it is deselected, the 'zzz', stars and
// bubbles attached to it are killed, and it leaves the creature lists.
// 0x00418b30
void Creature::Kill()
{
    Object::Kill();
    ForgetObjectMessages(this);
    if (reinterpret_cast<Creature*>(g_macroTarget) == this) {
        reinterpret_cast<SFCDoc*>(g_doc)->SelectCreature(NULL, TRUE);
    }
    if (m_object440c != NULL) {
        m_object440c->SendEvent(0, m_object440c, FALSE, 0, 0);
        m_object440c->Kill();
        m_object440c = NULL;
    }
    if (m_object4410 != NULL) {
        m_object4410->Kill();
        m_object4410 = NULL;
    }
    if (m_object4414 != NULL) {
        m_object4414->Kill();
        m_object4414 = NULL;
    }
    Unregister();
}

// Whether the creature holds a reference to the object (its attachments, its body's references, or one of its
// 40 attention slots). The world uses this before deleting an object.
// 0x00418470
BOOL Creature::RefersTo(Object* object)
{
    if (object == NULL) {
        return FALSE;
    }
    if (m_object440c != object && !Skeleton::RefersTo(object) && m_object4410 != object) {
        for (int i = 0; m_slots[i].m_value00 != (int)object->m_handle;) {
            i++;
            if (i > 39) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Clears every reference the creature holds to an object that is about to be deleted.
// 0x00418bd0
void Creature::Forget(Object* object)
{
    if (object == NULL) {
        return;
    }
    Skeleton::Forget(object);
    for (int i = 0; i < 40; i++) {
        if (m_slots[i].m_value00 == (int)object->m_handle) {
            m_slots[i].m_value00 = 0;
        }
    }
    if (object == m_object440c) {
        m_object440c = NULL;
    }
    if (object == m_object4410) {
        m_object4410 = NULL;
    }
}

// Recomputes the creature's limits and remembers its current room. A living norn also marks the room it is in
// (SetValue54cTo1), apparently so the game knows norns have visited it.
// 0x00418e40
void Creature::UpdateLimits()
{
    Object::UpdateLimits();
    m_point258.x = m_x;
    m_point258.y = m_y;
    m_room260 = g_map->RoomAt(m_point258.x, m_y);
    if (m_value1ec != NULL) {
        if (IsNorn() && m_value44e4 == 0) {
            m_value1ec->SetValue54cTo1();
        }
    }
}

// Only lets the body's version answer when the attended object is near (within 55 pixels across); otherwise -1.
// 0x00411530
int Creature::Slotf4(BOOL low)
{
    if (WorldDeltaX(m_x, m_carryX, TRUE) < 55) {
        return Skeleton::Slotf4(low);
    }
    return -1;
}

// TRUE for a norn (genus 1). A document flag at +0x1e0 makes every creature count as a norn.
// 0x00418c30
BOOL Creature::IsNorn()
{
    CClassifier classifier = GetClassifier();
    if (LOBYTE(classifier.m_ids) == 1 ||
        *reinterpret_cast<const int*>(reinterpret_cast<const unsigned char*>(g_doc) + 0x1e0) != 0) {
        return TRUE;
    }
    return FALSE;
}

// Takes the creature out of both creature lists and rebuilds the creature menu.
// 0x00410d30
void Creature::Unregister()
{
    int i = 0;
    if (0 < g_creatures.GetSize()) {
        do {
            if (g_creatures.GetAt(i) == this) {
                g_creatures.RemoveAt(i, 1);
                break;
            }
            i = i + 1;
        } while (i < g_creatures.GetSize());
    }
    i = 0;
    if (0 < g_creatureList.GetSize()) {
        while (g_creatureList.GetAt(i) != this) {
            i = i + 1;
            if (g_creatureList.GetSize() <= i) {
                UpdateCreatureMenu();
                return;
            }
        }
        g_creatureList.RemoveAt(i, 1);
    }
    UpdateCreatureMenu();
    return;
}

// The creature is picked up by the hand: it stops falling, is drawn on top of everything and follows the mouse.
// 0x00413390
void Creature::AttachToPointer()
{
    RemoveFromUpdateList();
    m_value14 = 1;               // movement mode 1: held by the hand
    m_value2c = NULL;
    m_body->m_field0c = 9999;    // drawing plane: in front of everything
    UpdateLimits();
    LimbPlanes();
    FollowPointerPosition();
}

// Moves the held creature to the mouse position, so it dangles from the hand.
// 0x00413560
void Creature::FollowPointerPosition()
{
    if (g_mainView->m_valuef0 != 0) {
        g_mainView->m_valuef0 = 0;
        PostObjectMessage(this, this, 5, 0, 0, 0);
    }
    int x, y;
    g_mainView->GetPointerPosition(&x, &y);
    Slot78(x, y + Slotac());
    static_cast<SimpleObject*>(g_pointer)->FollowPointer();
}

// Message 4 (pick up). From a vehicle (flag 8) the creature climbs in and is placed inside it.
// From the hand: normally a click just selects a norn; with the app's pick-up switch on, or in a type 2 room
// (apparently water) when not in a vehicle, the hand picks the creature up instead.
// 0x00413020
void Creature::Handle20(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    Object* from = FindByHandle(m[0]);
    if (from == NULL) {
        return;
    }
    if (from->m_flags & 8) {  // flag 8: the sender is a vehicle; the creature gets in
        if (m_value14 == 1) {
            PostObjectMessage(g_pointer, g_pointer, 4, 0, 0, 0);
            if (g_object4805b8 == this) {
                g_object4805b8 = NULL;
            }
        }
        m_lastRect = m_rect;
        m_body->m_field0c = from->GetCompoundPlane();
        m_value14 = 3;           // movement mode 3: riding in a vehicle
        m_value2c = from;
        UpdateLimits();
        if (m_y < m_value28) {
            AddToUpdateList();
        } else {
            m_y = m_value28;
        }
        // m_value1c .. m_value24 are the limits UpdateLimits just set (the vehicle's inside): wholly outside, the
        // creature is centred; overlapping an edge, it is shifted back inside
        RECT bound;
        GetBound(&bound);
        if ((bound.left < m_value1c && bound.right < m_value1c) ||
            (bound.left > m_value24 && bound.right > m_value24)) {
            m_x = (m_value24 + m_value1c) / 2;
        } else if (bound.left < m_value1c && bound.right > m_value1c) {
            m_x += m_value1c - bound.left;
        } else {
            m_x += m_value24 - bound.right;
        }
        m_point258.x = m_x;
        m_point258.y = m_y;
        m_room260 = g_map->RoomAt(m_point258.x, m_y);
        Update(TRUE);
        DirtyRects();
        m_value344 = 0;
    }
    int type;
    if (m_room26c == NULL) {
        type = -1;
    } else {
        type = *m_room26c->GetType();
    }
    if (from == g_pointer) {
        // g_app + 200 appears to be a "creatures can be picked up" switch; room type 2 appears to be water
        if (*(int*)(g_app + 200) == 0 && (type != 2 || m_value14 == 3)) {
            if (IsNorn()) {
                reinterpret_cast<SFCDoc*>(g_doc)->SelectCreature(this, TRUE);
            }
        } else {
            AttachToPointer();
            g_object4805b8 = this;
            m_value2c = g_pointer;
            PostObjectMessage(this, g_pointer, 5, 0, 0, 0);
            SendEvent(4, from, FALSE, 0, 0);
            g_mainView->SetRedrawMode(FALSE);
        }
    }
}

// Message 5 (drop / put down). Held by the hand: dropped where it is if the room allows it, else the
// hand plays a refusal sound. Otherwise the creature leaves its vehicle.
// 0x00413240
void Creature::Handle24(void* message)
{
    DWORD* m = static_cast<DWORD*>(message);
    CPoint position = GetPosition();
    CRoom* room = g_map->RoomAt(position.x, position.y);
    if (m_value14 == 1) {
        if (room != NULL && (room->IsValue54cSet() || *(int*)(g_app + 200) != 0) && room->m_value568 != 0) {
            m_value214 = 0;
            Object* from = FindByHandle(m[0]);
            if (from != NULL) {
                Slot5c(from);
            }
            PostObjectMessage(g_pointer, g_pointer, 4, 0, 0, 0);
            g_object4805b8 = NULL;
            m_value2c = NULL;
            LimbPlanes();
            return;
        }
        m_value214 = 5;  // for 5 ticks Slot98 reports "nothing here", so the refused drop is not repeated at once
        g_object480030 = this;
        g_pointer->PlaySound(0x6c637865, 0);  // the sound 'excl' (the four bytes in memory order)
        // FIXED (was ORIGINAL BUG): check `room != NULL` before dereferencing `room->m_value568`.
    } else if (room != NULL && room->m_value568 != 0) {
        m_lastRect = m_rect;
        m_body->m_field0c = m_value254;
        m_value14 = 0;
        m_value2c = NULL;
        UpdateLimits();
        if (m[3] != 0) {
            AddToUpdateList();
            LimbPlanes();
            return;
        }
    }
    LimbPlanes();
}

// Puts the creature down after `object` let go of it: onto a vehicle under it, or on the floor with the
// hand's throw speed.
// 0x004133d0
void Creature::Slot5c(Object* object)
{
    Slota0();
    m_value2c = NULL;
    Object* under = FindObjectUnder(8, 8);  // a vehicle (flag 8) under the creature
    if (under != NULL) {
        PostObjectMessage(under, this, 4, 0, 0, 0);  // message 4 (pick up) from the vehicle: it takes the creature in
    } else {
        int top = m_y;
        FindFloorTop(&top);
        if (top != m_y) {
            Slot78(m_x, top);
        }
        m_value14 = 0;
        m_body->m_field0c = m_value254;
        UpdateLimits();
        AddToUpdateList();
        CPoint velocity = g_mainView->GetScrollVelocity();
        m_velocity.x = velocity.x;
        m_velocity.y = velocity.y;
    }
    SendEvent(5, object, FALSE, 0, 0);
}

// Finds where the creature would land in its room. Returns TRUE and sets *top to just above the floor when the
// floor is solid enough for it; otherwise returns whether the room is not of type 0.
// 0x004134a0
BOOL Creature::FindFloorTop(int* top)
{
    RECT bound;
    GetBound(&bound);
    BOOL above = FALSE;
    CPoint position = GetPosition();
    CRoom* room = g_map->RoomAt(position.x, position.y);
    if (room == NULL) {
        return position.y != 0;
    }
    BOOL hasFloor;
    int floor = room->GetFloorY(position.x, position.y, &above, &hasFloor);
    int type = room->m_value568;
    if (type == 1 && !above && hasFloor) {
        // the floor's permeability (GetValue70) against what the creature can pass (m_value1e4): solid enough to stand on
        if ((BYTE)*room->GetValue70() < (BYTE)m_value1e4) {
            *top = floor - 1;
            return TRUE;
        }
    }
    return type != 0;
}

// The creature hears a sentence. Each word is looked up in its vocabulary and sorted into its own name, an
// object word or a verb; unknown words are learnt as the name of what it is looking at. It then reacts with a
// stimulus and passes the instruction (object + verb) to its brain. A few verbs act at once (see the switch).
// 0x00414090
void Creature::Hear(Object* from, const char* text)
{
    const int kWords = sizeof(m_entries) / sizeof(m_entries[0]);
    const int kName = 16;          // the creature's name
    const int kFirstObject = 0x11; // 0x11 .. 0x37: the object words (genus index + 16), the rest are verbs
    const int kLastObject = 0x37;
    int name = -1;
    int object = -1;
    int verb = -1;
    int objectId = -1;
    int verbId = -1;
    UINT objectStrength = 0xb4;
    UINT verbStrength = 0xb4;

    if (from == NULL || text == NULL || *text == '\0') {
        return;
    }
    Object* carried = NULL;
    if (m_carried != 0) {
        carried = FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
        }
    }

    // every word: the known ones sorted into name / object / verb, the unknown ones learnt
    // FIXED (was ORIGINAL BUG): split a local copy of `text` instead of mutating the caller's const buffer (so
    // PointerTool::m_text is preserved intact for every creature that hears it).
    char copy[512];
    lstrcpynA(copy, text, sizeof(copy));
    unsigned char* word = (unsigned char*)copy;
    for (;;) {
        unsigned char* next = word;
        while (*next != '\0' && *next != ' ') {
            next = _mbsinc(next);
        }
        if (*next == '\0') {
            next = NULL;
        } else {
            *next = '\0';
        }

        int i = 0;
        for (; i < kWords; i++) {
            if (_mbsicmp(word, (const unsigned char*)m_entries[i].m_word) == 0 ||
                _mbsicmp(word, (const unsigned char*)m_entries[i].m_spoken) == 0) {
                break;
            }
        }
        if (i == kWords) {
            // unknown: from the hand with nothing attended it becomes the creature's name, else the attended object's
            if (carried == NULL) {
                if (from == g_pointer) {
                    LearnWord((const char*)word, kName, from);
                }
            } else {
                LearnWord((const char*)word, carried->GetGenusIndex() + kName, from);
            }
        } else if (i == kName) {
            name = kName;
        } else if (kFirstObject <= i && i <= kLastObject) {
            object = i;
        } else {
            verb = i;
        }

        if (next == NULL) {
            break;
        }
        word = _mbsinc(next);
    }

    // stimulus 9: heard nonsense; 10: spoken to by the hand; 11: spoken to by a creature
    if (name == -1 && object == -1 && verb == -1) {
        Stimulate(from, 9, 0xff);
    } else if (from == g_pointer) {
        Stimulate(from, 10, 0xff);
    } else if (HIBYTE(from->m_classifier.m_ids) == 4) {
        Stimulate(from, 11, 0xff);
    }

    if (carried == NULL) {
        if (name == kName && from == g_pointer) {
            LearnWord(m_entries[kName].m_word, kName, from);
        }
    } else if (object == carried->GetGenusIndex() + kName) {
        LearnWord(m_entries[object].m_word, object, from);
    }
    if (object != -1) {
        objectId = object - kName;
    } else if (name != -1 && verb == -1 && (from->m_flags & 0x10) == 0) {
        // called by name alone: the speaker is the object
        objectId = from->GetGenusIndex();
    }

    switch (verb) {
    case 8:  // "how do you feel?"
        // an inlined RandomRange(2): half the time the creature also looks at the speaker
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        if (((g_randomSeed >> 0x11) & 0x7fffc000) == 0 && (from->m_flags & 0x10) == 0) {
            objectId = from->GetGenusIndex();
        }
        Hear08();
        break;
    case 9:  // action word 9 always goes with object 0 (genus 0)
        objectId = 0;
        break;
    case 0x49:  // praise: stimulus 0x28 from the hand, 0x29 from a creature
        if (from == g_pointer) {
            Stimulate(from, 0x28, 0xff);
        } else {
            Stimulate(from, 0x29, 0xff);
        }
        break;
    case 0x4a:  // scolding: stimulus 0x2a from the hand, 0x2b from a creature
        if (from == g_pointer) {
            Stimulate(from, 0x2a, 0xff);
        } else {
            Stimulate(from, 0x2b, 0xff);
        }
        break;
    case 0x4b:
        objectId = Hear4b();
        verbStrength = 0xff;
        break;
    case 0x4c:
        Hear4c();
        break;
    }

    // only words 0 .. 15 are actions the brain can be told; verbId is never changed, so any other verb gives -1
    int heardVerb = verb >= 0 && verb <= 0xf ? verb : verbId;
    if (carried == from || name != -1) {
        objectStrength = 0xff;
        verbStrength = 0xff;
    }
    // the instruction is weaker for words the creature hardly knows
    if (object >= 0) {
        objectStrength = (BYTE)m_entries[object].m_strength * objectStrength >> 8;
    }
    if (verb >= 0) {
        verbStrength = (BYTE)m_entries[verb].m_strength * verbStrength >> 8;
    }
    Instruct(objectId, heardVerb, objectStrength, verbStrength);
}

// Gives the creature one of its 46 stimuli, coming from `from`, at the given strength.
// 0x004156c0
void Creature::Stimulate(Object* from, int stimulus, int strength)
{
    if (stimulus < 0 || stimulus >= 46) {
        return;
    }
    m_stimuli[stimulus].m_source = StimulusSource(from);
    m_stimuli[stimulus].m_creature = this;
    React(m_stimuli[stimulus], strength);
}

// Gives the creature one of its stimuli as if it came from any object of the given genus (no particular object).
// 0x00415720
void Creature::StimulateGenus(int genus, int stimulus, int strength)
{
    if (genus < 0 || genus >= 40 || stimulus < 0 || stimulus >= 46) {
        return;
    }
    m_stimuli[stimulus].m_source.m_genus = genus;
    m_stimuli[stimulus].m_creature = this;
    React(m_stimuli[stimulus], strength);
}

// Applies a stimulus: scales it by the strength, points the creature's attention slot at the source, feeds
// the brain's attention lobe (2) and sensory lobe (5), adds the stimulus chemicals to the bloodstream, and
// updates how the source's kind of object is associated with those chemicals (what the creature learns to want).
// 0x00415760
void Creature::React(Stimulus stimulus, int strength)
{
    if (m_value44e4 != 0) {
        return;
    }
    // flag 1: everything scaled by the strength (0 .. 255); flag 2: the strength picks the sensory cell instead
    if ((stimulus.m_flags & 1) != 0) {
        UINT scale;
        if (strength < 0x100) {
            scale = strength;
            if (strength < 0) {
                scale = 0;
            }
        } else {
            scale = 0xff;
        }
        scale &= 0xff;
        stimulus.m_significance = (BYTE)(stimulus.m_significance * scale >> 8);
        stimulus.m_intensity = (BYTE)(stimulus.m_intensity * scale >> 8);
        int n = 0;
        do {
            stimulus.m_amounts[n] = (BYTE)(stimulus.m_amounts[n] * scale >> 8);
            n++;
        } while (n < 4);
    } else {
        if ((stimulus.m_flags & 2) != 0) {
            stimulus.m_input += (BYTE)strength;
        }
    }
    // asleep or unconscious: only stimuli with flag 4 get through, at half strength
    if (m_value352 != 0 || m_value354 != 0) {
        if ((stimulus.m_flags & 4) == 0) {
            return;
        }
        stimulus.m_intensity >>= 1;
        stimulus.m_significance >>= 1;
    }
    // the attention slot of the source's kind remembers it: by handle, or by place when the source is hidden
    // (flag 0x10) or is the creature itself
    int genus = stimulus.m_source.m_genus;
    if (genus < 0 || genus >= 40) {
        return;
    }
    CreatureSlot14* slot = &m_slots[genus];
    if (stimulus.m_source.m_handle == m_handle) {
        slot->m_value00 = 0;
        if (stimulus.m_source.m_hidden == 0) {
            goto done_slot;
        }
    } else if (stimulus.m_source.m_hidden == 0) {
        slot->m_value00 = stimulus.m_source.m_handle;
        goto done_slot;
    }
    slot->m_value10 = 1;
    slot->m_value08 = stimulus.m_source.m_x;
    slot->m_value0c = stimulus.m_source.m_y;
done_slot:
    slot->m_value04 = stimulus.m_input;
    slot->m_value05 = stimulus.m_intensity;
    if (m_brain != NULL) {
        m_brain->AddToOutput(2, genus, stimulus.m_significance);
        // the sensory input only counts for the object attended to, or for a sourceless stimulus
        if (slot->m_value00 == (int)m_carried || slot->m_value00 == 0) {
            if (stimulus.m_input < 0x20) {
                m_brain->AddToOutput(5, stimulus.m_input, stimulus.m_intensity);
            }
        }
    }
    if (m_biochemistry != NULL) {
        int i = 0;
        do {
            int chemical = stimulus.m_chemicals[i];
            if (chemical != 0) {
                int amount = stimulus.m_amounts[i] + m_biochemistry->m_chemicals[chemical].concentration;
                if (0xff < amount) {
                    amount = 0xff;
                }
                m_biochemistry->m_chemicals[chemical].concentration = (BYTE)amount;
            }
            i++;
        } while (i < 4);
    }
    // learning: chemicals 0x23 .. 0x33 (one per drive; apparently the drive-reducing chemicals) update the
    // association of this kind of object with that drive, as a running average (4 parts old, 1 part new)
    if (stimulus.m_source.m_handle != m_handle) {
        int i = 0;
        do {
            int k = stimulus.m_chemicals[i] - 0x23;
            if (-1 < k) {
                if (k < 0x11) {
                    int* association = &m_associations[genus][k];
                    *association = (UINT)(stimulus.m_amounts[i] + *association * 4) / 5;
                }
            }
            i++;
        } while (i < 4);
    }
}

// Passes an instruction to the brain: the object (lobe 4, the noun) and the verb (lobe 3). When the creature is
// not looking at the named object yet, the verb waits (m_pendingObject) until it is.
// 0x00414480
void Creature::Instruct(int object, int verb, int objectStrength, int verbStrength)
{
    if (m_value44e4 != 0 || m_brain == NULL) {
        return;
    }
    Object* carried;
    if (m_carried == 0) {
        carried = NULL;
    } else {
        carried = FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
            carried = NULL;
        }
    }
    if (object >= 0 && object < 40) {
        if (m_slots[object].m_value00 != 0) {  // only an object of that kind the creature knows about
            m_brain->AddToOutput(4, object, (BYTE)objectStrength);
        }
    }
    if (verb != -1) {
        if (object != -1) {
            // LOGIC NOTE: object 0 counts as present when nothing is attended to
            if (carried == NULL) {
                if (object != 0) {
                    goto pending;
                }
            } else {
                if (carried->GetGenusIndex() != object) {
pending:
                    m_pendingObject = object;
                    m_pendingVerb = verb;
                    m_pendingStrength = (BYTE)verbStrength;
                    m_pendingDelay = 5;
                    return;
                }
            }
        }
        m_brain->AddToOutput(3, verb, (BYTE)verbStrength);
        m_pendingObject = -1;
    }
}

// Verb 0x4b ("look"): the creature looks at whatever object is nearest the hand on the hand's side of it
// (within 150 pixels); otherwise it looks at the hand itself. Returns the genus it now looks at.
// 0x00414550
int Creature::Hear4b()
{
    int best = 9999;
    int x = Slota0();
    int pointerX = g_pointer->Slota0();
    DWORD bestHandle = 0;  // only read when best < 150, which means it was set
    Object* other = NULL;
    // the live object on the hand's side of the creature, in its sight, nearest the hand
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        other = NULL;
        g_objects.GetNextAssoc(pos, handle, other);
        if (other == NULL || other->m_killed || other == g_pointer || other == this) {
            continue;
        }
        RECT bound;
        other->GetBound(&bound);
        int centre = (bound.right - bound.left) / 2 + bound.left;
        if ((other->m_flags & 0x10) == 0
            && ((pointerX < x && centre < x) || (x < pointerX && x < centre))
            && WorldDeltaX(centre, x, TRUE) < m_value1e8
            && other->CanSee(this, -1) != 0) {
            int distance = WorldDeltaX(pointerX, centre, TRUE);
            if (distance < best) {
                bestHandle = handle;
                best = distance;
            }
        }
    }
    if (best >= 150 || !g_objects.Lookup(bestHandle, other) || other == NULL) {
        return g_pointer->GetGenusIndex();
    }
    Attend(other);  // the result is ignored: the genus is returned even when the creature refuses to look
    if (m_brain != NULL && m_brain->m_lobeCount > 7 && m_brain->m_lobes[7].m_cells != NULL && m_brain->m_lobes[7].m_cellCount > 1) {
        BYTE attention = m_brain->m_lobes[7].m_cells[1].m_output;
        if ((UINT)m_value1dc0 < (UINT)attention) {
            m_value1dc0 = attention;
        }
        m_brain->SetState(7, g_pointer->GetGenusIndex(), 0);
    }
    return other->GetGenusIndex();
}

// 0x00470fc0 the vocabulary entry naming each action, -1 none
const signed char g_actionWords[16] = {75, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, -1, -1};
// 0x00470fd0 the action is done to an object
const BYTE g_actionTakesObject[16] = {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0};
// 0x00470c18 when Step416810 may choose the action: 1 always, 2 with nothing attended to, 3 with an object attended
// to, 0 never (only the first 16 are used)
const BYTE g_actionKinds[20] = {2, 3, 3, 3, 3, 3, 3, 1, 1, 2, 1, 1, 3, 3, 0, 0, 0, 0, 0, 0};

// Points the attention slot for the object's genus at the object, unless the creature is already more
// interested in what that slot holds. Returns FALSE when it refuses.
// 0x00416740
BOOL Creature::Attend(Object* object)
{
    if (object == NULL) {
        return FALSE;
    }
    int genus = object->GetGenusIndex();
    if (genus < 0 || genus >= 40) {
        return FALSE;
    }
    if (object != FindByHandle(m_slots[genus].m_value00)) {
        if (m_brain != NULL && m_brain->m_lobeCount > 7 && m_brain->m_lobes[7].m_cells != NULL &&
            m_brain->m_lobes[7].m_cellCount > genus && m_brain->m_lobes[7].m_cellCount > 1) {
            BYTE threshold = m_brain->m_lobes[7].m_cells[1].m_output;
            if (threshold == 0) {
                threshold = (BYTE)m_value1dc0;
            }
            if (threshold < m_brain->m_lobes[7].m_cells[genus].m_output) {
                return FALSE;
            }
        }
        m_slots[genus].m_value08 = object->Slota0();
        m_slots[genus].m_value0c = object->Slota4();
        m_slots[genus].m_value00 = object->m_handle;
    }
    return TRUE;
}

// Appends the creature's own name, as it pronounces it, and a space.
// 0x00414770
void Creature::AppendName(char* text)
{
    if (text == NULL) {
        return;
    }
    AppendSpokenName(text, 128, m_entries[16].m_spoken);
}

// Says the text like Say, and returns in *delay how long the speech lasts so listeners can wait for it.
// 0x004153f0
void Creature::SayTimed(const char* text, int* delay)
{
    int localDelay = 0;
    int* delayPtr = delay != NULL ? delay : &localDelay;
    *delayPtr = 0;
    if (text == NULL) {
        return;
    }
    if (*(int*)(g_app + 0xc4) != 0 && m_voice.SetSentence(text)) {
        int sound;
        while (m_voice.NextSound(&sound, delayPtr)) {
            PlaySound(sound, *delayPtr);
        }
    }
    *delayPtr = m_voice.GetDuration();
    MakeBubble(text, (BYTE)(*delayPtr + 5), FALSE, 0, 0x238c);
}

// Verb 0x4c ("what are you doing?"): the creature names its current action, sometimes with its own name
// first and the object it is using, and nearby creatures are told the words (message 7).
// 0x004147d0
void Creature::Hear4c()
{
    if (m_value352 != 0 || m_value354 != 0 || m_value44e4 != 0) {
        return;
    }
    int action = (signed char)m_value1a9c;
    if (action < 0 || action >= 16) {
        return;
    }
    // FIXED (was ORIGINAL QUIRK): check that the action has a word before announcing the creature's name to others.
    int word = g_actionWords[action];
    if (word < 0 || word >= 86) {
        return;
    }
    char text[128];
    text[0] = '\0';
    if (RandomRange(3) == 0) {
        AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
        PostToCreaturesInSight(this, 7, GetGenusIndex() + 16, 0, 0);
    }
    AppendStr(text, sizeof(text), m_entries[word].m_spoken);
    Object* carried = NULL;
    int delay = 0;
    if (m_carried != 0 && g_actionTakesObject[action] != 0 && RandomRange(2) == 0) {
        carried = FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
        }
    }
    // FIXED (was ORIGINAL BUG): only append the attended object's word when `carried != NULL`, avoiding a NULL pointer
    // dereference if the attended object vanished.
    if (carried != NULL) {
        int genus = carried->GetGenusIndex();
        if (genus >= 0 && genus + 16 < 86) {
            AppendStr(text, sizeof(text), " ");
            AppendStr(text, sizeof(text), m_entries[genus + 16].m_spoken);
        }
        text[24] = '\0';  // the sentence is cut to 24 characters
        SayTimed(text, &delay);
        PostToCreaturesInSight(this, 7, genus + 16, 0, delay);
    } else {
        text[24] = '\0';
        SayTimed(text, &delay);
    }
    PostToCreaturesInSight(this, 7, word, 0, delay);
    // FIXED (was ORIGINAL QUIRK): removed redundant Say(text) call; SayTimed has already spoken the sentence and
    // shown its speech bubble.
}

// Verb 8 ("how do you feel?"): the creature names its strongest drive, e.g. "<name> very hungry, get food".
// Words come from its vocabulary: 56 .. 72 the drives, 73 "ok" (no strong drive), 77 .. 81 the "very"
// words, plus action and object words for the suggested remedy.
// 0x00414a00
void Creature::Hear08()
{
    if (m_value352 != 0 || m_value354 != 0 || m_value44e4 != 0) {
        return;
    }
    // FIXED (was ORIGINAL BUG): enlarged `text` from 80 to 256 bytes and use bounded appends so the longest sentence
    // (name, "very" word, drive, ", ", action, object) cannot overrun the stack buffer.
    char text[256];
    text[0] = '\0';
    BYTE strongest = 0;
    int drive = 0;
    for (int k = 0; k < 17; ++k) {
        if (strongest < m_drives[k]) {
            drive = k;
            strongest = m_drives[k];
        }
    }
    const char* last = "";
    int selfGenus = GetGenusIndex();
    const char* selfWord = (selfGenus >= 0 && selfGenus + 16 < 86) ? m_entries[selfGenus + 16].m_spoken : "";
    if (strongest < 0x40) {
        AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
        last = m_entries[73].m_spoken;  // no strong drive: "<name> ok"-style answer (entry 73)
    } else {
        // above 0xb3 the creature adds a random "very" word (entries 77 .. 81)
        // FIXED (was ORIGINAL QUIRK): InitVocabulary now fills entry 77 too, and we only append the "very" word and
        // trailing space when the entry is non-empty (protecting older saves).
        BOOL very = strongest > 0xb3;
        switch (drive) {
        case 0:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[56].m_spoken;
            break;
        case 1:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            if (very) {
                AppendVeryWord(text, sizeof(text), m_entries);
            }
            last = m_entries[57].m_spoken;
            break;
        case 2:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            if (very) {
                AppendVeryWord(text, sizeof(text), m_entries);
            }
            AppendStr(text, sizeof(text), m_entries[58].m_spoken);
            AppendStr(text, sizeof(text), ", ");
            AppendStr(text, sizeof(text), m_entries[6].m_spoken);
            AppendStr(text, sizeof(text), " ");
            last = m_entries[22].m_spoken;
            break;
        case 3:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[59].m_spoken;
            break;
        case 4:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[60].m_spoken;
            break;
        case 5:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[61].m_spoken;
            break;
        case 6:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[62].m_spoken;
            break;
        case 7:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            if (very) {
                AppendVeryWord(text, sizeof(text), m_entries);
            }
            AppendStr(text, sizeof(text), m_entries[63].m_spoken);
            AppendStr(text, sizeof(text), ", ");
            AppendStr(text, sizeof(text), m_entries[4].m_spoken);
            last = selfWord;
            break;
        case 8:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            if (very) {
                AppendVeryWord(text, sizeof(text), m_entries);
            }
            AppendStr(text, sizeof(text), m_entries[64].m_spoken);
            AppendStr(text, sizeof(text), ", ");
            AppendStr(text, sizeof(text), m_entries[5].m_spoken);
            last = selfWord;
            break;
        case 9:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            if (very) {
                AppendVeryWord(text, sizeof(text), m_entries);
            }
            AppendStr(text, sizeof(text), m_entries[65].m_spoken);
            AppendStr(text, sizeof(text), ", ");
            last = m_entries[5].m_spoken;
            break;
        case 10:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[66].m_spoken;
            break;
        case 11:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[67].m_spoken;
            break;
        case 12:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            if (very) {
                AppendVeryWord(text, sizeof(text), m_entries);
            }
            last = m_entries[68].m_spoken;
            break;
        case 13:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[69].m_spoken;
            break;
        case 14:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[70].m_spoken;
            break;
        case 15:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            if (very) {
                AppendVeryWord(text, sizeof(text), m_entries);
            }
            AppendStr(text, sizeof(text), m_entries[71].m_spoken);
            AppendStr(text, sizeof(text), ", ");
            AppendStr(text, sizeof(text), m_entries[6].m_spoken);
            AppendStr(text, sizeof(text), " ");
            last = m_entries[23].m_spoken;
            break;
        case 16:
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = m_entries[72].m_spoken;
            break;
        default:
            // ORIGINAL QUIRK: unreachable, drive is always 0 .. 16; a leftover joke string
            AppendSpokenName(text, sizeof(text), m_entries[16].m_spoken);
            last = " strum-baleece";
            break;
        }
    }
    AppendStr(text, sizeof(text), last);
    Say(text);
}

// Which part of the creature is at a world point, for the hand. Head 0, body or limb 2 (2); with the hand in
// its alternative mode, 11 / 10 for the left / right side. A recently refused drop (m_value214) answers "nothing".
// 0x004129a0
int Creature::Slot98(int x, int y)
{
    POINT point;
    point.x = x;
    point.y = y;
    int part = -1;
    if (m_value214 != 0) {
        --m_value214;
        return 0x7fffffff;
    }
    if (static_cast<PointerTool*>(g_pointer)->m_value24c == 0) {
        RECT bound;
        if (m_limbs[0] != NULL) {
            m_limbs[0]->GetBound(&bound);
            if (PtInWorldRect(&bound, &point)) {
                part = 0;
            }
        }
        if (m_limbs[1] != NULL) {
            m_limbs[1]->GetBound(&bound);
            if (PtInWorldRect(&bound, &point)) {
                part = 2;  // LOGIC NOTE: limb 1 (the body) answers 2, the same as limb 2; no part ever answers 1
            }
        }
        if (m_limbs[2] != NULL) {
            m_limbs[2]->GetBound(&bound);
            if (PtInWorldRect(&bound, &point)) {
                return 2;
            }
        }
    } else {
        RECT bound;
        GetBound(&bound);
        // the left and right parts of the bound, leaving out the middle quarter
        int half = (bound.right - bound.left) / 2;
        int eighth = (bound.right - bound.left) / 4 / 2;
        RECT left = {bound.left, bound.top, half - eighth + bound.left, bound.bottom};
        RECT right = {half + eighth + bound.left, bound.top, bound.right, bound.bottom};
        if (PtInWorldRect(&left, &point)) {
            return 11;
        }
        if (PtInWorldRect(&right, &point)) {
            return 10;
        }
    }
    return part;
}

// The point other objects aim at: the body's centre for message 1, otherwise the head's position.
// 0x00412b30
void Creature::Slot9c(int* x, int* y, int message)
{
    if (message == 1 && m_body != NULL) {
        RECT bound;
        m_body->GetBound(&bound);
        *x = (bound.right - bound.left) / 2 + bound.left;
        *y = (bound.bottom - bound.top) / 2 + bound.top;
        return;
    }
    *x = m_limbX[0];
    *y = m_limbY[0];
}

// Whether the creature can see another object: never from inside a vehicle (classifier 0x302); otherwise the
// basic check, then the creature must face the object (or touch it).
// 0x00412c90
BOOL Creature::CanSee(Object* other, int range)
{
    if (other == NULL) {
        return FALSE;
    }
    BOOL inVehicle = FALSE;
    if (m_value2c != NULL && m_value2c->m_classifier.m_ids == 0x302) {
        inVehicle = TRUE;
    }
    if (!Object::CanSee(other, range) || inVehicle) {
        return FALSE;
    }
    BOOL result = TRUE;
    RECT theirs;
    RECT mine;
    other->GetBound(&theirs);
    GetBound(&mine);
    if (WorldRectsOverlap(&theirs, &mine)) {
        return TRUE;
    }
    Limb* head = m_limbs[0];
    if (head == NULL || head->m_owner == NULL || head->m_owner->m_size <= 0) {
        return FALSE;
    }
    // the x's are shifted by half the world's width, apparently so the comparison works across the world's wrap
    int half = g_defaultEntityField10 / 2;
    int theirX = (theirs.left + theirs.right) / 2;
    if (theirX < half) {
        theirX += half;
    } else {
        theirX -= half;
    }
    int frame = head->m_flag8;
    if (head->m_owner->m_size <= frame) {
        frame = head->m_owner->m_size - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    int headX = (head->m_owner->m_images[frame].m_dim10 >> 1) + head->m_field10;
    if (headX < half) {
        headX += half;
    } else {
        headX -= half;
    }
    // m_bodyPlane 2: facing right (sees what is not left of the head); 3: facing left; others (towards or away
    // from the screen) see both ways
    if (m_bodyPlane == 2) {
        result = theirX >= headX;
    }
    if (m_bodyPlane == 3) {
        return theirX <= headX;
    }
    return result;
}

// 0x00470c6c the drives' weight in each of the 5 expressions (negative: the drive's absence counts)
const int g_expressionWeights[5][17] = {
    {0, -2, -1, 0, 0, -1, 0, 0, 0, -1, 0, -1, 1, -1, -1, 0, -1},
    {2, 4, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 2, 4, 0, 0, 0, 0, 2},
    {4, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 4, 2, 0, 0},
    {0, 0, 0, 1, 1, 2, 4, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0},
};
// 0x00470dc4 each expression's scale
const int g_expressionScales[5] = {64, 128, 255, 255, 255};
// 0x00465a48 sense 11 by the type of the room under the head (room types 0 .. 3)
const BYTE g_roomTypeSenses[4] = {0xbe, 0xe0, 0x00, 0xff};
// 0x00470dd8
// per genus (norn, grendel, ettin), 4 alternatives of each column: verbs, nouns, drives, the four after the drives,
// adjectives, the creature's own name (see InitVocabulary)
const char* const g_babyWords[3][4][6] = {
    {{"goo", "dis", "gaa", "ba", "vre", "em"},
     {"foo", "dat", "oogh", "coo", "rly", "me"},
     {"flib", "bab", "bibble", "flub", "exmly", "eem"},
     {"doo", "daa", "boop", "na", "i", "bub"}},
    {{"grah", "narg", "graaaah", "grish", "g", "grndl"},
     {"beh", "buh", "bleh", "bih", "bu", "beh"},
     {"urg", "arg", "oogle", "nug", "n", "ung"},
     {"urrh", "bilp", "narg", "flabber", "flr", "fig"}},
    {{"hoo", "dus", "gaa", "du", "vre", "er"},
     {"foo", "dut", "oogh", "coo", "rle", "me"},
     {"flub", "bub", "bibble", "fleb", "exmly", "eem"},
     {"doo", "daa", "buup", "nu", "u", "etn"}},
};
BYTE Creature::s_invalidLocus;

static CRuntimeClass* __stdcall Creature_GetBaseClass()  // 0x00452da0 (folded with Skeleton::GetRuntimeClass)
{
    return RUNTIME_CLASS(Skeleton);
}

const CRuntimeClass Creature::classCreature = {
    "Creature", sizeof(Creature), 0x80000002, &Creature::CreateObject, &Creature_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Creature(RUNTIME_CLASS(Creature));

// Decides each tick whether the eyes are open. Sleeping, dead or unconscious creatures keep them shut; awake
// ones blink at random, more often when sleepy (drive 6).
// 0x00412830
void Creature::Blink()
{
    if (m_value352 == 0 && m_value44e4 == 0 && m_value354 == 0 && RandomRange(0x22 - (m_drives[6] >> 3)) != 0) {
        m_value351 = 1;
        return;
    }
    m_value351 = 0;
}

// Updates the facial expression. A change always passes through the neutral face (0) for one tick first.
// 0x004128a0
void Creature::UpdateExpression()
{
    int expression = ChooseExpression(m_drives);  // m_value350: the face shown
    if (expression != m_value350) {
        m_value350 = m_value350 != 0 ? 0 : (BYTE)expression;
    }
}

// Picks the facial expression (1 .. 5, 0 neutral) whose weighted drive levels score highest.
// 0x004128e0
int __cdecl ChooseExpression(const BYTE* drives)
{
    int best = 0;
    int chosen = 0;  // neutral unless some expression scores above 0
    for (int expression = 0; expression < 5; ++expression) {
        int sum = 0;
        for (int drive = 0; drive < 17; ++drive) {
            int weight = g_expressionWeights[expression][drive];
            if (weight < 0) {
                sum += -((0xff - drives[drive]) * weight);
            } else {
                sum += drives[drive] * weight;
            }
        }
        int score = sum * g_expressionScales[expression] / 0xff;
        if (best < score) {
            chosen = expression + 1;
            best = score;
        }
    }
    return chosen;
}

// Line-of-sight test from the creature's centre to another object (or to the hand's tip), through walls the
// creature cannot see through, within its sight range m_value1e8.
// 0x00412bb0
BOOL Creature::CanSeeObject(Object* other)
{
    if (other == NULL || other == this) {
        return FALSE;
    }
    if (other == g_pointer) {  // the hand: its tip, not its centre
        int y = other->Slota4();
        int x = other->Slota0();
        int range = m_value1e8;
        int permeability = m_value1e4;
        CPoint centre = GetCentre();
        return g_map->CanSee(centre.x, centre.y, x, y, permeability, range);
    }
    int range = m_value1e8;
    int permeability = m_value1e4;
    CPoint theirs = other->GetCentre();
    CPoint mine = GetCentre();
    return g_map->CanSee(mine.x, mine.y, theirs.x, theirs.y, permeability, range);
}

// Per-tick housekeeping: follows the hand when held, steps the walking animation, blinks, keeps hold of what it
// carries and ages by one tick. A dead creature loses its attached objects. Attachments ('zzz', stars,
// bubbles) are then moved to follow the head.
// 0x00411f70
void Creature::UpdateSound()
{
    Object::UpdateSound();
    if (m_value14 == 1) {
        FollowPointerPosition();
    }
    StepGait();
    if (m_value44e4 == 0) {
        Blink();
        MoveCarried();
        ++m_value1a94;
    } else {
        if (m_object440c != NULL) {
            m_object440c->SendEvent(0, m_object440c, FALSE, 0, 0);
            m_object440c->Kill();
            m_object440c = NULL;
        }
        if (m_object4410 != NULL) {
            m_object4410->Kill();
            m_object4410 = NULL;
        }
        if (m_object4414 != NULL) {
            m_object4414->Kill();
            m_object4414 = NULL;
        }
    }
    // the 'zzz' (m_object440c) floats 50 pixels above the creature, the stars (m_object4410) above its head, and the
    // bubbles (m_object4414) at its mouth, which side depending on which way the head faces
    Limb* head = m_limbs[0];
    if (head == NULL) {
        return;
    }
    if (m_object440c != NULL) {
        int y = Slota4() - 50;
        int x = Slota0();
        m_object440c->Slot78(x, y);
        static_cast<SimpleObject*>(m_object440c)->SetPlane(head->GetPlane() + 1);
    }
    if (m_object4410 != NULL && head->m_owner != NULL && head->m_owner->m_size > 0) {
        CGallery* gallery = head->m_owner;
        int x = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim10 / 2 + head->m_field10;
        int y = Slota4() - 20;
        m_object4410->Slot78(x - 24, y);
        static_cast<SimpleObject*>(m_object4410)->SetPlane(head->GetPlane() + 1);
    }
    if (m_object4414 == NULL || head->m_owner == NULL || head->m_owner->m_size <= 0) {
        return;
    }
    int facing = head->m_field24;  // the head's pose group: 0 .. 3, 4 .. 7, 9, and the rest each place the bubbles differently
    if (facing < 4) {
        CGallery* gallery = head->m_owner;
        int height = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim12;
        int y = height / 2 + head->m_field14;
        int x = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim10 / 2 + head->m_field10 + 8;
        m_object4414->Slot78(x, y - 48);
        static_cast<SimpleObject*>(m_object4414)->SetPlane(head->GetPlane());
        return;
    }
    if (facing > 7) {
        CGallery* gallery = head->m_owner;
        int height = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim12;
        int y = head->m_field14;
        int x = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim10 / 2 + head->m_field10 - 16;
        m_object4414->Slot78(x, height / 2 + y - 48);
        static_cast<SimpleObject*>(m_object4414)->SetPlane(facing == 9 ? head->GetPlane() - 1 : head->GetPlane() + 1);
        return;
    }
    CGallery* gallery = head->m_owner;
    int height = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim12;
    int y = height / 2 + head->m_field14;
    int x = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim10 / 2 + head->m_field10 - 40;
    m_object4414->Slot78(x, y - 48);
    static_cast<SimpleObject*>(m_object4414)->SetPlane(head->GetPlane());
}

// Fills the creature's sense inputs that its biochemistry reads (temperature, light, crowding, time, wind, ...).
// It also handles growing up: when the chemistry sets the next life-stage sense the creature ages, and the
// "die" sense kills it.
// 0x00416aa0
void Creature::UpdateSenses()
{
    CRoom* room = g_map->RoomAt(Slota0(), Slota4());
    if (m_value44e4 != 0 || room == NULL) {
        return;
    }
    // m_senses[0x1d] is the fertility receptor (tissue 2, locus 0). Above 0xa0 the creature becomes fertile
    // (m_value44dc holds its own moniker, ready for Mate / Conceive); below 0x50 it stops being fertile.
    // RECONSTRUCTION NOTE: older notes in src/creature.h call 0x1d "tiredness" and m_value44dc "asleep"; the use in
    // Mate and Conceive shows they are fertility.
    if (m_value44dc != 0) {
        if (m_senses[0x1d] < 0x50) {
            m_value44dc = 0;
        }
    } else if (m_senses[0x1d] > 0xa0) {
        m_value44dc = m_value218;
    }
    m_senses[0] = m_value44dc != 0 ? 0xff : 0;  // emitter: fertile
    m_senses[1] = m_value44e0 != 0 ? 0xff : 0;  // emitter: pregnant
    // temperature: 128 is comfortable; colder fills sense 4, hotter sense 5
    BYTE heat = *room->GetValue74();
    m_senses[4] = 0;
    m_senses[5] = 0;
    int warmth = heat * 2 - 255;
    if (warmth > 0) {
        m_senses[5] = (BYTE)warmth;
    } else if (warmth < 0) {
        m_senses[4] = (BYTE)-warmth;
    }
    // crowding: each visible creature adds the square of how close it is (sight range minus distance)
    // FIXED (was ORIGINAL BUG): clamp crowdedness to 255 (and avoid 32-bit overflow before dividing) so a packed crowd
    // saturates at 255 instead of wrapping round.
    int full = m_value1e8 * m_value1e8 * 4;
    unsigned int crowd = 0;
    int count = g_creatureList.GetSize();
    for (int i = 0; i < count; ++i) {
        Creature* other = static_cast<Creature*>(g_creatureList.GetAt(i));
        if (CanSeeObject(other)) {
            int gap = m_value1e8 - WorldDeltaX(Slota0(), other->Slota0(), TRUE);
            if (gap > 0) {
                crowd += (unsigned int)(gap * gap);
            }
        }
    }
    if (full <= 0) {
        m_senses[7] = 0;
    } else if (crowd >= (unsigned int)full) {
        m_senses[7] = 255;
    } else {
        m_senses[7] = (BYTE)((double)crowd * 255.0 / (double)full);
    }
    m_senses[6] = *room->GetValue8d();  // light
    m_senses[8] = *room->GetValue95();  // radiation
    // time of day and season, as the byte negated and scaled (the exact meaning of the scaling is not known)
    m_senses[9] = (BYTE)((BYTE)-g_map->m_timeOfDay / 5);
    m_senses[10] = (BYTE)((BYTE)-g_map->m_day >> 4);
    if (m_value14 == 3) {
        m_senses[11] = 0x80;  // in a vehicle
    } else {
        Limb* head = m_limbs[0];
        if (head != NULL && head->m_owner != NULL && head->m_owner->m_size > 0) {
            CGallery* gallery = head->m_owner;
            int y = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim12 / 2 + head->m_field14;
            int x = gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim10 / 2 + head->m_field10;
            CRoom* under = g_map->RoomAt(x, y);
            if (under != NULL && under->m_type >= 0 && under->m_type < 4) {
                m_senses[11] = g_roomTypeSenses[under->m_type];
            }
        }
    }
    // wind (the room's point at +0x80): sense 12 from its x, otherwise sense 13 from its y
    // FIXED (was ORIGINAL QUIRK): clear both wind senses first and ignore negative y so stale values and negative-to-BYTE
    // wraparound do not occur.
    POINT wind;
    room->GetPoint80(&wind);
    m_senses[12] = 0;
    m_senses[13] = 0;
    if (wind.x > 0) {
        m_senses[12] = (BYTE)(wind.x > 255 ? 255 : wind.x);
    } else if (wind.y > 0) {
        m_senses[13] = (BYTE)(wind.y > 255 ? 255 : wind.y);
    }
    // growing up: the chemistry sets receptor 0x0e + stage when it is time for the next life stage (same steps as
    // AgeUp); stage 7 is death of old age
    if (m_lifeStage < 7 && m_senses[0x0e + m_lifeStage] != 0) {
        ++m_lifeStage;
        m_register.m_lifeStage = m_lifeStage;
        try {
            reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Update(&m_register);
        } catch (CException* e) {
            e->ReportError(0, 0);
            e->Delete();
        }
        NotifyClients(2, 9, m_lifeStage, 0);
        if (m_lifeStage < 7) {
            Develop();
        } else {
            Die();
        }
    }
    if (m_senses[0x21] != 0) {  // the "die" receptor (tissue 3)
        Die();
    }
}

// The senses tick: expression, the constant and sleep senses, the slowly fading attention threshold and
// UpdateSenses. Underwater (a type 2 room) the creature gets a stream of bubbles, removed again when it leaves.
// 0x004123f0
void Creature::Slotdc()
{
    Limb* head = m_limbs[0];
    if (head == NULL || head->m_owner == NULL || head->m_owner->m_size <= 0 || g_map == NULL) {
        return;
    }
    CGallery* gallery = head->m_owner;
    int frame = head->m_flag8 < gallery->m_size ? head->m_flag8 : gallery->m_size - 1;
    if (frame < 0) {
        frame = 0;
    }
    int y = (gallery->m_images[frame].m_dim12 >> 1) + head->m_field14;
    int x = (gallery->m_images[frame].m_dim10 >> 1) + head->m_field10;
    CRoom* room = g_map->RoomAt(x, y);
    if (m_value44e4 == 0) {
        UpdateExpression();
        m_senses[2] = 0xff;                          // emitter: always on
        m_value1928 = 0;                             // the somatic emitter byte, reset each tick
        m_senses[3] = m_value352 != 0 ? 0xff : 0;    // emitter: asleep
        if (m_value1dc0 != 0) {
            m_value1dc0 = (UINT)(m_value1dc0 * 6) / 7;  // the attention threshold fades by a seventh each tick
        }
        UpdateSenses();
        if (room == NULL) {
            return;
        }
        if (m_value14 != 3 && *room->GetType() == 2 && m_value354 == 0 && m_object4414 == NULL) {
            CGallery* bubbles = AcquireBacking(0x73627562, 0, 10, 0);  // sprite file 'bubs'
            if (bubbles != NULL) {
                Object* object = new SimpleObject(bubbles, g_defaultEntityField10, g_defaultEntityField14, head->GetPlane(), 0x10, CClassifier(2, 1, 6, 0), 0xff, 0xff, 0xff, 0);
                m_object4414 = object;
                object->SendEvent(1, object, FALSE, 0, 0);
            }
        }
    }
    if (room != NULL && m_object4414 != NULL) {
        if (m_value14 != 3 && *room->GetType() == 2 && m_value354 == 0 && m_value44e4 == 0) {
            return;
        }
        m_object4414->Kill();
        m_object4414 = NULL;
    }
}

// The creature dies: attachments go, the death script runs (event 0x48), the eyes close, and the death and its
// final chemistry are recorded in the game log. The kits are told if it was the selected creature.
// 0x00417b60
void Creature::Die()
{
    if (m_value44e4 != 0) {
        return;
    }
    ReleaseAttachments();
    SendEvent(0x48, this, FALSE, 0, 0);  // the death script
    m_value44e4 = 0xff;                  // dead
    m_value351 = 0;                      // eyes shut
    try {
        m_register.m_state = 1;
        m_register.m_time48 = CTime::GetCurrentTime();
        if (m_biochemistry != NULL) {
            for (int i = 0; i < 0x100; ++i) {  // the chemistry at death, for the kits' post-mortem
                m_register.m_bytes[i] = m_biochemistry->m_chemicals[i].concentration;
            }
        }
        reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Update(&m_register);
    } catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }
    UpdateCreatureMenu();
    if (g_mainFrame != NULL) {
        g_mainFrame->UpdateCreatureBar();
    }
    if (reinterpret_cast<Creature*>(g_macroTarget) == this) {
        if (g_eyeView != NULL) {
            g_eyeView->SavePosition();
            delete g_eyeView;
            g_eyeView = NULL;
        }
        NotifyClients(2, 8, 0, 0);
    }
}

// Kills the 'zzz', stars and bubble attachments, makes the creature drop what it holds and stops its scripts.
// 0x00417ca0
void Creature::ReleaseAttachments()
{
    if (m_object440c != NULL) {
        m_object440c->SendEvent(0, m_object440c, FALSE, 0, 0);
        m_object440c->Kill();
        m_object440c = NULL;
    }
    if (m_object4410 != NULL) {
        m_object4410->Kill();
        m_object4410 = NULL;
    }
    if (m_object4414 != NULL) {
        m_object4414->Kill();
        m_object4414 = NULL;
    }
    DropAll();
    m_value44d4 = 0;
    ReleaseMacrosOf(this);
}

// Switches on the genes for the current life stage: brain (newborns only), body, biochemistry, stimuli, poses,
// gaits and instincts. Also loads the voice that suits the species and sex.
// 0x004176d0
void Creature::Develop()
{
    CGenome genome(m_value218, m_value44d9, m_lifeStage);
    if (m_lifeStage == 0 && m_brain != NULL) {  // the brain is built once, at birth; later stages only add to the rest
        m_brain->m_biochemistry = m_biochemistry;
        m_brain->Init(&genome);
    }
    Express(&genome, m_lifeStage);
    if (m_biochemistry != NULL) {
        m_biochemistry->ExpressGenes(&genome);
    }
    if (m_brain != NULL) {
        m_brain->ResolveLoci();
    }
    ExpressGenes(&genome);
    BYTE genus = (BYTE)GetClassifier().m_ids;
    const char* voice;
    if (genus == 1) {
        if (m_value44d9 == 1) {  // m_value44d9: sex, 1 male, 2 female
            voice = "male.vce";
        } else {
            voice = "female.vce";
        }
    } else if (genus == 2) {
        voice = "grendel.vce";
    } else {
        if (genus != 3) {
            return;  // not a norn, grendel or ettin: no voice
        }
        voice = "ettin.vce";
    }
    m_voice.LoadFile(voice);
}

// Reads the creature-specific genes of type 2: stimuli (2.0), poses (2.3), gaits (2.4) and instincts (2.5).
// 0x00411850
void Creature::ExpressGenes(CGenome* genome)
{
    if (genome == NULL) {
        return;
    }
    const int kPoseLength = sizeof(m_poses[0]) - 1;
    const int kGaitSteps = 8;  // three digits per pose, then 'R'

    // 2/0: the stimuli
    genome->Rewind();
    while (genome->FindNextGene(2, 0, 8, 0, 5)) {
        Stimulus* stimulus = &m_stimuli[genome->ReadRange(0, 0x2d)];
        stimulus->m_significance = (BYTE)genome->ReadRange(0, 0xff);
        stimulus->m_input = (BYTE)genome->ReadRange(0, 0xff);
        stimulus->m_intensity = (BYTE)genome->ReadRange(0, 0xff);
        stimulus->m_flags = (BYTE)genome->ReadRange(0, 0xff);
        for (int j = 0; j < 4; j++) {
            stimulus->m_chemicals[j] = (BYTE)genome->ReadRange(0, 0xff);
            stimulus->m_amounts[j] = (BYTE)genome->ReadRange(0, 0xff);
        }
    }

    // 2/3: the poses (characters outside "?!X0123456789" become 'X')
    genome->Rewind();
    while (genome->FindNextGene(2, 3, 8, 0, 5)) {
        char* pose = m_poses[genome->ReadRange(0, 0xff)];
        for (int k = 0; k < kPoseLength; k++) {
            int c = genome->ReadRange(0x20, 0x5a);
            if (strchr("?!X0123456789", c) == NULL) {
                c = 'X';
            }
            pose[k] = (char)c;
        }
        pose[kPoseLength] = 0;
    }

    // 2/4: the gaits (pose numbers as three digits, up to the first 0)
    genome->Rewind();
    while (genome->FindNextGene(2, 4, 8, 0, 5)) {
        char* gait = m_gaits[genome->ReadRange(0, 0xf)];
        int count = 0;
        // LOGIC NOTE: 8 poses of 3 digits plus 'R' and the zero fit easily in the 0x5c-byte gait string
        for (; count < kGaitSteps; count++) {
            int pose = genome->ReadRange(0, 0xff);
            if (pose == 0) {
                break;
            }
            gait[count * 3] = (char)(pose / 100) + '0';
            gait[count * 3 + 1] = (char)(pose / 10 % 10) + '0';
            gait[count * 3 + 2] = (char)(pose % 10) + '0';
        }
        gait[count * 3] = 'R';
        gait[count * 3 + 1] = 0;
    }

    // 2/5: the instincts (at most 20)
    genome->Rewind();
    while (genome->FindNextGene(2, 5, 8, 0, 5)) {
        if (m_objectCount < 20) {  // further instinct genes are ignored
            m_objects[m_objectCount] = new CInstinct(reinterpret_cast<CGeneReader*>(genome), reinterpret_cast<const BYTE*>(m_brain));
            m_objectCount++;
        }
    }
}

// The creature is exported (sent to another world or saved out): everything is released, it leaves the world,
// and the game log records it as exported. Exporting a norn counts in the score.
// 0x00417f10
void Creature::Slot8c()
{
    // the live objects this creature carries are dropped
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* other = NULL;
        g_objects.GetNextAssoc(pos, handle, other);
        if (other == NULL || other->m_killed) {
            continue;
        }
        if (other->m_value2c == this) {
            other->Slot5c(this);
        }
    }
    if (m_value14 == 1) {  // held by the hand: the hand lets go
        static_cast<PointerTool*>(g_pointer)->PickUp(g_pointer);
    }
    m_value2c = NULL;
    RemoveFromUpdateList();
    if (reinterpret_cast<Creature*>(g_macroTarget) == this) {
        reinterpret_cast<SFCDoc*>(g_doc)->SelectCreature(NULL, TRUE);
    }
    m_value14 = 0;
    m_value1ec = NULL;
    m_room260 = NULL;
    m_room26c = NULL;
    ReleaseAttachments();
    try {
        m_register.m_state = 2;
        reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Update(&m_register);  // the doc's game log
    } catch (CException* e) {
        // FIXED (was ORIGINAL QUIRK & ORIGINAL BUG): removed unused GetErrorMessage buffer and added e->Delete() so
        // the MFC exception object does not leak.
        e->ReportError(0, 0);
        e->Delete();
    }
    if ((BYTE)GetClassifier().m_ids == 1) {
        reinterpret_cast<CScore*>(g_doc + 0x210)->Increment4();  // the doc's score
    }
}

// Sets every field to its starting value and adds the creature to g_creatures. Used by both constructors.
// 0x004110d0
void Creature::Init(BOOL hatched)
{
    m_brain = NULL;
    m_biochemistry = NULL;
    m_object440c = NULL;
    m_object4410 = NULL;
    m_object4414 = NULL;
    m_value4418 = 0;
    m_value441c = 0;
    m_value1dc0 = 0;
    m_classifier.Assign(CClassifier(4, 0, 0, 0));  // family 4: creatures; the genus comes from the genome later
    m_flags |= 2;
    m_value1a9d = 0;
    m_value1a9c = 0;
    m_value1a9e = 0xff;  // no involuntary action running
    m_pendingObject = -1;
    for (int k = 0; k < 46; ++k) {
        m_stimuli[k] = *g_stimulusTemplates[k];
    }
    m_senses[0] = 0;
    m_senses[1] = 0;
    m_senses[2] = 0xff;
    m_senses[3] = 0;
    m_senses[4] = 0;
    m_senses[5] = 0;
    m_senses[6] = 0x7f;
    m_senses[7] = 0;
    m_senses[8] = 0;
    m_senses[9] = 0;
    m_senses[10] = 0;
    m_senses[11] = g_roomTypeSenses[1];
    m_senses[12] = 0;
    m_senses[13] = 0;
    for (int k = 0x0e; k < 0x1d; ++k) {
        m_senses[k] = 0;
    }
    m_senses[0x1f] = 0x7f;  // mutation chance and degree receptors start in the middle (passed to CGenome::Breed)
    m_senses[0x20] = 0x7f;
    m_senses[0x1d] = 0;
    m_senses[0x1e] = 0;
    m_senses[0x21] = 0;
    for (int k = 0x22; k < 0x42; ++k) {
        m_senses[k] = 0;
    }
    for (int k = 0; k < 17; ++k) {
        m_drives[k] = 0;
    }
    m_objectCount = 0;
    m_value44d4 = 0;
    m_lifeStage = 0;
    m_value44e0 = 0;
    m_value44dc = 0;
    m_value4428 = 0;
    m_value44e4 = 0;
    m_value1a94 = 0;
    memset(m_associations, 0, sizeof m_associations);
    memset(m_bytes1a98, 0, sizeof m_bytes1a98);
    Register();
}

// Adds the creature to g_creatures.
// 0x00410d10
void Creature::Register()
{
    g_creatures.SetAtGrow(g_creatures.GetSize(), this);
}

// Gives the biochemistry the address of a creature "locus": a byte that a receptor (type 0) writes or an
// emitter (type 1) reads. This is how chemicals drive senses, drives, ageing, death and reproduction.
// 0x00411bc0
BYTE* Creature::GetLocusAddress(int type, BYTE tissue, BYTE locus)
{
    if (type == 0) {
        switch (tissue) {
        case 0:
            if (locus < 7) {
                return &m_senses[0x0e + locus];
            }
            break;
        case 1:
            if (locus < 8) {
                return &m_senses[0x15 + locus];
            }
            break;
        case 2:
            if (locus < 4) {
                return &m_senses[0x1d + locus];
            }
            break;
        case 3:
            if (locus == 0) {
                return &m_senses[0x21];
            }
            break;
        case 4:
            if (locus < 8) {
                return &m_senses[0x22 + locus * 2];
            }
            if (locus < 0x18) {
                return &m_senses[0x2a + locus];
            }
            break;
        case 5:
            if (locus < 0x11) {
                return &m_drives[locus];
            }
            break;
        }
    } else {
        switch (tissue) {
        case 0:
            if (locus == 0) {
                return &m_value1928;
            }
            break;
        case 1:
            if (locus < 8) {
                return &m_senses[0x15 + locus];
            }
            break;
        case 2:
            if (locus < 2) {
                return &m_senses[locus];
            }
            break;
        case 3:
            if (locus == 0) {
                return &m_value44e4;
            }
            break;
        case 4:
            if (locus < 10) {
                return &m_senses[2 + locus];
            }
            if (locus == 10) {
                return &m_value1929;
            }
            if (locus == 11) {
                return &m_value192a;
            }
            if (locus < 14) {
                return &m_senses[locus];
            }
            break;
        case 5:
            if (locus < 0x11) {
                return &m_drives[locus];
            }
            break;
        }
    }
    // FIXED (was ORIGINAL QUIRK): removed unused sprintf formatting of an error message that was never shown.
    return &s_invalidLocus;
}

// Writes the creature's genome (and, when pregnant, the unborn child's genome) into an export file.
// 0x004180a0
void Creature::WriteGenomes(CArchive& ar)
{
    CGenome* genome = new CGenome(m_value218, m_value44d9, m_lifeStage);
    ar.WriteObject(genome);
    delete genome;
    if (m_value44e0 != 0) {
        genome = new CGenome(m_value44e0, 1, 0);
        ar.WriteObject(genome);
        delete genome;
    }
}

// Reads the genomes back from an export file when a creature is imported, renumbering them if a creature with
// the same moniker already lives here, then puts the creature into the world.
// 0x00417d10
void Creature::ReadGenomes(CArchive& ar)
{
    int clashes = 0;
    for (int i = 0; i < g_creatures.GetSize(); ++i) {
        Creature* other = (Creature*)g_creatures[i];
        if (other != this && other->m_value218 == m_value218) {
            ++clashes;
        }
    }
    CGenome* genome = NULL;
    ar >> genome;
    if (genome != NULL) {
        if (clashes != 0) {
            genome->NewFileId();
            m_value218 = genome->m_fileId;
            m_register.m_value04 = genome->m_fileId;
        }
        genome->Save();
        Express(genome, m_lifeStage);
        delete genome;
    }

    if (m_value44e0 != 0) {
        int holders = 0;
        for (int i = 0; i < g_creatures.GetSize(); ++i) {
            if (((Creature*)g_creatures[i])->m_value218 == (DWORD)m_value44e0) {
                ++holders;
            }
        }
        CGenome* child = NULL;
        ar >> child;
        if (child != NULL) {
            if (holders != 0) {
                child->NewFileId();
                m_value44e0 = child->m_fileId;
            }
            child->Save();
            delete child;
        }
    }

    m_value14 = 2;
    UpdateLimits();
    Slot78(0x1324, 0x31c);
    m_value14 = 0;
    UpdateLimits();
    AddToUpdateList();
    reinterpret_cast<SFCDoc*>(g_doc)->SelectCreature(this, TRUE);
    UpdateCreatureMenu();
    try {
        m_register.m_state = 0;
        reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->SaveImported(&m_register);
    } catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }
    if ((BYTE)GetClassifier().m_ids == 1) {
        reinterpret_cast<CScore*>(g_doc + 0x210)->Increment3();
    }
}

// Counts the genes of each type in the creature's genome, for the kits' genetics display.
// 0x004182c0
void Creature::CountGenes(int* counts)
{
    CGenome genome(m_value218, m_value44d9, m_lifeStage);
    counts[0] = genome.CountGenes(0, 0, 2);
    counts[1] = genome.CountGenes(1, 0, 5);
    counts[2] = genome.CountGenes(1, 1, 5);
    counts[3] = genome.CountGenes(1, 2, 5);
    counts[4] = genome.CountGenes(1, 3, 5);
    counts[5] = genome.CountGenes(1, 4, 5);
    counts[6] = genome.CountGenes(2, 0, 8);
    counts[7] = genome.CountGenes(2, 1, 8);
    counts[8] = genome.CountGenes(2, 2, 8);
    counts[9] = genome.CountGenes(2, 3, 8);
    counts[10] = genome.CountGenes(2, 4, 8);
    counts[11] = genome.CountGenes(2, 5, 8);
    counts[12] = genome.CountGenes(2, 6, 8);
    counts[13] = genome.CountGenes(3, 0, 1);
    genome.Rewind();
    int total = 0;
    while (genome.FindNextGene(2, 6, 8, 1, 5)) {
        genome.ReadRange(0, 2);
        total += genome.ReadRange(0, 0xff);
    }
    counts[14] = total;
}

// MFC serialisation factory: makes an empty creature for loading.
// 0x0040e890
CObject* __stdcall Creature::CreateObject()
{
    return new Creature;
}

// MFC run-time type information.
// 0x0040e8f0
CRuntimeClass* Creature::GetRuntimeClass() const
{
    return RUNTIME_CLASS(Creature);
}

// MFC extraction operator: reads a creature pointer from an archive.
// 0x0040e920
CArchive& __stdcall operator>>(CArchive& ar, Creature*& pOb)
{
    pOb = (Creature*)ar.ReadObject(RUNTIME_CLASS(Creature));
    return ar;
}

// Deletes the brain, the biochemistry and any instincts not yet processed, then leaves the creature lists.
// 0x004115e0
Creature::~Creature()
{
    delete m_brain;
    delete m_biochemistry;
    for (int k = 0; k < m_objectCount; ++k) {
        delete m_objects[k];
    }
    Unregister();
}

// Default constructor (used when loading): members built, then Init.
// 0x004112e0
Creature::Creature()
{
    Init(FALSE);
}

// An empty attention slot: nothing attended, no known position.
// 0x004156a0
CreatureSlot14::CreatureSlot14()
{
    m_value00 = 0;
    m_value04 = 0xff;
    m_value05 = 0;
    m_value0c = -1;
    m_value08 = -1;
    m_value10 = 1;
    m_value11 = 0;
}

// An empty vocabulary entry.
// 0x0040f4d0
CreatureEntry38::CreatureEntry38()
{
    m_word[0] = 0;
    m_spoken[0] = 0;
    m_strength = 0;
}

// Sets a vocabulary entry to a word, said as written, known with a random strength of 30 .. 50.
// 0x0040f4e0
void CreatureEntry38::SetWord(const char* word)
{
    if (word != NULL) {
        lstrcpynA(m_word, word, sizeof(m_word));
        lstrcpynA(m_spoken, word, sizeof(m_spoken));
    } else {
        m_word[0] = '\0';
        m_spoken[0] = '\0';
    }
    m_strength = RandomRange(0x15) + 0x1e;
}

// Creates the creature's entry in the game log (its register): name, moniker, parents, birthplace and sex.
// 0x004116d0
void Creature::InitRegister()
{
    try {  // the original's catch (0x00411815): ReportError(0, 0), Delete
        CString name;
        name.LoadString(0x18fc);
        m_register.m_name = (LPCSTR)name;
        m_register.m_value04 = m_value218;
        m_register.m_value14 = m_value220;
        m_register.m_father = (LPCSTR)m_text228;
        m_register.m_value0c = m_value21c;
        m_register.m_mother = (LPCSTR)m_text224;
        m_register.m_text20 = "The birthplace";
        m_register.m_state = 0;
        if (m_value44d9 == 1) {
            m_register.m_sex = 1;
        } else {
            m_register.m_sex = 2;
        }
        BYTE genus = (BYTE)GetClassifier().m_ids;
        if (genus >= 1 && genus <= 3) {
            m_register.m_genus = genus;
        }
        reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->SaveBorn(&m_register);  // the doc's game log
    } catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }
}

// Gives a newborn its baby vocabulary: each group of entries gets random baby words of its species.
// 0x00413730
void Creature::InitVocabulary()
{
    // each pick steps the game's random generator and takes 2 of its bits (0 .. 3): one of the 4 words of a group
    int genus = (int)(BYTE)GetClassifier().m_ids - 1;
    if (genus < 0 || genus >= 3) {
        genus = 0;
    }
    CreatureEntry38* entry = &m_entries[0];
    int count = 16;
    do {
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        entry->SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][0]);
        entry++;
        count = count - 1;
    } while (count != 0);
    count = 40;
    entry = &m_entries[16];
    do {
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        entry->SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][1]);
        entry++;
        count = count - 1;
    } while (count != 0);
    entry = &m_entries[56];
    count = 17;
    do {
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        entry->SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][2]);
        entry++;
        count = count - 1;
    } while (count != 0);
    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
    m_entries[73].SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][3]);
    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
    m_entries[74].SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][3]);
    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
    m_entries[75].SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][3]);
    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
    m_entries[76].SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][3]);
    entry = &m_entries[77];
    count = 5;
    do {
        g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
        entry->SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][4]);
        entry++;
        count = count - 1;
    } while (count != 0);
    // LOGIC NOTE: entry 16 (the creature's own name) was filled from group 1 above and is replaced here.
    g_randomSeed = g_randomSeed * 0x19660d + 0x3c6ef35f;
    m_entries[16].SetWord(g_babyWords[genus][(int)((g_randomSeed >> 0x11) << 2) >> 0xf][5]);
}

// Hatches a new creature from the moniker of a genome file. Picks a sex when `sex` is 0, builds the brain and
// biochemistry, expresses the newborn genes, records its birth and gives it baby words.
// 0x00417390
Creature::Creature(DWORD moniker, int sex)
    : Skeleton(moniker)
{
    if (sex == 0) {
        // the sex the living norns have fewer of is likelier (an even chance when there are none)
        int counts[2] = {0, 0};
        for (int k = 0; k < g_creatureList.GetSize(); ++k) {
            Creature* creature = (Creature*)g_creatureList.GetAt(k);
            if (creature != NULL && (BYTE)creature->m_classifier.m_ids == 1 && creature->m_value44e4 == 0 &&
                (creature->m_value44d9 == 1 || creature->m_value44d9 == 2)) {
                ++counts[creature->m_value44d9 - 1];
            }
        }
        int living = counts[0] + counts[1];
        if (living == 0) {
            sex = RandomRange(2) + 1;
        } else {
            sex = (RandomRange(living) + 1 <= counts[0]) + 1;
        }
    }
    m_value44d9 = (BYTE)sex;
    Init(TRUE);
    m_biochemistry = new CBiochemistry(this);
    m_brain = new CBrain;
    m_value14 = 2;
    Develop();
    {   // parent is destroyed before InitRegister (0x0041762c); the parents' lookup has its own catch (0x0041763e)
        CCreatureRegister parent;
        try {
            CGameLog* log = reinterpret_cast<CGameLog*>(g_doc + 0x1f0);  // the doc's game log
            if (log->Exists(m_value21c)) {
                log->Load(m_value21c, &parent);
                m_text224 = (LPCSTR)parent.m_name;
            }
            if (log->Exists(m_value220)) {
                log->Load(m_value220, &parent);
                m_text228 = (LPCSTR)parent.m_name;
            }
        } catch (CException* e) {
            e->ReportError(0, 0);
            e->Delete();
        }
    }
    InitRegister();
    UpdateLimits();
    Slot70(g_defaultEntityField10, g_defaultEntityField14);
    InitVocabulary();
    m_biochemistry->Update(m_value4428);
    UpdateSenses();
    m_value44d4 = 1;
    UpdateCreatureMenu();
}

// Saves or loads the creature: vocabulary, attention, stimuli, brain, biochemistry, life state, senses and
// drives, instincts, associations, attachments and voice, then its register.
// 0x0040f9c0
void Creature::Serialize(CArchive& ar)
{
    const int kWords = sizeof(m_entries) / sizeof(m_entries[0]);
    const int kSlots = sizeof(m_slots) / sizeof(m_slots[0]);
    const int kStimuli = sizeof(m_stimuli) / sizeof(m_stimuli[0]);
    const int kOldStimuli = 36;  // schema 1 files hold fewer stimuli
    const int kChemicals = sizeof(m_stimuli[0].m_chemicals);
    const int kSenses = sizeof(m_senses);
    const int kDrives = sizeof(m_drives);
    const int kAttention = sizeof(m_associations) / sizeof(m_associations[0]);
    const int kAssociations = sizeof(m_associations[0]) / sizeof(m_associations[0][0]);
    CString text;
    int k;
    int j;

    Skeleton::Serialize(ar);
    if (ar.IsStoring()) {
        for (k = 0; k < kWords; ++k) {
            int strength = m_entries[k].m_strength;
            CString spoken(m_entries[k].m_spoken);
            CString word(m_entries[k].m_word);
            ar << word << spoken << strength;
        }
        for (k = 0; k < kSlots; ++k) {
            ar << (DWORD)m_slots[k].m_value08;
            ar << (DWORD)m_slots[k].m_value0c;
        }
        for (k = 0; k < kStimuli; ++k) {
            const Stimulus& s = m_stimuli[k];
            ar << s.m_significance << s.m_input << s.m_intensity << s.m_flags;
            for (j = 0; j < kChemicals; ++j) {
                ar << s.m_chemicals[j] << s.m_amounts[j];
            }
        }
        ar.WriteObject((CObject*)m_brain);
        ar.WriteObject((CObject*)m_biochemistry);
        ar << m_value44d9;
        ar << m_lifeStage;
        ar << m_value4428;
        ar << (DWORD)m_value44dc;
        ar << (DWORD)m_value44e0;
        ar << m_value44e4;
        ar << (DWORD)m_value1a94;
        for (k = 0; k < kSenses; ++k) {
            ar << m_senses[k];
        }
        for (k = 0; k < kDrives; ++k) {
            ar << m_drives[k];
        }
        ar << m_objectCount << m_value44d4;
        for (k = 0; k < m_objectCount; ++k) {
            ar.WriteObject(m_objects[k]);
        }
        for (k = 0; k < kAttention; ++k) {
            for (j = 0; j < kAssociations; ++j) {
                ar << m_associations[k][j];
            }
        }
        ar.WriteObject(m_object440c);
        ar.WriteObject(m_object4410);
        ar.WriteObject(m_object4414);
        ar << (DWORD)m_value4418;
        ar << (DWORD)m_value441c;
        ar << m_value1dc0;
        m_voice.Serialize(ar);
    } else {
        WordList from(0x71, 1);
        WordList to(0x74, 0);
        for (k = 0; k < kWords; ++k) {
            CreatureEntry38& entry = m_entries[k];
            // FIXED (was ORIGINAL BUG): bound all vocabulary copies with lstrcpynA so words over 24/26 characters
            // cannot overrun m_word / m_spoken into m_strength.
            ar >> text;
            lstrcpynA(entry.m_word, text, sizeof(entry.m_word));
            ar >> text;
            lstrcpynA(entry.m_spoken, text, sizeof(entry.m_spoken));
            ar >> entry.m_strength;
            if (*reinterpret_cast<const int*>(g_doc + 0xec) != 0) {  // the doc's m_valueec
                // the old words translated through the word lists
                CString replacement;
                CString item;
                for (int i = 0; from.GetItem(i, item); ++i) {
                    to.GetItem(i, replacement);
                    CString lower;
                    lower = entry.m_word;
                    lower.MakeLower();
                    if (_mbscmp((const unsigned char*)(LPCSTR)item, (const unsigned char*)(LPCSTR)lower) == 0) {
                        lstrcpynA(entry.m_word, replacement, sizeof(entry.m_word));
                    }
                    lower = entry.m_spoken;
                    lower.MakeLower();
                    if (_mbscmp((const unsigned char*)(LPCSTR)item, (const unsigned char*)(LPCSTR)lower) == 0) {
                        lstrcpynA(entry.m_spoken, replacement, sizeof(entry.m_spoken));
                    }
                }
            }
        }
        for (k = 0; k < kSlots; ++k) {
            ar >> m_slots[k].m_value08;
            ar >> m_slots[k].m_value0c;
        }
        const int stimuli = m_value1e0 == 2 ? kStimuli : kOldStimuli;
        for (k = 0; k < stimuli; ++k) {
            Stimulus& s = m_stimuli[k];
            ar >> s.m_significance >> s.m_input >> s.m_intensity >> s.m_flags;
            for (j = 0; j < kChemicals; ++j) {
                ar >> s.m_chemicals[j] >> s.m_amounts[j];
            }
        }
        ar >> m_brain;
        ar >> m_biochemistry;
        if (m_brain != NULL) {
            m_brain->m_biochemistry = m_biochemistry;
            m_brain->ResolveLoci();
        }
        ar >> m_value44d9;
        ar >> m_lifeStage;
        ar >> m_value4428;
        ar >> m_value44dc;
        ar >> m_value44e0;
        ar >> m_value44e4;
        ar >> m_value1a94;
        if (m_value1e0 == 2) {
            for (k = 0; k < kSenses; ++k) {
                ar >> m_senses[k];
            }
            for (k = 0; k < kDrives; ++k) {
                ar >> m_drives[k];
            }
        }
        ar >> m_objectCount >> m_value44d4;
        int loadedCount = m_objectCount;
        if (m_objectCount < 0) {
            m_objectCount = 0;
        } else if (m_objectCount > 20) {
            m_objectCount = 20;
        }
        for (k = 0; k < loadedCount; ++k) {
            CInstinct* instinct = NULL;
            ar >> instinct;
            if (k < 20) {
                m_objects[k] = instinct;
            } else {
                delete instinct;
            }
        }
        for (k = 0; k < kAttention; ++k) {
            for (j = 0; j < kAssociations; ++j) {
                ar >> m_associations[k][j];
            }
        }
        ar >> reinterpret_cast<SimpleObject*&>(m_object440c);
        ar >> reinterpret_cast<SimpleObject*&>(m_object4410);
        ar >> reinterpret_cast<SimpleObject*&>(m_object4414);
        if (m_value1e0 == 2) {
            ar >> m_value4418;
            ar >> m_value441c;
        }
        ar >> m_value1dc0;
        m_voice.Serialize(ar);
    }
    m_register.Serialize(ar);
}

// 0x00470fe0 Step416fc0's preferences for its 12 ways to approach a place, per situation (rows 0 / 1: slot 27 empty / not,
// 2 / 3: slot 31, 4 / 5: slot 26, 6 / 7: slot 33, 8 .. 10: no object in slot 2 / it gone / it there (10 + its m_value34),
// 10 / 11: the place left / right of the creature), 15: the instruction's object, 16: its verb
const signed char g_approachTable[17][12] = {
    {-9, -9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, -9, 0, 0, 0},
    {0, 0, -9, -9, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, -9, 0, 0, 0},
    {0, 0, 0, 0, -9, -9, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, -9, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, -9, -9, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, -9, -9, 1, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, -9, 8, -1, -1}, {0, 0, -9, 9, 5, 5, 5, 5, 0, 0, 5, -5},
    {0, 0, 9, -9, 5, 5, 5, 5, 0, 0, -5, 5}, {0, 9, 0, 0, 1, 1, 1, 1, 5, 0, 1, 1},
    {9, 0, 0, 0, 1, 1, 1, 1, 5, 0, 1, 1}, {27, 27, 31, 31, 26, 26, 33, 33, 2, 2, -1, -1},
    {1, 2, 1, 2, 1, 2, 1, 2, 1, 4, 10, 11}};
// 0x004710ac the drives' weights in choosing what to approach (Step416fc0); the original also reads its first 24 bytes as
// approach preference rows 17 (the place above the creature) and 18 (below), past the end of g_approachTable
const int g_driveApproachWeights[17] = {255, 120, 255, 255, 255, 220, 200, 180, 200, 255, 100, 180, 255, 255, 255, 255, 255};
// the drives' weights in the music's mood (0x004710f0)
const int g_driveMoodWeights[17] = {-4, -2, -1, -1, -1, -1, 0, -1, -1, -2, 0, -1, 4, -4, -4, -1, -2};

// TRUE for a newborn still waiting for its instincts to be processed.
// 0x00418c70
BOOL Creature::IsUnborn()
{
    if (m_value44d4 == 0 || m_objectCount == 0 || m_lifeStage != 0) {
        return FALSE;
    }
    return TRUE;
}

// How happy the creature is, for the music (0 .. 1; 0 when dead). Good drives raise it, bad drives lower it.
// 0x00418ca0
float Creature::GetMusicMood()
{
    if (m_value44e4 != 0) {
        return 0.0f;
    }
    int mood = 0;
    int least = 0;
    int most = 0;
    for (int i = 0; i < 17; i++) {
        int weight = g_driveMoodWeights[i];
        mood -= m_drives[i] * weight;
        if (weight > 0) {
            least -= weight * 255;
        } else {
            most -= weight * 255;
        }
    }
    return 1.0f - (float)(mood - least) / (float)(most - least);
}

// How threatened the creature is, for the music: the average threat of the objects that can see it (0 .. 1).
// 0x00418d20
float Creature::GetMusicThreat()
{
    int count = 0;
    int total = 0;
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* object = NULL;
        g_objects.GetNextAssoc(pos, handle, object);
        if (object == NULL || object->m_killed) {
            continue;
        }
        if (object->CanSee(this, -1) && object->m_value1f4 != 0) {
            total += object->m_value1f4;
            count++;
        }
    }
    if (count == 0) {
        return 0.0f;
    }
    return (float)(total / (count * 255.0));
}

// Builds the status line the kits show for the creature: name|moniker|sex|age|pregnancy|life force|health|
// room|x|y. Returns the text's length.
// 0x004184c0
int Creature::AppendStatus(char* text)
{
    if (text == NULL) {
        return 0;
    }
    static const size_t kStatusBufSize = 0x1000;  // MACRO_OUTPUT_SIZE
    CString string;
    char number[32];
    AppendStr(text, kStatusBufSize, (LPCSTR)m_register.m_name);
    AppendStr(text, kStatusBufSize, "|");
    string.Format("%u", m_register.m_value04);
    AppendStr(text, kStatusBufSize, (LPCSTR)string);
    AppendStr(text, kStatusBufSize, "|");
    AppendStr(text, kStatusBufSize, m_value44d9 == 1 ? "1" : "2");
    AppendStr(text, kStatusBufSize, "|");
    // the age, hours:minutes (ten ticks a second)
    int hours = m_value1a94 / 36000;
    int minutes = m_value1a94 / 600 - hours * 60;
    _itoa(hours, number, 10);
    AppendStr(text, kStatusBufSize, number);
    _itoa(minutes, number, 10);
    AppendStr(text, kStatusBufSize, ":");
    if (minutes < 10) {
        AppendStr(text, kStatusBufSize, "0");
    }
    AppendStr(text, kStatusBufSize, number);
    AppendStr(text, kStatusBufSize, "|");
    // pregnancy: "N/A" for a male, "No", else the stage 1 .. 8 by chemical 108
    if (m_value44d9 == 1) {
        string.LoadString(0xef30);
        AppendStr(text, kStatusBufSize, (LPCSTR)string);
    } else if (m_value44e0 == 0) {
        string.LoadString(0xef2f);
        AppendStr(text, kStatusBufSize, (LPCSTR)string);
    } else {
        // FIXED (was ORIGINAL BUG): default to stage "1" when chemical 108 is 0, so the kit is not shown the leftover
        // minutes string in `number`.
        int level = m_biochemistry != NULL ? m_biochemistry->m_chemicals[108].concentration : 0;
        int stage = 1;
        _itoa(1, number, 10);
        for (int threshold = 0; threshold < 256; threshold += 32, stage++) {
            if (level > threshold) {
                _itoa(stage, number, 10);
            }
        }
        AppendStr(text, kStatusBufSize, number);
    }
    AppendStr(text, kStatusBufSize, "|");
    _itoa(GetChemical72(), number, 10);
    AppendStr(text, kStatusBufSize, number);
    AppendStr(text, kStatusBufSize, "%|");
    // health: "Dead"; else "Healthy", "Starving" (chemical 72 below 25) or "Sick" (any of chemicals 248 .. 255 or 234 .. 239
    // above 50)
    if (m_value44e4 != 0) {
        string.LoadString(0xef2d);
        AppendStr(text, kStatusBufSize, (LPCSTR)string);
    } else {
        BOOL sick = FALSE;
        string.LoadString(0xef2c);
        lstrcpynA(number, string, sizeof(number));
        if (m_biochemistry != NULL) {
            for (int k = 0; k < 8; k++) {
                if (m_biochemistry->m_chemicals[248 + k].concentration > 50) {
                    sick = TRUE;
                }
            }
            for (int k = 0; k < 6; k++) {
                if (m_biochemistry->m_chemicals[234 + k].concentration > 50) {
                    sick = TRUE;
                }
            }
        }
        if (GetChemical72() < 25) {
            string.LoadString(0x8d);
            lstrcpynA(number, string, sizeof(number));
        }
        if (sick) {
            string.LoadString(0xef2b);
            lstrcpynA(number, string, sizeof(number));
        }
        AppendStr(text, kStatusBufSize, number);
    }
    AppendStr(text, kStatusBufSize, "|");
    _itoa(g_map != NULL ? g_map->RoomIndexAt(m_x, m_y) : -1, number, 10);
    AppendStr(text, kStatusBufSize, number);
    AppendStr(text, kStatusBufSize, "|");
    _itoa(m_x, number, 10);
    AppendStr(text, kStatusBufSize, number);
    AppendStr(text, kStatusBufSize, "|");
    _itoa(m_y, number, 10);
    AppendStr(text, kStatusBufSize, number);
    return (int)strlen(text);
}

// Chemical 72, shown in the status as a percentage (it appears to be the creature's life force).
// 0x00418e30
BYTE Creature::GetChemical72()
{
    if (m_biochemistry == NULL) {
        return 0;
    }
    return m_biochemistry->m_chemicals[72].concentration;
}

// Moves the creature to its next life stage (the "age" command); stage 7 means death of old age.
// 0x00418190
void Creature::AgeUp()
{
    if (m_lifeStage < 7) {
        try {
            ++m_lifeStage;
            m_register.m_lifeStage = m_lifeStage;
            reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Update(&m_register);
        } catch (CException* e) {
            e->ReportError(0, 0);
            e->Delete();
        }
        NotifyClients(2, 9, m_lifeStage, 0);
        if (m_lifeStage < 7) {
            Develop();
        } else {
            Die();
        }
    }
}

// Debug menu command: makes the creature strongly associate many objects with chemical 0x2d and a few others,
// so it goes for them at once.
// 0x00415980
void Creature::SetInstantGoal()
{
    m_associations[6][2] = 0xff;
    m_associations[7][15] = 0xff;
    m_associations[13][1] = 0xff;
    m_associations[13][9] = 0xff;
    m_associations[20][7] = 0xff;
    m_associations[23][2] = 0xff;
    m_associations[24][1] = 0xff;
    m_associations[25][2] = 0xff;
    m_associations[36][7] = 0xff;
    for (int slot = 0; slot < 40; slot++) {
        m_associations[slot][10] = 0xff;
    }
}

// Stops the brain wanting the current action (the decision lobe's cell set to 0).
// 0x00410fd0
void Creature::ClearDecision()
{
    if (m_brain != NULL) {
        m_brain->SetState(6, (signed char)m_value1a9c, 0);
    }
}

// Picks the walking style (gait) the chemistry wants most and starts it.
// 0x00410f80
void Creature::ChooseGait()
{
    BYTE strongest = 0;
    int chosen = 0;
    for (int gait = 0; gait < 16; gait++) {
        if (m_gaits[gait][0] != '\0' && strongest < m_senses[0x32 + gait]) {
            chosen = gait;
            strongest = m_senses[0x32 + gait];
        }
    }
    SetGait(m_gaits[chosen]);
}

// Opens kit 3 if needed and sends it this creature's moniker (the kit then shows this creature).
// 0x00418270
void Creature::SendToKit()
{
    if (g_mainFrame == NULL) {
        return;
    }
    if (g_mainFrame->m_kit3Dispatch == 0) {
        OpenKit(NULL, 0, 3);
    }
    if (g_mainFrame->m_kit3Dispatch != 0) {
        NotifyKit(3, 1, 4, 0, 0, m_value218);
    }
}

// Stops paying attention to an object: empties its attention slot and the matching brain cells, then picks
// a new object to look at.
// 0x00415d90
void Creature::ForgetObject(Object* object)
{
    if (object == NULL) {
        return;
    }
    int cell = object->GetGenusIndex();
    if (cell < 0 || cell >= 40) {
        return;
    }
    if (m_slots[cell].m_value00 == (int)object->m_handle) {
        if (cell == 1 && m_brain != NULL && m_brain->m_lobeCount > 7 &&
            m_brain->m_lobes[7].m_cells != NULL && m_brain->m_lobes[7].m_cellCount > 1) {
            UINT attention = m_brain->m_lobes[7].m_cells[1].m_output;
            if ((UINT)m_value1dc0 < attention) {
                m_value1dc0 = attention;
            }
        }
        m_slots[cell].m_value08 = -1;
        m_slots[cell].m_value0c = -1;
        m_slots[cell].m_value00 = 0;
        if (m_brain != NULL) {
            m_brain->SetState(7, cell, 0);
            m_brain->SetOutput(2, cell, 0);
        }
        Step415a20();
    }
}

// Clears the brain cells that hold the current decision, senses and attention, ready for a new focus.
// 0x004159d0
void Creature::ClearBrainStates()
{
    if (m_brain == NULL) {
        return;
    }
    for (int cell = 0; cell < 16; cell++) {
        m_brain->SetState(6, cell, 0);
    }
    for (int cell = 0; cell < 32; cell++) {
        m_brain->SetState(5, cell, 0);
    }
    for (int cell = 0; cell < 40; cell++) {
        m_brain->SetState(2, cell, 0);
    }
}

// Picks the object the creature attends to ("it"): the slot with the most active attention cell. On a change
// the brain is told about the new object, the creature starts the default action, any waiting instruction for
// it is carried out, and sometimes it asks what the object is called.
// 0x00415a20
void Creature::Step415a20()
{
    if (m_value44e4 != 0 || m_value354 != 0 || m_brain == NULL || m_brain->m_lobeCount <= 7 ||
        m_brain->m_lobes[7].m_cells == NULL || m_brain->m_lobes[7].m_cellCount < 40 ||
        m_brain->m_lobes[6].m_cells == NULL || m_brain->m_lobes[6].m_cellCount < 16) {
        return;
    }
    if (m_pendingDelay != 0) {
        m_pendingDelay--;
    }
    // the most active attention cell (lobe 7) among the slots holding an object; slot 0 when none beats it
    int attended = 0;
    BYTE strongest = m_brain->m_lobes[7].m_cells[0].m_state;
    for (int cell = 1; cell < 40; cell++) {
        BYTE state = m_brain->m_lobes[7].m_cells[cell].m_state;
        if (m_slots[cell].m_value00 != 0 && state > strongest) {
            attended = cell;
            strongest = state;
        }
    }
    if (m_slots[attended].m_value00 != (int)m_carried) {
        m_carried = m_slots[attended].m_value00;
        m_carryPlane = 0;
        MoveCarried();
        ClearBrainStates();
        if (m_slots[attended].m_value04 < 32) {
            m_brain->SetOutput(5, m_slots[attended].m_value04, (signed char)m_slots[attended].m_value05);
        }
        m_brain->AddToOutput(2, attended, 30);
        PerformAction(0);
        // the actions open to it now: those g_actionKinds allows are enabled (0), the others disabled (1)
        for (int k = 0; k < 16; k++) {
            BYTE kind = g_actionKinds[k];
            BOOL allowed = kind == 1 || (m_carried != 0 && kind == 3) || (m_carried == 0 && kind == 2);
            m_brain->m_lobes[6].m_cells[k].m_value0e = allowed ? 0 : 1;
        }
        BOOL instructed = FALSE;
        if (m_pendingObject != -1 && m_pendingDelay != 0 && m_carried != 0) {
            // an instruction waiting for this kind of object is carried out now
            Object* object = Object::FindByHandle(m_carried);
            // FIXED (was ORIGINAL BUG): check `object != NULL` before calling GetGenusIndex() in both blocks below so
            // a vanished attended object does not crash.
            if (object == NULL) {
                m_carried = 0;
            } else if (object->GetGenusIndex() == m_pendingObject) {
                m_brain->AddToOutput(3, m_pendingVerb, m_pendingStrength);
                m_pendingObject = -1;
                instructed = TRUE;
            }
        }
        if (!instructed && m_carried != 0) {
            Object* object = Object::FindByHandle(m_carried);
            if (object == NULL) {
                m_carried = 0;
            } else {
                int genus = object->GetGenusIndex();
                // a word it hardly knows: 1 in 5 it asks what the object is ("<what> dat?" or "<what> dis?")
                if (genus >= 0 && 16 + genus < 86 && m_entries[16 + genus].m_strength < 160 && RandomRange(5) == 0) {
                    m_brain->AddToOutput(2, genus, 30);
                    char question[36];
                    lstrcpynA(question, m_entries[76].m_spoken, sizeof(question) - 6);
                    AppendStr(question, sizeof(question), RandomRange(2) == 0 ? " dat?" : " dis?");
                    Say(question);
                }
            }
        }
    }
    for (int cell = 0; cell < 40; cell++) {
        m_slots[cell].m_value04 = 0xff;
    }
}

// How strongly to notice an object of a genus: strongly (180) the first time, weakly (80) after that.
// 0x004167d0
int Creature::Notice(Object* object)
{
    if (object == NULL) {
        return 80;
    }
    int genus = object->GetGenusIndex();
    if (genus < 0 || genus >= 40) {
        return 80;
    }
    if (m_slots[genus].m_value11 == 0) {
        m_slots[genus].m_value11 = 1;
        return 180;
    }
    return 80;
}

// Says one vocabulary word aloud and lets the creatures in sight hear it (message 6).
// 0x004153b0
void Creature::SayWord(int word)
{
    if (word < 0 || word >= 86) {
        return;
    }
    int delay;
    SayTimed(m_entries[word].m_spoken, &delay);
    PostToCreaturesInSight(this, 6, word, 0, delay);
}

// The "mate" script command: if the creature is attending to a female of its own kind, she may conceive by it.
// 0x00416e40
void Creature::Mate()
{
    CClassifier mate(GetClassifier().m_ids >> 8, (BYTE)GetClassifier().m_ids, 2, 0);
    if (m_carried == 0) {
        return;
    }
    Object* other = Object::FindByHandle(m_carried);
    if (other == NULL) {
        m_carried = 0;
        return;
    }
    if (other->GetClassifier().IsEqual(mate)) {
        static_cast<Creature*>(other)->Conceive(m_value44dc, m_senses[0x1f], m_senses[0x20]);
        m_value44dc = 0;
    }
}

// This creature (the mother) may conceive: when fertile, not yet pregnant and lucky, a child genome is bred
// from both parents and kept in m_value44e0.
// 0x00416f40
void Creature::Conceive(DWORD dadId, UINT dadScale, UINT dadAge)
{
    if (m_value44dc != 0 && dadId != 0 && m_value44e0 == 0 &&
        (UINT)RandomRange(256) < (UINT)m_senses[0x1e]) {
        m_value44e0 = CGenome::Breed(m_value44dc, dadId, m_senses[0x1f], m_senses[0x20], dadScale, dadAge);
    }
}

// Decides where to go: scores every remembered place and object by how much its associated chemicals would
// satisfy the current drives. An object of interest gets more attention; a place gets the best of 12 ways of
// approaching it, given to the brain as an instruction.
// 0x00416fc0
void Creature::Step416fc0()
{
    int weights[17];
    int scores[39];
    int moved = 0;
    for (int k = 0; k < 17; ++k) {
        weights[k] = g_driveApproachWeights[k] * m_drives[k] / 256;
    }
    // FIXED (was ORIGINAL QUIRK): find the true maximum drive weight before dividing by 4 (with a floor of 10), so a
    // smaller later drive cannot reduce `scale`.
    int maxWeight = 40;
    for (int k = 0; k < 17; ++k) {
        if (weights[k] > maxWeight) {
            maxWeight = weights[k];
        }
    }
    int scale = maxWeight / 4;
    // each known place (slots 1 .. 39 with an x) scored by its chemical associations against the weighted drives
    for (int i = 0; i < 39; ++i) {
        scores[i] = 0;
        if (m_slots[i + 1].m_value08 != -1) {
            for (int k = 0; k < 17; ++k) {
                scores[i] += (UINT)(m_associations[i + 1][k] * weights[k]) >> 8;
            }
        }
    }
    int chosen = 1;
    int best = -0x7fff;
    for (int i = 1; i < 40; ++i) {
        if (scores[i - 1] > best && m_slots[i].m_value08 > -1) {
            best = scores[i - 1];
            chosen = i;
        }
    }
    if (best <= 0) {
        return;
    }
    CreatureSlot14* slot = &m_slots[chosen];
    if (slot->m_value00 == 0) {
        // a place: forgotten (x / y -1) when it can be seen from the head
        Limb* head = m_limbs[0];
        if (head != NULL && head->m_owner != NULL && head->m_owner->m_size > 0 && g_map != NULL) {
            CGallery* gallery = head->m_owner;
            int x = (gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim10 >> 1) + head->m_field10;
            int y = (gallery->m_images[gallery->ClampFrame(head->m_flag8)].m_dim12 >> 1) + head->m_field14;
            if (g_map->CanSee(x, y, slot->m_value08, slot->m_value0c, m_value1e4, m_value1e8)) {
                slot->m_value08 = -1;
                slot->m_value0c = -1;
                return;
            }
        }
    }
    if (slot->m_value00 != 0) {
        // an object: attended unless it is the one carried
        if (slot->m_value00 == (int)m_carried) {
            return;
        }
        if (m_brain != NULL) {
            m_brain->AddToOutput(2, chosen, (BYTE)scale);
        }
        return;
    }
    // the way to approach the place: each of the 12 scored by the situation, the best instructed
    int ways[12];
    for (int k = 0; k < 12; ++k) {
        ways[k] = 0;
    }
    int slot27 = m_slots[27].m_value00 != 0;
    int slot26 = m_slots[26].m_value00 != 0;
    int slot31 = m_slots[31].m_value00 != 0;
    int slot33 = m_slots[33].m_value00 != 0;
    if (m_slots[2].m_value00 != 0) {
        Object* object = Object::FindByHandle(m_slots[2].m_value00);
        if (object == NULL) {
            moved = 1;
        } else {
            moved = (object->m_value34 != 0) + 1;
        }
    }
    int right = slot->m_value08 > m_x;
    int below = slot->m_value0c > m_value28;
    int above = slot->m_value0c < m_value20;
    // FIXED: use the actual left/right rows (11 / 12) and above/below rows (13 / 14) of g_approachTable instead of
    // off-by-one [10 + right] and out-of-bounds reads into g_driveApproachWeights (rows 17 / 18).
    for (int k = 0; k < 12; ++k) {
        ways[k] += g_approachTable[11 + right][k] + g_approachTable[8 + moved][k] + g_approachTable[6 + slot33][k] +
                   g_approachTable[4 + slot26][k] + g_approachTable[2 + slot31][k] + g_approachTable[slot27][k];
        if (above) {
            ways[k] += g_approachTable[13][k];
        }
        if (below) {
            ways[k] += g_approachTable[14][k];
        }
    }
    int way = 0;
    int top = -9999;
    for (int k = 0; k < 12; ++k) {
        if (ways[k] > top) {
            top = ways[k];
            way = k;
        }
    }
    if (top > 0) {
        Instruct(g_approachTable[15][way], g_approachTable[16][way], scale, scale);
    }
}

// Per-tick upkeep: bacteria act on the biochemistry, the creature decides where to go (when free to), and its
// threat level for the music is set from anger (drive 11), with grendels counting as more threatening.
// 0x00412620
void Creature::Step412620()
{
    m_bacterium.Affect(m_biochemistry);
    if (m_value44e4 == 0 && m_value354 == 0 && m_value2c == NULL && m_value44d4 == 0) {
        Step416fc0();
    }
    BYTE genus = (BYTE)GetClassifier().m_ids;
    if (genus == 1) {
        m_value1f4 = m_drives[11];
    } else if (genus == 2) {
        m_value1f4 = (m_drives[11] >> 1) + 0x80;
    } else if (genus == 3) {
        m_value1f4 = m_drives[11] >> 1;
    }
}

int g_instinctsProcessed;  // 0x00475c40 the instincts processed so far (all creatures)

// Processes one pending instinct (a dream-like training run of the brain) per call. While instincts remain the
// creature is held still (m_value44d4 set).
// 0x00412770
void Creature::Step412770()
{
    if (m_value44d4 == 0) {
        return;
    }
    if (m_objectCount <= 0) {
        m_value44d4 = 0;
        return;
    }
    if (m_objects[0] != NULL &&
        static_cast<CInstinct*>(m_objects[0])->Process(m_brain, m_biochemistry, g_instinctsProcessed) != 1) {
        return;
    }
    delete m_objects[0];
    for (int k = 1; k < m_objectCount; k++) {
        m_objects[k - 1] = m_objects[k];
    }
    m_objectCount--;
    if (m_objectCount == 0) {
        m_value44d4 = 0;
    } else if (m_lifeStage != 0) {
        m_value44d4--;
    }
    g_instinctsProcessed++;
}

// The main thinking tick: every second tick the brain runs and the creature picks an action; the biochemistry
// runs every tick. Nothing happens while instincts are being processed or after death.
// 0x004126c0
void Creature::Step4126c0()
{
    if (m_value44d4 == 0) {
        if (m_value44e4 != 0) {
            return;
        }
        if ((m_value4428 & 1) && m_brain != NULL) {
            m_brain->AddToOutput(6, (signed char)m_value1a9c, m_value1a9d * 2);
            BOOL unconscious = !m_brain->Update();
            if (m_value44e4 == 0) {
                m_brain->m_value32f8++;
            }
            if (unconscious != m_value354) {
                SetUnconscious(unconscious);
            }
            if (!unconscious) {
                Step416810();
            }
        }
        if (m_biochemistry != NULL) {
            m_biochemistry->Update(m_value4428);
        }
    }
    if (m_value44e4 == 0) {
        m_value4428++;
    }
}

// Forgets the attended objects that have gone out of view.
// 0x00415d00
void Creature::Step415d00()
{
    if (m_value44e4 == 0) {
        for (int cell = 1; cell < 40; cell++) {
            if (m_slots[cell].m_value00 != 0) {
                Object* object = Object::FindByHandle(m_slots[cell].m_value00);
                if (object != NULL && GetProximity(object) == 0) {
                    if (cell == 1 && m_brain != NULL && m_brain->m_lobeCount > 7 &&
                        m_brain->m_lobes[7].m_cells != NULL && m_brain->m_lobes[7].m_cellCount > 1) {
                        UINT attention = m_brain->m_lobes[7].m_cells[1].m_output;
                        if ((UINT)m_value1dc0 < attention) {
                            m_value1dc0 = attention;
                        }
                    }
                    m_slots[cell].m_value00 = 0;
                    m_slots[cell].m_value10 = 0;
                    if (m_brain != NULL) {
                        m_brain->SetState(7, cell, 0);
                    }
                }
            }
        }
    }
}

// Watches the world: tracks how the attended objects move, notices new objects in view, reacts to lifts on
// either side, and feeds the brain's sensory lobe with what it carries and with any edge (drop) ahead of it.
// 0x00416010
void Creature::Step416010()
{
    if (m_value44e4 != 0) {
        return;
    }
    if (m_value352 == 0 || m_value354 == 0) {
        AttendDropped();
        // the objects attended to: a gone one is forgotten; a seen one that moved stimulates (5 nearer, 6 further away, by how
        // far it went sideways) or, moving more up or down, gains attention (lobe 2); its place is noted
        for (int cell = 1; cell < 40; cell++) {
            CreatureSlot14& slot = m_slots[cell];
            if (slot.m_value00 == 0) {
                continue;
            }
            Object* object = Object::FindByHandle(slot.m_value00);
            if (object == NULL) {
                slot.m_value00 = 0;
                continue;
            }
            int x = object->Slota0();
            int lastX = slot.m_value08;
            int y = object->Slota4();
            int lastY = slot.m_value0c;
            BOOL moved = lastX != -1 && (WorldDeltaX(lastX, x, TRUE) > 0 || abs(lastY - y) > 0);
            BOOL seen = CanSee(object, -1) != 0;
            if (moved && seen) {
                int across = WorldDeltaX(lastX, x, TRUE) / 2;
                if (across > 255) {
                    across = 255;
                }
                int down = abs(lastY - y) / 2;
                if (down > 255) {
                    down = 255;
                }
                if (across > down) {
                    int before = WorldDeltaX(lastX, Slota0(), TRUE);
                    int after = WorldDeltaX(x, Slota0(), TRUE);
                    if (after < before) {
                        Stimulate(object, 5, across);
                    } else {
                        Stimulate(object, 6, across);
                    }
                } else if (m_brain != NULL) {
                    m_brain->AddToOutput(2, object->GetGenusIndex(), (BYTE)(down / 3));
                }
            }
            slot.m_value08 = x;
            slot.m_value0c = object->Slota4();
        }
        // every live object it can see whose genus slot is empty, or holds another object it has not noticed yet (and not the
        // one carried), is noticed (stimulus 8); a replaced one also clears its attention cell (lobe 7)
        POSITION pos = g_objects.GetStartPosition();
        while (pos != NULL) {
            DWORD handle;
            Object* object = NULL;
            g_objects.GetNextAssoc(pos, handle, object);
            if (object == NULL || object->m_killed != 0) {
                continue;
            }
            int genus = object->GetGenusIndex();
            if (genus < 0 || genus >= 40) {
                continue;
            }
            CreatureSlot14& slot = m_slots[genus];
            if (slot.m_value00 == 0) {
                if (CanSee(object, -1)) {
                    Stimulate(object, 8, Notice(object));
                    slot.m_value10 = 1;
                }
            } else if (slot.m_value00 != (int)handle && slot.m_value10 == 0 && slot.m_value00 != (int)m_carried &&
                       CanSee(object, -1)) {
                Stimulate(object, 8, Notice(object));
                slot.m_value10 = 1;
                if (m_brain != NULL) {
                    m_brain->SetState(7, genus, 0);
                }
            }
        }
        // the attended objects coming into sight are noticed again (a third as strongly); those out of sight are unmarked
        for (int cell = 1; cell < 40; cell++) {
            CreatureSlot14& slot = m_slots[cell];
            if (slot.m_value00 == 0) {
                continue;
            }
            Object* object = Object::FindByHandle(slot.m_value00);
            if (object == NULL) {
                continue;
            }
            if (slot.m_value10 == 0 && CanSee(object, -1)) {
                Stimulate(object, 8, Notice(object) / 3);
                slot.m_value10 = 1;
            } else if (slot.m_value10 != 0 && !CanSee(object, -1)) {
                slot.m_value10 = 0;
            }
        }
        // the lifts on either side (outside a vehicle): one coming nearer (0x24) or going away (0x25) stimulates genus 10, the
        // more the nearer it is and the faster it moves (in three quarters of the creature's width)
        if (m_value14 != 3) {
            int reach = Slota8() * 3 / 4;
            int distance = FindLiftDistance(0, this);
            if (reach > 0 && distance != -1 && m_value4418 != -1) {
                int speed = abs(distance - m_value4418) * 255 / reach;
                if (speed > 255) {
                    speed = 255;
                }
                int nearness = 300 - abs(distance);
                int strength = nearness * nearness * speed / 90000;
                if (distance > m_value4418) {
                    StimulateGenus(10, 0x25, strength);
                } else if (distance < m_value4418) {
                    StimulateGenus(10, 0x24, strength);
                }
            }
            m_value4418 = distance;
            distance = FindLiftDistance(1, this);
            if (reach > 0 && distance != -1 && m_value441c != -1) {
                int speed = abs(distance - m_value441c) * 255 / reach;
                if (speed > 255) {
                    speed = 255;
                }
                int nearness = 300 - abs(distance);
                int strength = nearness * nearness * speed / 90000;
                if (distance > m_value441c) {
                    StimulateGenus(10, 0x25, strength);
                } else if (distance < m_value441c) {
                    StimulateGenus(10, 0x24, strength);
                }
            }
            m_value441c = distance;
        }
    }
    // a creature carried: lobe 5 cell 15, and its relation to this one (17 a parent, 18 a child, 16 a sibling, 19 of the same
    // kind and the other sex)
    if (m_carried != 0) {
        Object* object = Object::FindByHandle(m_carried);
        if (object == NULL) {
            m_carried = 0;
        } else if (HIBYTE(object->m_classifier.m_ids) == 4 && m_brain != NULL) {
            Creature* other = (Creature*)object;
            m_brain->SetOutput(5, 15, 255);
            if (other->m_value218 == m_value21c || other->m_value218 == m_value220) {
                m_brain->SetOutput(5, 17, 255);
            }
            if (other->m_value21c == m_value218 || other->m_value220 == m_value218) {
                m_brain->SetOutput(5, 18, 255);
            }
            // FIXED (was ORIGINAL QUIRK): require non-zero parent moniker so creatures with unknown parents do not
            // falsely count as siblings.
            if ((m_value21c != 0 && other->m_value21c == m_value21c) ||
                (m_value220 != 0 && other->m_value220 == m_value220)) {
                m_brain->SetOutput(5, 16, 255);
            }
            if (other->m_classifier.m_ids == m_classifier.m_ids && other->m_value44d9 != m_value44d9) {
                m_brain->SetOutput(5, 19, 255);
            }
        }
    }
    // the edge it faces (plane row 2: right, 3: left): within 0x80 of it, with no wall found there or the floor steeper than
    // 200, lobe 5 cell 3 gets (0x7f - the distance) * 2
    if (m_value1ec != NULL) {
        // FIXED (was ORIGINAL BUG): initialise `side = -1` so planes other than 2 and 3 do not read a stale stack value.
        int side = -1;
        if (m_bodyPlane == 2) {
            side = 1;
        } else if (m_bodyPlane == 3) {
            side = 0;
        }
        if (side == 1 || side == 0) {
            BYTE permeability;
            BOOL found;
            CPoint centre = GetCentre();
            int wall = m_value1ec->FindWall(centre.x, centre.y, side, m_value1e4, &permeability, &found);
            if (wall >= 0) {
                int slope = m_value1ec->GetFloorSlope(wall);
                int distance = CRoom::EdgeDistance(side, this, wall);
                if (distance <= 0x80 && distance >= 0 && (!found || slope > 200) && m_brain != NULL) {
                    m_brain->SetOutput(5, 3, (0x7f - distance) * 2);
                }
            }
        }
    }
    // in a vehicle (or held): lobe 5 cell 4
    if (m_value2c != NULL && m_brain != NULL) {
        m_brain->SetOutput(5, 4, 0x7f);
    }
}

// How close an object is: 0 out of sight, 2 within reach of a hand, 1 visible but not in reach.
// 0x00412dd0
int Creature::GetProximity(Object* object)
{
    if (object == NULL) {
        return 0;
    }
    int x;
    int y;
    object->Slot9c(&x, &y, 0);
    if (!object->CanSee(this, m_value1e8 * 4)) {
        return 0;
    }
    if (WorldDeltaX(x, m_limbX[3], TRUE) <= 0x36 && abs(y - m_limbY[3]) <= 0x36) {
        return 2;
    }
    if (WorldDeltaX(x, m_limbX[4], TRUE) <= 0x36 && abs(y - m_limbY[4]) <= 0x36) {
        return 2;
    }
    return 1;
}

// Whether any creature other than the object is touching it or carrying it. (Static in practice: `this` is not
// used.)
// 0x00412e90
BOOL Creature::IsTouching(Object* object)
{
    if (object == NULL) {
        return FALSE;
    }
    RECT bound;
    object->GetBound(&bound);
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures.GetAt(i);
        if (creature == NULL || creature == object) {
            continue;
        }
        if ((object->m_flags & 8) != 0 && creature->m_value2c == object) {
            return TRUE;
        }
        RECT theirs;
        RECT overlap;
        creature->GetBound(&theirs);
        if (IntersectRect(&overlap, &bound, &theirs)) {
            return TRUE;
        }
    }
    return FALSE;
}

// Looks at the object the hand last let go of, if the creature can see it.
// 0x004166f0
void Creature::AttendDropped()
{
    if (g_object4805b8 != NULL) {
        int genus = g_object4805b8->GetGenusIndex();
        if (genus < 0 || genus >= 40) {
            return;
        }
        Object* attended = FindByHandle(m_slots[genus].m_value00);
        if (g_object4805b8 != attended) {
            if (CanSee(g_object4805b8, -1)) {
                Attend(g_object4805b8);
            }
        }
    }
}

// Knocks the creature out (stars over its head, it lets go of everything, collapses) or brings it round.
// 0x004179a0
void Creature::SetUnconscious(BOOL unconscious)
{
    if (unconscious == m_value354) {
        return;
    }
    m_value354 = unconscious;
    if (unconscious) {
        if (m_value352 != 0) {
            SetAsleep(FALSE);
        }
        RECT bound;
        GetBound(&bound);
        CGallery* stars = AcquireBacking(0x72617473, 0, 10, 0);
        if (stars != NULL && m_limbs[0] != NULL) {
            Object* object = new SimpleObject(stars, m_limbs[0]->GetFrameCentre().x - 0x18, Slota4() - 0x14, m_limbs[0]->GetPlane() + 1, 0x10,
                                              CClassifier(2, 1, 4, 0), 0xff, 0xff, 0xff, 0);
            m_object4410 = object;
            object->SendEvent(1, object, FALSE, 0, 0);
        }
        m_carried = 0;
        ReleaseMacrosOf(this);
        Slotc8(0x3a, 0);
    } else if (m_object4410 != NULL) {
        m_object4410->Kill();
        m_object4410 = NULL;
    }
}

// Puts the creature to sleep (a 'zzz' above its head) or wakes it.
// 0x00417810
void Creature::SetAsleep(BOOL asleep)
{
    if ((UINT)asleep == m_value352) {
        return;
    }
    m_value352 = (BYTE)asleep;
    if (asleep) {
        if (m_value354 != 0) {
            SetUnconscious(FALSE);
        }
        CGallery* zs = AcquireBacking(0x7a7a7a7a, 0, 0x11, 0);
        if (zs != NULL && m_limbs[0] != NULL) {
            m_object440c = new SimpleObject(zs, Slota0(), Slota4() - 0x32, m_limbs[0]->GetPlane() + 1, 0x10, CClassifier(2, 1, 5, 0), 0xff, 0xff,
                                            0xff, 0);
            BYTE genus = (BYTE)GetClassifier().m_ids;
            m_object440c->SendEvent(genus == 2 ? 2 : 1, m_object440c, FALSE, 0, 0);
        }
    } else if (m_object440c != NULL) {
        m_object440c->SendEvent(0, m_object440c, FALSE, 0, 0);
        m_object440c->Kill();
        m_object440c = NULL;
    }
}

// Physical sensations: what it carries, bumps, falling and landing become stimuli and sensory inputs, and the
// drive levels are copied into the brain's drive lobe (1).
// 0x00415e30
void Creature::Step415e30()
{
    if (m_value44e4 != 0 || m_value354 != 0) {
        return;
    }
    if (m_carried != 0) {
        Object* carried = Object::FindByHandle(m_carried);
        if (carried == NULL) {
            m_carried = 0;
        } else if (m_brain != NULL) {
            m_brain->SetOutput(5, 13, carried->m_value34 != 0 ? 0xff : 0);
            int distance = WorldDeltaX(Slota0(), m_carryX, TRUE);
            if (distance < 0x80) {
                m_brain->SetOutput(5, 12, 0xff - distance * 2);
            }
        }
    }
    if (m_value344 != 0) {
        m_value344 = 0;
        if (m_value2c == NULL) {
            Stimulate(this, 7, 0xff);
        }
    }
    // ORIGINAL QUIRK: reboundX is computed and never used; only the vertical factor matters for a fall.
    int reboundX = m_value208;
    int reboundY = m_value208;
    if (m_value1ec != NULL && *m_value1ec->GetType() == 2) {
        GetReboundFactors(&reboundX, &reboundY);
    }
    if (m_updateIndex != -1 && m_value1f8 * (100 - reboundY) / 100 <= m_velocity.y) {
        int fall = abs(GetVelocity().y) < 0xff ? abs(GetVelocity().y) : 0xff;
        Stimulate(this, 0x26, fall);
    }
    if (m_value348 != 0) {
        m_value348 = 0;
        int landing = m_value34c - m_value1f8;
        if (landing < 0) {
            landing = 0;
        }
        if (landing >= 0xff) {
            landing = 0xff;
        }
        Stimulate(this, 0x27, landing);
        m_value34c = 0;
    }
    if (m_brain != NULL) {
        for (int drive = 0; drive < 17; drive++) {
            m_brain->SetOutput(1, drive, m_drives[drive]);
        }
    }
}

// The "name" script command: renames the creature in its register and as its own vocabulary word.
// 0x00410db0
void Creature::SetName(const char* name)
{
    if (name == NULL) {
        return;
    }
    try {  // the original's catch (0x00410e5c): ReportError(0, 0), Delete
        m_register.m_name = name;
        // FIXED (was ORIGINAL BUG): CreatureEntry38::SetWord now bounds copies with lstrcpynA so names over 24
        // characters cannot overrun m_word / m_spoken (fixes both SetName and SetRecord).
        m_entries[16].SetWord(name);
        m_entries[16].m_strength = 0xff;
        reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Update(&m_register);
        UpdateCreatureMenu();
        if (reinterpret_cast<Creature*>(g_macroTarget) == this) {
            NotifyClients(2, 7, 0, 0);
            if (g_eyeView != NULL) {
                g_eyeView->Retarget();
            }
        }
    } catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }
}

// Fills the creature's register from a text record (e.g. from a kit) and updates its name everywhere.
// 0x00410e80
void Creature::SetRecord(const char* record)
{
    if (record == NULL) {
        return;
    }
    try {  // the original's catch (0x00410f5d): ReportError(0, 0), Delete
        m_register.ParseRecord(record);
        CString name((LPCSTR)m_register.m_name);  // CString(LPCSTR) #537 (0x00410ec5), not the copy constructor
        UpdateCreatureMenu();
        m_entries[16].SetWord((LPCSTR)name);
        m_entries[16].m_strength = 0xff;
        // FIXED (was ORIGINAL QUIRK): update the game log unconditionally (matching SetName), not only when selected.
        reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Update(&m_register);
        if (reinterpret_cast<Creature*>(g_macroTarget) == this) {
            NotifyClients(2, 7, 0, 0);
            if (g_eyeView != NULL) {
                g_eyeView->Retarget();
            }
            if (g_mainFrame != NULL) {
                g_mainFrame->UpdateTitle();
            }
        }
    } catch (CException* e) {
        e->ReportError(0, 0);
        e->Delete();
    }
}

// the names a creature taught every word may get: 15 when m_value44d9 is 1, else 2
static const char* const s_learntNames1[15] = {"Steve", "Dr.Pete", "Chilvers", "Mark", "Pete", "Gary", "Ben", "Sean",
                                               "Dylan", "Toby", "Keith", "Robin", "Kiwi Ben", "John", "Robert"};
static const char* const s_learntNames2[2] = {"Alima", "Sigh!"};

// Debug menu command: teaches the creature every object word at full strength, gives it a random name, makes a
// newborn a baby, and sets it waiting for instincts.
// 0x00413e20
void Creature::LearnAllWords()
{
    {   // the original destroys words right after the loop (~CString at 0x00413ee4, seen on XP): its own block
        CString words;
        words = (LPCSTR)reinterpret_cast<SFCDoc*>(g_doc)->m_objectNames;
        int length = words.GetLength();
        int entry = 0;
        for (int i = 0; entry < 86 && i < length; i++) {
            // FIXED (was ORIGINAL QUIRK): stop at end of string (`i < length`), and skip any trailing characters up to
            // the next '|' when a word exceeds 24 characters instead of splitting it into the next entry.
            char word[0x2c];
            char* out = word;
            while (i < length && ((LPCSTR)words)[i] != '|') {
                if (out - word < 0x18) {
                    *out++ = ((LPCSTR)words)[i];
                }
                i++;
            }
            *out = '\0';
            m_entries[entry].SetWord(word);
            m_entries[entry].m_strength = 0xff;
            entry++;
        }
    }
    const char* name = m_value44d9 == 1 ? s_learntNames1[RandomRange(15)] : s_learntNames2[RandomRange(2)];
    m_entries[16].SetWord(name);
    m_entries[16].m_strength = 0xff;
    if (m_lifeStage < 1) {
        try {
            ++m_lifeStage;
            m_register.m_lifeStage = m_lifeStage;
            reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Update(&m_register);
        } catch (CException* e) {
            e->ReportError(0, 0);
            e->Delete();
        }
        NotifyClients(2, 9, m_lifeStage, 0);
        Develop();
    }
    m_value44d4 = 8;
    Say("WAIT FOR INSTINCTS!");
}

// Tells every object the creature holds to drop (message 5). If it held nothing, it gets stimulus 0.
// 0x00410ff0
void Creature::DropAll()
{
    int dropped = 0;
    POSITION pos = g_objects.GetStartPosition();
    while (pos != NULL) {
        DWORD handle;
        Object* object = NULL;
        g_objects.GetNextAssoc(pos, handle, object);
        if (object == NULL || object->m_killed != 0) {
            continue;
        }
        if (object->m_value2c == this) {
            PostObjectMessage(this, object, 5, 0, 0, 0);
            dropped++;
        }
    }
    if (dropped == 0) {
        Stimulate(this, 0, 0xff);
    }
}

// The decision: first the involuntary actions the chemistry triggers (their scripts run), otherwise the
// action the brain's decision lobe wants most among those possible now. A new action is started, and now and
// then the creature says what it does or how it feels.
// 0x00416810
void Creature::Step416810()
{
    int best = 0;
    int choice = 0;
    if (m_value44d4 != 0 || m_value354 != 0 || (m_value1f5 & 2) != 0 || (signed char)m_value1a9e > -1 ||
        m_brain == NULL || m_brain->m_lobeCount <= 6 || m_brain->m_lobes[6].m_cells == NULL ||
        m_brain->m_lobes[6].m_cellCount < 16) {
        return;
    }
    // the instincts: each pair of m_senses[0x22 ..] is a level and a delay; a waiting one counts its delay down, a ready one
    // beats a random 0 .. 255 to compete; the strongest wins
    int instinct = -1;
    int strongest = 0;
    BYTE* pair = &m_senses[0x22];
    for (int k = 0; k < 8; ++k, pair += 2) {
        if (pair[1] != 0) {
            --pair[1];
        } else if (pair[0] != 0) {
            int level = pair[0];
            if (level > RandomRange(256) && level > strongest) {
                instinct = k;
                strongest = level;
            }
        }
    }
    if (strongest > 0 && m_value352 == 0 && m_value354 == 0 && m_value44e4 == 0 && instinct != (signed char)m_value1a9e) {
        m_value1a9e = (BYTE)instinct;
        m_value1a9d = 0;
        m_value1a9c = 0;
        CClassifier script = GetClassifier();
        script.SetEvent(instinct + 0x40);
        if (FireScript(this, this, script, FALSE, 0, 0)) {
            return;
        }
    }
    // the decision: the most active cell of lobe 6 among the actions possible now
    for (int k = 0; k < 16; ++k) {
        BYTE kind = g_actionKinds[k];
        if (kind == 1 || (m_carried != 0 && kind == 3) || (m_carried == 0 && kind == 2)) {
            int state = m_brain->m_lobes[6].m_cells[k].m_state;
            if (state > best) {
                best = state;
                choice = k;
            }
        }
    }
    if (choice != (signed char)m_value1a9c) {
        m_brain->SetState(6, (signed char)m_value1a9c, 0);
        SetAsleep(FALSE);
        m_value1a9e = 0xff;
        PerformAction(choice);
        if (RandomRange(6) == 0) {
            if (RandomRange(256) > m_drives[16]) {
                Hear4c();
            } else {
                Hear08();
            }
        }
        m_brain->AddToOutput(6, choice, 10);
    }
}

// Starts action `action`: runs the script for it, on the object attended to (event 0x10 + action) or, failing
// that, the creature's own (event 0x20 + action). Inside a vehicle a positive action also works the vehicle.
// 0x00415500
void Creature::PerformAction(int action)
{
    Object* carried = NULL;
    if (m_carried != 0) {
        carried = Object::FindByHandle(m_carried);
        if (carried == NULL)
            m_carried = 0;
    }
    CompoundObject* vehicle = (CompoundObject*)m_value2c;
    if (vehicle != NULL && carried != vehicle) {
        for (int k = 0; k < 6; ++k) {
            if (vehicle->m_functionHotspot[k] != -1 && vehicle->m_functionMessage[k] == 2 &&
                (vehicle->m_functionFlags[k] & 1) != 0) {
                if (carried != NULL && action > 0)
                    PostObjectMessage(this, vehicle, 2, 0, 0, 0);
                break;
            }
        }
    }
    m_value1a9c = (BYTE)action;
    m_value1a9e = 0xff;
    UINT event = action + (carried != NULL ? 0x10 : 0x20);
    CClassifier script;
    if (carried != NULL) {
        // LOGIC NOTE: for an attended creature the classifier stays empty, so this lookup normally fails and the
        // creature's own script for the action runs below.
        if (HIBYTE(carried->m_classifier.m_ids) != 4)  // not a creature
            script.Assign(carried->GetClassifier());
        script.SetEvent(event);
        if (FireScript(this, this, script, FALSE, 0, 0))
            return;
    }
    script.Assign(GetClassifier());
    script.SetEvent(event);
    if (!FireScript(this, this, script, FALSE, 0, 0) && m_brain != NULL)
        m_brain->SetState(6, (char)m_value1a9c, 0);
}
