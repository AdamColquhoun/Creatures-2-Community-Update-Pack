// ToolState (Creatures2.exe declaration): two saved settings for one of the kits, a 12 byte saved object; the world
// document keeps an array of 20 of them. Members are in src/tool_state.cpp of Creatures 2; the DECLARE_SERIAL members
// are written out.
// NornVerter.exe links none of this code: the declaration is kept from the Creatures 2 source because the ported
// files include it (via src/sfc_doc.h), and the addresses are Creatures2.exe's.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// One kit's saved settings (see the file header).
class ToolState : public CObject {  // vtable Creatures2.exe 0x00466e20, CRuntimeClass Creatures2.exe 0x00474fd0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // Creatures2.exe 0x0045b5a0
    static const CRuntimeClass classToolState;        // Creatures2.exe 0x00474fd0 (its _GetBaseClass, Creatures2.exe 0x0045b620, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, Creatures2.exe 0x0045b600

    DWORD m_value04;    // +0x04  0 when constructed
    DWORD m_value08;    // +0x08  0 when constructed

    ToolState();                                      // Creatures2.exe 0x0045b630
    virtual void Serialize(CArchive& ar);             // Creatures2.exe 0x0045b650, vtable +0x08
};
VALIDATE_SIZE(ToolState, 0x0c);
VALIDATE_OFFSET(ToolState, m_value04, 0x04);
VALIDATE_OFFSET(ToolState, m_value08, 0x08);
