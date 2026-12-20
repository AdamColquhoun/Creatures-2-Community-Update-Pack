// Creatures2.exe genome (CGenome).
//
// A creature's DNA: the gene byte stream loaded from its <id>.gen file in the genetics directory. The class reads
// genes one at a time for the parts of the game that build a creature (brain, biochemistry, organs, appearance,
// stimuli), and it breeds new genomes by crossing two parents' genes with random mutation.
//
// A 40 byte saved object. The data is a buffer of genes; every gene starts with the marker "gene" (0x656e6567) and
// the stream ends with "gend" (0x646e6567). Each gene header after the marker is: type, subtype, id, generation,
// switch-on life stage, flags, mutability (see the kGene* constants in src/genome.cpp), then the gene's own data.
// Members are in src/genome.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#define GENE_START 0x656e6567   // "gene"
#define GENE_END 0x646e6567     // "gend"

// A creature's genes, with a read cursor for scanning them.
class CGenome : public CObject {  // vtable 0x00464120, CRuntimeClass 0x00471af0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00420b70
    static const CRuntimeClass classCGenome;          // 0x00471af0 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00420bd0

    BYTE* m_data;       // +0x04  the gene buffer
    BYTE* m_mark;       // +0x08  saved read position
    BYTE* m_cursor;     // +0x0c  read position
    int m_length;       // +0x10  bytes in m_data
    DWORD m_fileId;     // +0x14  four character id of the genome file
    int m_gender;       // +0x18  1 or 2, 1 when constructed
    BYTE m_stage;       // +0x1c  life stage used by the gene conditions
    int m_atEnd;        // +0x20  set when the scan reached "gend"
    BYTE m_lastCode;    // +0x24  0xff when constructed or rewound, else the last gene's switch code

    CGenome();                                        // 0x00420c50
    // 0x00420ce0 reads the genome file of fileId (<id>.gen in the genetics directory: "dna2" then the genes); a bad
    // header throws a CFileException (generic) for it
    CGenome(DWORD fileId, int gender, BYTE stage);
    // 0x00420ff0 a new genome file for a child of mumId and dadId (dadId 0: a copy of the mother's); its first gene
    // records both parents; returns the new file id
    static DWORD __cdecl Breed(DWORD mumId, DWORD dadId, UINT mumScale, UINT mumAge, UINT dadScale, UINT dadAge);
    void Save();                                      // 0x00421160 "dna2" and the data to <id>.gen
    // 0x004211f0 this = a crossover of mum and dad: runs of 10..100 genes from one parent, then (where the other has the
    // same gene) a switch; one switch in 81 also duplicates (flag 2: generation + 1) or skips (flag 4) a gene
    void Cross(CGenome* mum, CGenome* dad, UINT mumScale, UINT mumAge, UINT dadScale, UINT dadAge);
    void NewFileId();                                 // 0x00421660 a random unused id "AAA0" .. "ZZZ9"
    BOOL FileIdInUse();                               // 0x00421730 its .gen file exists or the game log knows it
    void Reset();                                     // 0x00420c20
    virtual ~CGenome();                               // 0x00420c90 (scalar deleting destructor 0x00420c70)
    virtual void Serialize(CArchive& ar);             // 0x00420e10, vtable +0x08
    void WriteEndMarker();                            // 0x004213d0
    BOOL NextGene();                                  // 0x004213f0
    UINT GetGeneId() const;                           // 0x00421430
    BOOL FindGene(UINT id);                           // 0x00421450
    void CopyGene(CGenome* src, UINT mutationScale, UINT mutationAge);       // 0x00421490
    void CopyByte(CGenome* src, BOOL mutable_, UINT ageA, UINT mutationScale, UINT mutationAge);  // 0x00421540
    void Rewind();                                    // 0x004217b0
    void SaveCursor();                                // 0x004217d0
    void RestoreCursor();                             // 0x004217e0
    UINT ReadRange(int min, int max);                 // 0x004217f0
    DWORD ReadDword();                                // 0x00421820
    BOOL SkipToGene();                                // 0x00421830
    int CountGenes(UINT a, UINT b, int count);        // 0x00421880
    BOOL FindNextGene(UINT a, UINT b, int count, int condition, UINT skip);  // 0x004218d0
    BOOL CheckCondition(BYTE value, int condition) const;  // 0x004219b0
    // 0x00421a10 the byte four back from the cursor: just after FindNextGene, the matched gene's generation byte
    BYTE PrevByte() const;
    // 0x00421a20 the same as PrevByte (a second, identical function in the original)
    BYTE PrevByte2() const;
};
CArchive& __stdcall operator>>(CArchive& ar, CGenome*& pOb);  // 0x00420c00 ReadObject(RUNTIME_CLASS(CGenome))
VALIDATE_SIZE(CGenome, 0x28);

extern int g_mutationCount;  // 0x00479c28 mutations made by CopyByte (also declared in sfc_doc.h)
VALIDATE_OFFSET(CGenome, m_data, 0x04);
VALIDATE_OFFSET(CGenome, m_cursor, 0x0c);
VALIDATE_OFFSET(CGenome, m_length, 0x10);
VALIDATE_OFFSET(CGenome, m_stage, 0x1c);
VALIDATE_OFFSET(CGenome, m_lastCode, 0x24);
