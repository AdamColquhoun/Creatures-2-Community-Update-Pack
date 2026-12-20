// NornVerter.exe's copy of the Creatures2.exe tooltip declaration: a CToolTipCtrl that has the main view redrawn when it
// is hidden (the tip would otherwise leave its image on the world view). Part of the game's UI library; only the
// declaration is carried over here (addresses are Creatures2.exe's; the members are in its src/better_tool_tip.cpp).
#pragma once
#include "mfc_app.h"
#include "object.h"

class CBetterToolTipCtrl : public CToolTipCtrl {  // vtable Creatures2.exe 0x004635c4 (GetRuntimeClass is CToolTipCtrl's: no DECLARE_DYNAMIC)
public:
    CBetterToolTipCtrl();                             // (class 155) Creatures2.exe 0x00405950
    virtual ~CBetterToolTipCtrl();                    // (class 155) vtable +0x04 (scalar deleting Creatures2.exe 0x00405970), body Creatures2.exe 0x00405990

    // DECLARE_MESSAGE_MAP (Creatures2.exe 0x00463588: WM_SHOWWINDOW; base Creatures2.exe 0x004059a0 = CToolTipCtrl's)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, (class 155) Creatures2.exe 0x004059b0
    void OnShowWindow(BOOL show, UINT status);        // (class 155) Creatures2.exe 0x004059c0 Default(); hidden: the main view repainted now
};
