// NornVerter.exe's copy of the Creatures2.exe instinct: one inborn piece of learning of a creature, a 44 byte saved
// object built from the gene stream when a genome is loaded (three lobe/cell pairs, a level and three more values).
// Members are in src/instinct.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CBrain;
class CBiochemistry;

// RECONSTRUCTION NOTE: a stand-in for the genome reader the constructor draws its values from (the real class is not
// modelled): a byte cursor at +0x0c; ReadRange (Creatures2.exe 0x004217f0) returns the next stream byte, folded into
// [min, max] with a modulo when it is outside that range.
class CGeneReader {
public:
    BYTE m_pad[0x0c];
    const BYTE* m_cursor;       // +0x0c
    UINT ReadRange(int min, int max);                 // Creatures2.exe 0x004217f0
};

class CInstinct : public CObject {  // vtable 0x004165b0, CRuntimeClass 0x0041a3b8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00404b50
    static const CRuntimeClass classCInstinct;        // 0x0041a3b8 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00404b70

    UINT m_lobes[3];    // +0x04, +0x08, +0x0c  lobe numbers, 0 .. 7
    UINT m_cells[3];    // +0x10, +0x14, +0x18  cell numbers, one per lobe, 0 .. (the lobe's cell count - 1)
    UINT m_level;       // +0x1c  0 .. 15
    UINT m_value1;      // +0x20  0 .. 255
    UINT m_value2;      // +0x24  0 .. 255
    UINT m_state;       // +0x28  0 when built from a genome

    CInstinct() {}                                    // inline: CreateObject only stores the vtable, no member is initialized
    CInstinct(CGeneReader* genes, const BYTE* brain);  // Creatures2.exe 0x0040f560, brain+0x1fcc+lobe*0x140 holds a lobe's cell count
    virtual void Serialize(CArchive& ar);             // 0x00405810, vtable +0x08
    // Creatures2.exe 0x0040f840 the instinct wired into the brain (biochemistry and count unused): each of its lobes that is not a perception
    // lobe stands for the perception lobe of the same size fed from it (dendrite rules 0 / 1 with a maximum count; 0 when
    // none) and m_lobes keeps that; a lobe beyond the brain's lobes gives 0; the cells of the lobes set, offset by the
    // perception lobes before them, wire a concept cell (WireConcept, weight m_value2; 1 when there is none) whose decision cell
    // m_level gets a dendrite of type (m_value1 == 0x35) (WireDecision's result)
    UINT Process(CBrain* brain, CBiochemistry* biochemistry, int count);
};
VALIDATE_SIZE(CInstinct, 0x2c);
VALIDATE_OFFSET(CInstinct, m_lobes, 0x04);
VALIDATE_OFFSET(CInstinct, m_cells, 0x10);
CArchive& __stdcall operator>>(CArchive& ar, CInstinct*& pOb);  // 0x00404ba0 ReadObject(RUNTIME_CLASS(CInstinct)) 
