// Creatures2.exe ChemicallyActive interface.
//
// Anything that has "loci" implements this: small numbered byte slots that the biochemistry can read (through an
// emitter, which turns a locus value into a chemical) or write (through a receptor, which turns a chemical level into
// a locus value). COrgan (src/organ.h) and CBody (src/organ_body.h) have it as their second base class; the brain and
// the creature itself expose their loci the same way. Its only virtual returns the address of one locus byte.
#pragma once
#include "mfc_app.h"

// The pure interface; the vtable at 0x004639ec holds only _purecall.
class ChemicallyActive {  // vtable 0x004639ec (_purecall)
public:
    // Returns the byte a receptor (type 0) writes or an emitter (type 1) reads, for the given tissue and locus number.
    virtual BYTE* GetLocusAddress(int type, BYTE tissue, BYTE locus) = 0;  // vtable +0x00; type 0 receptor, 1 emitter
};
