// NornVerter.exe: what the converter (src/norn_converter.h) learns about the Creatures 1 creature it converts, and the
// messages it leaves for the dialog. The main dialog (template 0x66, constructor
// 0x004092a0) holds one at +0x11c and hands it to its converter (+0xe8); before each file the dialog calls Reset (with its
// batch flag +0x15f8), shows m_messages when a conversion fails and m_sourcePath / m_converted in the completion message
// (string 0x74). 0x14dc bytes; the layout is what Reset 0x00412950 and the converter's readers and writers show.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// a word of the Creatures 1 creature's vocabulary as its export saves it (the dialog constructs the 80 of them with
// 0x00409530: two empty strings)
struct C1Word {
    CString m_word;    // +0x00 the word as taught
    CString m_spoken;  // +0x04 the creature's own pronunciation of it
    int m_strength;    // +0x08 how well it is known (Reset leaves it alone)
};
VALIDATE_SIZE(C1Word, 0x0c);

class C1CreatureData {
public:
    enum {
        NUM_BODY_REGIONS = 5,    // appearance genes: the region numbers (not range checked by the gene readers)
        NUM_POSES = 256,         // pose genes: the pose number
        POSE_LENGTH = 15,        // a pose gene's 15 pose characters
        NUM_GAITS = 16,          // gait genes: the gait number
        NUM_C1_GAITS = 8,        // the gaits Creatures 1 has (all Reset clears)
        GAIT_LENGTH = 8,         // a gait gene's 8 pose numbers
        NUM_PIGMENTS = 3,        // pigment genes: red, green, blue
        NUM_REGISTER_TEXTS = 6,  // the texts of the Creatures 1 register entry (birth date and the rest)
        NUM_CHEMICAL_LEVELS = 256,
        NUM_WORDS = 80,          // the Creatures 1 vocabulary
        MALE = 1,
        FEMALE = 2               // what Reset assumes
    };

    BYTE m_appearance[NUM_BODY_REGIONS];             // +0x000 Creatures 1 appearance genes: the variant of each body region
    BYTE m_poses[NUM_POSES][POSE_LENGTH];            // +0x005 the Creatures 2 pose genes' characters (life stage tables)
    BYTE m_gaits[NUM_GAITS][GAIT_LENGTH];            // +0xf05 the Creatures 2 gait genes' poses (life stage tables)
    CByteArray m_pigments[NUM_PIGMENTS];             // +0xf88 the amounts of the Creatures 1 pigment genes, in gene order
    BYTE m_genus;                                    // +0xfc4 Creatures 1 genus (0 Norn); the genus gene's first byte
    DWORD m_mother;                                  // +0xfc8 the mother's moniker
    DWORD m_father;                                  // +0xfcc the father's moniker
    DWORD m_moniker;                                 // +0xfd0 the creature's moniker
    CString m_name;                                  // +0xfd4 its name, "<UnNamed>" when it has none
    CString m_registerTexts[NUM_REGISTER_TEXTS];     // +0xfd8 the Creatures 1 register texts (the register's +0x1c .. +0x30)
    BYTE m_expression;                               // +0xff0 the skeleton's face expression
    BYTE m_eyesOpen;                                 // +0xff1
    BYTE m_value115;                                 // +0xff2 (Creatures 1 Skeleton m_value115)
    BYTE m_sex;                                      // +0xff3 MALE or FEMALE
    BYTE m_lifeStage;                                // +0xff4 0 baby .. 6 senile
    CString m_pose;                                  // +0xff8 the current pose string
    DWORD m_gamete;                                  // +0xffc (Creatures 1 Creature m_gamete; not used)
    DWORD m_child;                                   // +0x1000 (m_child; not used)
    BYTE m_dead;                                     // +0x1004 (m_dead; not used)
    DWORD m_tick;                                    // +0x1008 Creatures 1 Creature m_tick
    DWORD m_ageTicks;                                // +0x100c Creatures 1 Creature m_ageTicks
    CString m_messages;                                // +0x1010 what went wrong (shown by the dialog)
    CString m_converted;                             // +0x1014 the titles of the files written, each followed by ", "
    CString m_sourcePath;                            // +0x1018 the path the dialog took the files from
    BYTE m_chemicals[NUM_CHEMICAL_LEVELS];                 // +0x101c the Creatures 1 chemical concentrations (not used)
    C1Word m_words[NUM_WORDS];                       // +0x111c

    // 0x00412950 everything cleared for the next file (sex FEMALE; the word strengths, m_gamete, m_child and m_dead stay);
    // the list of converted files and the source path only when keepFileList is false (a single conversion)
    void Reset(bool keepFileList);
};
VALIDATE_OFFSET(C1CreatureData, m_poses, 0x005);
VALIDATE_OFFSET(C1CreatureData, m_gaits, 0xf05);
VALIDATE_OFFSET(C1CreatureData, m_pigments, 0xf88);
VALIDATE_OFFSET(C1CreatureData, m_genus, 0xfc4);
VALIDATE_OFFSET(C1CreatureData, m_mother, 0xfc8);
VALIDATE_OFFSET(C1CreatureData, m_moniker, 0xfd0);
VALIDATE_OFFSET(C1CreatureData, m_name, 0xfd4);
VALIDATE_OFFSET(C1CreatureData, m_registerTexts, 0xfd8);
VALIDATE_OFFSET(C1CreatureData, m_expression, 0xff0);
VALIDATE_OFFSET(C1CreatureData, m_sex, 0xff3);
VALIDATE_OFFSET(C1CreatureData, m_lifeStage, 0xff4);
VALIDATE_OFFSET(C1CreatureData, m_pose, 0xff8);
VALIDATE_OFFSET(C1CreatureData, m_gamete, 0xffc);
VALIDATE_OFFSET(C1CreatureData, m_dead, 0x1004);
VALIDATE_OFFSET(C1CreatureData, m_tick, 0x1008);
VALIDATE_OFFSET(C1CreatureData, m_ageTicks, 0x100c);
VALIDATE_OFFSET(C1CreatureData, m_messages, 0x1010);
VALIDATE_OFFSET(C1CreatureData, m_converted, 0x1014);
VALIDATE_OFFSET(C1CreatureData, m_sourcePath, 0x1018);
VALIDATE_OFFSET(C1CreatureData, m_chemicals, 0x101c);
VALIDATE_OFFSET(C1CreatureData, m_words, 0x111c);
VALIDATE_SIZE(C1CreatureData, 0x14dc);
