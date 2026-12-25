// NornVerter.exe's converter: a Creatures 1 export made into a Creatures 2 export. Declaration and overview:
// src/norn_converter.h; the record it fills: src/c1_creature_data.h; the dialog that drives it: src/nornverter_dialog.cpp.
// The Creatures 1 export is walked with byte counts of its MFC archive (CArchive class headers, Object, Skeleton, Body,
// Creature, CBrain and CBiochemistry fields as Creatures 1 saves them); only the byte strings with a one-byte length are
// understood.
// FIXED (was ORIGINAL BUG): catch MFC exceptions by pointer (CFileException* / CArchiveException*) and call Delete().
// FIXED (was ORIGINAL BUG): bounds-check all reads and writes against the file buffer and template genome buffer.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x004100e0, the inline CFileException /
// CArchiveException destructors 0x00410be0 / 0x00411530 (and their deleting destructors 0x00410bc0 / 0x00411510) and the
// shared return path 0x00410529 of Convert.
#include <windows.h>
#include <math.h>
#include <string.h>
#include "norn_converter.h"
#include "creature.h"
#include "genome.h"
#include "biochemistry.h"
#include "organ.h"
#include "instinct.h"
#include "gallery.h"

// RE_CLASS(CNornConverter)
// RE_HOOK(CNornConverter, 0x00410070)
// RE_HOOK(~CNornConverter, 0x00410100)
// RE_HOOK(Convert, 0x004101a0)
// RE_HOOK(WriteC2Export, 0x00410560)
// RE_HOOK(StripExtension, 0x00410c30)
// RE_HOOK(ReadFrameCount, 0x00410c70)
// RE_HOOK(CheckNoMacros, 0x00410c90)
// RE_HOOK(ReadSkeleton, 0x00410d30)
// RE_HOOK(SkipBody, 0x00410e20)
// RE_HOOK(ReadVocabulary, 0x00410e40)
// RE_HOOK(ReadCreatureState, 0x00410ee0)
// RE_HOOK(LoadTemplate, 0x00410fc0)
// RE_HOOK(LoadStageData, 0x00411580)
// RE_HOOK(ReadRegister, 0x00411af0)
// RE_HOOK(SkipBrain, 0x00411ce0)
// RE_HOOK(ReadBiochemistry, 0x00411e50)
// RE_HOOK(ReadGenusGene, 0x00411ec0)
// RE_HOOK(ReadAppearanceGenes, 0x00411f10)
// RE_HOOK(ReadPigmentGenes, 0x00411f70)
// RE_HOOK(WriteGenusGene, 0x00412000)
// RE_HOOK(WriteAppearanceGenes, 0x004120c0)
// RE_HOOK(WritePoseGenes, 0x00412120)
// RE_HOOK(ReadPoseTable, 0x004121a0)
// RE_HOOK(ReadGaitTable, 0x004122d0)
// RE_HOOK(WriteGaitGenes, 0x00412420)
// RE_HOOK(WritePigmentGenes, 0x004124a0)
// RE_HOOK(FindC1Gene, 0x00412540)
// RE_HOOK(FindC2Gene, 0x004125a0)
// RE_HOOK(FindMoniker, 0x00412600)
// RE_HOOK(NextGene, 0x00412750)
// RE_HOOK(StoreDword, 0x00412790)
// RE_HOOK(ParseHex, 0x004127c0)

// Pigment genes read / written so far, never reset and never read (apparently debugging counters).
// 0x004207e0
int g_c1PigmentGenes;
// (the Creatures 2 counter)
// 0x004207e4
int g_c2PigmentGenes;

static const char kResourceType[] = "ExportFile";  // 0x0041aec8
static const char kNoName[] = "<UnNamed>";         // 0x0041ae90
static const char kC1NoName[] = "<Un Named>";      // 0x0041ae9c what Creatures 1 calls a creature without a name
static const char kC2Suffix[] = "C2.exp";          // 0x0041ae88
static const char kCopySuffix[] = " copy.exp";     // 0x0041ae7c
static const char kListSeparator[] = ", ";         // 0x0041ae78
static const char kHexDigits[] = "0123456789abcdef";  // 0x0041aed4

// the Creatures 1 export, in bytes (MFC archive of a Creatures 1 Creature)
enum {
    C1_FRAME_COUNT_OFFSET = 0x35,  // Creature class header, Object fields, the gallery's class header: its frame count
    C1_GALLERY_FIELDS = 0x10,      // frame count, file id, index, reference count
    C1_FRAME_SIZE = 15,            // a frame (CImage): gallery reference, flags, three dwords
    C1_MACRO_COUNT_OFFSET = 0x1a,  // after the frames: two dwords, a null object, the sound, three variables
    C1_BODY_HEADER = 10,           // the Body's class header (after the father)
    C1_ENTITY_FIELDS = 0x10,       // gallery reference, pose, base pose, plane, x, y; then the animation flag
    C1_ANIMATION = 0x21,           // the animation (only when the flag is set)
    C1_BODY_PART_FIELDS = 9,       // the rest of the body part
    C1_LIMBS_AND_FEET = 0x37b,     // the body's tables, the six limbs, direction, foot, foot x / y, m_value7a
    C1_SKELETON_BYTES = 3,         // expression, eyes, m_value115
    C1_POSE_STRINGS = 100 * 16,    // the 100 pose strings (length byte and 15 characters)
    C1_NUM_GAITS = 8,              // the gait strings that follow
    C1_SLOTS_AND_STIMULI = 0x2fc,  // the 40 attention slots, the 36 stimuli, the brain's class header
    C1_LOBE_COUNTS = 0x9c,         // a lobe's fields before its two counts (the first: its neurons)
    C1_NEURON_FIELDS = 6,          // a neuron before its two dendrite groups
    C1_DENDRITE_GROUP = 5,         // a dendrite group's count and fields (plus 10 bytes per dendrite)
    C1_DENDRITE_SIZE = 10,
    C1_NUM_DENDRITE_GROUPS = 2,
    C1_BIOCHEMISTRY_HEADER = 0x13, // the CBiochemistry class header
    C1_OWNER_REFERENCE = 2,        // the biochemistry's owner (a reference to the creature)
    C1_CHEMICAL_SIZE = 2,          // concentration, half-life
    C1_EMITTER_SIZE = 8,           // emitters and receptors
    C1_REACTION_SIZE = 9,
    C1_REGISTER_SEARCH = 0x226     // the register entry is looked for from this far before the first gene
};

