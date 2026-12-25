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
static const int RENDER_ERROR_FILE_SIZE = 0x104;
static UINT GetCursorImageCachePixels()
{
    static UINT s_budget = 0;
    if (s_budget == 0) {
        MEMORYSTATUS ms;
        ms.dwLength = sizeof(ms);
        GlobalMemoryStatus(&ms);
        if (ms.dwTotalPhys >= 200u * 1024u * 1024u) {
            s_budget = 16000000;
        } else if (ms.dwTotalPhys >= 96u * 1024u * 1024u) {
            s_budget = 8000000;
        } else {
            s_budget = 4000000;
        }
    }
    return s_budget;
}
#define CURSOR_CHECK(call, line)                                              \
    do {                                                                      \
        g_renderResult = (call);                                              \
        if (!DD_ACCEPTABLE(g_renderResult)) {                                 \
            g_renderErrorLine = (line);                                       \
            lstrcpynA(g_renderErrorFile, kRenderSystemFile, RENDER_ERROR_FILE_SIZE); \
            ThrowLastError();                                                 \
            return;                                                           \
        }                                                                     \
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
    if (image == NULL || image->m_dim10 == 0 || image->m_dim12 == 0 || image->m_field14 == 0) return;
    image->m_field18 = ++g_imageStamp;
    if (image->m_flags & 3) return;
    if (image->m_gallery == NULL) {
        ThrowLastError();
        return;
    }
    unsigned __int64 bytes64 = (unsigned __int64)image->m_dim10 * (unsigned __int64)image->m_dim12 * 2ULL;
    if (bytes64 == 0 || bytes64 > 0x7fffffffULL) {
        ThrowLastError();
        return;
    }
    CFile* file = OpenGalleryFile(image->m_gallery->m_tag);
    if (file == NULL) {
        ThrowLastError();
        return;
    }
    file->Seek(image->m_field14, CFile::begin);
    int count = (int)((UINT)image->m_dim10 * (UINT)image->m_dim12);
    UINT cacheBudget = GetCursorImageCachePixels();
    while ((unsigned __int64)(g_imagePixels > 0 ? g_imagePixels : 0) + (unsigned __int64)(UINT)count > cacheBudget &&
           g_imageCount > 0) {
        int before = g_imagePixels;
        FreeImageMemory();
        if (g_imagePixels >= before) break;
    }
    image->m_data = operator new((UINT)bytes64);
    while (image->m_data == NULL) {
        int before = g_imagePixels;
        FreeImageMemory();
        if (g_imagePixels >= before) break;
        image->m_data = operator new((UINT)bytes64);
    }
    if (image->m_data == NULL) {
        ThrowLastError();
        return;
    }
    g_imagePixels += count;
    g_imageCount++;
    if (ReadPixels(&image->m_data, file, image->m_dim10, image->m_dim12)) {
        image->m_flags |= 1;
    } else {
        operator delete(image->m_data);
        image->m_data = NULL;
        g_imagePixels -= count;
        g_imageCount--;
        ThrowLastError();
    }
}

