// Creatures2.exe genome (CGenome): loading, saving, scanning and breeding a creature's genes. Class declaration and
// the gene layout: src/genome.h. Readers: src/biochemistry.cpp, src/organ.cpp, src/brain.cpp, src/creature.cpp,
// src/skeleton.cpp.
// Expanded from IMPLEMENT_SERIAL(CGenome, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer 0x00420bf0 (AFX_CLASSINIT -> AfxClassInit),
// 0x00420c70 scalar deleting destructor.
#include <windows.h>
#include <new>
#include <string.h>
#include <math.h>
#include "genome.h"
#include "official_genome_fix.h"
#include "random.h"
#include "file_path.h"
#include "game_log.h"

static const int kGeneticsDir = 3;  // the genetics entry of MakeFilePath's directory table

// gene header layout (offsets from the "gene" marker; GetGeneId reads the type, subtype and id at +4 .. +6)
static const int kGeneGeneration = 7;
static const int kGeneSwitchOn = 8;
static const int kGeneFlags = 9;
static const int kGeneMutability = 10;
// kGeneFlags bits
static const BYTE kGeneFlagMutable = 1;
static const BYTE kGeneFlagDuplicate = 2;
static const BYTE kGeneFlagCut = 4;
// FindNextGene also tests 8 (only when m_gender is 1, apparently male), 0x10 (only when m_gender is 2, apparently
// female) and 0x20 (appears to mean dormant: never expressed)
// the genus gene (the first one) holds the parents' file ids after its header and genus byte
static const int kGenusGeneMum = 0x0c;
static const int kGenusGeneDad = 0x10;
static const int kCrossoverSlack = 50000;  // room for the genes a crossover duplicates

// RE_CLASS(CGenome)
// RE_HOOK(CreateObject, 0x00420b70)
// RE_HOOK(GetRuntimeClass, 0x00420bd0)
// RE_HOOK(Reset, 0x00420c20)
// RE_HOOK(CGenome, 0x00420c50)
// RE_HOOK(CGenome, 0x00420ce0)
// RE_HOOK(Breed, 0x00420ff0)
// RE_HOOK(Save, 0x00421160)
// RE_HOOK(Cross, 0x004211f0)
// RE_HOOK(CopyByte, 0x00421540)
// RE_HOOK(NewFileId, 0x00421660)
// RE_HOOK(FileIdInUse, 0x00421730)
// RE_HOOK(~CGenome, 0x00420c90)
// RE_HOOK(Serialize, 0x00420e10)
// RE_HOOK(WriteEndMarker, 0x004213d0)
// RE_HOOK(NextGene, 0x004213f0)
// RE_HOOK(GetGeneId, 0x00421430)
// RE_HOOK(FindGene, 0x00421450)
// RE_HOOK(CopyGene, 0x00421490)
// RE_HOOK(Rewind, 0x004217b0)
// RE_HOOK(SaveCursor, 0x004217d0)
// RE_HOOK(RestoreCursor, 0x004217e0)
// RE_HOOK(ReadRange, 0x004217f0)
// RE_HOOK(ReadDword, 0x00421820)
// RE_HOOK(SkipToGene, 0x00421830)
// RE_HOOK(CountGenes, 0x00421880)
// RE_HOOK(FindNextGene, 0x004218d0)
// RE_HOOK(CheckCondition, 0x004219b0)
// RE_HOOK(PrevByte, 0x00421a10)
// RE_HOOK(PrevByte2, 0x00421a20)
// RE_HOOK(operator>>, 0x00420c00)

static CRuntimeClass* __stdcall CGenome_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CGenome::classCGenome = {  // schema: the original's (VERSIONABLE_SCHEMA | 2); was 1 (linking)
    "CGenome", sizeof(CGenome), 0x80000002, &CGenome::CreateObject, &CGenome_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGenome(RUNTIME_CLASS(CGenome));

static const DWORD s_genomeMagic = 0x32616e64;  // 0x00464118 "dna2", the genome file header
int g_mutationCount;                            // 0x00479c28
extern unsigned char* g_doc;                    // 0x00481e04 the SFCDoc (its CGameLog at +0x1f0)

// MFC factory: an empty genome for the loader.
// 0x00420b70
CObject* __stdcall CGenome::CreateObject()
{
    return new CGenome;
}

// MFC run-time type information.
// 0x00420bd0
CRuntimeClass* CGenome::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGenome::classCGenome;
}

