// Creatures2.exe receptor (CReceptor).
//
// One receptor gene of an organ: it watches the level of one chemical and drives a locus from it, so chemistry can
// change behaviour (for example a hormone level setting an organ's clock rate or a brain locus). Receptors on the same
// locus are kept together in a group (COrgan::m_receptorGroups) and their results are averaged in
// COrgan::ProcessGenes (src/organ.cpp).
//
// A 16 byte saved object of eight single byte settings. Members are in src/receptor.cpp; the DECLARE_SERIAL members
// are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CReceptor : public CObject {  // vtable 0x00465a34, CRuntimeClass 0x00472d08
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00445190
    static const CRuntimeClass classCReceptor;        // 0x00472d08 (its _GetBaseClass, 0x00445210, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004451f0

    // The gene's settings, in gene order: 0 organ, 1 tissue, 2 locus (which locus it drives), 3 chemical,
    // 4 threshold, 5 nominal (resting output), 6 gain, 7 flags (1 inhibit, 2 digital). See kReceptor* in
    // src/organ.cpp.
    BYTE m_settings[8]; // +0x04 .. +0x0b, saved in this order
    BYTE* m_locusAddress;  // +0x0c  the locus it writes, set when the organ resolves its loci; zero when constructed, not saved

    CReceptor();                                      // 0x00445220
    virtual void Serialize(CArchive& ar);             // 0x00445260, vtable +0x08
};
VALIDATE_SIZE(CReceptor, 0x10);
VALIDATE_OFFSET(CReceptor, m_settings, 0x04);
VALIDATE_OFFSET(CReceptor, m_locusAddress, 0x0c);
