// ToolState: two saved settings for one of the kits (the separate applet programs such as the Health Kit).
//
// The world document keeps one ToolState for each of 20 kits and saves them with the world. CAOS scripts
// read and change the two values (the "game" variables), and the main window checks m_value04 to decide
// whether a kit may be opened, so a world can lock kits until the player has earned them.
//
// Related files: tool_state.cpp (the members), sfc_doc.h (m_tools), macro.cpp (the "game" variables),
// main_frame.cpp (CMainFrame::CanOpenKit).
//
// Technical notes: Creatures2.exe class ToolState; a 12 byte saved object of two values; the document keeps
// an array of 20 of them. Members are in src/tool_state.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// One kit's saved settings (see the file header).
class ToolState : public CObject {  // vtable 0x00466e20, CRuntimeClass 0x00474fd0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0045b5a0
    static const CRuntimeClass classToolState;        // 0x00474fd0 (its _GetBaseClass, 0x0045b620, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0045b600

    DWORD m_value04;    // +0x04  0 when constructed; non-zero lets the kit open (when the kit requires it)
    DWORD m_value08;    // +0x08  0 when constructed; meaning unknown, kept for scripts

    ToolState();                                      // 0x0045b630
    virtual void Serialize(CArchive& ar);             // 0x0045b650, vtable +0x08
};
VALIDATE_SIZE(ToolState, 0x0c);
VALIDATE_OFFSET(ToolState, m_value04, 0x04);
VALIDATE_OFFSET(ToolState, m_value08, 0x08);
