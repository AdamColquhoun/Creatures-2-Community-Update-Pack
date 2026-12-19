// NeuroscienceKit.exe meter window (the same code as HealthKit.exe's; class name ours): DEAD CODE, a CWnd that painted a
// horizontal bar: the part of the client rectangle for m_value between m_min and m_max filled in one colour (enabled:
// RGB(64, 64, 255) on white; disabled: RGB(0, 0, 200) on RGB(220, 220, 220)), the rest in the other. Only its message
// map 0x0040d6a0 (WM_PAINT 0x00408950; base CWnd's through the folded 0x00408940) and the one handler it points to are in
// the program: nothing references the map, so the linker dropped the class's constructor, destructor, vtable and
// GetMessageMap as unreferenced COMDATs and kept the non-COMDAT map data with what it points to (the same happened in
// HealthKit.exe, map 0x00411a78: no code or data pointer to 0x00411a78 exists there either). The map follows CTipWnd's data and the handler CTipWnd's code: both classes were
// compiled in one object file.
// No DECLARE_DYNAMIC. The size is unknown (no constructor or `new` survives); the layout below is what the handler
// touches. Members are in src/meter_wnd.cpp.
#pragma once
#include "mfc_app.h"
#include "mfc_gdi.h"
#include "layout_check.h"

class CMeterWnd : public CWnd {
public:
    int m_max;            // +0x40 the value of a full bar
    int m_min;            // +0x44 the value of an empty bar
    int m_value;          // +0x48
    BOOL m_enabled;       // +0x4c selects the colours

    void OnPaint();                                   // WM_PAINT 0x00408950

    // Not in the program (discarded with the unreferenced vtable, as in HealthKit.exe): the DECLARE_MESSAGE_MAP members
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040d6a8
    static const AFX_MSGMAP messageMap;               // 0x0040d6a0
};
VALIDATE_OFFSET(CMeterWnd, m_max, 0x40);
VALIDATE_OFFSET(CMeterWnd, m_min, 0x44);
VALIDATE_OFFSET(CMeterWnd, m_value, 0x48);
VALIDATE_OFFSET(CMeterWnd, m_enabled, 0x4c);
