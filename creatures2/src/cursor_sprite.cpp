// Creatures 2 mouse pointer sprite.
//
// The game does not use a Windows cursor. The pointer (the hand the player strokes and slaps creatures with) is a
// world object whose current picture is copied into a small 64 x 64 DirectDraw surface and drawn straight onto the
// primary (screen) surface. Before drawing, the part of the screen under it is saved, so that it can be put back
// when the pointer moves. When the pointer is over a creature, a small overlay icon is added to show which part of
// the creature it is over.
//
// This was an inline part of the original RenderSystem.h (CursorSprite; its state is the globals from 0x0047ffd8:
// g_cursorSaved .. g_cursorSourceRect, plus g_object480030). CursorSprite::Clear is in src/render_target.cpp.
// The starting values are the ones the original's start-up routine 0x00445970 (compiler-generated from that header)
// stores: no pointer frame or overlay (-1) and the whole sprite as the source rectangle; the rest 0.
// Related: src/pointer_tool.cpp (the pointer object), src/image.cpp (CImage), src/view_camera.cpp.
#include <windows.h>
#include "sfc_view.h"
#include "sfc_doc.h"
#include "pointer_tool.h"
#include "image.h"
#include "render_target.h"
#include <string.h>

// RE_CLASS(CursorSprite)
// RE_HOOK(Draw, 0x004486d0)

BOOL g_cursorSaved;           // 0x0047ffd8 the screen under the pointer has been saved (and must be restored)
int g_cursorHotX;             // 0x0047ffdc offset from the mouse position to the sprite's top-left corner
int g_cursorHotY;             // 0x0047ffe0
int g_cursorImage = -1;       // 0x0047ffe4 the pointer frame last composed; negative means no pointer is drawn
int g_cursorDocFlag;          // 0x0047ffe8 the document flag (m_valuee4) last composed: set draws a checkered pointer
int g_cursorOverlay = -1;     // 0x0047ffec overlay frame (0x7fffffff none); top bit set once composed into the sprite
int g_cursorOverlayX;         // 0x0047fff0
int g_cursorOverlayY;         // 0x0047fff4
HWND g_renderWindow;          // 0x0047fff8
DdSurface* g_primary;         // 0x0047fffc
DdClipper* g_clipper;         // 0x00480004
DdSurface* g_cursorSurface;   // 0x00480008
DdSurface* g_cursorSave;      // 0x0048000c
RECT g_cursorScreenRect;      // 0x00480010 where the sprite was drawn, in client coordinates of the render window
// 0x00480020 the part of the 64 x 64 sprite (and of the save surface) that was used
RECT g_cursorSourceRect = {0, 0, 64, 64};
extern DWORD g_imageStamp;    // 0x00482c8c (src/image.cpp)
extern int g_defaultEntityField10;  // 0x004805a4 the world width
CFile* __cdecl OpenGalleryFile(int tag);  // 0x004598f0 (src/gallery.cpp)
void __cdecl FreeImageMemory();           // 0x0045a950

// RenderSystem.h's DirectDraw check (inlined): a failed call records where it was, ThrowLastError, and Draw returns.
// The line numbers passed are the original RenderSystem.h line numbers, kept for the error report.
static const char kRenderSystemFile[] = "C:\\C2Dev\\Small Furries\\RenderSystem.h";
#define CURSOR_CHECK(call, line)                       \
    do {                                               \
        g_renderResult = (call);                       \
        if (!DD_ACCEPTABLE(g_renderResult)) {          \
            g_renderErrorLine = (line);                \
            strcpy(g_renderErrorFile, kRenderSystemFile); \
            ThrowLastError();                          \
            return;                                    \
        }                                              \
    } while (0)

// Chooses the overlay frame and its place in the sprite. When anything changes, the "composed" top bit is cleared so
// that Draw composes the sprite again.
static void SetOverlay(int frame, int x, int y)
{
    if (g_cursorOverlayX != x || g_cursorOverlayY != y || (g_cursorOverlay & 0x7fffffff) != frame) {
        g_cursorOverlayX = x;
        g_cursorOverlayY = y;
        g_cursorOverlay = frame;
    }
}

// CImage::Lock (inlined): the image is stamped as recently used and read from its gallery's file when not loaded.
// Same as LockImage in src/image.cpp, except that it returns nothing.
static void LockFrame(CImage* image)
{
    if (image->m_dim10 == 0 || image->m_dim12 == 0 || image->m_field14 == 0) return;
    image->m_field18 = ++g_imageStamp;
    if (image->m_flags & 3) return;
    CFile* file = OpenGalleryFile(image->m_gallery->m_tag);
    if (file == NULL) {
        ThrowLastError();
        return;
    }
    file->Seek(image->m_field14, CFile::begin);
    int count = image->m_dim10 * image->m_dim12;
    while ((UINT)(g_imagePixels + count) > 0x400000) FreeImageMemory();  // the 4M pixel image cache budget
    image->m_data = operator new(image->m_dim10 * image->m_dim12 * 2);
    while (image->m_data == NULL) {
        FreeImageMemory();
        image->m_data = operator new(image->m_dim10 * image->m_dim12 * 2);
    }
    g_imagePixels += count;
    g_imageCount++;
    if (ReadPixels(&image->m_data, file, image->m_dim10, image->m_dim12)) image->m_flags |= 1;
    else ThrowLastError();
}

