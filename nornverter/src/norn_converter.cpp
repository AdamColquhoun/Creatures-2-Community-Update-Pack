// NornVerter.exe's converter: a Creatures 1 export made into a Creatures 2 export. Declaration and overview:
// src/norn_converter.h; the record it fills: src/c1_creature_data.h; the dialog that drives it: src/nornverter_dialog.cpp.
// The Creatures 1 export is walked with byte counts of its MFC archive (CArchive class headers, Object, Skeleton, Body,
// Creature, CBrain and CBiochemistry fields as Creatures 1 saves them); only the byte strings with a one-byte length are
// understood.
// ORIGINAL BUG: the catch clauses catch the MFC exceptions BY VALUE, but MFC throws pointers, so they never catch
// anything; an MFC file or archive error passes straight out of the converter (MFC's message handler then reports it).
// ORIGINAL BUG: the Creatures 1 file is read with almost no bounds checks; a truncated or corrupt export makes the
// converter read (and in places write) past its buffers.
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

// Nothing loaded yet; data is the dialog's record, filled by each conversion.
// 0x00410070
CNornConverter::CNornConverter(C1CreatureData* data)
    : m_value04(0), m_genes(NULL), m_genome(NULL), m_creature(NULL), m_data(data), m_buffer(NULL)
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
// ORIGINAL BUG: the early returns after a successful Open (empty file, macros present, failed creature state) leave
// m_file open; the next conversion's Open then overwrites the handle, so the file stays open until NornVerter exits.
// 0x004101a0
bool CNornConverter::Convert(CString path)
{
    m_path = path;
    CFileException fileError;
    try {
        if (!m_file.Open(path, CFile::modeRead, &fileError)) {
            CString message;
            AfxFormatString1(message, IDS_CANNOT_OPEN, path);
            m_data->m_messages += message;
            return false;
        }
        m_fileSize = m_file.GetLength();
        if (m_fileSize == 0) {
            CString message;
            AfxFormatString1(message, IDS_EMPTY_FILE, path);
            m_data->m_messages += message;
            return false;
        }
        if (m_buffer != NULL)
            delete[] m_buffer;
        m_buffer = new BYTE[m_fileSize];
        if (m_buffer == NULL)  // (new never returns NULL here: dead check)
            return false;
        m_file.Read(m_buffer, m_fileSize);

        BYTE* cursor = m_buffer;
        int frameCount;
        ReadFrameCount(cursor, frameCount);
        const int frameBytes = frameCount * C1_FRAME_SIZE;
        if (cursor + frameBytes >= cursor + m_fileSize) {  // (the frames against the whole file's size)
            m_file.Close();
            CString message;
            AfxFormatString1(message, IDS_NOT_CONVERTIBLE, path);
            m_data->m_messages += message;
            return false;
        }
        cursor += frameBytes;
        if (!CheckNoMacros(cursor))
            return false;
        if (!ReadSkeleton(cursor)) {  // ORIGINAL QUIRK: never taken, ReadSkeleton always returns true
            CString message;
            AfxFormatString1(message, IDS_NOT_CONVERTIBLE, path);
            m_data->m_messages = message;
            return false;
        }
        ReadVocabulary(cursor);
        if (!ReadCreatureState(cursor)) {
            // ORIGINAL QUIRK: '=' replaces the message, so LoadTemplate's "internal resources could not be loaded"
            // is always shown as "cannot be converted" instead.
            CString message;
            AfxFormatString1(message, IDS_NOT_CONVERTIBLE, path);
            m_data->m_messages = message;
            return false;
        }
        WriteAppearanceGenes(m_genes);
        WriteGenusGene(m_genes);
        WriteGaitGenes(m_genes);
        WritePoseGenes(m_genes);
        WritePigmentGenes(m_genes);
    } catch (CFileException exception) {  // ORIGINAL BUG: by value, never matches (see the file header)
        exception.ReportError();
        return false;
    }
    m_file.Close();
    return WriteC2Export();
}

