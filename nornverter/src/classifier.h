// NornVerter.exe's copy of the Creatures2.exe classifier: the family / genus / species / event number that names a kind of
// object, a 12 byte saved object. Match compares two classifiers where a zero field of the pattern matches
// anything. Members are in src/classifier.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CClassifier : public CObject {  // vtable 0x0041659c, CRuntimeClass 0x0041a390
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // Creatures2.exe 0x0040e450
    static const CRuntimeClass classCClassifier;      // 0x0041a390 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00404960

    WORD m_ids;          // +0x04 low byte = genus, high byte = family
    WORD m_unused6;      // +0x06 never written
    DWORD m_codes;       // +0x08 low word = event, high word = species

    CClassifier();                                                       // 0x00404990 all zero
    CClassifier(BYTE family, BYTE genus, int species, UINT event);       // 0x004049b0
    CClassifier(UINT packed);                                            // 0x004049f0 family << 24 | genus << 16 | species << 8 | event
    CClassifier(const CClassifier& other);                               // 0x00404a20
    virtual void Serialize(CArchive& ar);                                // 0x00404a40, vtable +0x08
    void SetEvent(UINT event);                                           // Creatures2.exe 0x0040e650
    BOOL IsEqual(const CClassifier& other) const;                        // Creatures2.exe 0x0040e670
    // Creatures2.exe 0x0040e6a0: a field takes part in the comparison when its flag is non-zero; a zero field of `pattern` matches anything
    BOOL Match(const CClassifier& pattern, BOOL family, BOOL genus, BOOL species, BOOL event) const;
    void Assign(const CClassifier& other);                               // 0x00404b00
    // in the macro module (src/macro.cpp): the wildcard script classifiers FireScript falls back to
    CClassifier GenusWildcard() const;   // Creatures2.exe 0x00422900 family, genus and event; species 0
    CClassifier FamilyWildcard() const;  // Creatures2.exe 0x00422930 family and event; genus and species 0
};
VALIDATE_SIZE(CClassifier, 0xc);
VALIDATE_OFFSET(CClassifier, m_ids, 0x04);
VALIDATE_OFFSET(CClassifier, m_codes, 0x08);
