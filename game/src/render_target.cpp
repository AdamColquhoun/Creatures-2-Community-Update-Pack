// The game's DirectDraw render system (the original's RenderSystem.h / .cpp): start-up and shutdown, each window's
// off-screen surface (RenderTarget, declared in src/render_target.h), copying it to the screen, the cyan map overlay,
// error reporting, and converting the sprite galleries between RGB 555 and 565 when the display changes.
// ViewCamera::Update (src/view_camera.cpp) is the main user.
#include <windows.h>
#include "render_target.h"
#include "world_geometry.h"
#include "registry.h"
#include "sfc_view.h"
#include "progress_dlg.h"
#include <stdio.h>
#include <io.h>
#include <string.h>

// RE_CLASS(RenderTarget)
// RE_HOOK(~RenderTarget, 0x00446de0)
// RE_HOOK(BeginOverlay, 0x004470e0)
// RE_HOOK(EndOverlay, 0x004472e0)
// RE_HOOK(OutlineRect, 0x00447140)
// RE_HOOK(MoveTo, 0x00447260)
// RE_HOOK(LineTo, 0x00447230)
// RE_HOOK(OutlineRectOnce, 0x00447330)
// RE_HOOK(GetRenderErrorText, 0x00445a20)
// RE_HOOK(ThrowLastError, 0x00446790)
// RE_HOOK(Resize, 0x00446e10)
// RE_HOOK(WriteRect, 0x004484e0)
// RE_HOOK(Flash, 0x00446f60)
// RE_HOOK(PresentWindow, 0x00447390)
// RE_HOOK(PresentRect, 0x004475f0)
// RE_HOOK(Clear, 0x00446cb0)
// RE_HOOK(ReleaseRenderSystem, 0x00448650)
// RE_HOOK(ConvertGalleryPixels, 0x004479d0)
// RE_HOOK(ConvertGalleryFile, 0x00447870)
// RE_HOOK(ShowConversionProgress, 0x004483f0)
// RE_HOOK(CloseConversionProgress, 0x004484c0)
// RE_HOOK(InitRenderSystem, 0x00447ca0)
// RE_HOOK(Create, 0x004468f0)
// RE_HOOK(ShutdownDisplay, 0x00449060)

extern int g_defaultEntityField10;  // 0x004805a4 the world width
int g_renderTargetCount;            // 0x00480464 live render targets (Create counts them in)
long g_renderResult;                // 0x00480448
int g_renderErrorLine;              // 0x0048044c
char g_renderErrorFile[0x104];      // 0x00480238
DirectDraw* g_directDraw;           // 0x00480450
DdSurface* g_renderPrimary;         // 0x0048045c
DdClipper* g_renderClipper;         // 0x00480460
CProgressDialog* g_progressDialog;  // 0x00480468
const char* g_conversionDataKey = "Conversion Data";  // 0x004736ec
extern int g_renderReady;           // 0x00471568 (src/view_camera.cpp)
extern int g_autoSave;              // 0x004738f0 (src/sfc_doc.cpp)
extern char g_lastFilePath[];       // 0x00480034 (src/file_path.cpp)
int g_pixelFormat;                  // 0x00480458 the screen's pixel format (1 RGB 555, 2 RGB 565; src/image.h)
extern DWORD g_bubblePaper;         // 0x0047fe48 (src/bubble.h)
extern DWORD g_bubbleInk;           // 0x0047fe44
extern DWORD g_bubbleShade;         // 0x0047fe40
extern DWORD g_compoundBubblePaper;  // 0x0047ff8c (src/compound_bubble.h; its low word)
int g_value480454;                  // 0x00480454 the world ticks once the render system is set up (src/sfc_doc.h)

// Destroys a window's surface and counts the target out.
// 0x00446de0
RenderTarget::~RenderTarget()
{
    g_renderTargetCount--;
    if (m_surface != NULL) {
        m_surface->Release();
        m_surface = NULL;
    }
}

// Starts drawing the map overlay: takes the window's DC and selects a cyan brush and pen into it.
// 0x004470e0
void RenderTarget::BeginOverlay()
{
    // the window's DC with a cyan brush and pen selected (the old ones kept)
    m_dc = GetDC(m_window);
    m_brush = CreateSolidBrush(0xffff00);
    m_pen = CreatePen(PS_SOLID, 0, 0xffff00);
    m_oldBrush = SelectObject(m_dc, m_brush);
    m_oldPen = SelectObject(m_dc, m_pen);
}

// Ends the map overlay: restores the DC's old brush and pen, frees ours and releases the DC.
// 0x004472e0
void RenderTarget::EndOverlay()
{
    SelectObject(m_dc, m_oldBrush);
    SelectObject(m_dc, m_oldPen);
    DeleteObject(m_brush);
    DeleteObject(m_pen);
    ReleaseDC(m_window, m_dc);
    m_dc = NULL;
}

