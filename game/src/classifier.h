// Creatures2.exe: a classifier (CClassifier).
//
// Every object in the world has a classifier: family, genus and species numbers that say what kind of thing it is
// (a creature, a toy, a lift...). Adding an event number names one of that kind of object's scripts, for example
// "what happens when a creature pushes it". Scripts are looked up by classifier, and Match lets a zero field act as
// a wildcard. It is saved with the world as a 12-byte object. Code: src/classifier.cpp; the wildcard helpers are in
// src/macro.cpp.
//
// Technical notes: the DECLARE_SERIAL members are written out by hand.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Family / genus / species / event, packed into two fields.
class CClassifier : public CObject {  // vtable 0x004638ac, CRuntimeClass 0x00470ae0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040e450
    static const CRuntimeClass classCClassifier;      // 0x00470ae0 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040e4b0

    WORD m_ids;          // +0x04 low byte = genus, high byte = family
    WORD m_unused6;      // +0x06 never written (padding; not saved or compared)
    DWORD m_codes;       // +0x08 low word = event, high word = species

    CClassifier();                                                       // 0x0040e4e0 all zero
    CClassifier(BYTE family, BYTE genus, int species, UINT event);       // 0x0040e500
    CClassifier(UINT packed);                                            // 0x0040e540 family << 24 | genus << 16 | species << 8 | event
    CClassifier(const CClassifier& other);                               // 0x0040e570
    virtual void Serialize(CArchive& ar);                                // 0x0040e590, vtable +0x08
    void SetEvent(UINT event);                                           // 0x0040e650
    BOOL IsEqual(const CClassifier& other) const;                        // 0x0040e670
    // 0x0040e6a0: a field takes part in the comparison when its flag is non-zero; a zero field of `pattern` matches anything
    BOOL Match(const CClassifier& pattern, BOOL family, BOOL genus, BOOL species, BOOL event) const;
    void Assign(const CClassifier& other);                               // 0x0040e750
    // in the macro module (src/macro.cpp): the wildcard script classifiers FireScript falls back to
    CClassifier GenusWildcard() const;   // 0x00422900 family, genus and event; species 0
    CClassifier FamilyWildcard() const;  // 0x00422930 family and event; genus and species 0
};
VALIDATE_SIZE(CClassifier, 0xc);
VALIDATE_OFFSET(CClassifier, m_ids, 0x04);
VALIDATE_OFFSET(CClassifier, m_codes, 0x08);
