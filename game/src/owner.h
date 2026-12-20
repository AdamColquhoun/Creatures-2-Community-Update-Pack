// Creatures2.exe owner: a small saved record of six strings that appears to describe the person a creature belongs to.
//
// It is a 32 byte saved object (MFC Serialize). Only the second string is ever filled in by the game itself: the
// constructor stamps it with the time the record was made. What the other five strings hold is not known from this
// executable (nothing in it writes them); they are simply saved and loaded.
//
// Members are in src/owner.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

// Six saved strings; [1] is the creation time.
class COwner : public PersistentObject {  // vtable 0x004655bc, CRuntimeClass 0x00472bd8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x00444620
    static const CRuntimeClass classCOwner;           // 0x00472bd8 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00444680

    DWORD m_unused4;         // +0x04 never written
    CString m_strings[6];    // +0x08 .. +0x1c, all empty except m_strings[1] = the creation time when constructed

    COwner();                                         // 0x004446b0
    virtual ~COwner();                                // 0x00444770 (scalar deleting destructor 0x00444750)
    virtual void Serialize(CArchive& ar);             // 0x004447f0, vtable +0x08
};
VALIDATE_SIZE(COwner, 0x20);
VALIDATE_OFFSET(COwner, m_strings, 0x08);