// Outlines a world rectangle (a room, a vehicle's area) on the overlay, relative to the view; TRUE when drawn.
// 0x00447140
BOOL RenderTarget::OutlineRect(RECT view, RECT rect)
{
    // Both rectangles wrapped (WrapRect) when their left edges are half a world or more apart; nothing unless they
    // overlap. The outline is drawn relative to the view's corner: top edge, right, bottom, left.
    int apart = view.left - rect.left;
    if (apart >= g_defaultEntityField10 / 2 || apart < -(g_defaultEntityField10 / 2)) {
        WrapRect(&view);
        WrapRect(&rect);
    }
    if (!WorldRectsOverlap(&view, &rect)) {
        return FALSE;
    }
    rect.left -= view.left;
    rect.right -= view.left;
    rect.top -= view.top;
    rect.bottom -= view.top;
    MoveToEx(m_dc, rect.left, rect.top, NULL);
    ::LineTo(m_dc, rect.right, rect.top);
    ::LineTo(m_dc, rect.right, rect.bottom);
    ::LineTo(m_dc, rect.left, rect.bottom);
    ::LineTo(m_dc, rect.left, rect.top);
    return TRUE;
}

// Moves the overlay pen to a world point relative to the view's corner, allowing for the world wrapping.
// LOGIC NOTE: the wrap adjustment is written back into *origin and *point, and the callers rely on that: the
// following LineTo calls use the adjusted values.
// 0x00447260
void RenderTarget::MoveTo(POINT* origin, POINT* point)
{
    // When the two are half a world or more apart, each moves half a world towards the middle (back when at or past
    // half a world, else forward); then the pen moves to the point relative to the origin
    int half = g_defaultEntityField10 / 2;
    int x = origin->x;
    if (x - point->x >= half || x - point->x < -half) {
        origin->x = x >= half ? x - half : x + half;
        half = g_defaultEntityField10 / 2;
        point->x += point->x >= half ? -half : half;
    }
    MoveToEx(m_dc, point->x - origin->x, point->y - origin->y, NULL);
}

// Draws an overlay line to a world point, relative to the view corner `origin`.
// 0x00447230
void RenderTarget::LineTo(POINT origin, int x, int y)
{
    ::LineTo(m_dc, x - origin.x, y - origin.y);
}

// Outlines one rectangle (the selection, ViewCamera::m_dirty) with its own Begin / EndOverlay pair.
// 0x00447330
void RenderTarget::OutlineRectOnce(RECT* rect, RECT* view)
{
    BeginOverlay();
    OutlineRect(*view, *rect);
    EndOverlay();
}

