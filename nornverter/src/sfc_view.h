// MainView / SFCView (Creatures2.exe declaration): the CView of the world window (g_mainView, Creatures2.exe 0x00481e1c)
// with its camera, the pointer tooltip and the mouse / keyboard scrolling. Members are in src/sfc_view.cpp of
// Creatures 2. Other code reaches it as the MainView view in src/object.h.
// NornVerter.exe links none of the view's code, but it does have its own copy of the cursor sprite globals below
// (0x0041f5d8 .., 0x60a00 below Creatures2.exe's), with start-up 0x0040dc60 and shutdown 0x0040dcd0. They are
// defined in src/cursor_globals.cpp; the rest of this file is kept for reference.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "better_tool_tip.h"
#include "object.h"

// the render system's cursor sprite (RenderSystem.h, inlined into OnMouseMove)
extern BOOL g_cursorSaved;          // 0x0041f5d8 the screen under the cursor sprite is in g_cursorSave
extern int g_cursorHotX;            // 0x0041f5dc added to the pointer position
extern int g_cursorHotY;            // 0x0041f5e0
extern int g_cursorImage;           // 0x0041f5e4 the sprite shown (< 0: none)
extern int g_cursorDocFlag;         // 0x0041f5e8 the document's m_valuee4 the sprite was composed with (checkered)
extern int g_cursorOverlay;         // 0x0041f5ec the overlay frame (0x7fffffff none); bit 31 set: composed
extern int g_cursorOverlayX;        // 0x0041f5f0 its place in the sprite
extern int g_cursorOverlayY;        // 0x0041f5f4
extern HWND g_renderWindow;         // 0x0041f5f8
extern DdSurface* g_primary;        // 0x0041f5fc the screen
extern DdClipper* g_clipper;        // 0x0041f604
extern DdSurface* g_cursorSurface;  // 0x0041f608 the cursor sprite
extern DdSurface* g_cursorSave;     // 0x0041f60c the screen under the sprite
extern RECT g_cursorScreenRect;     // 0x0041f610 where the sprite is (client coordinates; screen while restoring)
extern RECT g_cursorSourceRect;     // 0x0041f620 the part of the sprite shown
extern volatile int g_tick;         // Creatures2.exe 0x00479bf0 the world tick counter
extern Object* g_lastUnderPointer;  // Creatures2.exe 0x004805d8 the object the tooltip was last shown for
extern int g_worldWidth;            // Creatures2.exe 0x004805a4
extern int g_worldHeight;           // Creatures2.exe 0x0048050c
extern int g_scrollHalfHeight;      // Creatures2.exe 0x00474240 half the vertical scroll range
extern int g_scrollHalfWidth;       // Creatures2.exe 0x00474244 half the horizontal scroll range
void __cdecl QueueKey(char key);    // Creatures2.exe 0x004207a0 into the macro keyboard buffer (src/file_path.cpp)
// Creatures2.exe 0x00420840 one typed key into the speech line (return: the pointer says it; backspace; allowed characters by class)
// (declared only)
void __cdecl ProcessKeyboardInput();
struct CursorSprite {  // the cursor sprite state at 0x0041f5d8 (g_cursorSaved, g_cursorHotX / Y, g_cursorImage)
    // Creatures2.exe 0x004486d0 (thiscall on &g_cursorSaved): the pointer's frame (and the overlay for what it points at: a creature's
    // part, or the hand / none) composed into g_cursorSurface when anything changed (or force), checkered while the
    // document's m_valuee4 is set, then the screen under the old place restored and the sprite drawn at the pointer
    void Draw(BOOL force);
    BOOL Clear();          // Creatures2.exe 0x00446cb0 the 64 x 64 sprite surface (this + 0x30, g_cursorSurface) cleared to 0; FALSE on failure
};

class SFCView : public CView {  // vtable Creatures2.exe 0x0046687c, CRuntimeClass Creatures2.exe 0x00466678, 0xfc bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // Creatures2.exe 0x00451530
    static const CRuntimeClass classSFCView;           // Creatures2.exe 0x00466678 (its _GetBaseClass, Creatures2.exe 0x00451590, returns RUNTIME_CLASS(CView))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, Creatures2.exe 0x004515a0

    BOOL m_cameraReady;          // +0x44 the camera has its drawing surfaces (SetWindows)
    POINT m_mouse;               // +0x48 the last pointer position (client)
    POINT m_velocity;            // +0x50 its last move, times the ticks it took
    POINT m_clickVelocity;       // +0x58 m_velocity when a button went down
    int m_moveTick;              // +0x60
    BOOL m_hasFocus;             // +0x64
    int m_redrawMode;            // +0x68 2: everything redrawn (Track Norn off), 1 the camera tracks
    int m_value6c;               // +0x6c
    BYTE m_unknown70[0x80 - 0x70];
    int m_scrollX;               // +0x80 the keyboard scrolling speed
    int m_scrollY;               // +0x84
    CBetterToolTipCtrl m_toolTip;  // +0x88 (its window +0xa8)
    BOOL m_soundsOn;             // +0xe4 the view lets the sounds play
    BOOL m_activeSounds;         // +0xe8
    ViewCamera* m_camera;        // +0xec
    DWORD m_buttons;             // +0xf0 1 left, 2 right, 4 left with shift (privileged)
    Object* m_underPointer;      // +0xf4 the object the pointer is over
    BOOL m_showTips;             // +0xf8 0x80ef