// Draws the pointer at the mouse position. The sprite surface is composed again only when the pointer's picture,
// overlay or checkered state changed (or `force` is set); the screen under the old position is restored, the
// screen under the new position saved, and the sprite drawn there with black transparent.
// 0x004486d0
void CursorSprite::Draw(BOOL force)
{
    const int kCursorSize = 0x40;  // the cursor surface: 64 x 64 pixels
    if (g_pointer == NULL || g_mainView == NULL || g_mainView->m_camera == NULL || g_doc == NULL) return;
    PointerTool* pointer = (PointerTool*)g_pointer;
    // The overlay for what the pointer is over. g_object480030 appears to be the object under the pointer, and
    // Slot98 appears to return the part of it at the pointer's tip (0x7fffffff: no particular part).
    if (g_object480030 != NULL && pointer->m_part != NULL) {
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
    if ((force || !same) && g_cursorSurface != NULL && pointer->m_part != NULL && pointer->m_part->m_owner != NULL) {
        // the sprite composed again
        g_cursorDocFlag = docFlag;
        g_cursorImage = image;
        g_cursorOverlay |= 0x80000000;
        DdSurfaceDesc desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = 0x6c;  // sizeof(DDSURFACEDESC)
        if (g_cursorSurface->Lock(NULL, &desc, 1, NULL) == 0) {  // DDLOCK_WAIT
            if (desc.lpSurface != NULL) {
                CImage* frame = &pointer->m_part->m_owner->Image(pointer->m_part->m_flag8);
                frame->Lock();
                WORD* from = (WORD*)frame->m_data;
                WORD* to = (WORD*)desc.lpSurface;
                int srcWidth = g_pointer->Slota8();
                int width = srcWidth > kCursorSize ? kCursorSize : srcWidth;
                if (width < 0) width = 0;
                int rows = g_pointer->Slotac();
                if (rows > kCursorSize) rows = kCursorSize;
                if (rows < 0) rows = 0;
                int pitch = desc.lPitch >> 1;  // the surface's row length in pixels (lPitch is in bytes)
                int pad = kCursorSize - width;
                if (from != NULL && width > 0 && rows > 0) {
                    for (int r = rows; r != 0; r--) {
                        for (int k = width; k != 0; k--) *to++ = *from++;
                        from += srcWidth - width;
                        for (int k = pad; k != 0; k--) *to++ = 0;
                        to += pitch - kCursorSize;
                    }
                } else {
                    rows = 0;
                }
                int below = kCursorSize - rows;
                // FIXED (was ORIGINAL BUG): clear each remaining row using the surface's pitch rather than kCursorSize.
                for (int r = 0; r < below; r++) {
                    memset(to, 0, kCursorSize * sizeof(WORD));
                    to += pitch;
                }
                int frameIndex = g_cursorOverlay & 0x7fffffff;
                if (frameIndex != 0x7fffffff &&
                    g_cursorOverlayX >= 0 && g_cursorOverlayX < kCursorSize &&
                    g_cursorOverlayY >= 0 && g_cursorOverlayY < kCursorSize) {
                    CImage* overlay = &pointer->m_part->m_owner->Image(frameIndex);
                    int w = kCursorSize - g_cursorOverlayX;
                    if (w > overlay->m_dim10) w = overlay->m_dim10;
                    int h = kCursorSize - g_cursorOverlayY;
                    if (h > overlay->m_dim12) h = overlay->m_dim12;
                    if (w > 0 && h > 0) {
                        LockFrame(overlay);
                        WORD* src = (WORD*)overlay->m_data;
                        if (src != NULL) {
                            // FIXED (was ORIGINAL BUG): use the surface's pitch instead of kCursorSize to locate the first row.
                            WORD* dst = (WORD*)desc.lpSurface + (g_cursorOverlayY * pitch + g_cursorOverlayX);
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
    if (g_clipper == NULL || g_primary == NULL || g_cursorSave == NULL || g_cursorSurface == NULL || g_renderWindow == NULL) {
        return;
    }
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
    // Clip the sprite to the client area.
    // FIXED (was ORIGINAL QUIRK): use the full client width/height instead of subtracting 1, and skip blitting if empty.
    int w = shown.right - left;
    if (w > kCursorSize) w = kCursorSize;
    g_cursorSourceRect.right = w;
    g_cursorScreenRect.right = w + left;
    shown.right = origin.x + w + left;
    int h = shown.bottom - top;
    if (h > kCursorSize) h = kCursorSize;
    g_cursorSourceRect.bottom = h;
    g_cursorScreenRect.bottom = h + top;
    shown.bottom = origin.y + h + top;
    if (g_cursorSourceRect.right <= g_cursorSourceRect.left ||
        g_cursorSourceRect.bottom <= g_cursorSourceRect.top) {
        g_cursorSaved = FALSE;
        return;
    }
    // Save the screen under the new place, then draw the sprite with its source colour key (0x8000, DDBLT_KEYSRC).
    CURSOR_CHECK(g_cursorSave->Blt(&g_cursorSourceRect, g_primary, &shown, 0x1000200, NULL), 0x222);
    CURSOR_CHECK(g_primary->Blt(&shown, g_cursorSurface, &g_cursorSourceRect, 0x1008200, NULL), 0x223);
    g_cursorSaved = TRUE;
}
