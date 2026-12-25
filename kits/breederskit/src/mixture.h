// BreedersKit.exe chemical mixture (shared kit code, ported from ObservationKit.exe): a named set of up to 16 chemicals
// with amounts, stored with MFC serialization (IMPLEMENT_SERIAL(CMixture, CObject, 1) written out). Nothing else in
// BreedersKit uses it: it is linked in with the shared code. Definitions are in src/mixture.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

class CMixture : public CObject {  // vtable 0x0040ffd8, CRuntimeClass 0x00414350, 0x34 bytes
public:
    CString m_name;          // +0x04
    CString m_description;   // +0x08
    int m_count;             // +0x0c entries used in the arrays below
    BYTE m_chemicals[16];    // +0x10
    BYTE m_amounts[16];      // +0x20
    COLORREF m_colour;       // +0x30 the syringe fluid colour (CSyringePage::LoadMixtures); not set by the constructor or Serialize

    CMixture() : m_count(0), m_colour(0) {}   // inlined into CreateObject
    virtual ~CMixture();         // 0x00406040
    virtual void Serialize(CArchive& ar);  // 0x004060d0 (vtable +0x08)
    void AddChemical(BYTE chemical, BYTE amount);  // ScienceKit.exe 0x00405f00 (ScienceKit.exe)

    static CObject* __stdcall CreateObject();         // 0x00405f90
    static CRuntimeClass* __stdcall _GetBaseClass();  // 0x00406090
    static const CRuntimeClass classCMixture;         // 0x00414350
    virtual CRuntimeClass* GetRuntimeClass() const;   // 0x004060a0 (vtable +0x00)
};
VALIDATE_SIZE(CMixture, 0x34);
VALIDATE_OFFSET(CMixture, m_count, 0x0c);
VALIDATE_OFFSET(CMixture, m_amounts, 0x20);
