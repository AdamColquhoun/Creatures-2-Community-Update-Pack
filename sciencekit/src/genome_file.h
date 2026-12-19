// ScienceKit.exe genome file: CGeneticsPage's m_genome (+0x2cc), the selected creature's genes read straight from its
// <moniker>.gen file. Load reads the file ("dna2", then the genes) from the genetics directory into memory, and
// Rewind / AtGene / NextGene / GetGene walk its genes by their "gene" markers (the layout of Creatures2.exe's CGenome
// data, ../creatures2/src/genome.h). The class was also meant to hold the gene notes of norn.gno / grendel.gno: Load
// still builds that path and Clear frees a notes array, but nothing in ScienceKit.exe reads or allocates the notes.
// Code range 0x004063a0..0x004069e0 is shared with HeartTrace (src/heart_trace.h), which comes first.
// No vtable, no CRuntimeClass; 0x14 bytes. Definitions are in src/genome_file.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// One gene note (0x14 bytes): only its destructor survives (0x004065e0, the implicit one, the vector destructor callback
// of Clear's delete[]); the first 12 bytes are never touched in ScienceKit.exe.
struct GeneNote {
    DWORD m_unused[3];  // +0x00
    CString m_title;    // +0x0c
    CString m_text;     // +0x10
};
VALIDATE_SIZE(GeneNote, 0x14);
VALIDATE_OFFSET(GeneNote, m_title, 0x0c);
VALIDATE_OFFSET(GeneNote, m_text, 0x10);

class GenomeFile {
public:
    GeneNote* m_notes;   // +0x00 never allocated in ScienceKit.exe; Clear deletes it
    int m_noteCount;     // +0x04 cleared with m_notes
    BYTE* m_data;        // +0x08 the genome file after its "dna2" header
    UINT m_length;       // +0x0c bytes in m_data
    int m_position;      // +0x10 offset of the current gene's "gene" marker in m_data, kNoGene past the last gene

    GenomeFile();                                 // 0x00406550
    ~GenomeFile();                                // 0x00406570 (a jump to Clear)
    void Clear();                                 // 0x00406580
    void Load(LPCSTR moniker, LPCSTR directory);  // 0x00406630 <directory>\<moniker>.gen
    void ReadFile(LPCSTR path);                   // 0x00406850 throws a CFileException when it is no genome file
    void Rewind();                                // 0x00406950
    BOOL AtGene() const;                          // 0x00406960
    void NextGene();                              // 0x00406990
    BYTE* GetGene() const;                        // 0x004069e0 the current gene after its marker (the gene header)
};
VALIDATE_SIZE(GenomeFile, 0x14);
VALIDATE_OFFSET(GenomeFile, m_notes, 0x00);
VALIDATE_OFFSET(GenomeFile, m_noteCount, 0x04);
VALIDATE_OFFSET(GenomeFile, m_data, 0x08);
VALIDATE_OFFSET(GenomeFile, m_length, 0x0c);
VALIDATE_OFFSET(GenomeFile, m_position, 0x10);