// the Creatures 1 words that have no place in the Creatures 2 vocabulary (their Creatures 2 entries keep the template's)
static bool IsDroppedWord(int word)
{
    switch (word) {
    case 0x13:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1e:
    case 0x2d:
    case 0x2e:
        return true;
    default:
        return false;
    }
}

enum {
    NAME_WORD = 16,      // the Creatures 1 word that is the creature's own name
    INSERTED_WORD = 72,  // from this word on, the Creatures 2 entries are one further on
    SENSE_TABLE = 50,    // the life stage tables' 16 bytes go to the senses from this one on
    NUM_STAGE_SENSES = 16
};

// Returns the exclusive end of whichever converter buffer (`m_buffer` or `m_genome->m_data`) contains `ptr`, or NULL.
static BYTE* BufferEndFor(const CNornConverter* self, const BYTE* ptr)
{
    if (self->m_buffer != NULL && ptr >= self->m_buffer && ptr <= self->m_buffer + self->m_fileSize)
        return self->m_buffer + self->m_fileSize;
    if (self->m_genome != NULL && self->m_genome->m_data != NULL && self->m_genome->m_length > 0 &&
        ptr >= self->m_genome->m_data && ptr <= self->m_genome->m_data + self->m_genome->m_length)
        return self->m_genome->m_data + self->m_genome->m_length;
    return NULL;
}

// Nothing loaded yet; data is the dialog's record, filled by each conversion.
// 0x00410070
CNornConverter::CNornConverter(C1CreatureData* data)
    : m_value04(0), m_fileSize(0), m_genes(NULL), m_genome(NULL), m_creature(NULL), m_data(data), m_buffer(NULL)
{
}

// Frees the file buffer and the template creature and genome of the last conversion.
// 0x00410100
CNornConverter::~CNornConverter()
{
    if (m_buffer != NULL)
        delete[] m_buffer;
    if (m_creature != NULL) {
        delete m_creature;
        m_creature = NULL;
    }
    if (m_genome != NULL) {
        delete m_genome;
        m_genome = NULL;
    }
}

// Converts one Creatures 1 export: reads it into memory, walks it (frames, macros, skeleton, vocabulary, creature
// state, register), patches the template genome and writes the Creatures 2 export. False, with a message in
// m_data->m_messages, when any step fails.
// FIXED (was ORIGINAL BUG): always close m_file right after reading (and on error/exception paths) so early returns
// never leak the open file handle.
// 0x004101a0
bool CNornConverter::Convert(CString path)
{
    if (m_data == NULL)
        return false;
    m_path = path;
    CFileException fileError;
    bool fileOpen = false;
    try {
        if (!m_file.Open(path, CFile::modeRead, &fileError)) {
            CString message;
            AfxFormatString1(message, IDS_CANNOT_OPEN, path);
            m_data->m_messages += message;
            return false;
        }
        fileOpen = true;
        m_fileSize = m_file.GetLength();
        if (m_fileSize == 0) {
            m_file.Close();
            fileOpen = false;
            CString message;
            AfxFormatString1(message, IDS_EMPTY_FILE, path);
            m_data->m_messages += message;
            return false;
        }
        if (m_buffer != NULL) {
            delete[] m_buffer;
            m_buffer = NULL;
        }
        m_buffer = new BYTE[m_fileSize];
        if (m_buffer == NULL) {  // (new never returns NULL here: dead check)
            m_file.Close();
            fileOpen = false;
            return false;
        }
        UINT nRead = m_file.Read(m_buffer, m_fileSize);
        m_file.Close();
        fileOpen = false;
        if (nRead != m_fileSize) {
            CString message;
            AfxFormatString1(message, IDS_NOT_CONVERTIBLE, path);
            m_data->m_messages += message;
            return false;
        }

        BYTE* cursor = m_buffer;
        BYTE* end = m_buffer + m_fileSize;
        int frameCount = -1;
        ReadFrameCount(cursor, frameCount);
        if (frameCount < 0 || (DWORD)frameCount > (DWORD)(end - cursor) / C1_FRAME_SIZE) {
            CString message;
            AfxFormatString1(message, IDS_NOT_CONVERTIBLE, path);
            m_data->m_messages += message;
            return false;
        }
        cursor += (DWORD)frameCount * C1_FRAME_SIZE;
        if (!CheckNoMacros(cursor))
            return false;
        // FIXED (was ORIGINAL QUIRK): ReadSkeleton now validates bounds and returns false on truncated/corrupt input.
        if (!ReadSkeleton(cursor)) {
            CString message;
            AfxFormatString1(message, IDS_NOT_CONVERTIBLE, path);
            m_data->m_messages = message;
            return false;
        }
        ReadVocabulary(cursor);
        if (!ReadCreatureState(cursor)) {
            // FIXED (was ORIGINAL QUIRK): keep LoadTemplate's message if it already set m_data->m_messages instead of
            // overwriting it with IDS_NOT_CONVERTIBLE.
            if (m_data->m_messages.IsEmpty()) {
                CString message;
                AfxFormatString1(message, IDS_NOT_CONVERTIBLE, path);
                m_data->m_messages = message;
            }
            return false;
        }
        WriteAppearanceGenes(m_genes);
        WriteGenusGene(m_genes);
        WriteGaitGenes(m_genes);
        WritePoseGenes(m_genes);
        WritePigmentGenes(m_genes);
    } catch (CFileException* exception) {  // FIXED (was ORIGINAL BUG): catch MFC exception by pointer and Delete()
        if (fileOpen)
            m_file.Close();
        exception->ReportError();
        exception->Delete();
        return false;
    }
    return WriteC2Export();
}

