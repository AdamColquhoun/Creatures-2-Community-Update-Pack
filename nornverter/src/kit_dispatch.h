// NornVerter.exe's copy of the Creatures2.exe kit automation interface: the ClassWizard wrapper over the IDispatch of a
// kit (an OLE automation applet on the game's kits toolbar), held by every KitSlot. Only the declaration is carried over
// here; the member is in Creatures2.exe's src/kit_dispatch.cpp.
#pragma once
#include "mfc_app.h"

class CKitDispatch : public COleDispatchDriver {  // no vtable, 8 bytes
public:
    // Sends a game event to the kit. Creatures2.exe 0x00442a60 DISPID 1 (a method): the event and its data, both by reference; the kit's BOOL answer
    BOOL Event(VARIANT* event, VARIANT* data);
};
