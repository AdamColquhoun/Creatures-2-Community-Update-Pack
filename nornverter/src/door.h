// NornVerter.exe's copy of the Creatures2.exe door: a 12 byte saved object linking a room connection (a link number and a flags
// byte). Members are in src/door.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDoor : public CObject {  // vtable 0x00416d84, CRuntimeClass 0x0041ac28
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // Creatures2.exe 0x00449230
    static const CRuntimeClass classCDoor;            // 0x0041ac28 (its _GetBaseClass, Creatures2.exe 0x004492b0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040dda0

    int m_link;         // +0x04  -1 when constructed
    BYTE m_flags;       // +0x08  0xff when constructed

    CDoor();                                          // 0x0040de80
    virtual void Serialize(CArchive& ar);             // 0x0040ded0, vtable +0x08
};
VALIDATE_SIZE(CDoor, 0x0c);
VALIDATE_OFFSET(CDoor, m_link, 0x04);
VALIDATE_OFFSET(CDoor, m_flags, 0x08);