// Sets every field to the empty state (no data, gender 1, stage 0). Does not free m_data.
// 0x00420c20
void CGenome::Reset()
{
    m_gender = 1;
    m_data = NULL;
    m_mark = NULL;
    m_length = 0;
    m_fileId = 0;
    m_cursor = NULL;
    m_stage = 0;
    m_atEnd = 0;
    m_lastCode = 0xff;
}

// An empty genome.
// 0x00420c50
CGenome::CGenome()
{
    Reset();
}

// Frees the gene buffer.
// 0x00420c90
CGenome::~CGenome()
{
    operator delete(m_data);
}

// Loads the genome file for fileId (unless fileId is 0, which gives an empty genome) for a creature of the given gender
// and life stage. A file that does not start with "dna2" throws a CFileException.
// 0x00420ce0
CGenome::CGenome(DWORD fileId, int gender, BYTE stage)
{
    Reset();
    m_fileId = fileId;
    m_gender = gender;
    m_stage = stage;
    if (fileId != 0) {
        CFile file(MakeFilePath(fileId, "gen", kGeneticsDir), CFile::modeRead);
        CFileStatus status;
        file.GetStatus(status);
        DWORD magic;
        if (status.m_size >= (LONG)sizeof(magic) &&
            file.Read(&magic, sizeof(magic)) == sizeof(magic) && magic == s_genomeMagic) {
            UINT bodySize = (UINT)(status.m_size - sizeof(magic));
            m_data = (BYTE*)operator new(bodySize);
            m_length = (int)file.Read(m_data, bodySize);
        } else {
            AfxThrowFileException(CFileException::generic, -1, MakeFilePath(m_fileId, "gen", kGeneticsDir));
        }
        file.Close();
        UpgradeFaultyStockGenome(m_fileId, m_data, m_length);
        Rewind();
    }
}

// Saves or loads the genome inside a world or creature file: length, file id, gender, stage, then the gene bytes.
// FIXED (was ORIGINAL QUIRK): free any existing m_data buffer before allocating the loaded one.
// 0x00420e10
void CGenome::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << (DWORD)m_length;
        ar << (DWORD)m_fileId;
        ar << (DWORD)m_gender;
        ar << (BYTE)m_stage;
        for (int i = 0; i < m_length; i++) {
            ar << (BYTE)m_data[i];
        }
    } else {
        operator delete(m_data);
        m_data = NULL;
        m_cursor = NULL;
        ar >> (DWORD&)m_length;
        ar >> (DWORD&)m_fileId;
        ar >> (DWORD&)m_gender;
        ar >> (BYTE&)m_stage;
        if (m_length < 0) {
            m_length = 0;
        }
        m_data = (BYTE*)operator new(m_length);
        m_cursor = m_data;
        m_mark = m_data;
        m_atEnd = 0;
        for (int i = 0; i < m_length; i++) {
            ar >> (BYTE&)m_data[i];
        }
    }
}

// Makes the genome file of a new child and returns its new file id. With a father, the child's genes are a crossover
// of both parents (Cross); with dadId 0 a plain copy of the
// mother's. The scale / age pairs set each parent's mutation chance and size (see CopyByte).
// 0x00420ff0
DWORD __cdecl CGenome::Breed(DWORD mumId, DWORD dadId, UINT mumScale, UINT mumAge, UINT dadScale, UINT dadAge)
{
    CGenome child;
    CGenome mum(mumId, 1, 0);
    CGenome dad(dadId, 1, 0);
    child.NewFileId();
    int longest = mum.m_length < dad.m_length ? dad.m_length : mum.m_length;
    // LOGIC NOTE: Cross writes into this buffer with no bounds check; the slack is what allows for duplicated genes.
    child.m_data = (BYTE*)operator new(longest + kCrossoverSlack);
    child.m_length = 0;
    if (dadId == 0) {
        if (mum.m_data != NULL && mum.m_length > 0) {
            memcpy(child.m_data, mum.m_data, mum.m_length);
            child.m_length = mum.m_length;
        }
    } else {
        child.Cross(&mum, &dad, mumScale, mumAge, dadScale, dadAge);
    }
    // the first gene (the genus gene) records both parents
    child.Rewind();
    if (child.m_cursor != NULL && child.m_length >= kGenusGeneDad + (int)sizeof(DWORD)) {
        *(DWORD*)(child.m_cursor + kGenusGeneMum) = mumId;
        *(DWORD*)(child.m_cursor + kGenusGeneDad) = dadId;
    }
    child.Save();
    return child.m_fileId;
}

