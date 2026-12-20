// Kit automation interface for Creatures2.exe. A "kit" is a separate applet program (Owner's Kit, Health Kit,
// Breeder's Kit, ...) that runs as an OLE automation server and is listed on the game's kits toolbar. The game talks to an
// open kit through this ClassWizard-style wrapper round the kit's IDispatch. Every KitSlot (src/main_frame.h) holds one.
// Members are in src/kit_dispatch.cpp; the callers are in src/kits.cpp.
#pragma once
#include "mfc_app.h"

// The game's side of the link to one kit: a COleDispatchDriver with one method.
class CKitDispatch : public COleDispatchDriver {  // no vtable, 8 bytes
public:
    // 0x00442a60 DISPID 1 (a method): the event and its data, both by reference; the kit's BOOL answer
    BOOL Event(VARIANT* event, VARIANT* data);
};