// Turns a DirectDraw (DDERR_) or game-specific (C2ERR_) result code into its name for the error message.
// 0x00445a20
void __cdecl GetRenderErrorText(long result, char* text)
{
    switch ((DWORD)result) {
    case 0x80004001:
        sprintf(text, "DDERR_UNSUPPORTED");
        return;
    case 0x80004005:
        sprintf(text, "DDERR_GENERIC");
        return;
    case 0x800401f0:
        sprintf(text, "DDERR_NOTINITIALIZED");
        return;
    case 0x8007000e:
        sprintf(text, "DDERR_OUTOFMEMORY");
        return;
    case 0x80070057:
        sprintf(text, "DDERR_INVALIDPARAMS");
        return;
    case 0x88760005:
        sprintf(text, "DDERR_ALREADYINITIALIZED");
        return;
    case 0x8876000a:
        sprintf(text, "DDERR_CANNOTATTACHSURFACE");
        return;
    case 0x88760014:
        sprintf(text, "DDERR_CANNOTDETACHSURFACE");
        return;
    case 0x88760028:
        sprintf(text, "DDERR_CURRENTLYNOTAVAIL");
        return;
    case 0x88760037:
        sprintf(text, "DDERR_EXCEPTION");
        return;
    case 0x8876005a:
        sprintf(text, "DDERR_HEIGHTALIGN");
        return;
    case 0x8876005f:
        sprintf(text, "DDERR_INCOMPATIBLEPRIMARY");
        return;
    case 0x88760064:
        sprintf(text, "DDERR_INVALIDCAPS");
        return;
    case 0x8876006e:
        sprintf(text, "DDERR_INVALIDCLIPLIST");
        return;
    case 0x88760078:
        sprintf(text, "DDERR_INVALIDMODE");
        return;
    case 0x88760082:
        sprintf(text, "DDERR_INVALIDOBJECT");
        return;
    case 0x88760091:
        sprintf(text, "DDERR_INVALIDPIXELFORMAT");
        return;
    case 0x88760096:
        sprintf(text, "DDERR_INVALIDRECT");
        return;
    case 0x887600a0:
        sprintf(text, "DDERR_LOCKEDSURFACES");
        return;
    case 0x887600aa:
        sprintf(text, "DDERR_NO3D");
        return;
    case 0x887600b4:
        sprintf(text, "DDERR_NOALPHAHW");
        return;
    case 0x887600cd:
        sprintf(text, "DDERR_NOCLIPLIST");
        return;
    case 0x887600d2:
        sprintf(text, "DDERR_NOCOLORCONVHW");
        return;
    case 0x887600d4:
        sprintf(text, "DDERR_NOCOOPERATIVELEVELSET");
        return;
    case 0x887600d7:
        sprintf(text, "DDERR_NOCOLORKEY");
        return;
    case 0x887600dc:
        sprintf(text, "DDERR_NOCOLORKEYHW");
        return;
    case 0x887600de:
        sprintf(text, "DDERR_NODIRECTDRAWSUPPORT");
        return;
    case 0x887600e1:
        sprintf(text, "DDERR_NOEXCLUSIVEMODE");
        return;
    case 0x887600e6:
        sprintf(text, "DDERR_NOFLIPHW");
        return;
    case 0x887600f0:
        sprintf(text, "DDERR_NOGDI");
        return;
    case 0x887600fa:
        sprintf(text, "DDERR_NOMIRRORHW");
        return;
    case 0x887600ff:
        sprintf(text, "DDERR_NOTFOUND");
        return;
    case 0x88760104:
        sprintf(text, "DDERR_NOOVERLAYHW");
        return;
    case 0x88760118:
        sprintf(text, "DDERR_NORASTEROPHW");
        return;
    case 0x88760122:
        sprintf(text, "DDERR_NOROTATIONHW");
        return;
    case 0x88760136:
        sprintf(text, "DDERR_NOSTRETCHHW");
        return;
    case 0x8876013c:
        sprintf(text, "DDERR_NOT4BITCOLOR");
        return;
    case 0x8876013d:
        sprintf(text, "DDERR_NOT4BITCOLORINDEX");
        return;
    case 0x88760140:
        sprintf(text, "DDERR_NOT8BITCOLOR");
        return;
    case 0x8876014a:
        sprintf(text, "DDERR_NOTEXTUREHW");
        return;
    case 0x8876014f:
        sprintf(text, "DDERR_NOVSYNCHW");
        return;
    case 0x88760154:
        sprintf(text, "DDERR_NOZBUFFERHW");
        return;
    case 0x8876015e:
        sprintf(text, "DDERR_NOZOVERLAYHW");
        return;
    case 0x88760168:
        sprintf(text, "DDERR_OUTOFCAPS");
        return;
    case 0x8876017c:
        sprintf(text, "DDERR_OUTOFVIDEOMEMORY");
        return;
    case 0x8876017e:
        sprintf(text, "DDERR_OVERLAYCANTCLIP");
        return;
    case 0x88760180:
        sprintf(text, "DDERR_OVERLAYCOLORKEYONLYONEACTIVE");
        return;
    case 0x88760183:
        sprintf(text, "DDERR_PALETTEBUSY");
        return;
    case 0x88760190:
        sprintf(text, "DDERR_COLORKEYNOTSET");
        return;
    case 0x8876019a:
        sprintf(text, "DDERR_SURFACEALREADYATTACHED");
        return;
    case 0x887601a4:
        sprintf(text, "DDERR_SURFACEALREADYDEPENDENT");
        return;
    case 0x887601ae:
        sprintf(text, "DDERR_SURFACEBUSY");
        return;
    case 0x887601b3:
        sprintf(text, "DDERR_CANTLOCKSURFACE");
        return;
    case 0x887601b8:
        sprintf(text, "DDERR_SURFACEISOBSCURED");
        return;
    case 0x887601c2:
        sprintf(text, "DDERR_SURFACELOST");
        return;
    case 0x887601cc:
        sprintf(text, "DDERR_SURFACENOTATTACHED");
        return;
    case 0x887601d6:
        sprintf(text, "DDERR_TOOBIGHEIGHT");
        return;
    case 0x887601e0:
        sprintf(text, "DDERR_TOOBIGSIZE");
        return;
    case 0x887601ea:
        sprintf(text, "DDERR_TOOBIGWIDTH");
        return;
    case 0x887601fe:
        sprintf(text, "DDERR_UNSUPPORTEDFORMAT");
        return;
    case 0x88760208:
        sprintf(text, "DDERR_UNSUPPORTEDMASK");
        return;
    case 0x88760219:
        sprintf(text, "DDERR_VERTICALBLANKINPROGRESS");
        return;
    case 0x8876021c:
        sprintf(text, "DDERR_WASSTILLDRAWING");
        return;
    case 0x88760230:
        sprintf(text, "DDERR_XALIGN");
        return;
    case 0x88760231:
        sprintf(text, "DDERR_INVALIDDIRECTDRAWGUID");
        return;
    case 0x88760232:
        sprintf(text, "DDERR_DIRECTDRAWALREADYCREATED");
        return;
    case 0x88760233:
        sprintf(text, "DDERR_NODIRECTDRAWHW");
        return;
    case 0x88760234:
        sprintf(text, "DDERR_PRIMARYSURFACEALREADYEXISTS");
        return;
    case 0x88760235:
        sprintf(text, "DDERR_NOEMULATION");
        return;
    case 0x88760236:
        sprintf(text, "DDERR_REGIONTOOSMALL");
        return;
    case 0x88760237:
        sprintf(text, "DDERR_CLIPPERISUSINGHWND");
        return;
    case 0x88760238:
        sprintf(text, "DDERR_NOCLIPPERATTACHED");
        return;
    case 0x88760239:
        sprintf(text, "DDERR_NOHWND");
        return;
    case 0x8876023a:
        sprintf(text, "DDERR_HWNDSUBCLASSED");
        return;
    case 0x8876023b:
        sprintf(text, "DDERR_HWNDALREADYSET");
        return;
    case 0x8876023c:
        sprintf(text, "DDERR_NOPALETTEATTACHED");
        return;
    case 0x8876023d:
        sprintf(text, "DDERR_NOPALETTEHW");
        return;
    case 0x8876023e:
        sprintf(text, "DDERR_BLTFASTCANTCLIP");
        return;
    case 0x8876023f:
        sprintf(text, "DDERR_NOBLTHW");
        return;
    case 0x88760240:
        sprintf(text, "DDERR_NODDROPSHW");
        return;
    case 0x88760241:
        sprintf(text, "DDERR_OVERLAYNOTVISIBLE");
        return;
    case 0x88760242:
        sprintf(text, "DDERR_NOOVERLAYDEST");
        return;
    case 0x88760243:
        sprintf(text, "DDERR_INVALIDPOSITION");
        return;
    case 0x88760244:
        sprintf(text, "DDERR_NOTAOVERLAYSURFACE");
        return;
    case 0x88760245:
        sprintf(text, "DDERR_EXCLUSIVEMODEALREADYSET");
        return;
    case 0x88760246:
        sprintf(text, "DDERR_NOTFLIPPABLE");
        return;
    case 0x88760247:
        sprintf(text, "DDERR_CANTDUPLICATE");
        return;
    case 0x88760248:
        sprintf(text, "DDERR_NOTLOCKED");
        return;
    case 0x88760249:
        sprintf(text, "DDERR_CANTCREATEDC");
        return;
    case 0x8876024a:
        sprintf(text, "DDERR_NODC");
        return;
    case 0x8876024b:
        sprintf(text, "DDERR_WRONGMODE");
        return;
    case 0x8876024c:
        sprintf(text, "DDERR_IMPLICITLYCREATED");
        return;
    case 0x8876024d:
        sprintf(text, "DDERR_NOTPALETTIZED");
        return;
    case 0x8876024e:
        sprintf(text, "DDERR_UNSUPPORTEDMODE");
        return;
    case 0x8876024f:
        sprintf(text, "DDERR_NOMIPMAPHW");
        return;
    case 0x88760250:
        sprintf(text, "DDERR_INVALIDSURFACETYPE");
        return;
    case 0x8876026c:
        sprintf(text, "DDERR_DCALREADYCREATED");
        return;
    case 0x88760280:
        sprintf(text, "DDERR_CANTPAGELOCK");
        return;
    case 0x88760294:
        sprintf(text, "DDERR_CANTPAGEUNLOCK");
        return;
    case 0x887602a8:
        sprintf(text, "DDERR_NOTPAGELOCKED");
        return;
    case 0x8aaa0001:
        sprintf(text, "C2ERR_NOPIXELDESC");
        return;
    case 0x8aaa0002:
        sprintf(text, "C2ERR_UNKNOWNS16FORMAT");
        return;
    case 0x8aaa0003:
        sprintf(text, "C2ERR_NOGRAPHICSDIR");
        return;
    case 0x8aaa0004:
        sprintf(text, "C2ERR_MUSTCONVERTSPRITES");
        return;
    case 0x8aaa0005:
        sprintf(text, "C2ERR_COULDNOTLOADSPRITE");
        return;
    }
    sprintf(text, "Unknown Error 0x%x", result);  // (long is 32 bits on Win32, so %x is fine)
}

