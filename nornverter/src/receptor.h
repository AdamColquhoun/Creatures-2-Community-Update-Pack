// NornVerter.exe's copy of CReceptor from Creatures 2: one chemical receptor gene of an organ, a 16 byte saved object
// of eight single byte settings. It watches one chemical and drives a locus from it; the receptor logic itself is in
// COrgan (src/organ.cpp). Members are in src/receptor.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// One receptor gene's settings, as loaded from a genome or a saved file.
class CReceptor : public CObject {  // vtable 0x00416c7c, CRuntimeClass 0x0041ac00
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040d930
    static const CRuntimeClass classCReceptor;        // 0x0041ac00 (its _GetBaseClass, Creatures2.exe 0x00445210, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040d990

    // The gene's settings, in gene order: 0 organ, 1 tissue, 2 locus (which locus it drives), 3 chemical,
    // 4 threshold, 5 nominal (resting output), 6 gain, 7 flags (1 inhibit, 2 digital). See kReceptor* in
    // src/organ.cpp.
    BYTE m_settings[8]; // +0x04 .. +0x0b, saved in this order
    BYTE* m_locusAddress;  // +0x0c  the locus it writes, set when the organ resolves its loci; zero when constructed, not saved

    CReceptor();                                      // 0x0040d9c0
    virtual void Serialize(CArchive& ar);             // 0x0040da00, vtable +0x08
};
VALIDATE_SIZE(CReceptor, 0x10);
VALIDATE_OFFSET(CReceptor, m_settings, 0x04);
VALIDATE_OFFSET(CReceptor, m_locusAddress, 0x0c);
