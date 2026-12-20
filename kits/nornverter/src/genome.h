// NornVerter.exe's copy of the Creatures2.exe genome: the gene byte stream of a creature, a 40 byte saved object. The data is a
// buffer of genes; every gene starts with the marker "gene" (0x656e6567) and the stream ends with "gend"
// (0x646e6567). Members are in src/genome.cpp; the DECLARE_SERIAL members are written out.
// The converter patches the template genome's bytes directly (src/norn_converter.cpp); most members here are
// Creatures2.exe's and not linked.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#define GENE_START 0x656e6567   // "gene"
#define GENE_END 0x646e6567     // "gend"

class CGenome : public CObject {  // vtable 0x00416634, CRuntimeClass 0x0041a7b8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00407c70
    static const CRuntimeClass classCGenome;          // 0x0041a7b8 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00407cd0

    BYTE* m_data;       // +0x04  the gene buffer
    BYTE* m_mark;       // +0x08  saved read position
    BYTE* m_cursor;     // +0x0c  read position
    int m_length;       // +0x10  bytes in m_data
    DWORD m_fileId;     // +0x14  four character id of the genome file
    int m_gender;       // +0x18  1 or 2, 1 when constructed
    BYTE m_stage;       // +0x1c  life stage used by the gene conditions
    int m_atEnd;        // +0x20  set when the scan reached "gend"
    BYTE m_lastCode;    // +0x24  0xff when constructed or rewound, else the last gene's switch code

    CGenome();                                        // 0x00407d50
    // Creatures2.exe 0x00420ce0 reads the genome file of fileId (<id>.gen in the genetics directory: "dna2" then the genes); a bad
    // header throws a CFileException (generic) for it
    CGenome(DWORD fileId, int gender, BYTE stage);
    // Creatures2.exe 0x00420ff0 a new genome file for a child of mumId and dadId (dadId 0: a copy of the mother's); its first gene
    // records both parents; returns the new file id
    static DWORD __cdecl Breed(DWORD mumId, DWORD dadId, UINT mumScale, UINT mumAge, UINT dadScale, UINT dadAge);
    void Save();                                      // Creatures2.exe 0x00421160 "dna2" and the data to <id>.gen
    // Creatures2.exe 0x004211f0 this = a crossover of mum and dad: runs of 10..100 genes from one parent, then (where the other has the
    // same gene) a switch; one switch in 81 also duplicates (flag 2: generation + 1) or skips (flag 4) a gene
    void Cross(CGenome* mum, CGenome* dad, UINT mumScale, UINT mumAge, UINT dadScale, UINT dadAge);
    void NewFileId();                                 // Creatures2.exe 0x00421660 a random unused id "AAA0" .. "ZZZ9"
    BOOL FileIdInUse();                               // Creatures2.exe 0x00421730 its .gen file exists or the game log knows it
    void Reset();                                     // 0x00407d20
    virtual ~CGenome();                               // 0x00407d90 (scalar deleting destructor Creatures2.exe 0x00420c70)
    virtual void Serialize(CArchive& ar);             // 0x00407de0, vtable +0x08
    void WriteEndMarker();                            // Creatures2.exe 0x004213d0
    BOOL NextGene();                                  // Creatures2.exe 0x004213f0
    UINT GetGeneId() const;                           // Creatures2.exe 0x00421430
    BOOL FindGene(UINT id);                           // Creatures2.exe 0x00421450
    void CopyGene(CGenome* src, UINT mutationScale, UINT mutationAge);       // Creatures2.exe 0x00421490
    void CopyByte(CGenome* src, BOOL mutable_, UINT ageA, UINT mutationScale, UINT mutationAge);  // Creatures2.exe 0x00421540
    void Rewind();                                    // Creatures2.exe 0x004217b0
    void SaveCursor();                                // Creatures2.exe 0x004217d0
    void RestoreCursor();                             // Creatures2.exe 0x004217e0
    UINT ReadRange(int min, int max);                 // Creatures2.exe 0x004217f0
    DWORD ReadDword();                                // Creatures2.exe 0x00421820
    BOOL SkipToGene();                                // Creatures2.exe 0x00421830
    int CountGenes(UINT a, UINT b, int count);        // Creatures2.exe 0x00421880
    BOOL FindNextGene(UINT a, UINT b, int count, int condition, UINT skip);  // Creatures2.exe 0x004218d0
    BOOL CheckCondition(BYTE value, int condition) const;  // Creatures2.exe 0x004219b0
    BYTE PrevByte() const;                            // Creatures2.exe 0x00421a10
    BYTE PrevByte2() const;                           // Creatures2.exe 0x00421a20
};
CArchive& __stdcall operator>>(CArchive& ar, CGenome*& pOb);  // 0x00407d00 ReadObject(RUNTIME_CLASS(CGenome))
VALIDATE_SIZE(CGenome, 0x28);

extern int g_mutationCount;  // Creatures2.exe 0x00479c28 mutations made by CopyByte (also declared in sfc_doc.h)
VALIDATE_OFFSET(CGenome, m_data, 0x04);
VALIDATE_OFFSET(CGenome, m_cursor, 0x0c);
VALIDATE_OFFSET(CGenome, m_length, 0x10);
VALIDATE_OFFSET(CGenome, m_stage, 0x1c);
VALIDATE_OFFSET(CGenome, m_lastCode, 0x24);
