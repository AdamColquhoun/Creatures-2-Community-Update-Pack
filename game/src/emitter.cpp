// Creatures2.exe emitter: one emitter gene of an organ, which watches a locus and releases a chemical while the locus
// is above a threshold. Struct declaration: src/organ.h; the emitter logic runs in COrgan::ProcessGenes
// (src/organ.cpp).
#include <windows.h>
#include "organ.h"

// RE_CLASS(Emitter)
// RE_HOOK(Emitter, 0x0041cc70)

// Clears an emitter slot. Called 128 times by COrgan's vector constructor for m_emitters; COrgan::ReadGenes fills in
// the slots that genes use. Note that organ, tissue and locus are left unset.
// 0x0041cc70
Emitter::Emitter()
{
    flags = 0;
    rate = 0;
    threshold = 0;
    chemical = 0;
    gain = 0;
    locusAddress = NULL;
}