// Reports a fatal render failure: a message box, "Last Error" in the registry, autosave and drawing switched off,
// then throws CRenderException so the view can close the game (ViewCamera::Draw / Resize post WM_CLOSE).
// 0x00446790
void __cdecl ThrowLastError()
{
    try {
        CString format;
        format.LoadString(0x72);
        char error[260];
        GetRenderErrorText(g_renderResult, error);
        CString message;
        message.Format(format, error);
        message += "\nExtra information: " + CString(g_lastFilePath);
        g_registry.SetString(TRUE, "Last Error", error);
        AfxMessageBox(message, MB_ICONHAND, 0);
        g_autoSave = 0;
        g_renderReady = 0;
        CRenderException exception;
        strcpy(exception.m_message, message);
        throw exception;
    } catch (CMemoryException* e) {
        e->ReportError();
    }
}

// RenderSystem.h / RenderSystem.cpp's DirectDraw check (inlined): a failed call records where it was and returns FALSE
static const char kRenderSystemH[] = "C:\\C2Dev\\Small Furries\\RenderSystem.h";
static const char kRenderSystemCpp[] = "C:\\C2Dev\\Small Furries\\RenderSystem.cpp";
#define RENDER_FAIL(line, file)            \
    do {                                   \
        g_renderErrorLine = (line);        \
        strcpy(g_renderErrorFile, (file)); \
        return FALSE;                      \
    } while (0)
#define RENDER_TRY(call, line, file)                         \
    do {                                                     \
        g_renderResult = (call);                             \
        if (!DD_ACCEPTABLE(g_renderResult)) RENDER_FAIL(line, file); \
    } while (0)

// RenderSystem.h (inlined after a lost screen was restored): the cursor sprite's surfaces restored and the sprite drawn
// again; FALSE on failure
static BOOL RestoreCursorSurfaces()
{
    RENDER_TRY(g_cursorSurface->Restore(), 0x25e, kRenderSystemH);
    RENDER_TRY(g_cursorSave->Restore(), 0x25f, kRenderSystemH);
    g_cursorSaved = FALSE;
    // RECONSTRUCTION NOTE: the cursor sprite's fields are separate globals starting at g_cursorSaved, so its address
    // stands in for the sprite's `this`.
    ((CursorSprite*)&g_cursorSaved)->Draw(TRUE);
    return TRUE;
}

