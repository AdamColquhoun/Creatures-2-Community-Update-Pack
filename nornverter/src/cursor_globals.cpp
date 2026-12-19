// NornVerter.exe's copy of the Creatures 2 mouse pointer sprite state (the cursor block).
//
// NornVerter.exe never draws the pointer, but it links in its own copy of these globals, 0x60a00 below the
// Creatures2.exe block at 0x0047ffd8 (src/cursor_sprite.cpp of Creatures 2). Its start-up routine 0x0040dc60 resets
// them and its shutdown routine 0x0040dcd0 releases them, matching Creatures2.exe 0x00445970. The declarations
// and what each one means are in src/sfc_view.h.
//
// RECONSTRUCTION NOTE: the start-up and shutdown routines are compiler-generated (from RenderSystem.h's static
// state), so, as in Creatures 2, they are not written out; the definitions carry the values the start-up routine
// stores (no pointer frame or overlay, the whole 64 x 64 sprite as the source rectangle). Nothing else in
// NornVerter.exe reads these values.
#include <windows.h>
#include "sfc_view.h"

BOOL g_cursorSaved;           // 0x0041f5d8
int g_cursorHotX;             // 0x0041f5dc
int g_cursorHotY;             // 0x0041f5e0
int g_cursorImage = -1;       // 0x0041f5e4
int g_cursorDocFlag;          // 0x0041f5e8
int g_cursorOverlay = -1;     // 0x0041f5ec
int g_cursorOverlayX;         // 0x0041f5f0
int g_cursorOverlayY;         // 0x0041f5f4
HWND g_renderWindow;          // 0x0041f5f8
DdSurface* g_primary;         // 0x0041f5fc
DdClipper* g_clipper;         // 0x0041f604
DdSurface* g_cursorSurface;   // 0x0041f608
DdSurface* g_cursorSave;      // 0x0041f60c
RECT g_cursorScreenRect;      // 0x0041f610
RECT g_cursorSourceRect = {0, 0, 64, 64};  // 0x0041f620
