// CNornConverter: the heart of NornVerter.exe. It turns a Creatures 1 export (.exp, one creature saved by the
// Creatures 1 game) into a Creatures 2 export. It reads the whole Creatures 1 file and walks it by hand (the Creatures 1
// classes are not linked): it skips what Creatures 2 cannot use and keeps the moniker, parents, pose, vocabulary, sex,
// life stage, ages, register texts, name and the appearance / genus / pigment genes in a C1CreatureData. It then loads
// a Creatures 2 template creature and genome for the sex (EXPORTFILE resource 0xf6 female / 0xf7 male), the template
// organs, poses, gaits, senses and instincts for the life stage (further EXPORTFILE resources), patches the template
// genes (appearance, genus, gaits, poses, pigments) and fields with what it kept, and writes "<name>C2.exp" next to the
// source (" copy.exp" while the name is taken) with WriteObject(creature), WriteObject(genome). The main dialog
// (template 0x66) holds one at +0xe8. Members are in src/norn_converter.cpp; the gene markers GENE_START / GENE_END
// are genome.h's.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "c1_creature_data.h"

class Creature;
class CGenome;

class CNornConverter : public CObject {  // vtable 0x0041706c (CObject's GetRuntimeClass / Serialize / AssertValid / Dump,
                                         // scalar deleting destructor 0x004100e0), 0x34 bytes, no CRuntimeClass
public:
    enum {
        // string resources
        IDS_EMPTY_FILE = 0x6a,       // "The conversion was abandoned because the following file was empty "%1"."
        IDS_UNKNOWN_FORMAT = 0x6b,   // "... the selected file has an incorrect format." (German: unidentified macros)
        IDS_CANNOT_OPEN = 0x6e,      // "The conversion did not take place because the following file could not be opened "%1"."
        IDS_NOT_CONVERTIBLE = 0x6f,  // "Sorry, the file "%1" cannot be converted ... You may have selected a Creatures 2 Export file."
        IDS_NO_REGISTER = 0x70,      // "The creature register details were not found. ..."
        IDS_NO_RESOURCES = 0x72,     // "The conversion could not be completed because internal resources could not be loaded."
        // EXPORTFILE resources
        IDR_FEMALE_TEMPLATE = 0xf6,  // a Creatures 2 export: the template creature and genome
        IDR_MALE_TEMPLATE = 0xf7,
        IDR_STAGE_TABLES = 0x124,    // + life stage: 256 poses, 16 gaits, 16 sense bytes, the gait and pose gene tables
        NUM_LIFE_STAGES = 7,
        // gene types of both games (genome.h: every gene starts with GENE_START, the genome ends with GENE_END)
        CREATURE_GENE = 2,
        GENUS_GENE = 1,              // creature gene subtypes
        APPEARANCE_GENE = 2,
        POSE_GENE = 3,
        GAIT_GENE = 4,
        PIGMENT_GENE = 6,
        C1_GENE_HEADER = 6,          // after the marker: type, subtype, id, generation, switch-on time, flags
        C2_GENE_HEADER = 7,          // ... and the mutability
        NUM_POSE_ENTRIES = 242,      // the life stage tables' pose gene entries (pose number, 15 characters)
        NUM_GAIT_ENTRIES = 14,       // ... gait gene entries (gait number, 8 poses)
        MONIKER_DIGITS = 8           // a moniker in the Creatures 1 register: 8 hex digits
    };

    // 0x00410070 nothing loaded yet; data is the dialog's record
    CNornConverter(C1CreatureData* data);
    // vtable +0x04 (scalar deleting 0x004100e0), body 0x00410100: the file buffer, the template creature and genome freed
    virtual ~CNornConverter();