// Recreates the window's surface at the new client size after the window is resized.
// ORIGINAL QUIRK: Release returns the remaining reference count, not an HRESULT, yet it is checked like one. It is
// 0 (success) as long as nothing else holds the surface, so this works in practice.
// 0x00446e10
BOOL RenderTarget::Resize()
{
    if (g_directDraw != NULL) {
        RECT client;
        GetClientRect(m_window, &client);
        RENDER_TRY((long)m_surface->Release(), 0x101, kRenderSystemCpp);
        m_surface = NULL;
        DdSurfaceDesc desc;
        desc.dwSize = 0x6c;  // sizeof (DDSURFACEDESC) on the target
        desc.dwFlags = 7;  // DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH
        desc.ddsCaps = 0x800;  // DDSCAPS_SYSTEMMEMORY
        desc.dwWidth = client.right - client.left;
        desc.dwHeight = client.bottom - client.top;
        RENDER_TRY(g_directDraw->CreateSurface(&desc, &m_surface, NULL), 0x108, kRenderSystemCpp);
    }
    return TRUE;
}

// Saves a rectangle of the drawn picture to a file, row by row (used for creature snapshots).
// LOGIC NOTE: the rectangle is not checked against the surface; the caller must keep it inside.
// 0x004484e0
BOOL RenderTarget::WriteRect(CFile* file, RECT* rect)
{
    DdSurfaceDesc desc;
    desc.dwSize = 0x6c;  // sizeof (DDSURFACEDESC) on the target
    desc.ddckDestOverlay[0] = 0;
    RENDER_TRY(m_surface->Lock(NULL, &desc, 0, NULL), 0x104, kRenderSystemH);
    m_bits = (WORD*)desc.lpSurface;
    m_pitch = desc.lPitch >> 1;  // in WORDs
    WORD* row = m_bits + (rect->top * m_pitch + rect->left);
    int width = rect->right - rect->left;
    for (int rows = rect->bottom - rect->top; rows > 0; rows--) {
        file->Write(row, width * (int)sizeof(WORD));
        row += m_pitch;
    }
    RENDER_TRY(m_surface->Unlock(NULL), 0x10c, kRenderSystemH);
    return TRUE;
}

// Fills the whole screen with one colour: the white flash shown by a screen-flash effect.
// ORIGINAL BUG: as in PresentWindow, RestoreCursorSurfaces overwrites g_renderResult, so after one retry the loop
// ends and the function reports success even if the screen is still lost.
// 0x00446f60
BOOL RenderTarget::Flash(DWORD colour)
{
    DDBltFx fx;
    fx.dwSize = sizeof fx;
    fx.dwFillColor = colour;
    g_renderResult = g_renderPrimary->Blt(NULL, NULL, NULL, 0x400, &fx);  // DDBLT_COLORFILL
    while (g_renderResult == (long)0x887601c2) {  // DDERR_SURFACELOST
        g_renderPrimary->Restore();
        g_renderResult = g_renderPrimary->Blt(NULL, NULL, NULL, 0x400, &fx);
        if (!RestoreCursorSurfaces()) return FALSE;
    }
    return g_renderResult == 0 || g_renderResult == (long)0x88760096;
}

static const long DDERR_SURFACE_LOST = (long)0x887601c2;  // DDERR_SURFACELOST
static const DWORD BLT_WAIT = 0x1000000;                  // DDBLT_WAIT
static const DWORD BLT_WAIT_ASYNC = 0x1000200;            // DDBLT_WAIT | DDBLT_ASYNC

// Copies the whole drawn surface onto the window's area of the screen (the normal end of a full redraw).
// 0x00447390
BOOL RenderTarget::PresentWindow()
{
    POINT origin = {0, 0};
    RENDER_TRY(g_renderClipper->SetHWnd(0, m_window), 0x180, kRenderSystemCpp);
    RECT shown;
    GetClientRect(m_window, &shown);
    ClientToScreen(m_window, &origin);
    OffsetRect(&shown, origin.x, origin.y);
    g_renderResult = g_renderPrimary->Blt(&shown, m_surface, NULL, BLT_WAIT, NULL);
    while (g_renderResult == DDERR_SURFACE_LOST) {
        g_renderPrimary->Restore();
        // ORIGINAL BUG: the retried Blt's result is overwritten by the cursor restores: the loop and the check test theirs,
        // so a Blt that fails again (or loses the screen again) is reported as success and the frame is not shown.
        g_renderResult = g_renderPrimary->Blt(&shown, m_surface, NULL, BLT_WAIT, NULL);
        if (!RestoreCursorSurfaces()) return FALSE;
    }
    if (!DD_ACCEPTABLE(g_renderResult)) RENDER_FAIL(0x18d, kRenderSystemCpp);
    return TRUE;
}

