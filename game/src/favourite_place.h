// CFavouritePlace: one of the player's bookmarked camera positions ("favourite places").
//
// The player can store the current view under a name and later jump back to it from the toolbar's
// favourite places list. The world document keeps six of these and saves them with the world.
//
// Related files: favourite_place.cpp (the members), sfc_doc.h / sfc_doc.cpp (m_places, AddFavourite,
// OnStoreCamera, the combo box), persistent_object.h (the base class).
//
// Technical notes: Creatures2.exe class CFavouritePlace; a 12 byte saved object of a name and two 16 bit
// coordinates (the top-left corner of the view). Members are in src/favourite_place.cpp; the DECLARE_SERIAL
// members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "persistent_object.h"

// A named, saved camera position (see the file header).
class CFavouritePlace : public PersistentObject {  // vtable 0x00463f5c, CRuntimeClass 0x00471730
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();              // 0x0041eec0
    static const CRuntimeClass classCFavouritePlace;       // 0x00471730 (its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00, 0x0041ef20

    CString m_name;     // +0x04 empty when constructed
    WORD m_x;           // +0x08 0 when constructed; the view's left edge in world pixels
    WORD m_y;           // +0x0a 0 when constructed; the view's top edge

    CFavouritePlace();                                     // 0x0041ef50
    virtual ~CFavouritePlace();                            // 0x0041efe0 (scalar deleting destructor 0x0041efc0)
    virtual void Serialize(CArchive& ar);                  // 0x0041f030, vtable +0x08
};
VALIDATE_SIZE(CFavouritePlace, 0xc);
VALIDATE_OFFSET(CFavouritePlace, m_name, 0x04);
VALIDATE_OFFSET(CFavouritePlace, m_x, 0x08);
VALIDATE_OFFSET(CFavouritePlace, m_y, 0x0a);
