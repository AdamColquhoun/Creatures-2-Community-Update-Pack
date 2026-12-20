// NornVerter.exe's copy of the Creatures2.exe "chemically active" interface: anything with loci (the bytes that the
// biochemistry's receptors read and its emitters write), such as organs and the body. COrgan and CBody have it as their
// second base. Its only virtual returns the address of one locus byte. Related: src/organ.h, src/receptor.h.
#pragma once
#include "mfc_app.h"

class ChemicallyActive {  // vtable 0x004165e0 (_purecall)
public:
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus) = 0;  // vtable +0x00; type 0 receptor, 1 emitter
};
