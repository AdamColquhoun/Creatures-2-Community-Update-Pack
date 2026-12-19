// HealthKit.exe brain picture window: DEAD CODE, a CWnd that showed Brain.bmp with the lobe
// images (Lobes.s16) loaded from a directory it was given, sized to the picture with a static edge. Only its message map
// 0x00410b18 (WM_CREATE 0x004049d0, WM_PAINT 0x00404ad0; base CWnd's through the folded 0x0040d830) and the two handlers
// it points to are in HealthKit.exe: nothing references the map (no `mov eax, 0x00410b18`, no data pointer), so the
// linker dropped the class's constructor, destructor, vtable and GetMessageMap as unreferenced COMDATs and kept the
// non-COMDAT map data with what it points to. CBrainMonitorPage (src/brain_monitor_page.h) replaced it: the same
// "Brain.bmp" string serves both (one string per object file, so both were compiled in brain_monitor_page.obj).
// No DECLARE_DYNAMIC. The size is unknown (no constructor or `new` survives); the layout below is what the two handlers
// touch. Members are in src/brain_wnd.cpp.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "sprite_file.h"
#include "layout_check.h"

class CBrainWnd : public CWnd {
public:
    Dib m_brain;              // +0x40 Brain.bmp
    SpriteFile m_lobeImages;  // +0x60 Lobes.s16
    CString m_directory;      // +0x74 where both files are (with its trailing backslash)

    int OnCreate(LPCREATESTRUCT lpCreateStruct);  // WM_CREATE 0x004049d0
    void OnPaint();                               // WM_PAINT 0x00404ad0

    // Not in HealthKit.exe (discarded with the unreferenced vtable): the DECLARE_MESSAGE_MAP members
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00410b20
    static const AFX_MSGMAP messageMap;               // 0x00410b18
};
VALIDATE_OFFSET(CBrainWnd, m_brain, 0x40);
VALIDATE_OFFSET(CBrainWnd, m_lobeImages, 0x60);
VALIDATE_OFFSET(CBrainWnd, m_directory, 0x74);