// Draws the pointer at the mouse position. The sprite surface is composed again only when the pointer's picture,
// overlay or checkered state changed (or `force` is set); the screen under the old position is restored, the
// screen under the new position saved, and the sprite drawn there with black transparent.
// 0x004486d0
void CursorSprite::Draw(BOOL force)
{
    const int kCursorSize = 0x40;  // the cursor surface: 64 x 64 pixels
    if (g_pointer == NULL) return;
    PointerTool* pointer = (PointerTool*)g_pointer;
    // The overlay for what the pointer is over. g_object480030 appears to be the object under the pointer, and
    // Slot98 appears to return the part of it at the pointer's tip (0x7fffffff: no particular part).
    if (g_object480030 != NULL) {
        Entity* part = pointer->m_part;
        int where = g_object480030->Slot98(part->m_field10 + pointer->m_tipX, part->m_field14 + pointer->m_tipY);
        if ((g_object480030->m_classifier.m_ids >> 8) == 4) {  // a creature: its part
            // Parts 10, 11, 0 and 2 get pointer frames 0xd..0x10 drawn at (32, 32) in the sprite.
            if (where == 10) SetOverlay(0xd, 0x20, 0x20);
            else if (where == 11) SetOverlay(0xe, 0x20, 0x20);
            else if (where == 0) SetOverlay(0xf, 0x20, 0x20);
            else if (where == 2) SetOverlay(0x10, 0x20, 0x20);
            else if (where == 0x7fffffff) SetOverlay(0x11, 0, 0);
            else SetOverlay(0x7fffffff, 0, 0);
        } else if (where == 0x7fffffff) {
            SetOverlay(0x11, 0, 0);
        } else {
            SetOverlay(0x7fffffff, 0, 0);
        }
    }
    int mouseX, mouseY;
    g_mainView->GetPointerPosition(&mouseX, &mouseY);
    int hotX = g_pointer->Slota0() - mouseX;
    int hotY = g_pointer->Slota4() - mouseY;
    int image = g_pointer->Slotcc(0);
    int docFlag = ((SFCDoc*)g_doc)->m_valuee4;
    // `same`: nothing that affects the sprite's picture has changed since it was last composed.
    BOOL same = image == g_cursorImage && g_cursorOverlay < 0 && g_cursorDocFlag == docFlag;
    if (!force && hotX == g_cursorHotX && hotY == g_cursorHotY && same) return;
    if (force || !same) {
        // the sprite composed again
        g_cursorDocFlag = docFlag;
        g_cursorImage = image;
        g_cursorOverlay |= 0x80000000;
        DdSurfaceDesc desc;
        desc.dwSize = 0x6c;  // sizeof(DDSURFACEDESC)
        if (g_cursorSurface->Lock(NULL, &desc, 1, NULL) == 0) {  // DDLOCK_WAIT
            CImage* frame = &pointer->m_part->m_owner->Image(pointer->m_part->m_flag8);
            // LOGIC NOTE: Lock's result is not checked. It fails without throwing only for an image with no size or
            // file offset, in which case the copy below would read from a NULL buffer.
            frame->Lock();
            WORD* from = (WORD*)frame->m_data;
            WORD* to = (WORD*)desc.lpSurface;
            int width = g_pointer->Slota8();
            int rows = g_pointer->Slotac();
            int pitch = desc.lPitch >> 1;  // the surface's row length in pixels (lPitch is in bytes)
            int pad = kCursorSize - width;
            // LOGIC NOTE: this assumes the pointer frame is at most 64 x 64; nothing here checks it.
            for (; rows != 0; rows--) {
                for (int k = width; k != 0; k--) *to++ = *from++;
                for (int k = pad; k != 0; k--) *to++ = 0;
                to += pitch - kCursorSize;
            }
            int below = kCursorSize - g_pointer->Slotac();
            // ORIGINAL BUG: the rows below are cleared as rows of kCursorSize pixels, not of the surface's pitch
            // (harmless when the surface's pitch is exactly 64 pixels, which is the usual case for a 64-pixel surface;
            // with a wider pitch some of the lower rows are left uncleared).
            if (below != 0) memset(to, 0, below * kCursorSize * sizeof(WORD));
            int frameIndex = g_cursorOverlay & 0x7fffffff;
            if (frameIndex != 0x7fffffff) {
                CImage* overlay = &pointer->m_part->m_owner->Image(frameIndex);
                int w = kCursorSize - g_cursorOverlayX;
                if (w > overlay->m_dim10) w = overlay->m_dim10;
                int h = kCursorSize - g_cursorOverlayY;
                if (h > overlay->m_dim12) h = overlay->m_dim12;
                if (w > 0 && h > 0) {
                    LockFrame(overlay);
                    WORD* src = (WORD*)overlay->m_data;
                    // ORIGINAL BUG: the overlay's first row is found with 64 pixels per row instead of the surface's
                    // pitch, while the following rows use the pitch. With a pitch wider than 64 pixels the overlay is
                    // drawn too high. Harmless when the pitch is exactly 64 pixels.
                    WORD* dst = (WORD*)desc.lpSurface + (g_cursorOverlayY * kCursorSize + g_cursorOverlayX);
                    for (int y = h; y != 0; y--) {
                        for (int k = w; k != 0; k--) {
                            WORD pixel = *src++;
                            if (pixel != 0) *dst = pixel;  // black (0) is transparent
                            dst++;
                        }
                        src += overlay->m_dim10 - w;
                        dst += pitch - w;
                    }
                }
            }
            // Checkered: every other pixel made transparent, giving a "greyed" pointer. Set from the document's
            // m_valuee4 flag (its exact meaning is not known).
            if (g_cursorDocFlag != 0) {  // checkered
                WORD* row = (WORD*)desc.lpSurface;
                for (int y = kCursorSize - 1; y >= 0; y--) {
                    for (int x = kCursorSize - 1; x >= 0; x--) {
                        if ((x + y) & 1) *row = 0;
                        row++;
                    }
                    row += pitch - kCursorSize;
                }
            }
            g_cursorSurface->Unlock(NULL);
        }
    }
    // The place on the screen. The world wraps round horizontally, so the x distance from the view is brought into
    // the range -half..+half a world width.
    RECT* view = &g_mainView->m_camera->m_view;
    int x = mouseX - view->left;
    if (x > g_defaultEntityField10 / 2) x -= g_defaultEntityField10;
    else if (x < -(g_defaultEntityField10 / 2)) x += g_defaultEntityField10;
    int y = mouseY - view->top;
    g_cursorHotX = hotX;
    g_cursorHotY = hotY;
    if (g_cursorImage < 0) return;
    int left = hotX + x;
    int top = hotY + y;
    CURSOR_CHECK(g_clipper->SetHWnd(0, g_renderWindow), 0x1f3);
    // The primary surface covers the whole screen, so client coordinates are turned into screen ones by adding the
    // render window's client origin.
    POINT origin = {0, 0};
    ClientToScreen(g_renderWindow, &origin);
    RECT shown;
    GetClientRect(g_renderWindow, &shown);
    // LOGIC NOTE: the old place is stored in client coordinates and converted with the window's current origin, so
    // if the window moved since the last frame the saved pixels are put back at the new place.
    // Blt flags 0x1000200: DDBLT_WAIT | DDBLT_ASYNC.
    if (g_cursorSaved) {  // the screen under the old place back
        g_cursorScreenRect.left += origin.x;
        g_cursorScreenRect.top += origin.y;
        g_cursorScreenRect.right += origin.x;
        g_cursorScreenRect.bottom += origin.y;
        CURSOR_CHECK(g_primary->Blt(&g_cursorScreenRect, g_cursorSave, &g_cursorSourceRect, 0x1000200, NULL), 0x1fc);
    }
    if (left >= 0) {
        g_cursorScreenRect.left = left;
        shown.left = origin.x + left;
        g_cursorSourceRect.left = 0;
    } else {
        g_cursorScreenRect.left = 0;
        shown.left = origin.x;
        g_cursorSourceRect.left = -left;
    }
    if (top >= 0) {
        g_cursorScreenRect.top = top;
        shown.top = origin.y + top;
        g_cursorSourceRect.top = 0;
    } else {
        g_cursorScreenRect.top = 0;
        shown.top = origin.y;
        g_cursorSourceRect.top = -top;
    }
    // Clip the sprite to the client area. ORIGINAL QUIRK: one less than the client width / height is used, so the
    // pointer is never drawn in the last column or row of the window.
    int w = shown.right - left - 1;
    if (w > kCursorSize) w = kCursorSize;
    g_cursorSourceRect.right = w;
    g_cursorScreenRect.right = w + left;
    shown.right = origin.x + w + left;
    int h = shown.bottom - top - 1;
    if (h > kCursorSize) h = kCursorSize;
    g_cursorSourceRect.bottom = h;
    g_cursorScreenRect.bottom = h + top;
    shown.bottom = origin.y + h + top;
    // Save the screen under the new place, then draw the sprite with its source colour key (0x8000, DDBLT_KEYSRC).
    CURSOR_CHECK(g_cursorSave->Blt(&g_cursorSourceRect, g_primary, &shown, 0x1000200, NULL), 0x222);
    CURSOR_CHECK(g_primary->Blt(&shown, g_cursorSurface, &g_cursorSourceRect, 0x1008200, NULL), 0x223);
    g_cursorSaved = TRUE;
}