// Writes "dna2" and the gene bytes to <id>.gen in the genetics directory.
// 0x00421160
void CGenome::Save()
{
    CFile file(MakeFilePath(m_fileId, "gen", kGeneticsDir), CFile::modeCreate | CFile::modeWrite);
    file.Write(&s_genomeMagic, sizeof(s_genomeMagic));
    if (m_data != NULL && m_length > 0) {
        file.Write(m_data, m_length);
    }
    file.Close();
}

// Builds this genome as a crossover of two parents. Starting with a random parent it copies runs of 10 .. 100 genes,
// then, if the other parent has the gene it stopped at (and it is not the gene just copied), carries on from the same
// gene in the other parent. At one crossover in 81 it may also duplicate a gene (if the gene allows it) or skip one
// (if the gene allows it). Each copied byte may mutate (CopyGene, CopyByte).
// 0x004211f0
void CGenome::Cross(CGenome* mum, CGenome* dad, UINT mumScale, UINT mumAge, UINT dadScale, UINT dadAge)
{
    if (mum == NULL || dad == NULL || mum->m_data == NULL || dad->m_data == NULL ||
        mum->m_length < 4 || dad->m_length < 4 || m_data == NULL) {
        if (m_data != NULL) {
            Rewind();
            WriteEndMarker();
        }
        return;
    }
    UINT lastId = 0;
    mum->Rewind();
    dad->Rewind();
    Rewind();
    BOOL fromMum;
    CGenome* src;
    CGenome* other;
    if (RandomRange(2) != 0) {
        fromMum = TRUE;
        src = mum;
        other = dad;
    } else {
        fromMum = FALSE;
        src = dad;
        other = mum;
    }
    for (;;) {
        int count = RandomRange(91) + 10;  // a run of 10 .. 100 genes
        for (int k = 0; k < count; k++) {
            if (src->m_cursor + 4 > src->m_data + src->m_length || *(DWORD*)src->m_cursor == GENE_END)
                break;
            lastId = src->GetGeneId();
            if (fromMum)
                CopyGene(src, mumScale, mumAge);
            else
                CopyGene(src, dadScale, dadAge);
        }
        if (src->m_cursor + 4 > src->m_data + src->m_length || *(DWORD*)src->m_cursor == GENE_END)
            break;
        if (!other->FindGene(src->GetGeneId()))
            continue;
        if (lastId == src->GetGeneId())
            continue;
        CGenome* prev = src;  // the crossover point: carry on in the other parent
        // FIXED (was ORIGINAL BUG): flip fromMum when swapping parents so subsequent copied genes (and any duplicated
        // gene below) use the matching parent's mutation scale and age.
        src = other;
        other = prev;
        fromMum = !fromMum;
        if (RandomRange(81) != 0)
            continue;
        int kind = RandomRange(2) + 1;
        if (kind == 1) {  // duplicate the gene of the parent just left
            if (prev->m_cursor + kGeneFlags >= prev->m_data + prev->m_length ||
                !(prev->m_cursor[kGeneFlags] & kGeneFlagDuplicate))
                continue;
            // LOGIC NOTE: the generation is raised in the parent's in-memory copy (never saved), so the duplicate
            // carries generation + 1 while the copy taken next from the other parent keeps its own generation.
            prev->m_cursor[kGeneGeneration]++;
            if (fromMum)
                CopyGene(prev, dadScale, dadAge);
            else
                CopyGene(prev, mumScale, mumAge);
        } else if (kind == 2) {  // skip a gene of the new parent (kind is always 1 or 2, so this test always passes)
            if (src->m_cursor + kGeneFlags >= src->m_data + src->m_length ||
                !(src->m_cursor[kGeneFlags] & kGeneFlagCut))
                continue;
            if (!src->NextGene())
                break;
        }
    }
    WriteEndMarker();
}

