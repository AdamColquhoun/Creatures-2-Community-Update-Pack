// ObservationKit.exe chemical mixture: a named set of up to 16 chemicals with amounts, stored with
// MFC serialization (IMPLEMENT_SERIAL(CMixture, CObject, 1) written out). Definitions are in src/mixture.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "layout_check.h"

// A saved chemical mix: name, description and up to 16 chemical / amount pairs.
class CMixture : public CObject {  // vtable 0x0040be50, CRuntimeClass 0x0040f400, 0x34 bytes
public:
    CString m_name;          // +0x04
    CString m_description;   // +0x08
    int m_count;             // +0x0c entries used in the arrays below
    BYTE m_chemicals[16];    // +0x10
    BYTE m_amounts[16];      // +0x20
    DWORD m_value30;         // +0x30 not set by the constructor or Serialize

    CMixture() : m_count(0), m_value30(0) {}   // inlined into CreateObject
    virtual ~CMixture();         // 0x00405e90
    virtual void Serialize(CArchive& ar);  // 0x00405f20 (vtable +0x08)

    static CObject* __stdcall CreateObject();         // 0x00405de0
    static CRuntimeClass* __stdcall _GetBaseClass();  // 0x00405ee0
    static const CRuntimeClass classCMixture;         // 0x0040f400
    virtual CRuntimeClass* GetRuntimeClass() const;   // 0x00405ef0 (vtable +0x00)
};
VALIDATE_SIZE(CMixture, 0x34);
VALIDATE_OFFSET(CMixture, m_count, 0x0c);
VALIDATE_OFFSET(CMixture, m_amounts, 0x20);