    SFCView();                                         // Creatures2.exe 0x004515d0
    virtual ~SFCView();                                // Creatures2.exe 0x004516d0 (scalar deleting destructor Creatures2.exe 0x004516b0)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, Creatures2.exe 0x004515c0
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);    // vtable +0x64, Creatures2.exe 0x004517b0
    virtual BOOL PreTranslateMessage(MSG* pMsg);       // vtable +0x98, Creatures2.exe 0x00452c50
    virtual void OnInitialUpdate();                    // vtable +0xe8, Creatures2.exe 0x004518f0
    virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);  // vtable +0xec, Creatures2.exe 0x00452cd0
    virtual void OnDraw(CDC* pDC);                     // vtable +0xf8, Creatures2.exe 0x004519a0

    void GetPointerPosition(int* x, int* y);           // Creatures2.exe 0x004519c0 m_mouse in world coordinates
    void OnSize(UINT nType, int cx, int cy);           // Creatures2.exe 0x004519f0
    void OnPaletteChanged(CWnd* pFocusWnd);            // Creatures2.exe 0x00451a20 (called by the frame)
    BOOL OnQueryNewPalette();                          // Creatures2.exe 0x00451a40 (called by the frame)
    void OnMouseMove(UINT nFlags, CPoint point);       // Creatures2.exe 0x00451a60
    void OnLButtonDown(UINT nFlags, CPoint point);     // Creatures2.exe 0x00451e90
    void OnRButtonDown(UINT nFlags, CPoint point);     // Creatures2.exe 0x00451ee0
    CPoint GetScrollVelocity();                        // Creatures2.exe 0x00451f10 the larger of m_velocity / m_clickVelocity, at most 50
    void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);  // Creatures2.exe 0x00451fa0
    void UpdateScrollRanges();                         // Creatures2.exe 0x00451fc0
    void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // Creatures2.exe 0x00452080
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // Creatures2.exe 0x004521e0
    void OnWrapWorld();                                // Creatures2.exe 0x00452320 0x8006 "Allow uninhibited movement around the world"
    void OnUpdateWrapWorld(CCmdUI* pCmdUI);            // Creatures2.exe 0x004523b0
    void EnableSounds();                               // Creatures2.exe 0x004523e0
    void DisableSounds();                              // Creatures2.exe 0x00452410
    void ResumeSounds();                               // Creatures2.exe 0x00452430
    void PauseSounds();                                // Creatures2.exe 0x00452470
    void OnSetFocus(CWnd* pOldWnd);                    // Creatures2.exe 0x004524b0
    void OnKillFocus(CWnd* pNewWnd);                   // Creatures2.exe 0x004524f0
    void SetRedrawMode(BOOL on);                       // Creatures2.exe 0x00452540
    void Tick();                                       // Creatures2.exe 0x00452570 the keyboard scrolling, then the camera follows
    void KeyboardScroll();                             // Creatures2.exe 0x004525c0 the arrow keys (shift: faster) scroll the view
    void Redraw();                                     // Creatures2.exe 0x004527d0
    void OnTrackNorn();                                // Creatures2.exe 0x00452800 0x800f "Follow selected creature with the camera"
    void OnUpdateTrackNorn(CCmdUI* pCmdUI);            // Creatures2.exe 0x00452820
    void OnSmoothScrolling();                          // Creatures2.exe 0x00452880 0x8062
    void OnUpdateSmoothScrolling(CCmdUI* pCmdUI);      // Creatures2.exe 0x004528f0
    void OnDestroy();                                  // Creatures2.exe 0x00452920 CView's
    BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);  // Creatures2.exe 0x00452930 no cursor over the client area
    BOOL GetToolTip(char* text);                       // Creatures2.exe 0x004529a0 the tip of m_underPointer
    void OnShowTips();                                 // Creatures2.exe 0x00452c80 0x80ef
    void OnUpdateShowTips(CCmdUI* pCmdUI);             // Creatures2.exe 0x00452ca0

    static const AFX_MSGMAP messageMap;                // Creatures2.exe 0x00466690
};
VALIDATE_SIZE(SFCView, 0xfc);
VALIDATE_OFFSET(SFCView, m_cameraReady, 0x44);
VALIDATE_OFFSET(SFCView, m_scrollX, 0x80);
VALIDATE_OFFSET(SFCView, m_toolTip, 0x88);
VALIDATE_OFFSET(SFCView, m_soundsOn, 0xe4);
VALIDATE_OFFSET(SFCView, m_camera, 0xec);
VALIDATE_OFFSET(SFCView, m_showTips, 0xf8);