// Writes "gend" at the cursor and sets the length to end just after it.
// 0x004213d0
void CGenome::WriteEndMarker()
{
    if (m_cursor == NULL || m_data == NULL) {
        return;
    }
    *(DWORD*)m_cursor = GENE_END;
    m_cursor = m_cursor + 4;
    m_length = (int)(m_cursor - m_data);
}

// Moves the cursor to the start of the next gene's "gene" marker (searching from one byte past the current position).
// Returns FALSE, with the cursor just inside the "gend" marker, when there are no more genes.
// 0x004213f0
BOOL CGenome::NextGene()
{
    if (m_data == NULL || m_cursor == NULL || m_length < 4) {
        return 0;
    }
    BYTE* end = m_data + m_length;
    BYTE* start = m_cursor;
    if (start + 5 > end) {
        m_cursor = end;
        return 0;
    }
    m_cursor = start + 1;
    int word = *(int*)(start + 1);
    m_cursor = start + 2;
    for (;;) {
        if (word == GENE_END) {
            return 0;
        }
        if (word == GENE_START) {
            break;
        }
        if (m_cursor + 4 > end) {
            return 0;
        }
        word = *(int*)m_cursor;
        m_cursor = m_cursor + 1;
    }
    m_cursor = m_cursor - 1;
    return 1;
}

// The gene at the cursor as one number: type << 16 | subtype << 8 | id. The cursor must be on a "gene" marker.
// 0x00421430
UINT CGenome::GetGeneId() const
{
    if (m_data == NULL || m_cursor == NULL || m_cursor + 7 > m_data + m_length) {
        return 0;
    }
    BYTE* p = m_cursor;
    return ((UINT)p[4] << 16) | ((UINT)p[5] << 8) | (UINT)p[6];
}

// Rewinds and looks for the gene with the given GetGeneId number, leaving the cursor on it. Returns FALSE if absent.
// LOGIC NOTE: right after Rewind the first id is read at the very start of the data, which is the first gene's marker
// as long as the data starts with a gene.
// 0x00421450
BOOL CGenome::FindGene(UINT id)
{
    Rewind();
    if (m_data == NULL || m_length < 7) {
        return 0;
    }
    UINT found = GetGeneId();
    for (;;) {
        if (id == found) {
            return 1;
        }
        if (!NextGene()) {
            break;
        }
        found = GetGeneId();
    }
    return 0;
}

// Copies the gene at src's cursor to this genome's cursor, advancing both, with possible mutations: the header is
// copied as is, the switch-on time and the gene data may mutate if the gene's mutable flag is set, the flags never do.
// 0x00421490
void CGenome::CopyGene(CGenome* src, UINT mutationScale, UINT mutationAge)
{
    if (src == NULL || src->m_data == NULL || src->m_cursor == NULL || m_cursor == NULL) {
        return;
    }
    BYTE* srcEnd = src->m_data + src->m_length;
    if (src->m_cursor + kGeneMutability >= srcEnd) {
        src->m_cursor = srcEnd;
        return;
    }
    UINT mutability = src->m_cursor[kGeneMutability];
    UINT mutable_ = src->m_cursor[kGeneFlags] & kGeneFlagMutable;
    // the marker, type, subtype, id and generation are copied as they are
    for (int k = 0; k < kGeneSwitchOn; k++)
        *m_cursor++ = *src->m_cursor++;
    CopyByte(src, mutable_, mutability, mutationScale, mutationAge);  // the switch-on time
    *m_cursor++ = *src->m_cursor++;                                    // the flags never mutate
    while (src->m_cursor + 4 <= srcEnd && *(int*)src->m_cursor != GENE_START && *(int*)src->m_cursor != GENE_END)
        CopyByte(src, mutable_, mutability, mutationScale, mutationAge);
}