// Copies what was kept from the Creatures 1 creature into the template creature, its register entry and genome, then
// writes both objects to "<source>C2.exp" (adding " copy" while that name exists). Adds the new file's title to the
// list of converted files. False when the file cannot be created.
// 0x00410560
bool CNornConverter::WriteC2Export()
{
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
        m_creature->SetWord(entry, old.m_word);
        m_creature->SetSpokenWord(entry, old.m_spoken);
        m_creature->m_entries[entry].m_strength = old.m_strength;
    }

    m_creature->m_lifeStage = m_data->m_lifeStage;
    m_creature->m_value44d9 = m_data->m_sex;
    m_creature->m_value1a94 = m_data->m_ageTicks;
    m_creature->m_value4428 = m_data->m_tick;
    m_creature->m_value218 = m_data->m_moniker;
    strcpy(m_creature->m_pose, m_data->m_pose);  // (no length check: a corrupt file's long pose would overrun m_pose)
    m_creature->m_value350 = m_data->m_expression;
    m_creature->m_value351 = m_data->m_eyesOpen;
    m_creature->m_value352 = m_data->m_value115;
    m_creature->m_value21c = m_data->m_mother;
    m_creature->m_value220 = m_data->m_father;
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
    } catch (CFileException exception) {  // ORIGINAL BUG: by value, never matches (see the file header)
        exception.ReportError();
        return false;
    }
    return true;
}

// Blanks the last four characters (assumed to be ".exp") and trims the trailing spaces.
// 0x00410c30
void CNornConverter::StripExtension(CString& path)
{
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
    cursor += C1_FRAME_COUNT_OFFSET;
    frameCount = *(const int*)cursor;
    cursor += C1_GALLERY_FIELDS;
}

// Skips the rest of the Object fields. A creature with scripts (macros) attached cannot be converted: the
// incorrect-format message is added and false returned.
// 0x00410c90
bool CNornConverter::CheckNoMacros(BYTE*& cursor)
{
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
// LOGIC NOTE: always returns true, so Convert's failure branch for it can never run.
// 0x00410d30
bool CNornConverter::ReadSkeleton(BYTE*& cursor)
{
    m_data->m_moniker = *(const DWORD*)cursor;
    m_data->m_mother = *(const DWORD*)(cursor + sizeof(DWORD));
    m_data->m_father = *(const DWORD*)(cursor + 2 * sizeof(DWORD));
    cursor += 3 * sizeof(DWORD) + C1_BODY_HEADER;
    SkipBody(cursor);
    cursor += C1_LIMBS_AND_FEET;
    BYTE length = *cursor;
    if (length != 0) {  // (an empty pose leaves the cursor on its length byte)
        ++cursor;
        for (; length != 0; --length)
            m_data->m_pose += (char)*cursor++;
    }
    m_data->m_expression = cursor[0];
    m_data->m_eyesOpen = cursor[1];
    m_data->m_value115 = cursor[2];
    cursor += C1_SKELETON_BYTES + C1_POSE_STRINGS;
    for (int i = 0; i < C1_NUM_GAITS; ++i)
        cursor += *cursor + 1;
    return true;
}

// Skips the body's Entity and BodyPart fields (the animation only when its flag byte is set).
// 0x00410e20
void CNornConverter::SkipBody(BYTE*& cursor)
{
    cursor += C1_ENTITY_FIELDS;
    if (*cursor != 0)
        cursor += C1_ANIMATION;
    cursor += C1_BODY_PART_FIELDS;
}

// Reads the 80 vocabulary entries: word, pronunciation, strength.
// 0x00410e40
void CNornConverter::ReadVocabulary(BYTE*& cursor)
{
    for (int i = 0; i < C1CreatureData::NUM_WORDS; ++i) {
        C1Word& word = m_data->m_words[i];
        for (BYTE length = *cursor++; length != 0; --length)
            word.m_word += (char)*cursor++;
        for (BYTE length = *cursor++; length != 0; --length)
            word.m_spoken += (char)*cursor++;
        word.m_strength = *(const int*)cursor;
        cursor += sizeof(int);
    }
}

// Skips the attention slots, stimuli and brain, reads the chemicals and the creature's sex, life stage and ages,
// then loads the Creatures 2 template and reads the register entry and genes.
// 0x00410ee0
bool CNornConverter::ReadCreatureState(BYTE*& cursor)
{
    cursor += C1_SLOTS_AND_STIMULI;
    if (!SkipBrain(cursor))
        return false;
    cursor += C1_BIOCHEMISTRY_HEADER;
    ReadBiochemistry(cursor);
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
    } catch (CArchiveException exception) {  // ORIGINAL BUG: by value, never matches (see the file header)
        exception.ReportError();
        CString message;
        message.LoadString(IDS_NO_RESOURCES);
        m_data->m_messages = message;
        return false;
    }
    // ORIGINAL BUG: m_genome is used before the NULL test below; a template without a genome would crash here.
    m_genes = m_genome->m_cursor;
    if (m_creature == NULL || m_genome == NULL)
        return false;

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
    for (int i = 0; i < MAX_ORGANS; ++i) {
        COrgan*& organ = m_creature->m_biochemistry->m_organs[i];
        if (organ != NULL)
            delete organ;
        organAr >> organ;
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
            strcpy(m_creature->m_poses[i], text);
        }
        for (int i = 0; i < Skeleton::NUM_GAITS; ++i) {
            ar >> text;
            strcpy(m_creature->m_gaits[i], text);
        }
        for (int i = 0; i < NUM_STAGE_SENSES; ++i)
            ar >> m_creature->m_senses[SENSE_TABLE + i];
        if (!ReadGaitTable(ar, m_genes) || !ReadPoseTable(ar, m_genes))
            return false;
    } catch (CArchiveException exception) {  // ORIGINAL BUG: by value, never matches (see the file header)
        exception.ReportError();
        return false;
    }
    ar.Close();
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
    instinctAr >> m_creature->m_objectCount;
    instinctAr >> m_creature->m_value44d4;
    for (int i = 0; i < m_creature->m_objectCount; ++i) {
        if (m_creature->m_objects[i] != NULL)
            delete m_creature->m_objects[i];
        instinctAr >> m_creature->m_objects[i];
    }
    instinctAr.Close();
    file.Close();
    return true;
}