// Copies what was kept from the Creatures 1 creature into the template creature, its register entry and genome, then
// writes both objects to "<source>C2.exp" (adding " copy" while that name exists). Adds the new file's title to the
// list of converted files. False when the file cannot be created.
// 0x00410560
bool CNornConverter::WriteC2Export()
{
    if (m_creature == NULL || m_genome == NULL || m_data == NULL)
        return false;
    // the vocabulary: from INSERTED_WORD on the words go one entry further, and the dropped words leave their entries
    // as the template has them
    int entry = 0;
    for (int word = 0; word < C1CreatureData::NUM_WORDS; ++word, ++entry) {
        C1Word& old = m_data->m_words[word];
        if (word == NAME_WORD) {
            if (m_data->m_name.IsEmpty()) {
                if (strcmp(old.m_word, kC1NoName) == 0) {
                    old.m_word = kNoName;
                    old.m_spoken = kNoName;
                }
                m_data->m_name = old.m_word;
            } else {
                old.m_word = m_data->m_name;
                old.m_spoken = m_data->m_name;
            }
        } else if (word == INSERTED_WORD) {
            ++entry;
        } else if (IsDroppedWord(word)) {
            continue;
        }
        if (entry >= 0 && entry < Creature::NUM_WORDS) {
            m_creature->SetWord(entry, old.m_word);
            m_creature->SetSpokenWord(entry, old.m_spoken);
            m_creature->m_entries[entry].m_strength = old.m_strength;
        }
    }

    m_creature->m_lifeStage = m_data->m_lifeStage;
    m_creature->m_value44d9 = m_data->m_sex;
    m_creature->m_value1a94 = m_data->m_ageTicks;
    m_creature->m_value4428 = m_data->m_tick;
    m_creature->m_value218 = m_data->m_moniker;
    strncpy(m_creature->m_pose, m_data->m_pose, sizeof(m_creature->m_pose) - 1);
    m_creature->m_pose[sizeof(m_creature->m_pose) - 1] = '\0';
    m_creature->m_value350 = m_data->m_expression;
    m_creature->m_value351 = m_data->m_eyesOpen;
    m_creature->m_value352 = m_data->m_value115;
    m_creature->m_value21c = m_data->m_mother;
    m_creature->m_value220 = m_data->m_father;
    if (m_creature->m_gallery != NULL)
        m_creature->m_gallery->m_tag = m_data->m_moniker;
    m_genome->m_fileId = m_creature->m_value218;
    m_genome->m_gender = m_data->m_sex;
    m_genome->m_stage = m_data->m_lifeStage;

    CCreatureRegister& entryRegister = m_creature->m_register;
    entryRegister.m_value04 = m_data->m_moniker;
    entryRegister.m_name = (LPCSTR)m_data->m_name;
    entryRegister.m_value0c = m_data->m_mother;
    entryRegister.m_value14 = m_data->m_father;
    entryRegister.m_birthText = (LPCSTR)m_data->m_registerTexts[0];
    entryRegister.m_text20 = (LPCSTR)m_data->m_registerTexts[1];
    entryRegister.m_text24 = (LPCSTR)m_data->m_registerTexts[2];
    entryRegister.m_text28 = (LPCSTR)m_data->m_registerTexts[3];
    entryRegister.m_text2c = (LPCSTR)m_data->m_registerTexts[4];
    entryRegister.m_text30 = (LPCSTR)m_data->m_registerTexts[5];
    entryRegister.m_sex = m_creature->m_value44d9;
    entryRegister.m_lifeStage = m_creature->m_lifeStage;
    entryRegister.m_value3c = m_creature->m_value1a94;
    entryRegister.m_genus = m_data->m_genus + 1;  // Creatures 1 counts the genera from 0

    // "<path>C2.exp", with " copy" added while a file of that name exists
    CFile file;
    StripExtension(m_path);
    CString name = m_path + kC2Suffix;
    CFileStatus status;
    while (CFile::GetStatus(name, status)) {
        StripExtension(name);
        name += kCopySuffix;
    }
    try {
        if (!file.Open(name, CFile::modeCreate | CFile::modeWrite))
            return false;
        CArchive ar(&file, CArchive::store);
        ar.WriteObject(m_creature);
        ar.WriteObject(m_genome);
        m_data->m_converted += file.GetFileTitle() + kListSeparator;
        ar.Close();
        file.Close();
    } catch (CFileException* exception) {  // FIXED (was ORIGINAL BUG): catch MFC exception by pointer and Delete()
        exception->ReportError();
        exception->Delete();
        return false;
    } catch (CArchiveException* exception) {
        exception->ReportError();
        exception->Delete();
        return false;
    }
    return true;
}

// Blanks the last four characters (assumed to be ".exp") and trims the trailing spaces.
// 0x00410c30
void CNornConverter::StripExtension(CString& path)
{
    if (path.GetLength() < 4)
        return;
    path.MakeReverse();
    for (int i = 0; i < 4; ++i)
        path.SetAt(i, ' ');
    path.MakeReverse();
    path.TrimRight();
}

// Skips to the gallery's frame count, returns it, and leaves the cursor at the first frame.
// 0x00410c70
void CNornConverter::ReadFrameCount(BYTE*& cursor, int& frameCount)
{
    BYTE* end = m_buffer + m_fileSize;
    if (cursor < m_buffer || cursor > end || (DWORD)(end - cursor) < C1_FRAME_COUNT_OFFSET + C1_GALLERY_FIELDS) {
        frameCount = -1;
        return;
    }
    cursor += C1_FRAME_COUNT_OFFSET;
    frameCount = *(const int*)cursor;
    cursor += C1_GALLERY_FIELDS;
}

// Skips the rest of the Object fields. A creature with scripts (macros) attached cannot be converted: the
// incorrect-format message is added and false returned.
// 0x00410c90
bool CNornConverter::CheckNoMacros(BYTE*& cursor)
{
    BYTE* end = m_buffer + m_fileSize;
    if (cursor < m_buffer || cursor > end || (DWORD)(end - cursor) < C1_MACRO_COUNT_OFFSET + sizeof(int)) {
        CString message;
        message.LoadString(IDS_UNKNOWN_FORMAT);
        m_data->m_messages += message;
        return false;
    }
    cursor += C1_MACRO_COUNT_OFFSET;
    const int macroCount = *(const int*)cursor;
    cursor += sizeof(int);
    if (macroCount == 0)
        return true;
    CString message;
    message.LoadString(IDS_UNKNOWN_FORMAT);
    m_data->m_messages += message;
    return false;
}