    // 0x004101a0 path converted (see the header); false with a message in m_data->m_messages (added, or for a file that is
    // not a Creatures 1 export put in its place) when it cannot be opened, is empty, is not a Creatures 1 export, or
    // when the template or the new file fail
    bool Convert(CString path);
    // 0x00410560 the kept data into the template creature, its register and genome, then the new export written; adds
    // its title to m_data->m_converted. false when the file cannot be created
    bool WriteC2Export();
    // 0x00410c30 the last four characters (the ".exp") of path blanked and trailing spaces trimmed
    void StripExtension(CString& path);
    // 0x00410c70 cursor past the Creature and gallery class headers and the Object fields before the gallery; frameCount
    // the gallery's frame count; cursor past the gallery's four fields (its frames follow, 15 bytes each)
    void ReadFrameCount(BYTE*& cursor, int& frameCount);
    // 0x00410c90 the rest of the Object fields skipped; true when the object has no macros, else the incorrect-format
    // message is added
    bool CheckNoMacros(BYTE*& cursor);
    // 0x00410d30 the skeleton: moniker, mother and father, the body skipped (SkipBody), the limbs and feet skipped, the
    // current pose, expression, eyes, m_value115; the 100 poses and 8 gaits skipped. Always true
    bool ReadSkeleton(BYTE*& cursor);
    // 0x00410e20 the body's Entity and BodyPart fields skipped (the animation only when its flag byte is set)
    void SkipBody(BYTE*& cursor);
    // 0x00410e40 the 80 words (word, pronunciation, strength), the strings appended to the record's
    void ReadVocabulary(BYTE*& cursor);
    // 0x00410ee0 the attention slots, stimuli and brain skipped (SkipBrain), the biochemistry read (ReadBiochemistry),
    // sex, life stage, ticks, gamete, child, dead, age; then the template loaded (LoadTemplate) and the register and
    // genes read (ReadRegister)
    bool ReadCreatureState(BYTE*& cursor);
    // 0x00410fc0 the template creature and genome of the sex, and the organs of the life stage; then LoadStageData
    bool LoadTemplate();
    // 0x00411580 the life stage's poses, gaits and 16 sense bytes into the template creature, its gait and pose gene
    // tables into the record; for every stage but the first, its instincts
    bool LoadStageData();
    // 0x00411af0 from the first gene on: the register entry before the genome (found by the creature's moniker: its
    // name; by the mother's: the register texts), then the appearance, genus and pigment genes
    bool ReadRegister(BYTE*& cursor);
    // 0x00411ce0 the brain skipped: every lobe's neurons and their two dendrite groups. true while the cursor is short of
    // the cursor plus the file size (sic: the buffer end was meant)
    bool SkipBrain(BYTE*& cursor);
    // 0x00411e50 the chemical concentrations kept; emitters, receptors and reactions skipped
    void ReadBiochemistry(BYTE*& cursor);
    // 0x00411ec0 / 0x00411f10 / 0x00411f70 the Creatures 1 genus gene (read even when there is none), appearance genes
    // and pigment genes from genes on
    void ReadGenusGene(BYTE* genes);
    void ReadAppearanceGenes(BYTE* genes);
    void ReadPigmentGenes(BYTE* genes);
    // 0x00412000 / 0x004120c0 / 0x00412120 / 0x00412420 / 0x004124a0 the template's (Creatures 2) genus, appearance, pose,
    // gait and pigment genes overwritten with the record's
    void WriteGenusGene(BYTE* genes);
    void WriteAppearanceGenes(BYTE* genes);
    void WritePoseGenes(BYTE* genes);
    void WriteGaitGenes(BYTE* genes);
    void WritePigmentGenes(BYTE* genes);
    // 0x004121a0 / 0x004122d0 a life stage table's pose / gait gene entries into the record (genes is not used); true
    bool ReadPoseTable(CArchive& ar, BYTE* genes);
    bool ReadGaitTable(CArchive& ar, BYTE* genes);
    // 0x00412540 / 0x004125a0 genes moved to the data of the next Creatures 1 / Creatures 2 gene of that type and subtype;
    // false at the genome's end (or for no genome)
    bool FindC1Gene(BYTE*& genes, int type, int subtype);
    bool FindC2Gene(BYTE*& genes, int type, int subtype);
    // 0x00412600 p moved (a byte at a time) to the 8 characters that read as the hex number moniker (p then one past
    // their start); false at the genome's end
    bool FindMoniker(BYTE*& p, DWORD moniker);
    // 0x00412750 genes moved past the next gene marker; false at the genome's end marker
    bool NextGene(BYTE*& genes);
    // 0x00412790 value into bytes[0 .. 3], least significant first
    void StoreDword(DWORD value, BYTE*& bytes);
    // 0x004127c0 the last up to 8 hex digits of text ("0x" allowed; other characters skipped); 0 for an empty text
    DWORD ParseHex(CString text);

    DWORD m_value04;         // +0x04 0, not used
    DWORD m_fileSize;        // +0x08 the Creatures 1 export's length
    BYTE* m_genes;           // +0x0c the template genome's genes (its m_cursor after loading)
    CGenome* m_genome;       // +0x10 the template genome (written to the new export)
    Creature* m_creature;    // +0x14 the template creature (written to the new export)
    C1CreatureData* m_data;  // +0x18 the dialog's record
    CFile m_file;            // +0x1c the Creatures 1 export
    CString m_path;          // +0x2c its path (".exp" stripped by WriteC2Export)
    BYTE* m_buffer;          // +0x30 the whole Creatures 1 export
};
VALIDATE_OFFSET(CNornConverter, m_fileSize, 0x08);
VALIDATE_OFFSET(CNornConverter, m_genes, 0x0c);
VALIDATE_OFFSET(CNornConverter, m_creature, 0x14);
VALIDATE_OFFSET(CNornConverter, m_data, 0x18);
VALIDATE_OFFSET(CNornConverter, m_file, 0x1c);
VALIDATE_OFFSET(CNornConverter, m_path, 0x2c);
VALIDATE_OFFSET(CNornConverter, m_buffer, 0x30);
VALIDATE_SIZE(CNornConverter, 0x34);

// Pigment gene counters, apparently left over from debugging: nothing reads them.
// 0x004207e0 / 0x004207e4 how many Creatures 1 pigment genes were read / Creatures 2 pigment genes written (never reset)
extern int g_c1PigmentGenes;
extern int g_c2PigmentGenes;