// Copies one byte from src, with a chance of mutating it by flipping some bits. The chance is 1 in
// ((256 - mutability) * 4800 / 256 * (256 - mutationScale) / 256 + 1), so a higher mutability or scale makes
// mutation more likely. The flip pattern is 255 * x^k for a random x in 0..1, with k from 1 (mutationAge 255) to
// 128 (mutationAge 0): a low mutationAge gives mostly small flips (low bits). A zero pattern becomes 1, so a mutation
// always changes the byte.
// 0x00421540
void CGenome::CopyByte(CGenome* src, BOOL mutable_, UINT mutability, UINT mutationScale, UINT mutationAge)
{
    BYTE value = *src->m_cursor++;
    if (mutable_) {
        int chance = (0x100 - (BYTE)mutability) * 4800 / 256 * (0x100 - (BYTE)mutationScale) / 256 + 1;
        if (RandomRange(chance) == 0) {
            BYTE flip = (BYTE)(pow(RandomRange(32768) * (double)(1.0f / 32767.0f), (0xff - (BYTE)mutationAge) * (127.0 / 255.0) + 1.0) * 255.0);
            if (flip == 0)
                flip = 1;
            value ^= flip;
            g_mutationCount++;
        }
    }
    *m_cursor++ = value;
}

// Picks random file ids of the form "AAA0" .. "ZZZ9" (three letters and a digit, as four characters packed into
// a DWORD) until it finds one not in use. An id already set is kept if it is free.
// 0x00421660
void CGenome::NewFileId()
{
    for (;;) {
        if (m_fileId != 0) {
            if (FileIdInUse() == 0) {
                return;
            }
        }
        m_fileId = (RandomRange(26) + 0x41) * 0x1000000;
        m_fileId |= (RandomRange(26) + 0x41) * 0x10000;
        m_fileId |= (RandomRange(26) + 0x41) * 0x100;
        m_fileId |= RandomRange(10) + 0x30;
    }
}

// TRUE if <id>.gen already exists or the game log has a record of the id (so ids of dead creatures are not reused).
// 0x00421730
BOOL CGenome::FileIdInUse()
{
    char path[260];
    CFileStatus status;
    lstrcpynA(path, MakeFilePath(m_fileId, "gen", 3), sizeof(path));  // 3: kGeneticsDir
    BOOL inLog = g_doc != NULL ? reinterpret_cast<CGameLog*>(g_doc + 0x1f0)->Exists(m_fileId) : FALSE;
    return CFile::GetStatus(path, status) | inLog;
}

// Moves the cursor back to the first gene and clears the scan state.
// 0x004217b0
void CGenome::Rewind()
{
    m_atEnd = 0;
    m_cursor = m_data;
    m_lastCode = 0xff;
}

// Remembers the cursor position (an organ uses this to scan its genes several times).
// 0x004217d0
void CGenome::SaveCursor()
{
    m_mark = m_cursor;
}

// Returns to the remembered cursor position.
// 0x004217e0
void CGenome::RestoreCursor()
{
    m_atEnd = 0;
    m_cursor = m_mark;
}

// Reads one gene byte and forces it into min .. max: a value outside the range is wrapped round (modulo) into it,
// so a mutated byte still gives a legal value.
// 0x004217f0
UINT CGenome::ReadRange(int min, int max)
{
    if (m_data == NULL || m_cursor == NULL || m_cursor >= m_data + m_length) {
        m_atEnd = 1;
        return (UINT)min;
    }
    UINT value = (UINT)(unsigned char)*m_cursor;
    m_cursor = m_cursor + 1;
    if (max < min) {
        return (UINT)min;
    }
    if ((int)value < min || max < (int)value) {
        value = (UINT)((int)value % ((max - min) + 1) + min);
    }
    return value;
}

// Reads four gene bytes as a DWORD.
// 0x00421820
DWORD CGenome::ReadDword()
{
    if (m_data == NULL || m_cursor == NULL || m_cursor + 4 > m_data + m_length) {
        m_atEnd = 1;
        return 0;
    }
    DWORD value = *(DWORD*)m_cursor;
    m_cursor = m_cursor + 4;
    return value;
}