// Reads the moniker, parents, current pose, expression and eyes, and skips the body, limbs, poses and gaits.
// 0x00410d30
bool CNornConverter::ReadSkeleton(BYTE*& cursor)
{
    BYTE* end = m_buffer + m_fileSize;
    if (cursor < m_buffer || cursor > end || (DWORD)(end - cursor) < 3 * sizeof(DWORD) + C1_BODY_HEADER)
        return false;
    m_data->m_moniker = *(const DWORD*)cursor;
    m_data->m_mother = *(const DWORD*)(cursor + sizeof(DWORD));
    m_data->m_father = *(const DWORD*)(cursor + 2 * sizeof(DWORD));
    cursor += 3 * sizeof(DWORD) + C1_BODY_HEADER;
    SkipBody(cursor);
    if (cursor >= end || (DWORD)(end - cursor) < C1_LIMBS_AND_FEET + 1)
        return false;
    cursor += C1_LIMBS_AND_FEET;
    BYTE length = *cursor;
    if (length != 0) {  // (an empty pose leaves the cursor on its length byte)
        if ((DWORD)(end - cursor) < (DWORD)(1 + length))
            return false;
        ++cursor;
        for (; length != 0; --length)
            m_data->m_pose += (char)*cursor++;
    }
    if ((DWORD)(end - cursor) < C1_SKELETON_BYTES + C1_POSE_STRINGS)
        return false;
    m_data->m_expression = cursor[0];
    m_data->m_eyesOpen = cursor[1];
    m_data->m_value115 = cursor[2];
    cursor += C1_SKELETON_BYTES + C1_POSE_STRINGS;
    for (int i = 0; i < C1_NUM_GAITS; ++i) {
        if (cursor >= end)
            return false;
        BYTE gaitLen = *cursor;
        if ((DWORD)(end - cursor) < (DWORD)(1 + gaitLen))
            return false;
        cursor += gaitLen + 1;
    }
    return true;
}

// Skips the body's Entity and BodyPart fields (the animation only when its flag byte is set).
// 0x00410e20
void CNornConverter::SkipBody(BYTE*& cursor)
{
    BYTE* end = m_buffer + m_fileSize;
    if (cursor < m_buffer || cursor > end || (DWORD)(end - cursor) < C1_ENTITY_FIELDS + 1) {
        cursor = end;
        return;
    }
    cursor += C1_ENTITY_FIELDS;
    if (*cursor != 0) {
        if ((DWORD)(end - cursor) < C1_ANIMATION) {
            cursor = end;
            return;
        }
        cursor += C1_ANIMATION;
    }
    if ((DWORD)(end - cursor) < C1_BODY_PART_FIELDS) {
        cursor = end;
        return;
    }
    cursor += C1_BODY_PART_FIELDS;
}

// Reads the 80 vocabulary entries: word, pronunciation, strength.
// 0x00410e40
void CNornConverter::ReadVocabulary(BYTE*& cursor)
{
    BYTE* end = m_buffer + m_fileSize;
    for (int i = 0; i < C1CreatureData::NUM_WORDS; ++i) {
        if (cursor < m_buffer || cursor >= end) {
            cursor = end;
            return;
        }
        C1Word& word = m_data->m_words[i];
        BYTE length = *cursor++;
        if ((DWORD)(end - cursor) < length) {
            cursor = end;
            return;
        }
        for (; length != 0; --length)
            word.m_word += (char)*cursor++;
        if (cursor >= end) {
            cursor = end;
            return;
        }
        length = *cursor++;
        if ((DWORD)(end - cursor) < length) {
            cursor = end;
            return;
        }
        for (; length != 0; --length)
            word.m_spoken += (char)*cursor++;
        if ((DWORD)(end - cursor) < sizeof(int)) {
            cursor = end;
            return;
        }
        word.m_strength = *(const int*)cursor;
        cursor += sizeof(int);
    }
}

// Skips the attention slots, stimuli and brain, reads the chemicals and the creature's sex, life stage and ages,
// then loads the Creatures 2 template and reads the register entry and genes.
// 0x00410ee0
bool CNornConverter::ReadCreatureState(BYTE*& cursor)
{
    BYTE* end = m_buffer + m_fileSize;
    if (cursor < m_buffer || cursor > end || (DWORD)(end - cursor) < C1_SLOTS_AND_STIMULI)
        return false;
    cursor += C1_SLOTS_AND_STIMULI;
    if (!SkipBrain(cursor))
        return false;
    if ((DWORD)(end - cursor) < C1_BIOCHEMISTRY_HEADER)
        return false;
    cursor += C1_BIOCHEMISTRY_HEADER;
    ReadBiochemistry(cursor);
    if ((DWORD)(end - cursor) < 19)
        return false;
    m_data->m_sex = cursor[0];
    m_data->m_lifeStage = cursor[1];
    m_data->m_tick = *(const DWORD*)(cursor + 2);
    m_data->m_gamete = *(const DWORD*)(cursor + 6);
    m_data->m_child = *(const DWORD*)(cursor + 10);
    m_data->m_dead = cursor[14];
    m_data->m_ageTicks = *(const DWORD*)(cursor + 15);
    cursor += 19;
    if (!LoadTemplate())
        return false;
    return ReadRegister(cursor);
}