// Copies one rectangle of the drawn surface to the same place on screen (used for dirty-rectangle updates).
// 0x004475f0
BOOL RenderTarget::PresentRect(RECT* rect)
{
    POINT origin = {0, 0};
    RECT shown = *rect;
    RENDER_TRY(g_renderClipper->SetHWnd(0, m_window), 0x197, kRenderSystemCpp);
    ClientToScreen(m_window, &origin);
    OffsetRect(&shown, origin.x, origin.y);
    g_renderResult = g_renderPrimary->Blt(&shown, m_surface, rect, BLT_WAIT_ASYNC, NULL);
    while (g_renderResult == DDERR_SURFACE_LOST) {
        g_renderPrimary->Restore();
        // ORIGINAL BUG: the retried Blt's result is overwritten by the cursor restores: the loop and the check test theirs
        g_renderResult = g_renderPrimary->Blt(&shown, m_surface, rect, BLT_WAIT_ASYNC, NULL);
        if (!RestoreCursorSurfaces()) return FALSE;
    }
    if (!DD_ACCEPTABLE(g_renderResult)) RENDER_FAIL(0x1a2, kRenderSystemCpp);
    return TRUE;
}

// Clears the 64 x 64 cursor sprite surface to black (transparent).
// 0x00446cb0
BOOL CursorSprite::Clear()
{
    DdSurfaceDesc desc;
    desc.dwSize = 0x6c;
    desc.ddckDestOverlay[0] = 0;
    RENDER_TRY(g_cursorSurface->Lock(NULL, &desc, 0x20, NULL), 0x233, kRenderSystemH);  // DDLOCK_WRITEONLY
    WORD* row = (WORD*)desc.lpSurface;
    for (int y = 0; y < 64; y++) {
        memset(row, 0, 64 * sizeof(WORD));
        row += desc.lPitch >> 1;
    }
    RENDER_TRY(g_cursorSurface->Unlock(NULL), 0x23b, kRenderSystemH);
    return TRUE;
}

// Frees the cursor surfaces, the screen surface, the clipper and DirectDraw itself.
// ORIGINAL QUIRK: the screen surface is only released while a render target still exists; after the last one is
// destroyed it is left for DirectDraw's own Release to clean up.
// 0x00448650
void __cdecl ReleaseRenderSystem()
{
    if (g_cursorSurface != NULL) {
        g_cursorSurface->Release();
        g_cursorSurface = NULL;
    }
    if (g_cursorSave != NULL) {
        g_cursorSave->Release();
        g_cursorSave = NULL;
    }
    if (g_renderPrimary != NULL && g_renderTargetCount > 0) {
        g_renderPrimary->Release();
        g_renderPrimary = NULL;
    }
    if (g_renderClipper != NULL) {
        g_renderClipper->Release();
        g_renderClipper = NULL;
    }
    if (g_directDraw != NULL) {
        g_directDraw->Release();
        g_directDraw = NULL;
    }
}

// Converts every pixel of a sprite gallery (.s16) file in place between RGB 555 and 565, via a memory-mapped
// view, updating the progress dialog as it goes.
// 0x004479d0
BOOL __cdecl ConvertGalleryPixels(LPCSTR path, int from, int to)
{
    HANDLE file = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) return FALSE;
    DWORD size = GetFileSize(file, NULL);
    HANDLE mapping = CreateFileMappingA(file, NULL, PAGE_READWRITE, 0, size, NULL);
    if (mapping == NULL) {
        CloseHandle(file);
        return FALSE;
    }
    DWORD* data = (DWORD*)MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0, 0);
    if (data == NULL) {
        CloseHandle(mapping);
        CloseHandle(file);
        return FALSE;
    }
    // the header: the format flags, the image count and 8 bytes per image; the pixels follow
    DWORD is565 = data[0] & 1;
    if ((is565 && to == 1) || (!is565 && to == 2)) {
        data[0] ^= 1;
        WORD images = *(WORD*)(data + 1);
        if (images != 0) {
            int header = images * 4 + 3;  // in WORDs
            DWORD count = (size >> 1) - header;
            WORD* pixel = (WORD*)data + header;
            if (g_progressDialog != NULL) g_progressDialog->SetRange((int)count / 1023);
            if (from == 1 && to == 2) {
                for (int k = 1; count != 0; count--, k++) {  // RGB 555 to 565 (bit 4 doubles as green's lowest)
                    WORD in = *pixel;
                    // ORIGINAL QUIRK: green's new lowest bit is copied from blue's top bit (a slight tint, not visible)
                    WORD out = (WORD)((((in >> 7) & 0xfff8) << 5 | ((in >> 2) & 0xfc)) << 3 | (in & 0x1f));
                    if (out == 0 && in != 0) out = 0x821;  // not black (black is the transparent colour)
                    *pixel++ = out;
                    if (k % 1024 == 512 && g_progressDialog != NULL) g_progressDialog->StepIt();
                }
            } else if (from == 2 && to == 1) {
                for (int k = 1; count != 0; count--, k++) {  // RGB 565 to 555
                    WORD in = *pixel;
                    WORD out = (WORD)((((in >> 8) & 0xf8) << 5 | ((in >> 3) & 0xf8)) << 2 | (in & 0x1f));
                    if (out == 0 && in != 0) out = 0x421;
                    *pixel++ = out;
                    if (k % 1024 == 512 && g_progressDialog != NULL) g_progressDialog->StepIt();
                }
            }
        }
    }
    UnmapViewOfFile(data);
    CloseHandle(mapping);
    CloseHandle(file);
    return TRUE;
}

