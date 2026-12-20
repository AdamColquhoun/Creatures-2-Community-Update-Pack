// Creatures2.exe tooltip control (CBetterToolTipCtrl).
//
// A standard tooltip that has the main world view repainted at once when the tip disappears. The world view is drawn
// by the game itself (DirectDraw), so without this the tip's image would be left behind on it until the next redraw.
// Part of the UI library at the bottom of the image. Members are in src/better_tool_tip.cpp.
#pragma once
#include "mfc_app.h"
#include "object.h"

// A tooltip that cleans up after itself over the world view.
class CBetterToolTipCtrl : public CToolTipCtrl {  // vtable 0x004635c4 (GetRuntimeClass is CToolTipCtrl's: no DECLARE_DYNAMIC)
public:
    CBetterToolTipCtrl();                             // (class 155) 0x00405950
    virtual ~CBetterToolTipCtrl();                    // (class 155) vtable +0x04 (scalar deleting 0x00405970), body 0x00405990

    // DECLARE_MESSAGE_MAP (0x00463588: WM_SHOWWINDOW; base 0x004059a0 = CToolTipCtrl's)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, (class 155) 0x004059b0
    void OnShowWindow(BOOL show, UINT status);        // (class 155) 0x004059c0 Default(); hidden: the main view repainted now
};