// Loads the Creatures 2 template creature and genome for the creature's sex, replaces its organs with the life
// stage's organ resource, then loads the stage's poses, gaits and instincts (LoadStageData). False, with the
// "internal resources" message, when a resource is missing.
// LOGIC NOTE: the last female entry is 0x160, not 0x15e as the pattern suggests; reproduced as found.
// 0x00410fc0
bool CNornConverter::LoadTemplate()
{
    static const WORD kMaleOrgans[NUM_LIFE_STAGES] = {0x151, 0x152, 0x153, 0x154, 0x155, 0x156, 0x157};
    static const WORD kFemaleOrgans[NUM_LIFE_STAGES] = {0x158, 0x159, 0x15a, 0x15b, 0x15c, 0x15d, 0x160};
    HRSRC creatureResource;
    HRSRC organResource = NULL;
    const WORD* organs;
    if (m_data->m_sex == C1CreatureData::MALE) {
        creatureResource = FindResource(NULL, MAKEINTRESOURCE(IDR_MALE_TEMPLATE), kResourceType);
        organs = kMaleOrgans;
    } else if (m_data->m_sex == C1CreatureData::FEMALE) {
        creatureResource = FindResource(NULL, MAKEINTRESOURCE(IDR_FEMALE_TEMPLATE), kResourceType);
        organs = kFemaleOrgans;
    } else {
        return false;
    }
    if (m_data->m_lifeStage < NUM_LIFE_STAGES)
        organResource = FindResource(NULL, MAKEINTRESOURCE(organs[m_data->m_lifeStage]), kResourceType);

    CMemFile creatureFile;
    if (creatureResource == NULL) {
        CString message;
        message.LoadString(IDS_NO_RESOURCES);
        m_data->m_messages = message;
        return false;
    }
    HGLOBAL handle = LoadResource(NULL, creatureResource);
    if (handle == NULL) {
        CString message;
        message.LoadString(IDS_NO_RESOURCES);
        m_data->m_messages = message;
        return false;
    }
    BYTE* data = (BYTE*)LockResource(handle);
    DWORD size = SizeofResource(NULL, creatureResource);
    if (data == NULL)
        return false;
    creatureFile.Attach(data, size);
    CArchive ar(&creatureFile, CArchive::load);
    ar.m_bForceFlat = FALSE;
    if (m_creature != NULL) {
        delete m_creature;
        m_creature = NULL;
    }
    if (m_genome != NULL) {
        delete m_genome;
        m_genome = NULL;
    }
    try {
        ar >> m_creature;
        ar >> m_genome;
    } catch (CArchiveException* exception) {  // FIXED (was ORIGINAL BUG): catch MFC exception by pointer and Delete()
        exception->ReportError();
        exception->Delete();
        CString message;
        message.LoadString(IDS_NO_RESOURCES);
        m_data->m_messages = message;
        return false;
    }
    // FIXED (was ORIGINAL BUG): check m_creature, m_genome, and m_genome->m_cursor for NULL before using them.
    if (m_creature == NULL || m_genome == NULL || m_creature->m_biochemistry == NULL || m_genome->m_cursor == NULL)
        return false;
    m_genes = m_genome->m_cursor;

    CMemFile organFile;
    if (organResource == NULL) {
        CString message;
        message.LoadString(IDS_NO_RESOURCES);
        m_data->m_messages = message;
        return false;
    }
    handle = LoadResource(NULL, organResource);
    if (handle == NULL) {
        CString message;
        message.LoadString(IDS_NO_RESOURCES);
        m_data->m_messages = message;
        return false;
    }
    data = (BYTE*)LockResource(handle);
    if (data == NULL)
        return false;
    organFile.Attach(data, SizeofResource(NULL, organResource));
    CArchive organAr(&organFile, CArchive::load);
    try {
        for (int i = 0; i < MAX_ORGANS; ++i) {
            COrgan*& organ = m_creature->m_biochemistry->m_organs[i];
            if (organ != NULL) {
                delete organ;
                organ = NULL;
            }
            organAr >> organ;
        }
    } catch (CArchiveException* exception) {
        exception->ReportError();
        exception->Delete();
        return false;
    }
    organAr.Close();
    organFile.Detach();
    organFile.Close();
    ar.Close();
    creatureFile.Detach();
    creatureFile.Close();
    return LoadStageData();
}

// Loads the life stage's table resource: 256 pose strings and 16 gait strings into the template creature, 16 sense
// bytes, and the gait and pose gene tables into the record. For every stage but the baby, the stage's instincts
// replace the template's.
// 0x00411580
bool CNornConverter::LoadStageData()
{
    static const WORD kInstincts[NUM_LIFE_STAGES] = {0, 0x16a, 0x16b, 0x16c, 0x16d, 0x16f, 0x170};  // none for the baby
    CFile unused;
    const BYTE stage = m_data->m_lifeStage;
    if (stage >= NUM_LIFE_STAGES)
        return false;
    HRSRC tableResource = FindResource(NULL, MAKEINTRESOURCE(IDR_STAGE_TABLES + stage), kResourceType);
    HRSRC instinctResource = NULL;
    if (stage != 0)
        instinctResource = FindResource(NULL, MAKEINTRESOURCE(kInstincts[stage]), kResourceType);

    CMemFile file;
    if (tableResource == NULL)
        return false;
    HGLOBAL handle = LoadResource(NULL, tableResource);
    if (handle == NULL) {
        CString message;  // (loaded, never shown)
        message.LoadString(IDS_NO_RESOURCES);
        return false;
    }
    BYTE* data = (BYTE*)LockResource(handle);
    DWORD size = SizeofResource(NULL, tableResource);
    if (data == NULL)
        return false;
    file.Attach(data, size);
    CArchive ar(&file, CArchive::load);
    ar.m_bForceFlat = FALSE;
    try {
        CString text;
        for (int i = 0; i < Skeleton::NUM_POSES; ++i) {
            ar >> text;
            strncpy(m_creature->m_poses[i], text, sizeof(m_creature->m_poses[i]) - 1);
            m_creature->m_poses[i][sizeof(m_creature->m_poses[i]) - 1] = '\0';
        }
        for (int i = 0; i < Skeleton::NUM_GAITS; ++i) {
            ar >> text;
            strncpy(m_creature->m_gaits[i], text, sizeof(m_creature->m_gaits[i]) - 1);
            m_creature->m_gaits[i][sizeof(m_creature->m_gaits[i]) - 1] = '\0';
        }
        for (int i = 0; i < NUM_STAGE_SENSES; ++i)
            ar >> m_creature->m_senses[SENSE_TABLE + i];
        if (!ReadGaitTable(ar, m_genes) || !ReadPoseTable(ar, m_genes))
            return false;
    } catch (CArchiveException* exception) {  // FIXED (was ORIGINAL BUG): catch MFC exception by pointer and Delete()
        exception->ReportError();
        exception->Delete();
        return false;
    }
    ar.Close();
    file.Detach();
    file.Close();
    if (stage == 0)
        return true;

    if (instinctResource == NULL)
        return false;
    handle = LoadResource(NULL, instinctResource);
    if (handle == NULL) {
        CString message;  // (loaded, never shown)
        message.LoadString(IDS_NO_RESOURCES);
        return false;
    }
    data = (BYTE*)LockResource(handle);
    size = SizeofResource(NULL, instinctResource);
    if (data == NULL)
        return false;
    file.Attach(data, size);
    CArchive instinctAr(&file, CArchive::load);
    instinctAr.m_bForceFlat = FALSE;
    try {
        int oldCount = m_creature->m_objectCount;
        int instinctCount = 0;
        instinctAr >> instinctCount;
        instinctAr >> m_creature->m_value44d4;
        if (instinctCount < 0)
            instinctCount = 0;
        for (int i = 0; i < oldCount && i < Creature::MAX_OBJECTS; ++i) {
            delete m_creature->m_objects[i];
            m_creature->m_objects[i] = NULL;
        }
        m_creature->m_objectCount = instinctCount > Creature::MAX_OBJECTS ? Creature::MAX_OBJECTS : instinctCount;
        for (int i = 0; i < instinctCount; ++i) {
            CInstinct* instinct = NULL;
            instinctAr >> instinct;
            if (i < Creature::MAX_OBJECTS)
                m_creature->m_objects[i] = instinct;
            else
                delete instinct;
        }
    } catch (CArchiveException* exception) {
        exception->ReportError();
        exception->Delete();
        return false;
    }
    instinctAr.Close();
    file.Detach();
    file.Close();
    return true;
}