// Finds the Creatures 1 register entries just before the genome: the creature's own (by its moniker) gives the name,
// the mother's gives the six register texts. Then reads the appearance, genus and pigment genes from there on.
// ORIGINAL BUG: when the mother's entry is not found (for example a creature with no mother), p is left on the
// genome's end marker. No appearance or pigment genes are then read, and ReadGenusGene takes the genus and parents
// from the bytes after the end marker, possibly past the end of the buffer.
// 0x00411af0
bool CNornConverter::ReadRegister(BYTE*& cursor)
{
    if (!NextGene(cursor))
        return false;
    BYTE* p = cursor - C1_REGISTER_SEARCH;
    if (FindMoniker(p, m_data->m_moniker)) {
        BYTE length = p[MONIKER_DIGITS - 1];
        p += MONIKER_DIGITS;
        for (; length != 0; --length)
            m_data->m_name += (char)*p++;
    }
    if (strcmp(m_data->m_name, kC1NoName) == 0)
        m_data->m_name = kNoName;

    p = cursor - C1_REGISTER_SEARCH;
    if (!FindMoniker(p, m_data->m_mother)) {
        CString message;
        message.LoadString(IDS_NO_REGISTER);
        m_data->m_messages += message;
    } else {
        p += MONIKER_DIGITS - 1;
        for (int i = 0; i < C1CreatureData::NUM_REGISTER_TEXTS; ++i) {
            for (BYTE length = *p++; length != 0; --length)
                m_data->m_registerTexts[i] += (char)*p++;
        }
    }
    ReadAppearanceGenes(p);
    ReadGenusGene(p);
    ReadPigmentGenes(p);
    return true;
}