static const UINT IDS_PROGRESS_CHECKING = 0x89;    // the progress label while a gallery's format is read
static const UINT IDS_PROGRESS_CONVERTING = 0xd7;  // the progress label while its pixels are converted

// Converts one gallery file if it is in the wrong pixel format, keeping a backup and a registry note so that an
// interrupted conversion can be undone at the next start; always TRUE.
// 0x00447870
BOOL __cdecl ConvertGalleryFile(LPCSTR path, LPCSTR backup, int to)
{
    if (g_progressDialog != NULL) g_progressDialog->SetLabel(IDS_PROGRESS_CHECKING);
    CFile file;
    BOOL convert = FALSE;
    if (file.Open(path, CFile::modeRead, NULL)) {
        DWORD flags;
        int from;
        if (file.Read(&flags, 4) != 0) {
            from = (int)flags;
            if ((flags & 1) && to == 1) {
                from = 2;
                convert = TRUE;
            }
            if (!(flags & 1) && to == 2) {
                from = 1;
                convert = TRUE;
            }
        }
        file.Close();
        if (convert) {
            CopyFileA(path, backup, FALSE);
            g_registry.SetString(TRUE, g_conversionDataKey, path);
            if (g_progressDialog != NULL) g_progressDialog->SetLabel(IDS_PROGRESS_CONVERTING);
            ConvertGalleryPixels(path, from, to);  // (the original passes its own unused fourth argument on)
        }
    }
    if (!convert && g_progressDialog != NULL) g_progressDialog->ShowFileCount();
    if (g_progressDialog != NULL) g_progressDialog->NextFile();
    g_registry.SetString(TRUE, g_conversionDataKey, "");
    return TRUE;
}

// Opens the "converting graphics" progress dialog (modeless, always on top).
// 0x004483f0
void __cdecl ShowConversionProgress()
{
    g_progressDialog = new CProgressDialog(AfxGetMainWnd(), 0x84);
    g_progressDialog->Create(0xcd, AfxGetMainWnd());
    g_progressDialog->SetWindowPos(&CWnd::wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOOWNERZORDER);
}

// Closes the progress dialog.
// 0x004484c0
void __cdecl CloseConversionProgress()
{
    g_progressDialog->DestroyWindow();
    g_progressDialog = NULL;
}

// Starts DirectDraw: the screen surface and clipper, the screen's pixel format (and the speech bubble colours to
// match), and a one-off conversion of every gallery when the display format differs from last time.
// 0x00447ca0
BOOL __cdecl InitRenderSystem()
{
    RENDER_TRY(DirectDrawCreate(NULL, &g_directDraw, NULL), 0x25c, kRenderSystemCpp);
    CWnd* main = AfxGetMainWnd();
    RENDER_TRY(g_directDraw->SetCooperativeLevel(main != NULL ? main->m_hWnd : NULL, 8), 0x25d, kRenderSystemCpp);  // DDSCL_NORMAL
    DdSurfaceDesc desc;
    desc.dwSize = 0x6c;
    desc.dwFlags = 1;      // DDSD_CAPS
    desc.ddsCaps = 0x200;  // DDSCAPS_PRIMARYSURFACE
    RENDER_TRY(g_directDraw->CreateSurface(&desc, &g_renderPrimary, NULL), 0x261, kRenderSystemCpp);
    RENDER_TRY(g_directDraw->CreateClipper(0, &g_renderClipper, NULL), 0x262, kRenderSystemCpp);
    RENDER_TRY(g_renderPrimary->SetClipper(g_renderClipper), 0x263, kRenderSystemCpp);

    // the screen's pixel format (an unknown one keeps an earlier format)
    DWORD displayType = 0;
    DdPixelFormat format;
    format.dwSize = sizeof format;
    g_renderPrimary->GetPixelFormat(&format);
    if ((format.dwFlags & 0x40) && format.dwRBitMask == 0x7c00 && format.dwGBitMask == 0x3e0 && format.dwBBitMask == 0x1f) {
        g_pixelFormat = 1;
        g_bubblePaper = 0x63ff;
        g_bubbleInk = 0x422;
        g_bubbleShade = 0x4632;
        *(WORD*)&g_compoundBubblePaper = 0x1084;
    } else if ((format.dwFlags & 0x40) && format.dwRBitMask == 0xf800 && format.dwGBitMask == 0x7e0 && format.dwBBitMask == 0x1f) {
        g_pixelFormat = 2;
        g_bubblePaper = 0xc7ff;
        g_bubbleInk = 0x842;
        g_bubbleShade = 0x8c52;
        *(WORD*)&g_compoundBubblePaper = 0x2104;
    } else if (g_pixelFormat == 0) {
        g_renderResult = 0x8aaa0001;  // C2ERR_ unknown pixel format
    }
    if (!DD_ACCEPTABLE(g_renderResult)) RENDER_FAIL(0x282, kRenderSystemCpp);

    // the galleries converted when the display type changed
    g_registry.QueryDword(TRUE, "Display Type", &displayType);
    if (displayType == 0) displayType = 2;
    if (displayType != (DWORD)g_pixelFormat) {
        AfxMessageBox(0x82, MB_TASKMODAL | MB_ICONEXCLAMATION, (UINT)-1);
        char pattern[0x104];  // the images directory, then its *.s16 files
        if (!g_registry.Query(TRUE, "Images Directory", (BYTE*)pattern, 0x104)) {
            g_renderResult = 0x8aaa0003;  // C2ERR_ no images directory
            RENDER_FAIL(0x2ec, kRenderSystemCpp);
        }
        char* converting = (char*)operator new(0x104);
        int directoryLength = strlen(pattern);
        char backup[0x104];
        strcpy(backup, pattern);
        strcat(pattern, "*.s16");
        strcat(backup, "Tmp.s16");
        ShowConversionProgress();
        struct _finddata_t found;
        int files = 0;
        intptr_t search = _findfirst(pattern, &found);
        // ORIGINAL BUG: the count starts after _findfirst's match: the first gallery is not counted
        while (_findnext(search, &found) == 0) files++;
        _findclose(search);
        g_progressDialog->SetFileCount(files);
        // a conversion that was interrupted: its file back from the backup
        *converting = '\0';
        // (the original reads its own copy of the key pointer, 0x004736f0)
        if (g_registry.Query(TRUE, g_conversionDataKey, (BYTE*)converting, 0x104) && strcmp(converting, "") != 0) {
            CopyFileA(backup, converting, FALSE);
        } else {
            operator delete(converting);
            converting = NULL;
        }
        search = _findfirst(pattern, &found);
        if (search != -1) {
            char* name = pattern + directoryLength;
            do {
                *name = '\0';
                strcat(pattern, found.name);
                ConvertGalleryFile(pattern, backup, g_pixelFormat);  // (the original also passes `converting`, unused)
            } while (_findnext(search, &found) == 0);
            _findclose(search);
            CloseConversionProgress();
        }
        // ORIGINAL BUG: with no *.s16 files the progress dialog opened above is never closed (nor freed).
        operator delete(converting);
    }
    g_registry.SetDword(TRUE, "Display Type", g_pixelFormat);
    g_value480454 = 1;
    return TRUE;
}