// Finds the Creatures 1 register entries just before the genome: the creature's own (by its moniker) gives the name,
// the mother's gives the six register texts. Then reads the appearance, genus and pigment genes from there on.
// FIXED (was ORIGINAL BUG): if the mother's moniker is not found, rewind p to the first gene (cursor - 4) so the
// appearance, genus and pigment genes are still read; also bounds-check register search and string reads.
// 0x00411af0
bool CNornConverter::ReadRegister(BYTE*& cursor)
{
    if (!NextGene(cursor))
        return false;
    BYTE* end = m_buffer + m_fileSize;
    BYTE* genomeStart = cursor - sizeof(DWORD);
    BYTE* searchStart = (cursor >= m_buffer + C1_REGISTER_SEARCH) ? (cursor - C1_REGISTER_SEARCH) : m_buffer;

    BYTE* p = searchStart;
    if (FindMoniker(p, m_data->m_moniker)) {
        if ((DWORD)(end - p) >= MONIKER_DIGITS) {
            BYTE length = p[MONIKER_DIGITS - 1];
            p += MONIKER_DIGITS;
            if ((DWORD)(end - p) >= length) {
                for (; length != 0; --length)
                    m_data->m_name += (char)*p++;
            }
        }
    }
    if (strcmp(m_data->m_name, kC1NoName) == 0)
        m_data->m_name = kNoName;

    p = searchStart;
    if (!FindMoniker(p, m_data->m_mother)) {
        CString message;
        message.LoadString(IDS_NO_REGISTER);
        m_data->m_messages += message;
        p = genomeStart;
    } else if ((DWORD)(end - p) >= MONIKER_DIGITS - 1) {
        p += MONIKER_DIGITS - 1;
        for (int i = 0; i < C1CreatureData::NUM_REGISTER_TEXTS; ++i) {
            if (p >= end)
                break;
            BYTE length = *p++;
            if ((DWORD)(end - p) < length)
                break;
            for (; length != 0; --length)
                m_data->m_registerTexts[i] += (char)*p++;
        }
    } else {
        p = genomeStart;
    }
    ReadAppearanceGenes(p);
    ReadGenusGene(p);
    ReadPigmentGenes(p);
    return true;
}

// Skips the brain: every lobe's fields, then every neuron and its two dendrite groups.
// FIXED (was ORIGINAL BUG): compare cursor against m_buffer + m_fileSize (not cursor + m_fileSize) at every step
// and at the final return so a truncated or corrupt brain section is detected.
// 0x00411ce0
bool CNornConverter::SkipBrain(BYTE*& cursor)
{
    BYTE* end = m_buffer + m_fileSize;
    if (cursor < m_buffer || cursor > end || (DWORD)(end - cursor) < sizeof(int))
        return false;
    const int lobeCount = *(const int*)cursor;
    cursor += sizeof(int);
    if (lobeCount < 0 || (DWORD)lobeCount > (DWORD)(end - cursor) / (C1_LOBE_COUNTS + 2 * sizeof(UINT)))
        return false;
    CUIntArray neuronCounts;
    neuronCounts.SetSize(0, 8);
    CUIntArray secondCounts;  // (kept, never used)
    secondCounts.SetSize(0, 8);
    for (int lobe = 0; lobe != lobeCount; ++lobe) {
        if ((DWORD)(end - cursor) < C1_LOBE_COUNTS + 2 * sizeof(UINT))
            return false;
        cursor += C1_LOBE_COUNTS;
        neuronCounts.Add(*(const UINT*)cursor);
        cursor += sizeof(UINT);
        secondCounts.Add(*(const UINT*)cursor);
        cursor += sizeof(UINT);
    }
    for (int lobe = 0; lobe != lobeCount; ++lobe) {
        for (UINT neuron = neuronCounts[lobe]; neuron != 0; --neuron) {
            if ((DWORD)(end - cursor) < C1_NEURON_FIELDS)
                return false;
            cursor += C1_NEURON_FIELDS;
            for (int group = 0; group < C1_NUM_DENDRITE_GROUPS; ++group) {
                if (cursor >= end)
                    return false;
                DWORD groupBytes = (DWORD)(*cursor) * C1_DENDRITE_SIZE + C1_DENDRITE_GROUP;
                if ((DWORD)(end - cursor) < groupBytes)
                    return false;
                cursor += groupBytes;
            }
        }
    }
    return cursor < end;
}

// Keeps the chemical concentrations; skips the half-lives, emitters, receptors and reactions.
// 0x00411e50
void CNornConverter::ReadBiochemistry(BYTE*& cursor)
{
    BYTE* end = m_buffer + m_fileSize;
    if (cursor < m_buffer || cursor > end || (DWORD)(end - cursor) < C1_OWNER_REFERENCE + 3 * sizeof(int)) {
        cursor = end;
        return;
    }
    const int emitterCount = *(const int*)(cursor + C1_OWNER_REFERENCE);
    const int receptorCount = *(const int*)(cursor + C1_OWNER_REFERENCE + sizeof(int));
    const int reactionCount = *(const int*)(cursor + C1_OWNER_REFERENCE + 2 * sizeof(int));
    cursor += C1_OWNER_REFERENCE + 3 * sizeof(int);
    if (emitterCount < 0 || receptorCount < 0 || reactionCount < 0 ||
        (DWORD)(end - cursor) < C1CreatureData::NUM_CHEMICAL_LEVELS * C1_CHEMICAL_SIZE) {
        cursor = end;
        return;
    }
    for (int i = 0; i < C1CreatureData::NUM_CHEMICAL_LEVELS; ++i) {
        m_data->m_chemicals[i] = *cursor;
        cursor += C1_CHEMICAL_SIZE;
    }
    ULONGLONG skipBytes = (ULONGLONG)reactionCount * C1_REACTION_SIZE +
                          ((ULONGLONG)emitterCount + (ULONGLONG)receptorCount) * C1_EMITTER_SIZE;
    if (skipBytes > (ULONGLONG)(end - cursor)) {
        cursor = end;
        return;
    }
    cursor += (DWORD)skipBytes;
}

