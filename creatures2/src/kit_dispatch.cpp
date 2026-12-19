// Kit automation interface for Creatures2.exe: the one call the game makes into an open kit applet.
// Class declaration: src/kit_dispatch.h. Callers: NotifyClients / NotifyKit in src/kits.cpp.
#include <windows.h>
#include "kit_dispatch.h"

// RE_CLASS(CKitDispatch)
// RE_HOOK(Event, 0x00442a60)

// Tells a kit that something happened in the game. Calls the kit's automation method with DISPID 1, passing
// the packed event (see PackKitEvent) and its data by reference, and returns the kit's BOOL answer. Errors in the kit
// come back as COleException / COleDispatchException, which the callers catch.
// 0x00442a60
BOOL CKitDispatch::Event(VARIANT* event, VARIANT* data)
{
    BOOL result;
    static const BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, event, data);
    return result;
}