// Moves the cursor forward to just after the next "gene" marker (the current position counts). Returns FALSE and sets
// m_atEnd when "gend" comes first.
// 0x00421830
BOOL CGenome::SkipToGene()
{
    if (m_data == NULL || m_cursor == NULL || m_length < 4) {
        m_atEnd = 1;
        return 0;
    }
    BYTE* end = m_data + m_length;
    if (m_cursor + 4 > end) {
        m_atEnd = 1;
        return 0;
    }
    BYTE* here;
    int word = *(int*)m_cursor;
    m_atEnd = (word == GENE_END);
    for (;;) {
        if (m_atEnd != 0) {
            return 0;
        }
        here = m_cursor;
        m_cursor = here + 1;
        if (word == GENE_START) {
            break;
        }
        if (m_cursor + 4 > end) {
            m_atEnd = 1;
            return 0;
        }
        word = *(int*)m_cursor;
        m_atEnd = (word == GENE_END);
    }
    m_cursor = here + 4;
    return 1;
}

// Counts the genes of a given type and subtype, at any life stage (used for the gene statistics).
// 0x00421880
int CGenome::CountGenes(UINT a, UINT b, int count)
{
    Rewind();
    int found = 0;
    while (FindNextGene(a, b, count, 1, 5)) {
        found++;
    }
    return found;
}

// Finds the next gene of type `a` and subtype `b` that should be expressed now, and leaves the cursor on its data.
// `count` is the number of subtypes of that type (the subtype byte is wrapped into 0 .. count - 1), `condition` is
// how the switch-on time is checked (CheckCondition), and the gene must suit this genome's gender and not be dormant.
// Meeting a gene of type `skip` ends the search with the cursor put back, so an organ reads only the genes up to the
// next organ gene (type 3). Returns FALSE when nothing is found.
// 0x004218d0
BOOL CGenome::FindNextGene(UINT a, UINT b, int count, int condition, UINT skip)
{
    BYTE* saved = m_cursor;
    while (true) {
        if (!SkipToGene()) {
            return 0;
        }
        UINT kind = ReadRange(0, 3);
        // LOGIC NOTE: kind is always 0 .. 3, so the usual skip value 5 never matches and those searches run to "gend".
        if (kind == skip) {
            break;
        }
        if (kind == a && ReadRange(0, count - 1) == b) {
            m_cursor = m_cursor + 2;  // past the id and generation
            UINT code = ReadRange(0, 0xff);  // the switch-on life stage
            m_lastCode = (BYTE)code;
            if (CheckCondition((BYTE)code, condition)) {
                UINT flags = ReadRange(0, 0xff);
                if ((flags & 0x20) == 0 &&
                    ((flags & 0x18) == 0 ||
                     ((flags & 8) != 0 && m_gender == 1) ||
                     ((flags & 0x10) != 0 && m_gender == 2))) {
                    m_cursor = m_cursor + 1;  // past the mutability byte, onto the gene data
                    return 1;
                }
            }
        }
    }
    m_cursor = saved;
    return 0;
}

// Whether a gene with switch-on stage `value` is expressed: condition 0 only at exactly that life stage, 2 only at
// stage 0 (birth), 3 at that stage or later, anything else (1) always.
// 0x004219b0
BOOL CGenome::CheckCondition(BYTE value, int condition) const
{
    switch (condition) {
    case 0:
        return value == m_stage;
    case 2:
        return m_stage == 0;
    case 3:
        return (value <= m_stage);
    default:
        return 1;
    }
}

// The byte four back from the cursor. Called just after FindNextGene, that is the found gene's generation byte.
// 0x00421a10
BYTE CGenome::PrevByte() const
{
    if (m_data == NULL || m_cursor == NULL || m_cursor < m_data + 4) {
        return 0;
    }
    return m_cursor[-4];
}

// ORIGINAL QUIRK: an exact duplicate of PrevByte at a different address; the original had two such functions.
// 0x00421a20
BYTE CGenome::PrevByte2() const
{
    if (m_data == NULL || m_cursor == NULL || m_cursor < m_data + 4) {
        return 0;
    }
    return m_cursor[-4];
}

// Loads a CGenome pointer from an archive (MFC's standard extraction operator).
// 0x00420c00 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CGenome*& pOb)
{
    pOb = (CGenome*)ar.ReadObject(RUNTIME_CLASS(CGenome));
    return ar;
}