// Reads the Creatures 1 genus gene: genus, mother and father.
// 0x00411ec0
void CNornConverter::ReadGenusGene(BYTE* genes)
{
    if (!FindC1Gene(genes, CREATURE_GENE, GENUS_GENE))
        return;
    BYTE* end = BufferEndFor(this, genes);
    if (end != NULL && (DWORD)(end - genes) < 1 + 2 * sizeof(DWORD))
        return;
    m_data->m_genus = genes[0];
    m_data->m_mother = *(const DWORD*)(genes + 1);
    m_data->m_father = *(const DWORD*)(genes + 1 + sizeof(DWORD));
}

// Reads every Creatures 1 appearance gene: the variant of each body region.
// 0x00411f10
void CNornConverter::ReadAppearanceGenes(BYTE* genes)
{
    BYTE* end = BufferEndFor(this, genes);
    while (FindC1Gene(genes, CREATURE_GENE, APPEARANCE_GENE)) {
        if (end != NULL && (DWORD)(end - genes) < 2)
            break;
        const BYTE region = genes[0];
        // FIXED (was ORIGINAL BUG): range-check region against NUM_BODY_REGIONS before writing m_appearance.
        if (region < C1CreatureData::NUM_BODY_REGIONS)
            m_data->m_appearance[region] = genes[1];
        genes += 2;
    }
}

// Reads every Creatures 1 pigment gene into a queue per pigment (several genes may set one pigment).
// 0x00411f70
void CNornConverter::ReadPigmentGenes(BYTE* genes)
{
    BYTE* end = BufferEndFor(this, genes);
    while (FindC1Gene(genes, CREATURE_GENE, PIGMENT_GENE)) {
        if (end != NULL && (DWORD)(end - genes) < 2)
            break;
        ++g_c1PigmentGenes;
        const BYTE pigment = genes[0];
        const BYTE amount = genes[1];
        genes += 2;
        if (pigment < C1CreatureData::NUM_PIGMENTS)
            m_data->m_pigments[pigment].Add(amount);
    }
}

// Overwrites the template's Creatures 2 genus gene with the Creatures 1 genus and parents.
// 0x00412000
void CNornConverter::WriteGenusGene(BYTE* genes)
{
    BYTE buf[sizeof(DWORD)];
    BYTE* bytes = buf;
    BYTE* end = BufferEndFor(this, genes);
    if (FindC2Gene(genes, CREATURE_GENE, GENUS_GENE)) {
        if (end != NULL && (DWORD)(end - genes) < 1 + 2 * sizeof(DWORD))
            return;
        *genes++ = m_data->m_genus;
        StoreDword(m_data->m_mother, bytes);
        for (int i = 0; i < (int)sizeof(DWORD); ++i)
            *genes++ = bytes[i];
        StoreDword(m_data->m_father, bytes);
        for (int i = 0; i < (int)sizeof(DWORD); ++i)
            *genes++ = bytes[i];
    }
}

// Overwrites each Creatures 2 appearance gene with the Creatures 1 variant for its body region.
// 0x004120c0
void CNornConverter::WriteAppearanceGenes(BYTE* genes)
{
    BYTE* end = BufferEndFor(this, genes);
    while (FindC2Gene(genes, CREATURE_GENE, APPEARANCE_GENE)) {
        if (end != NULL && (DWORD)(end - genes) < 2)
            break;
        if (genes[0] < C1CreatureData::NUM_BODY_REGIONS)
            genes[1] = m_data->m_appearance[genes[0]];
        genes += 2;
    }
}

// Overwrites the Creatures 2 pose genes with the pose strings in the record (from the life stage table).
// 0x00412120
void CNornConverter::WritePoseGenes(BYTE* genes)
{
    BYTE* end = BufferEndFor(this, genes);
    while (FindC2Gene(genes, CREATURE_GENE, POSE_GENE)) {
        if (end != NULL && (DWORD)(end - genes) < 1 + C1CreatureData::POSE_LENGTH)
            break;
        const int pose = *genes++;
        if (pose < C1CreatureData::NUM_POSES) {
            for (int i = 0; i < C1CreatureData::POSE_LENGTH; ++i)
                *genes++ = m_data->m_poses[pose][i];
        }
    }
}

// Reads the stage table's pose gene entries (pose number, 15 characters) into the record.
// FIXED (was ORIGINAL QUIRK): skip the 15 characters of an out-of-range pose number (matching ReadGaitTable) so the
// rest of the table stays aligned.
// 0x004121a0
bool CNornConverter::ReadPoseTable(CArchive& ar, BYTE* genes)
{
    for (int entry = 0; entry < NUM_POSE_ENTRIES; ++entry) {
        try {
            BYTE pose;
            ar >> pose;
            if ((int)pose < C1CreatureData::NUM_POSES) {
                for (int i = 0; i < C1CreatureData::POSE_LENGTH; ++i)
                    ar >> m_data->m_poses[pose][i];
            } else {
                for (int i = 0; i < C1CreatureData::POSE_LENGTH; ++i) {
                    BYTE skipped;
                    ar >> skipped;
                }
            }
        } catch (CArchiveException* exception) {  // FIXED (was ORIGINAL BUG): catch MFC exception by pointer and Delete()
            exception->ReportError();
            exception->Delete();
            return false;
        }
    }
    return true;
}