// Creates a window's off-screen surface at its client size. The first target also starts the render system and
// creates the mouse cursor's two 64 x 64 surfaces.
// 0x004468f0
BOOL RenderTarget::Create(HWND window)
{
    m_window = window;
    if (g_renderTargetCount++ != 0) {
        RECT client;
        GetClientRect(m_window, &client);
        m_surface = NULL;
        DdSurfaceDesc desc;
        desc.dwSize = 0x6c;
        desc.dwFlags = 7;      // DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH
        desc.ddsCaps = 0x800;  // DDSCAPS_SYSTEMMEMORY
        desc.dwWidth = client.right - client.left;
        desc.dwHeight = client.bottom - client.top;
        RENDER_TRY(g_directDraw->CreateSurface(&desc, &m_surface, NULL), 0xe7, kRenderSystemCpp);
        return TRUE;
    }
    // the first render target
    g_registry.SetString(TRUE, "Last Error", "");
    if (!InitRenderSystem()) return FALSE;
    RECT client;
    GetClientRect(m_window, &client);
    m_surface = NULL;
    DdSurfaceDesc desc;
    desc.dwSize = 0x6c;
    desc.dwFlags = 7;
    desc.ddsCaps = 0x800;
    desc.dwWidth = client.right - client.left;
    desc.dwHeight = client.bottom - client.top;
    RENDER_TRY(g_directDraw->CreateSurface(&desc, &m_surface, NULL), 0xd5, kRenderSystemCpp);
    // the cursor sprite draws onto this target's surface
    g_primary = g_renderPrimary;
    g_renderWindow = m_window;
    g_backSurface = m_surface;
    g_clipper = g_renderClipper;
    DWORD colourKey[2] = {0, 0};  // DDCOLORKEY: black is transparent
    DdSurfaceDesc sprite;
    sprite.dwSize = 0x6c;
    sprite.dwFlags = 7;
    sprite.dwHeight = 0x40;
    sprite.dwWidth = 0x40;
    sprite.ddsCaps = 0x4000;  // DDSCAPS_VIDEOMEMORY
    RENDER_TRY(g_directDraw->CreateSurface(&sprite, &g_cursorSurface, NULL), 0x19c, kRenderSystemH);
    RENDER_TRY(g_directDraw->CreateSurface(&sprite, &g_cursorSave, NULL), 0x19d, kRenderSystemH);
    // ORIGINAL QUIRK: mostly dead: a failed CreateSurface has already returned above (leaving the first cursor
    // surface to ReleaseRenderSystem); this only catches a NULL surface with an "acceptable" result.
    if (g_cursorSurface == NULL || g_cursorSave == NULL) {
        if (g_cursorSurface != NULL) {
            g_cursorSurface->Release();
            g_cursorSurface = NULL;
        }
        if (g_cursorSave != NULL) {
            g_cursorSave->Release();
            g_cursorSave = NULL;
        }
        return FALSE;
    }
    g_cursorSurface->SetColorKey(8, colourKey);  // DDCKEY_SRCBLT
    if (!((CursorSprite*)&g_cursorSaved)->Clear()) ThrowLastError();
    g_cursorImage = -1;
    return TRUE;
}

// Releases the render system when the game exits.
// 0x00449060
void __cdecl ShutdownDisplay()
{
    ReleaseRenderSystem();
}