// Skips the brain: every lobe's fields, then every neuron and its two dendrite groups.
// ORIGINAL BUG: the final test compares the cursor with itself plus the file size, so it is always true; the buffer
// end was meant, and a brain section that runs past the end of the file is not detected.
// 0x00411ce0
bool CNornConverter::SkipBrain(BYTE*& cursor)
{
    const int lobeCount = *(const int*)cursor;
    cursor += sizeof(int);
    CUIntArray neuronCounts;
    neuronCounts.SetSize(0, 8);
    CUIntArray secondCounts;  // (kept, never used)
    secondCounts.SetSize(0, 8);
    for (int lobe = 0; lobe != lobeCount; ++lobe) {
        cursor += C1_LOBE_COUNTS;
        neuronCounts.Add(*(const UINT*)cursor);
        cursor += sizeof(UINT);
        secondCounts.Add(*(const UINT*)cursor);
        cursor += sizeof(UINT);
    }
    for (int lobe = 0; lobe != lobeCount; ++lobe) {
        for (UINT neuron = neuronCounts[lobe]; neuron != 0; --neuron) {
            cursor += C1_NEURON_FIELDS;
            for (int group = 0; group < C1_NUM_DENDRITE_GROUPS; ++group)
                cursor += *cursor * C1_DENDRITE_SIZE + C1_DENDRITE_GROUP;
        }
    }
    return cursor < cursor + m_fileSize;
}

// Keeps the chemical concentrations; skips the half-lives, emitters, receptors and reactions.
// 0x00411e50
void CNornConverter::ReadBiochemistry(BYTE*& cursor)
{
    const int emitterCount = *(const int*)(cursor + C1_OWNER_REFERENCE);
    const int receptorCount = *(const int*)(cursor + C1_OWNER_REFERENCE + sizeof(int));
    const int reactionCount = *(const int*)(cursor + C1_OWNER_REFERENCE + 2 * sizeof(int));
    cursor += C1_OWNER_REFERENCE + 3 * sizeof(int);
    for (int i = 0; i < C1CreatureData::NUM_CHEMICAL_LEVELS; ++i) {
        m_data->m_chemicals[i] = *cursor;
        cursor += C1_CHEMICAL_SIZE;
    }
    cursor += reactionCount * C1_REACTION_SIZE + (emitterCount + receptorCount) * C1_EMITTER_SIZE;
}

// Reads the Creatures 1 genus gene: genus, mother and father.
// LOGIC NOTE: the values are read even when no genus gene was found (from wherever the search stopped).
// 0x00411ec0
void CNornConverter::ReadGenusGene(BYTE* genes)
{
    FindC1Gene(genes, CREATURE_GENE, GENUS_GENE);  // (read whether there is one or not)
    m_data->m_genus = genes[0];
    m_data->m_mother = *(const DWORD*)(genes + 1);
    m_data->m_father = *(const DWORD*)(genes + 1 + sizeof(DWORD));
}

// Reads every Creatures 1 appearance gene: the variant of each body region.
// 0x00411f10
void CNornConverter::ReadAppearanceGenes(BYTE* genes)
{
    while (FindC1Gene(genes, CREATURE_GENE, APPEARANCE_GENE)) {
        const BYTE region = genes[0];
        // ORIGINAL BUG: region is not range checked; a bad gene writes past m_appearance into the record
        m_data->m_appearance[region] = genes[1];
        genes += 2;
    }
}