// Reads the stage table's gait gene entries (gait number, 8 poses) into the record.
// 0x004122d0
bool CNornConverter::ReadGaitTable(CArchive& ar, BYTE* genes)
{
    for (int entry = 0; entry < NUM_GAIT_ENTRIES; ++entry) {
        try {
            BYTE gait;
            ar >> gait;
            if (gait < C1CreatureData::NUM_GAITS) {
                for (int i = 0; i < C1CreatureData::GAIT_LENGTH; ++i)
                    ar >> m_data->m_gaits[gait][i];
            } else {
                for (int i = 0; i < C1CreatureData::GAIT_LENGTH; ++i) {
                    BYTE skipped;
                    ar >> skipped;
                }
            }
        } catch (CArchiveException* exception) {  // FIXED (was ORIGINAL BUG): catch MFC exception by pointer and Delete()
            exception->ReportError();
            exception->Delete();
            return false;
        }
    }
    return true;
}

// Overwrites the Creatures 2 gait genes with the gait strings in the record.
// 0x00412420
void CNornConverter::WriteGaitGenes(BYTE* genes)
{
    BYTE* end = BufferEndFor(this, genes);
    while (FindC2Gene(genes, CREATURE_GENE, GAIT_GENE)) {
        if (end != NULL && (DWORD)(end - genes) < 1 + C1CreatureData::GAIT_LENGTH)
            break;
        const BYTE gait = *genes++;
        if (gait < C1CreatureData::NUM_GAITS) {
            for (int i = 0; i < C1CreatureData::GAIT_LENGTH; ++i)
                *genes++ = m_data->m_gaits[gait][i];
        }
    }
}

// Overwrites each Creatures 2 pigment gene with the next Creatures 1 amount queued for that pigment.
// 0x004124a0
void CNornConverter::WritePigmentGenes(BYTE* genes)
{
    BYTE* end = BufferEndFor(this, genes);
    while (FindC2Gene(genes, CREATURE_GENE, PIGMENT_GENE)) {
        if (end != NULL && (DWORD)(end - genes) < 2)
            break;
        ++g_c2PigmentGenes;
        const BYTE pigment = *genes++;
        if (pigment < C1CreatureData::NUM_PIGMENTS && m_data->m_pigments[pigment].GetSize() > 0) {
            *genes = m_data->m_pigments[pigment][0];
            m_data->m_pigments[pigment].RemoveAt(0, 1);
        }
    }
}

// Moves genes to the data of the next Creatures 1 gene of that type and subtype (6-byte header).
// 0x00412540
bool CNornConverter::FindC1Gene(BYTE*& genes, int type, int subtype)
{
    if (genes == NULL)
        return false;
    BYTE* end = BufferEndFor(this, genes);
    while (NextGene(genes)) {
        if (end != NULL && (DWORD)(end - genes) < C1_GENE_HEADER)
            return false;
        const BYTE geneType = genes[0];
        const BYTE geneSubtype = genes[1];
        genes += 2;
        if (geneType == type && geneSubtype == subtype) {
            genes += C1_GENE_HEADER - 2;
            return true;
        }
    }
    return false;
}

// The same for a Creatures 2 gene (7-byte header: the mutability byte added).
// 0x004125a0
bool CNornConverter::FindC2Gene(BYTE*& genes, int type, int subtype)
{
    if (genes == NULL)
        return false;
    BYTE* end = BufferEndFor(this, genes);
    while (NextGene(genes)) {
        if (end != NULL && (DWORD)(end - genes) < C2_GENE_HEADER)
            return false;
        const BYTE geneType = genes[0];
        const BYTE geneSubtype = genes[1];
        genes += 2;
        if (geneType == type && geneSubtype == subtype) {
            genes += C2_GENE_HEADER - 2;
            return true;
        }
    }
    return false;
}

// Slides an 8-character window a byte at a time until it reads as the hex number moniker; false at the genome's end.
// FIXED (was ORIGINAL QUIRK): skip windows containing NUL bytes (so CString::Find cannot match the terminator as a
// digit worth 16) and bounds-check p against the buffer end.
// 0x00412600
bool CNornConverter::FindMoniker(BYTE*& p, DWORD moniker)
{
    if (p == NULL)
        return false;
    BYTE* end = BufferEndFor(this, p);
    CString text;
    while ((end == NULL || (DWORD)(end - p) >= MONIKER_DIGITS) && *(const DWORD*)p != GENE_END) {
        bool hasNul = false;
        for (int i = 0; i < MONIKER_DIGITS; ++i) {
            if (p[i] == 0) {
                hasNul = true;
                break;
            }
            text += (char)p[i];
        }
        ++p;
        if (!hasNul) {
            const DWORD value = ParseHex(text);
            text.Empty();
            if (value == moniker)
                return true;
        } else {
            text.Empty();
        }
    }
    return false;
}

// Scans byte by byte for the next gene marker and moves past it; false at the genome's end marker.
// 0x00412750
bool CNornConverter::NextGene(BYTE*& genes)
{
    if (genes == NULL)
        return false;
    BYTE* end = BufferEndFor(this, genes);
    for (;;) {
        if (end != NULL && (DWORD)(end - genes) < sizeof(DWORD))
            return false;
        const DWORD marker = *(const DWORD*)genes;
        ++genes;
        if (marker == GENE_END)
            return false;
        if (marker == GENE_START)
            break;
    }
    genes += sizeof(DWORD) - 1;
    return true;
}

// Stores value little-endian in bytes[0 .. 3].
// 0x00412790
void CNornConverter::StoreDword(DWORD value, BYTE*& bytes)
{
    bytes[0] = (BYTE)value;
    bytes[1] = (BYTE)(value >> 8);
    bytes[2] = (BYTE)(value >> 16);
    bytes[3] = (BYTE)(value >> 24);
}

// Parses up to the last 8 hex digits of text (an optional "0x" is allowed, other characters are skipped).
// 0x004127c0
DWORD CNornConverter::ParseHex(CString text)
{
    text.MakeLower();
    CString digits(kHexDigits);
    if (text.GetLength() > 1 && text[0] == '0' && text[1] == 'x') {
        text.SetAt(0, ' ');
        text.SetAt(1, ' ');
        text.TrimLeft();
    }
    const int length = text.GetLength();
    if (length == 0)
        return 0;
    DWORD value = 0;
    int found = 0;
    for (int i = length - 1; i >= 0; --i) {  // from the last character on
        if (text[i] == '\0')
            continue;
        int digit = digits.Find(text[i]);
        if (digit != -1) {
            value = (DWORD)(LONGLONG)(digit * pow(16.0, found) + (double)value);
            if (++found >= MONIKER_DIGITS)
                break;
        }
    }
    return value;
}
