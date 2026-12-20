// CEyeView: the "creature's view" window, a small 128 x 128 pixel popup that follows the selected
// creature around the world.
//
// The window has its own camera onto the world. Each tick it glides towards the selected creature
// (or the thing the creature is carrying), and jumps straight there when the creature is far away or
// newly selected. Its screen position is remembered in the registry between sessions.
//
// Related files: eye_view.cpp (the members), creature.h (EyeView, the same object as the creatures see
// it), sfc_doc.cpp (creates it and calls Track each tick), macro.h (g_macroTarget, the selected creature),
// registry.h (the saved position), world_geometry.h (the world's horizontal wrap).
//
// Technical notes: Creatures2.exe eye view; the small popup window that shows the world around the macros'
// target (the selected creature, or what it carries) through a camera of its own, following it smoothly.
// Members are in src/eye_view.cpp. creature.h's EyeView (g_eyeView 0x00481e20, SavePosition) is this class as
// the creature calls it.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "object.h"

// The creature's-view popup window (see the file header).
class CEyeView : public CWnd {  // vtable 0x00463e94, 0x50 bytes; no CRuntimeClass of its own
public:
    ViewCamera* m_camera;  // +0x40 the camera (owned; 0x6c bytes)
    BOOL m_tracking;       // +0x44 m_x / m_y follow the target (0: the next Track jumps to it)
    int m_x;               // +0x48 the world point at the centre of the view
    int m_y;               // +0x4c

    // Creates the window object and its camera, centred on the selected creature (the window opens in Open).
    // 0x0041e7b0 m_y / m_x / m_tracking 0; the camera at the target's Slota0 / Slota4, 0x80 x 0x80, flags 0, tag 'bubb'
    CEyeView();
    virtual ~CEyeView();   // vtable +0x04 (scalar deleting 0x0041e860), body 0x0041e880: the camera deleted, then ~CWnd
    // DECLARE_MESSAGE_MAP (0x00463e10: WM_PAINT, WM_SIZE, WM_PALETTECHANGED, WM_QUERYNEWPALETTE)
    static const AFX_MSGMAP messageMap;
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x0041e9f0
    // Creates and shows the popup at its saved position, kept on screen.
    // vtable +0xc0 0x0041ea60 (new virtual) the popup created (class style 3, arrow cursor, icon 0x80, owner the main frame),
    // 0x80 x 0x80 client at the registry's EyePosn kept in the work area, the title set; the camera's windows & created
    virtual BOOL Open(LPCSTR title);
    // The title names the selected creature; Retarget is called when the selection changes.
    void UpdateTitle();         // 0x0041e8f0 "View - " + the target's name (string 0xef26)
    void Retarget();            // 0x0041e9c0 UpdateTitle, m_tracking 0
    void SavePosition();        // 0x0041ec10 the window's top left as EyePosn (current user), then DestroyWindow
    // Called every tick: moves the window's camera towards the selected creature.
    // 0x0041ec90 nothing without a target; the point followed: what it carries (when found, the target awake and the point
    // not below the world), else the centre of its bound (x wrapped); m_x / m_y step 16 towards it while the jump is
    // within 3/4 of the main view's width (the shorter way round the world), else jump; the camera's view 0x80 x 0x80
    void Track();
    // Window messages: painting, resizing and the palette.
    void OnPaint();                                 // 0x0041ea00 (WM_PAINT) the camera draws into a CPaintDC
    void OnSize(UINT type, int cx, int cy);         // 0x0041ec50 (WM_SIZE) Default, then the camera resized
    // WM_PALETTECHANGED: empty, folded with the in-image CWnd::DoDataExchange copy 0x0041a030 (not hooked here)
    void OnPaletteChanged(CWnd* focus);
    BOOL OnQueryNewPalette();                       // 0x0041ec80 (WM_QUERYNEWPALETTE) TRUE
};
VALIDATE_SIZE(CEyeView, 0x50);
VALIDATE_OFFSET(CEyeView, m_camera, 0x40);
VALIDATE_OFFSET(CEyeView, m_tracking, 0x44);
VALIDATE_OFFSET(CEyeView, m_x, 0x48);
VALIDATE_OFFSET(CEyeView, m_y, 0x4c);
