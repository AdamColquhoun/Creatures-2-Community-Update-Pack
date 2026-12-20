// NornVerter.exe's copy of COwner from Creatures 2: a small saved record of six strings that appears to describe
// the person a creature belongs to; only the second string is filled in by the program (the creation time). A 32 byte
// saved object. Members are in src/owner.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

// Six saved strings; [1] is the creation time.
class COwner : public PersistentObject {  // vtable 0x00416c68, CRuntimeClass 0x0041aba8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040d600
    static const CRuntimeClass classCOwner;           // 0x0041aba8 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040d660

    DWORD m_unused4;         // +0x04 never written
    CString m_strings[6];    // +0x08 .. +0x1c, all empty except m_strings[1] = the creation time when constructed

    COwner();                                         // 0x0040d690
    virtual ~COwner();                                // 0x0040d750 (scalar deleting destructor Creatures2.exe 0x00444750)
    virtual void Serialize(CArchive& ar);             // 0x0040d7d0, vtable +0x08
};
VALIDATE_SIZE(COwner, 0x20);
VALIDATE_OFFSET(COwner, m_strings, 0x08);
