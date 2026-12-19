// NornVerter.exe's copy of the Creatures2.exe favourite place declaration (addresses are Creatures2.exe's): a named spot of the world a creature likes, a 12 byte saved object
// of a name and two 16 bit coordinates. Members are in src/favourite_place.cpp; the DECLARE_SERIAL members are
// written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

class CFavouritePlace : public PersistentObject {  // vtable Creatures2.exe 0x00463f5c, CRuntimeClass Creatures2.exe 0x00471730
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();              // Creatures2.exe 0x0041eec0
    static const CRuntimeClass classCFavouritePlace;       // Creatures2.exe 0x00471730 (its _GetBaseClass, Creatures2.exe 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00, Creatures2.exe 0x0041ef20

    CString m_name;     // +0x04 empty when constructed
    WORD m_x;           // +0x08 0 when constructed
    WORD m_y;           // +0x0a 0 when constructed

    CFavouritePlace();                                     // Creatures2.exe 0x0041ef50
    virtual ~CFavouritePlace();                            // Creatures2.exe 0x0041efe0 (scalar deleting destructor Creatures2.exe 0x0041efc0)
    virtual void Serialize(CArchive& ar);                  // Creatures2.exe 0x0041f030, vtable +0x08
};
VALIDATE_SIZE(CFavouritePlace, 0xc);
VALIDATE_OFFSET(CFavouritePlace, m_name, 0x04);
VALIDATE_OFFSET(CFavouritePlace, m_x, 0x08);
VALIDATE_OFFSET(CFavouritePlace, m_y, 0x0a);
