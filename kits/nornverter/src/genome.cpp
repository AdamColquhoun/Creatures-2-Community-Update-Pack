// NornVerter.exe's copy of the Creatures2.exe genome (a creature's gene byte stream); only construction, destruction
// and Serialize are linked, enough to load the template genome and save the converted one. Class declaration:
// src/genome.h.
// Expanded from IMPLEMENT_SERIAL(CGenome, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: the dynamic initializer Creatures2.exe 0x00420bf0 (AFX_CLASSINIT -> AfxClassInit),
// Creatures2.exe 0x00420c70 scalar deleting destructor.
#include <windows.h>
#include <new>
#include <string.h>
#include <math.h>
#include "genome.h"
#include "random.h"
#include "file_path.h"
#include "game_log.h"

// RE_CLASS(CGenome)
// RE_HOOK(CreateObject, 0x00407c70)
// RE_HOOK(GetRuntimeClass, 0x00407cd0)
// RE_HOOK(Reset, 0x00407d20)
// RE_HOOK(CGenome, 0x00407d50)
// (not linked into NornVerter.exe: CGenome, Creatures2.exe 0x00420ce0)
// (not linked into NornVerter.exe: Breed, Creatures2.exe 0x00420ff0)
// (not linked into NornVerter.exe: Save, Creatures2.exe 0x00421160)
// (not linked into NornVerter.exe: Cross, Creatures2.exe 0x004211f0)
// (not linked into NornVerter.exe: CopyByte, Creatures2.exe 0x00421540)
// (not linked into NornVerter.exe: NewFileId, Creatures2.exe 0x00421660)
// (not linked into NornVerter.exe: FileIdInUse, Creatures2.exe 0x00421730)
// RE_HOOK(~CGenome, 0x00407d90)
// RE_HOOK(Serialize, 0x00407de0)
// (not linked into NornVerter.exe: WriteEndMarker, Creatures2.exe 0x004213d0)
// (not linked into NornVerter.exe: NextGene, Creatures2.exe 0x004213f0)
// (not linked into NornVerter.exe: GetGeneId, Creatures2.exe 0x00421430)
// (not linked into NornVerter.exe: FindGene, Creatures2.exe 0x00421450)
// (not linked into NornVerter.exe: CopyGene, Creatures2.exe 0x00421490)
// (not linked into NornVerter.exe: Rewind, Creatures2.exe 0x004217b0)
// (not linked into NornVerter.exe: SaveCursor, Creatures2.exe 0x004217d0)
// (not linked into NornVerter.exe: RestoreCursor, Creatures2.exe 0x004217e0)
// (not linked into NornVerter.exe: ReadRange, Creatures2.exe 0x004217f0)
// (not linked into NornVerter.exe: ReadDword, Creatures2.exe 0x00421820)
// (not linked into NornVerter.exe: SkipToGene, Creatures2.exe 0x00421830)
// (not linked into NornVerter.exe: CountGenes, Creatures2.exe 0x00421880)
// (not linked into NornVerter.exe: FindNextGene, Creatures2.exe 0x004218d0)
// (not linked into NornVerter.exe: CheckCondition, Creatures2.exe 0x004219b0)
// (not linked into NornVerter.exe: PrevByte, Creatures2.exe 0x00421a10)
// (not linked into NornVerter.exe: PrevByte2, Creatures2.exe 0x00421a20)
// RE_HOOK(operator>>, 0x00407d00)

static CRuntimeClass* __stdcall CGenome_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CGenome::classCGenome = {  // schema: the original's (VERSIONABLE_SCHEMA | 2); was 1 (linking)
    "CGenome", sizeof(CGenome), 0x80000002, &CGenome::CreateObject, &CGenome_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGenome(RUNTIME_CLASS(CGenome));

int g_mutationCount;                            // Creatures2.exe 0x00479c28
extern unsigned char* g_doc;                    // Creatures2.exe 0x00481e04 the SFCDoc (its CGameLog at +0x1f0)

// MFC factory used when a genome is read from an archive.
// 0x00407c70
CObject* __stdcall CGenome::CreateObject()
{
    return new CGenome;
}

// Returns the CGenome runtime class.
// 0x00407cd0
CRuntimeClass* CGenome::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGenome::classCGenome;
}

// Loads a CGenome pointer from an archive (MFC's standard extraction operator).
// 0x00407d00 (IMPLEMENT_SERIAL)
CArchive& __stdcall operator>>(CArchive& ar, CGenome*& pOb)
{
    pOb = (CGenome*)ar.ReadObject(RUNTIME_CLASS(CGenome));
    return ar;
}

// Clears every field (no buffer, gender 1, no last switch code). Does not free m_data.
// 0x00407d20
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
// 0x00407d50
CGenome::CGenome()
{
    Reset();
}

// Frees the gene buffer.
// 0x00407d90
CGenome::~CGenome()
{
    operator delete(m_data);
}

// Saves or loads the length, file id, gender, life stage and the gene bytes; loading allocates a new buffer and
// puts the read cursor at its start.
// 0x00407de0
void CGenome::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        int len = (m_data != NULL && m_length > 0) ? m_length : 0;
        ar << (DWORD)len;
        ar << (DWORD)m_fileId;
        ar << (DWORD)m_gender;
        ar << (BYTE)m_stage;
        for (int i = 0; i < len; i++) {
            ar << (BYTE)m_data[i];
        }
    } else {
        ar >> (DWORD&)m_length;
        ar >> (DWORD&)m_fileId;
        ar >> (DWORD&)m_gender;
        ar >> (BYTE&)m_stage;
        operator delete(m_data);
        m_data = NULL;
        m_cursor = NULL;
        if (m_length < 0)
            m_length = 0;
        if (m_length > 0) {
            m_data = (BYTE*)operator new(m_length);
            m_cursor = m_data;
            for (int i = 0; i < m_length; i++) {
                ar >> (BYTE&)m_data[i];
            }
        }
    }
}

