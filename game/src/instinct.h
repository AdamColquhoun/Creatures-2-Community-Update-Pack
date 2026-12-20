// Creatures2.exe: an instinct (CInstinct).
//
// An instinct is an inborn lesson. Its gene names up to three input cells (lobe and cell pairs), a decision and a
// weight. When the creature processes it, the brain gets a concept cell wired to those inputs and the decision cell
// gets a dendrite from that concept, so the creature starts life with a link between "this situation" and "this
// action". Creature (src/creature.cpp) builds one CInstinct per instinct gene when a genome is loaded, keeps them in a
// queue and processes them one at a time. It is saved with the creature as a 44-byte object. Code: src/instinct.cpp;
// the wiring itself is CBrain::WireConcept / WireDecision (src/brain.cpp).
//
// Technical notes: the DECLARE_SERIAL members are written out by hand.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CBrain;
class CBiochemistry;

// The genome reader the constructor draws its values from (a stand-in view of CGenome with just what is needed here):
// a byte cursor at +0x0c; ReadRange (0x004217f0) returns the next stream byte, folded into [min, max] with a modulo when it is
// outside that range.
class CGeneReader {
public:
    BYTE m_pad[0x0c];
    const BYTE* m_cursor;       // +0x0c
    UINT ReadRange(int min, int max);                 // 0x004217f0
};

// One instinct gene, waiting to be wired into the brain.
class CInstinct : public CObject {  // vtable 0x004638d0, CRuntimeClass 0x00470b28
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040e820
    static const CRuntimeClass classCInstinct;        // 0x00470b28 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040e840

    UINT m_lobes[3];    // +0x04, +0x08, +0x0c  lobe numbers, 0 .. 7
    UINT m_cells[3];    // +0x10, +0x14, +0x18  cell numbers, one per lobe, 0 .. (the lobe's cell count - 1)
    UINT m_level;       // +0x1c  0 .. 15: the decision (cell of lobe 6) the instinct links to
    UINT m_value1;      // +0x20  0 .. 255: 0x35 selects dendrite type 1 of the decision, anything else type 0 (it
                        //        appears to be the reinforcing chemical's number; unverified)
    UINT m_value2;      // +0x24  0 .. 255: the weight and strength given to every new dendrite
    UINT m_state;       // +0x28  0 when built from a genome (saved and loaded, not otherwise used here)

    CInstinct() {}                                    // inline: CreateObject only stores the vtable, no member is initialized
    CInstinct(CGeneReader* genes, const BYTE* brain);  // 0x0040f560, brain+0x1fcc+lobe*0x140 holds a lobe's cell count
    virtual void Serialize(CArchive& ar);             // 0x0040f620, vtable +0x08
    // 0x0040f840 the instinct wired into the brain (biochemistry and count unused): each of its lobes that is not a perception
    // lobe stands for the perception lobe of the same size fed from it (dendrite rules 0 / 1 with a maximum count; 0 when
    // none) and m_lobes keeps that; a lobe beyond the brain's lobes gives 0; the cells of the lobes set, offset by the
    // perception lobes before them, wire a concept cell (WireConcept, weight m_value2; 1 when there is none) whose decision cell
    // m_level gets a dendrite of type (m_value1 == 0x35) (WireDecision's result)
    UINT Process(CBrain* brain, CBiochemistry* biochemistry, int count);
};
VALIDATE_SIZE(CInstinct, 0x2c);
VALIDATE_OFFSET(CInstinct, m_lobes, 0x04);
VALIDATE_OFFSET(CInstinct, m_cells, 0x10);
CArchive& __stdcall operator>>(CArchive& ar, CInstinct*& pOb);  // 0x0040e870 ReadObject(RUNTIME_CLASS(CInstinct)) 
