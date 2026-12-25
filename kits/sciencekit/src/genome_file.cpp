// ScienceKit.exe genome file: reading a creature's .gen file and stepping through its genes. Declarations:
// src/genome_file.h.
// Compiler-generated, not reconstructed as source: 0x004065e0 (GeneNote's implicit destructor, the vector destructor
// callback of Clear's delete[]).
#include <windows.h>
#include "genome_file.h"

// RE_CLASS(GenomeFile)
// RE_HOOK(GenomeFile, 0x00406550)
// RE_HOOK(~GenomeFile, 0x00406570)
// RE_HOOK(Clear, 0x00406580)
// RE_HOOK(Load, 0x00406630)
// RE_HOOK(ReadFile, 0x00406850)
// RE_HOOK(Rewind, 0x00406950)
// RE_HOOK(AtGene, 0x00406960)
// RE_HOOK(NextGene, 0x00406990)
// RE_HOOK(GetGene, 0x004069e0)

static const DWORD kGenomeMagic = 0x32616e64;  // "dna2", the genome file header
static const DWORD kGeneMarker = 0x656e6567;   // "gene", the start of every gene
static const int kNoGene = -1;                 // m_position past the last gene
// NextGene skips this much of the current gene before it looks for the next marker, and AtGene wants this much data
// at the position: the marker and the first six header bytes
static const UINT kMinGeneLength = 10;
enum Genus { GENUS_NORN = 0, GENUS_GRENDEL = 1 };
static const int kGeneGenus = 7;  // the creature's first gene is its genus gene: the genus is its first data byte

// An empty genome.
// 0x00406550
GenomeFile::GenomeFile()
{
    m_data = NULL;
    m_length = 0;
    m_position = 0;
    m_notes = NULL;
    m_noteCount = 0;
}

// Frees the genome.
// 0x00406570
GenomeFile::~GenomeFile()
{
    Clear();
}

// Frees the gene data (and the never-used notes) and resets the position.
// 0x00406580
void GenomeFile::Clear()
{
    if (m_data != NULL)
        delete[] m_data;
    m_data = NULL;
    m_length = 0;
    m_position = 0;
    delete[] m_notes;
    m_notes = NULL;
    m_noteCount = 0;
}

// Reads <directory>\<moniker>.gen; throws a CFileException when it cannot.
// 0x00406630
void GenomeFile::Load(LPCSTR moniker, LPCSTR directory)
{
    if (moniker == NULL || directory == NULL)
        return;
    CString folder;
    CString path;
    folder = directory;
    if (folder.Right(1) != "\\" && folder.Right(1) != "/")
        folder += "\\";
    path = folder + moniker;
    path += ".gen";
    ReadFile(path);

    Rewind();
    if (AtGene())
    {
        // ORIGINAL QUIRK: the path of the genus' gene notes is built and then dropped; no notes are ever read
        switch (GetGene()[kGeneGenus])
        {
        case GENUS_NORN:
            path = folder + "norn.gno";
            break;
        case GENUS_GRENDEL:
            path = folder + "grendel.gno";
            break;
        }
    }
}

// Reads a whole genome file into m_data after checking its "dna2" header; throws a CFileException on failure.
// 0x00406850
void GenomeFile::ReadFile(LPCSTR path)
{
    BOOL loaded = FALSE;
    CFile file(path, CFile::modeRead);
    CFileStatus status;
    BOOL hasStatus = file.GetStatus(status);
    if (m_data != NULL)
    {
        delete[] m_data;
        m_data = NULL;
        m_length = 0;
    }

    DWORD magic;
    if (hasStatus && status.m_size >= (LONG)sizeof magic && file.Read(&magic, sizeof magic) == sizeof magic && magic == kGenomeMagic)
    {
        m_length = (UINT)(status.m_size - (LONG)sizeof magic);
        m_data = new BYTE[m_length];
        if (file.Read(m_data, m_length) == m_length)
        {
            m_position = 0;
            loaded = TRUE;
        }
    }
    file.Close();
    // FIXED (was ORIGINAL QUIRK): clear partial buffer, m_length, and m_position when loading fails on a short/bad file
    if (!loaded)
    {
        Clear();
        AfxThrowFileException(CFileException::generic, -1, path);
    }
}

// Back to the first gene.
// 0x00406950
void GenomeFile::Rewind()
{
    m_position = 0;
}

// TRUE when the position holds a "gene" marker with room for a gene header after it.
// 0x00406960
BOOL GenomeFile::AtGene() const
{
    if (m_data == NULL || m_position < 0)
        return FALSE;
    if ((UINT)m_position > m_length || m_length - (UINT)m_position < kMinGeneLength)
        return FALSE;
    return *(DWORD*)(m_data + m_position) == kGeneMarker;
}

// Moves to the next "gene" marker, or past the end (kNoGene) when there is none.
// 0x00406990
void GenomeFile::NextGene()
{
    if (AtGene())
    {
        for (m_position += kMinGeneLength; (UINT)m_position < m_length && m_length - (UINT)m_position > sizeof(DWORD); m_position++)
        {
            if (*(DWORD*)(m_data + m_position) == kGeneMarker)
                return;
        }
    }
    m_position = kNoGene;
}

// The current gene, just after its "gene" marker.
// 0x004069e0
BYTE* GenomeFile::GetGene() const
{
    return m_data + m_position + sizeof(DWORD);
}