// Reads every Creatures 1 pigment gene into a queue per pigment (several genes may set one pigment).
// 0x00411f70
void CNornConverter::ReadPigmentGenes(BYTE* genes)
{
    while (FindC1Gene(genes, CREATURE_GENE, PIGMENT_GENE)) {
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
    BYTE* bytes = new BYTE[sizeof(DWORD)];
    if (FindC2Gene(genes, CREATURE_GENE, GENUS_GENE)) {
        *genes++ = m_data->m_genus;
        StoreDword(m_data->m_mother, bytes);
        for (int i = 0; i < (int)sizeof(DWORD); ++i)
            *genes++ = bytes[i];
        StoreDword(m_data->m_father, bytes);
        for (int i = 0; i < (int)sizeof(DWORD); ++i)
            *genes++ = bytes[i];
    }
    delete[] bytes;
}

// Overwrites each Creatures 2 appearance gene with the Creatures 1 variant for its body region.
// 0x004120c0
void CNornConverter::WriteAppearanceGenes(BYTE* genes)
{
    while (FindC2Gene(genes, CREATURE_GENE, APPEARANCE_GENE)) {
        genes[1] = m_data->m_appearance[genes[0]];
        genes += 2;
    }
}

// Overwrites the Creatures 2 pose genes with the pose strings in the record (from the life stage table).
// 0x00412120
void CNornConverter::WritePoseGenes(BYTE* genes)
{
    while (FindC2Gene(genes, CREATURE_GENE, POSE_GENE)) {
        const int pose = *genes++;
        if (pose < C1CreatureData::NUM_POSES) {
            for (int i = 0; i < C1CreatureData::POSE_LENGTH; ++i)
                *genes++ = m_data->m_poses[pose][i];
        }
    }
}

// Reads the stage table's pose gene entries (pose number, 15 characters) into the record. Always true.
// ORIGINAL QUIRK: unlike ReadGaitTable, an out-of-range pose number does not skip its 15 characters, so the rest of
// the table would be misread; the built-in tables appear never to contain one.
// 0x004121a0
bool CNornConverter::ReadPoseTable(CArchive& ar, BYTE* genes)
{
    for (int entry = 0; entry < NUM_POSE_ENTRIES; ++entry) {
        try {
            BYTE pose;
            ar >> pose;
            if (pose < C1CreatureData::NUM_POSES) {
                for (int i = 0; i < C1CreatureData::POSE_LENGTH; ++i)
                    ar >> m_data->m_poses[pose][i];
            }
        } catch (CArchiveException exception) {  // ORIGINAL BUG: by value, never matches (see the file header)
            exception.ReportError();
        }
    }
    return true;
}

// Reads the stage table's gait gene entries (gait number, 8 poses) into the record. Always true.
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
        } catch (CArchiveException exception) {  // ORIGINAL BUG: by value, never matches (see the file header)
            exception.ReportError();
        }
    }
    return true;
}

// Overwrites the Creatures 2 gait genes with the gait strings in the record.
// 0x00412420
void CNornConverter::WriteGaitGenes(BYTE* genes)
{
    while (FindC2Gene(genes, CREATURE_GENE, GAIT_GENE)) {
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
    while (FindC2Gene(genes, CREATURE_GENE, PIGMENT_GENE)) {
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
    while (NextGene(genes)) {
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
    while (NextGene(genes)) {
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
// ORIGINAL QUIRK: a zero byte in the window counts as a digit worth 16 (CString::Find finds the terminator), so a
// window holding zeros can in rare cases give a false match.
// 0x00412600
bool CNornConverter::FindMoniker(BYTE*& p, DWORD moniker)
{
    CString text;
    CString unused;  // ORIGINAL: a second CString (+0x14), constructed and destroyed but never used
    while (*(const DWORD*)p != GENE_END) {
        for (int i = 0; i < MONIKER_DIGITS; ++i)
            text += (char)p[i];
        ++p;
        const DWORD value = ParseHex(text);
        text.Empty();  // ORIGINAL: emptied before the comparison (0x004126de), so on a match too
        if (value == moniker)
            return true;
    }
    return false;
}

// Scans byte by byte for the next gene marker and moves past it; false at the genome's end marker.
// 0x00412750
bool CNornConverter::NextGene(BYTE*& genes)
{
    for (;;) {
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
        // ORIGINAL: Find is called twice for a digit, once to test it and once for its value (0x004128a7 / 0x004128b6)
        if (digits.Find(text[i]) != -1) {
            value = (DWORD)(LONGLONG)(digits.Find(text[i]) * pow(16.0, found) + (double)value);
            if (++found >= MONIKER_DIGITS)
                break;
        }
    }
    return value;
}
