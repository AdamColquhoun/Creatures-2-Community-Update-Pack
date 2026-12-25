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
    if (m_dc == NULL) {
        m_brush = NULL;
        m_pen = NULL;
        m_oldBrush = NULL;
        m_oldPen = NULL;
        return;
    }
    m_brush = CreateSolidBrush(0xffff00);
    m_pen = CreatePen(PS_SOLID, 0, 0xffff00);
    m_oldBrush = (m_brush != NULL) ? SelectObject(m_dc, m_brush) : NULL;
    m_oldPen = (m_pen != NULL) ? SelectObject(m_dc, m_pen) : NULL;
}

// Ends the map overlay: restores the DC's old brush and pen, frees ours and releases the DC.
// 0x004472e0
void RenderTarget::EndOverlay()
{
    if (m_dc != NULL) {
        if (m_oldBrush != NULL) SelectObject(m_dc, m_oldBrush);
        if (m_oldPen != NULL) SelectObject(m_dc, m_oldPen);
        ReleaseDC(m_window, m_dc);
        m_dc = NULL;
    }
    if (m_brush != NULL) {
        DeleteObject(m_brush);
        m_brush = NULL;
    }
    if (m_pen != NULL) {
        DeleteObject(m_pen);
        m_pen = NULL;
    }
    m_oldBrush = NULL;
    m_oldPen = NULL;
}

// Outlines a world rectangle (a room, a vehicle's area) on the overlay, relative to the view; TRUE when drawn.
// 0x00447140
BOOL RenderTarget::OutlineRect(RECT view, RECT rect)
{
    if (m_dc == NULL) {
        return FALSE;
    }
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
    if (m_dc == NULL || origin == NULL || point == NULL) {
        return;
    }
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
    if (m_dc == NULL) {
        return;
    }
    ::LineTo(m_dc, x - origin.x, y - origin.y);
}

// Outlines one rectangle (the selection, ViewCamera::m_dirty) with its own Begin / EndOverlay pair.
// 0x00447330
void RenderTarget::OutlineRectOnce(RECT* rect, RECT* view)
{
    if (rect == NULL || view == NULL) {
        return;
    }
    BeginOverlay();
    OutlineRect(*view, *rect);
    EndOverlay();
}

// Turns a DirectDraw (DDERR_) or game-specific (C2ERR_) result code into its name for the error message.
// 0x00445a20
void __cdecl GetRenderErrorText(long result, char* text)
{
    if (text == NULL) {
        return;
    }
    const char* name = NULL;
    switch ((DWORD)result) {
    case 0x80004001: name = "DDERR_UNSUPPORTED"; break;
    case 0x80004005: name = "DDERR_GENERIC"; break;
    case 0x800401f0: name = "DDERR_NOTINITIALIZED"; break;
    case 0x8007000e: name = "DDERR_OUTOFMEMORY"; break;
    case 0x80070057: name = "DDERR_INVALIDPARAMS"; break;
    case 0x88760005: name = "DDERR_ALREADYINITIALIZED"; break;
    case 0x8876000a: name = "DDERR_CANNOTATTACHSURFACE"; break;
    case 0x88760014: name = "DDERR_CANNOTDETACHSURFACE"; break;
    case 0x88760028: name = "DDERR_CURRENTLYNOTAVAIL"; break;
    case 0x88760037: name = "DDERR_EXCEPTION"; break;
    case 0x8876005a: name = "DDERR_HEIGHTALIGN"; break;
    case 0x8876005f: name = "DDERR_INCOMPATIBLEPRIMARY"; break;
    case 0x88760064: name = "DDERR_INVALIDCAPS"; break;
    case 0x8876006e: name = "DDERR_INVALIDCLIPLIST"; break;
    case 0x88760078: name = "DDERR_INVALIDMODE"; break;
    case 0x88760082: name = "DDERR_INVALIDOBJECT"; break;
    case 0x88760091: name = "DDERR_INVALIDPIXELFORMAT"; break;
    case 0x88760096: name = "DDERR_INVALIDRECT"; break;
    case 0x887600a0: name = "DDERR_LOCKEDSURFACES"; break;
    case 0x887600aa: name = "DDERR_NO3D"; break;
    case 0x887600b4: name = "DDERR_NOALPHAHW"; break;
    case 0x887600cd: name = "DDERR_NOCLIPLIST"; break;
    case 0x887600d2: name = "DDERR_NOCOLORCONVHW"; break;
    case 0x887600d4: name = "DDERR_NOCOOPERATIVELEVELSET"; break;
    case 0x887600d7: name = "DDERR_NOCOLORKEY"; break;
    case 0x887600dc: name = "DDERR_NOCOLORKEYHW"; break;
    case 0x887600de: name = "DDERR_NODIRECTDRAWSUPPORT"; break;
    case 0x887600e1: name = "DDERR_NOEXCLUSIVEMODE"; break;
    case 0x887600e6: name = "DDERR_NOFLIPHW"; break;
    case 0x887600f0: name = "DDERR_NOGDI"; break;
    case 0x887600fa: name = "DDERR_NOMIRRORHW"; break;
    case 0x887600ff: name = "DDERR_NOTFOUND"; break;
    case 0x88760104: name = "DDERR_NOOVERLAYHW"; break;
    case 0x88760118: name = "DDERR_NORASTEROPHW"; break;
    case 0x88760122: name = "DDERR_NOROTATIONHW"; break;
    case 0x88760136: name = "DDERR_NOSTRETCHHW"; break;
    case 0x8876013c: name = "DDERR_NOT4BITCOLOR"; break;
    case 0x8876013d: name = "DDERR_NOT4BITCOLORINDEX"; break;
    case 0x88760140: name = "DDERR_NOT8BITCOLOR"; break;
    case 0x8876014a: name = "DDERR_NOTEXTUREHW"; break;
    case 0x8876014f: name = "DDERR_NOVSYNCHW"; break;
    case 0x88760154: name = "DDERR_NOZBUFFERHW"; break;
    case 0x8876015e: name = "DDERR_NOZOVERLAYHW"; break;
    case 0x88760168: name = "DDERR_OUTOFCAPS"; break;
    case 0x8876017c: name = "DDERR_OUTOFVIDEOMEMORY"; break;
    case 0x8876017e: name = "DDERR_OVERLAYCANTCLIP"; break;
    case 0x88760180: name = "DDERR_OVERLAYCOLORKEYONLYONEACTIVE"; break;
    case 0x88760183: name = "DDERR_PALETTEBUSY"; break;
    case 0x88760190: name = "DDERR_COLORKEYNOTSET"; break;
    case 0x8876019a: name = "DDERR_SURFACEALREADYATTACHED"; break;
    case 0x887601a4: name = "DDERR_SURFACEALREADYDEPENDENT"; break;
    case 0x887601ae: name = "DDERR_SURFACEBUSY"; break;
    case 0x887601b3: name = "DDERR_CANTLOCKSURFACE"; break;
    case 0x887601b8: name = "DDERR_SURFACEISOBSCURED"; break;
    case 0x887601c2: name = "DDERR_SURFACELOST"; break;
    case 0x887601cc: name = "DDERR_SURFACENOTATTACHED"; break;
    case 0x887601d6: name = "DDERR_TOOBIGHEIGHT"; break;
    case 0x887601e0: name = "DDERR_TOOBIGSIZE"; break;
    case 0x887601ea: name = "DDERR_TOOBIGWIDTH"; break;
    case 0x887601fe: name = "DDERR_UNSUPPORTEDFORMAT"; break;
    case 0x88760208: name = "DDERR_UNSUPPORTEDMASK"; break;
    case 0x88760219: name = "DDERR_VERTICALBLANKINPROGRESS"; break;
    case 0x8876021c: name = "DDERR_WASSTILLDRAWING"; break;
    case 0x88760230: name = "DDERR_XALIGN"; break;
    case 0x88760231: name = "DDERR_INVALIDDIRECTDRAWGUID"; break;
    case 0x88760232: name = "DDERR_DIRECTDRAWALREADYCREATED"; break;
    case 0x88760233: name = "DDERR_NODIRECTDRAWHW"; break;
    case 0x88760234: name = "DDERR_PRIMARYSURFACEALREADYEXISTS"; break;
    case 0x88760235: name = "DDERR_NOEMULATION"; break;
    case 0x88760236: name = "DDERR_REGIONTOOSMALL"; break;
    case 0x88760237: name = "DDERR_CLIPPERISUSINGHWND"; break;
    case 0x88760238: name = "DDERR_NOCLIPPERATTACHED"; break;
    case 0x88760239: name = "DDERR_NOHWND"; break;
    case 0x8876023a: name = "DDERR_HWNDSUBCLASSED"; break;
    case 0x8876023b: name = "DDERR_HWNDALREADYSET"; break;
    case 0x8876023c: name = "DDERR_NOPALETTEATTACHED"; break;
    case 0x8876023d: name = "DDERR_NOPALETTEHW"; break;
    case 0x8876023e: name = "DDERR_BLTFASTCANTCLIP"; break;
    case 0x8876023f: name = "DDERR_NOBLTHW"; break;
    case 0x88760240: name = "DDERR_NODDROPSHW"; break;
    case 0x88760241: name = "DDERR_OVERLAYNOTVISIBLE"; break;
    case 0x88760242: name = "DDERR_NOOVERLAYDEST"; break;
    case 0x88760243: name = "DDERR_INVALIDPOSITION"; break;
    case 0x88760244: name = "DDERR_NOTAOVERLAYSURFACE"; break;
    case 0x88760245: name = "DDERR_EXCLUSIVEMODEALREADYSET"; break;
    case 0x88760246: name = "DDERR_NOTFLIPPABLE"; break;
    case 0x88760247: name = "DDERR_CANTDUPLICATE"; break;
    case 0x88760248: name = "DDERR_NOTLOCKED"; break;
    case 0x88760249: name = "DDERR_CANTCREATEDC"; break;
    case 0x8876024a: name = "DDERR_NODC"; break;
    case 0x8876024b: name = "DDERR_WRONGMODE"; break;
    case 0x8876024c: name = "DDERR_IMPLICITLYCREATED"; break;
    case 0x8876024d: name = "DDERR_NOTPALETTIZED"; break;
    case 0x8876024e: name = "DDERR_UNSUPPORTEDMODE"; break;
    case 0x8876024f: name = "DDERR_NOMIPMAPHW"; break;
    case 0x88760250: name = "DDERR_INVALIDSURFACETYPE"; break;
    case 0x8876026c: name = "DDERR_DCALREADYCREATED"; break;
    case 0x88760280: name = "DDERR_CANTPAGELOCK"; break;
    case 0x88760294: name = "DDERR_CANTPAGEUNLOCK"; break;
    case 0x887602a8: name = "DDERR_NOTPAGELOCKED"; break;
    case 0x8aaa0001: name = "C2ERR_NOPIXELDESC"; break;
    case 0x8aaa0002: name = "C2ERR_UNKNOWNS16FORMAT"; break;
    case 0x8aaa0003: name = "C2ERR_NOGRAPHICSDIR"; break;
    case 0x8aaa0004: name = "C2ERR_MUSTCONVERTSPRITES"; break;
    case 0x8aaa0005: name = "C2ERR_COULDNOTLOADSPRITE"; break;
    }
    if (name != NULL) {
        lstrcpynA(text, name, 260);
    } else {
        int written = _snprintf(text, 260, "Unknown Error 0x%lx", (unsigned long)result);
        if (written < 0 || written >= 260) {
            text[259] = '\0';
        }
    }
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
        lstrcpynA(exception.m_message, (LPCSTR)message, sizeof(exception.m_message));
        throw exception;
    } catch (CMemoryException* e) {
        e->ReportError();
        e->Delete();
    }
}

// RenderSystem.h / RenderSystem.cpp's DirectDraw check (inlined): a failed call records where it was and returns FALSE
static const char kRenderSystemH[] = "C:\\C2Dev\\Small Furries\\RenderSystem.h";
static const char kRenderSystemCpp[] = "C:\\C2Dev\\Small Furries\\RenderSystem.cpp";
static void RecordRenderError(int line, const char* file)
{
    g_renderErrorLine = line;
    lstrcpynA(g_renderErrorFile, file, sizeof(g_renderErrorFile));
}
#define RENDER_FAIL(line, file)             \
    do {                                    \
        RecordRenderError((line), (file));  \
        return FALSE;                       \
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
    if (g_cursorSurface == NULL || g_cursorSave == NULL) {
        return FALSE;
    }
    RENDER_TRY(g_cursorSurface->Restore(), 0x25e, kRenderSystemH);
    RENDER_TRY(g_cursorSave->Restore(), 0x25f, kRenderSystemH);
    g_cursorSaved = FALSE;
    // RECONSTRUCTION NOTE: the cursor sprite's fields are separate globals starting at g_cursorSaved, so its address
    // stands in for the sprite's `this`.
    ((CursorSprite*)&g_cursorSaved)->Draw(TRUE);
    return TRUE;
}

// Recreates the window's surface at the new client size after the window is resized.
// FIXED (was ORIGINAL QUIRK): do not check m_surface->Release()'s reference count as an HRESULT.
// 0x00446e10
BOOL RenderTarget::Resize()
{
    if (g_directDraw != NULL) {
        RECT client;
        GetClientRect(m_window, &client);
        if (m_surface != NULL) {
            m_surface->Release();
            m_surface = NULL;
        }
        DdSurfaceDesc desc;
        memset(&desc, 0, sizeof(desc));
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
// 0x004484e0
BOOL RenderTarget::WriteRect(CFile* file, RECT* rect)
{
    if (m_surface == NULL || file == NULL || rect == NULL) {
        return FALSE;
    }
    DdSurfaceDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = 0x6c;  // sizeof (DDSURFACEDESC) on the target
    RENDER_TRY(m_surface->Lock(NULL, &desc, 0, NULL), 0x104, kRenderSystemH);
    if (desc.lpSurface == NULL) {
        m_surface->Unlock(NULL);
        return FALSE;
    }
    m_bits = (WORD*)desc.lpSurface;
    m_pitch = desc.lPitch >> 1;  // in WORDs
    RECT r = *rect;
    if (r.left < 0) r.left = 0;
    if (r.top < 0) r.top = 0;
    if (desc.dwWidth > 0 && r.right > (LONG)desc.dwWidth) r.right = (LONG)desc.dwWidth;
    if (desc.dwHeight > 0 && r.bottom > (LONG)desc.dwHeight) r.bottom = (LONG)desc.dwHeight;
    int width = r.right - r.left;
    int rows = r.bottom - r.top;
    if (width > 0 && rows > 0) {
        WORD* row = m_bits + (r.top * m_pitch + r.left);
        for (; rows > 0; rows--) {
            file->Write(row, (UINT)(width * (int)sizeof(WORD)));
            row += m_pitch;
        }
    }
    m_bits = NULL;
    RENDER_TRY(m_surface->Unlock(NULL), 0x10c, kRenderSystemH);
    return TRUE;
}

// Fills the whole screen with one colour: the white flash shown by a screen-flash effect.
// FIXED (was ORIGINAL BUG): preserve the retried Blt result across RestoreCursorSurfaces and bound retries if
// Restore fails or the surface stays lost.
// 0x00446f60
BOOL RenderTarget::Flash(DWORD colour)
{
    if (g_renderPrimary == NULL) {
        return FALSE;
    }
    DDBltFx fx;
    memset(&fx, 0, sizeof(fx));
    fx.dwSize = sizeof fx;
    fx.dwFillColor = colour;
    g_renderResult = g_renderPrimary->Blt(NULL, NULL, NULL, 0x400, &fx);  // DDBLT_COLORFILL
    for (int retries = 0; g_renderResult == (long)0x887601c2 && retries < 4; retries++) {  // DDERR_SURFACELOST
        if (g_renderPrimary->Restore() != 0) break;
        long bltResult = g_renderPrimary->Blt(NULL, NULL, NULL, 0x400, &fx);
        if (!RestoreCursorSurfaces()) return FALSE;
        g_renderResult = bltResult;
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
    if (g_renderClipper == NULL || g_renderPrimary == NULL || m_surface == NULL) {
        return FALSE;
    }
    POINT origin = {0, 0};
    RENDER_TRY(g_renderClipper->SetHWnd(0, m_window), 0x180, kRenderSystemCpp);
    RECT shown;
    GetClientRect(m_window, &shown);
    ClientToScreen(m_window, &origin);
    OffsetRect(&shown, origin.x, origin.y);
    g_renderResult = g_renderPrimary->Blt(&shown, m_surface, NULL, BLT_WAIT, NULL);
    for (int retries = 0; g_renderResult == DDERR_SURFACE_LOST && retries < 4; retries++) {
        if (g_renderPrimary->Restore() != 0) break;
        // FIXED (was ORIGINAL BUG): save the retried Blt result in a local before RestoreCursorSurfaces overwrites g_renderResult.
        long bltResult = g_renderPrimary->Blt(&shown, m_surface, NULL, BLT_WAIT, NULL);
        if (!RestoreCursorSurfaces()) return FALSE;
        g_renderResult = bltResult;
    }
    if (!DD_ACCEPTABLE(g_renderResult)) RENDER_FAIL(0x18d, kRenderSystemCpp);
    return TRUE;
}

// Copies one rectangle of the drawn surface to the same place on screen (used for dirty-rectangle updates).
// 0x004475f0
BOOL RenderTarget::PresentRect(RECT* rect)
{
    if (rect == NULL || g_renderClipper == NULL || g_renderPrimary == NULL || m_surface == NULL) {
        return FALSE;
    }
    POINT origin = {0, 0};
    RECT shown = *rect;
    RENDER_TRY(g_renderClipper->SetHWnd(0, m_window), 0x197, kRenderSystemCpp);
    ClientToScreen(m_window, &origin);
    OffsetRect(&shown, origin.x, origin.y);
    g_renderResult = g_renderPrimary->Blt(&shown, m_surface, rect, BLT_WAIT_ASYNC, NULL);
    for (int retries = 0; g_renderResult == DDERR_SURFACE_LOST && retries < 4; retries++) {
        if (g_renderPrimary->Restore() != 0) break;
        // FIXED (was ORIGINAL BUG): save the retried Blt result in a local before RestoreCursorSurfaces overwrites g_renderResult.
        long bltResult = g_renderPrimary->Blt(&shown, m_surface, rect, BLT_WAIT_ASYNC, NULL);
        if (!RestoreCursorSurfaces()) return FALSE;
        g_renderResult = bltResult;
    }
    if (!DD_ACCEPTABLE(g_renderResult)) RENDER_FAIL(0x1a2, kRenderSystemCpp);
    return TRUE;
}

// Clears the 64 x 64 cursor sprite surface to black (transparent).
// 0x00446cb0
BOOL CursorSprite::Clear()
{
    if (g_cursorSurface == NULL) {
        return FALSE;
    }
    DdSurfaceDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = 0x6c;
    RENDER_TRY(g_cursorSurface->Lock(NULL, &desc, 0x20, NULL), 0x233, kRenderSystemH);  // DDLOCK_WRITEONLY
    if (desc.lpSurface != NULL) {
        WORD* row = (WORD*)desc.lpSurface;
        for (int y = 0; y < 64; y++) {
            memset(row, 0, 64 * sizeof(WORD));
            row += desc.lPitch >> 1;
        }
    }
    RENDER_TRY(g_cursorSurface->Unlock(NULL), 0x23b, kRenderSystemH);
    return TRUE;
}

// Frees the cursor surfaces, the screen surface, the clipper and DirectDraw itself.
// FIXED (was ORIGINAL QUIRK): always release g_renderPrimary when non-NULL regardless of g_renderTargetCount.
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
    if (g_renderPrimary != NULL) {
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
    if (size == INVALID_FILE_SIZE || size < 6) {
        CloseHandle(file);
        return FALSE;
    }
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
            if ((size >> 1) > (DWORD)header) {
                DWORD count = (size >> 1) - header;
                WORD* pixel = (WORD*)data + header;
                if (g_progressDialog != NULL) g_progressDialog->SetRange((int)count / 1023);
                if (from == 1 && to == 2) {
                    for (int k = 1; count != 0; count--, k++) {  // RGB 555 to 565
                        WORD in = *pixel;
                        // FIXED (was ORIGINAL QUIRK): replicate green's top bit into its new lowest bit instead of
                        // copying blue's top bit.
                        WORD r = (in >> 10) & 0x1f;
                        WORD g = (in >> 5) & 0x1f;
                        WORD b = in & 0x1f;
                        WORD out = (WORD)((r << 11) | (g << 6) | ((g >> 4) << 5) | b);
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
        DWORD flags = 0;
        int from = 0;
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

// Closes and frees the progress dialog.
// 0x004484c0
void __cdecl CloseConversionProgress()
{
    if (g_progressDialog != NULL) {
        g_progressDialog->DestroyWindow();
        delete g_progressDialog;
        g_progressDialog = NULL;
    }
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
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = 0x6c;
    desc.dwFlags = 1;      // DDSD_CAPS
    desc.ddsCaps = 0x200;  // DDSCAPS_PRIMARYSURFACE
    RENDER_TRY(g_directDraw->CreateSurface(&desc, &g_renderPrimary, NULL), 0x261, kRenderSystemCpp);
    RENDER_TRY(g_directDraw->CreateClipper(0, &g_renderClipper, NULL), 0x262, kRenderSystemCpp);
    RENDER_TRY(g_renderPrimary->SetClipper(g_renderClipper), 0x263, kRenderSystemCpp);

    // the screen's pixel format (an unknown one keeps an earlier format)
    DWORD displayType = 0;
    DdPixelFormat format;
    memset(&format, 0, sizeof(format));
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
        char pattern[300];  // the images directory, then its *.s16 files
        if (!g_registry.Query(TRUE, "Images Directory", (BYTE*)pattern, 0x104)) {
            g_renderResult = 0x8aaa0003;  // C2ERR_ no images directory
            RENDER_FAIL(0x2ec, kRenderSystemCpp);
        }
        pattern[0x103] = '\0';
        char* converting = (char*)operator new(0x104);
        int directoryLength = (int)strlen(pattern);
        char backup[300];
        lstrcpynA(backup, pattern, sizeof(backup));
        lstrcpynA(pattern + directoryLength, "*.s16", (int)(sizeof(pattern) - (size_t)directoryLength));
        lstrcpynA(backup + directoryLength, "Tmp.s16", (int)(sizeof(backup) - (size_t)directoryLength));
        ShowConversionProgress();
        struct _finddata_t found;
        int files = 0;
        intptr_t search = _findfirst(pattern, &found);
        // FIXED (was ORIGINAL BUG): count the first _findfirst match as well, and guard against search == -1.
        if (search != -1) {
            do {
                files++;
            } while (_findnext(search, &found) == 0);
            _findclose(search);
        }
        if (g_progressDialog != NULL) {
            g_progressDialog->SetFileCount(files);
        }
        // a conversion that was interrupted: its file back from the backup
        if (converting != NULL) {
            *converting = '\0';
            // (the original reads its own copy of the key pointer, 0x004736f0)
            if (g_registry.Query(TRUE, g_conversionDataKey, (BYTE*)converting, 0x104)) {
                converting[0x103] = '\0';
                if (converting[0] != '\0') {
                    CopyFileA(backup, converting, FALSE);
                } else {
                    operator delete(converting);
                    converting = NULL;
                }
            } else {
                operator delete(converting);
                converting = NULL;
            }
        }
        search = _findfirst(pattern, &found);
        if (search != -1) {
            char* name = pattern + directoryLength;
            do {
                *name = '\0';
                lstrcpynA(name, found.name, (int)(sizeof(pattern) - (size_t)directoryLength));
                ConvertGalleryFile(pattern, backup, g_pixelFormat);  // (the original also passes `converting`, unused)
            } while (_findnext(search, &found) == 0);
            _findclose(search);
        }
        // FIXED (was ORIGINAL BUG): always close and free the progress dialog even when no *.s16 files exist.
        CloseConversionProgress();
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
    m_surface = NULL;
    m_pitch = 0;
    m_bits = NULL;
    m_brush = NULL;
    m_oldBrush = NULL;
    m_pen = NULL;
    m_oldPen = NULL;
    m_dc = NULL;
    if (g_renderTargetCount++ != 0) {
        if (g_directDraw == NULL) {
            return FALSE;
        }
        RECT client;
        GetClientRect(m_window, &client);
        DdSurfaceDesc desc;
        memset(&desc, 0, sizeof(desc));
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
    DdSurfaceDesc desc;
    memset(&desc, 0, sizeof(desc));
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
    memset(&sprite, 0, sizeof(sprite));
    sprite.dwSize = 0x6c;
    sprite.dwFlags = 7;
    sprite.dwHeight = 0x40;
    sprite.dwWidth = 0x40;
    sprite.ddsCaps = 0x4000;  // DDSCAPS_VIDEOMEMORY
    // FIXED (was ORIGINAL QUIRK): check both CreateSurface results with cleanup so g_cursorSurface is released if
    // g_cursorSave fails to create.
    g_renderResult = g_directDraw->CreateSurface(&sprite, &g_cursorSurface, NULL);
    if (!DD_ACCEPTABLE(g_renderResult) || g_cursorSurface == NULL) {
        if (g_cursorSurface != NULL) {
            g_cursorSurface->Release();
            g_cursorSurface = NULL;
        }
        RENDER_FAIL(0x19c, kRenderSystemH);
    }
    g_renderResult = g_directDraw->CreateSurface(&sprite, &g_cursorSave, NULL);
    if (!DD_ACCEPTABLE(g_renderResult) || g_cursorSave == NULL) {
        if (g_cursorSurface != NULL) {
            g_cursorSurface->Release();
            g_cursorSurface = NULL;
        }
        if (g_cursorSave != NULL) {
            g_cursorSave->Release();
            g_cursorSave = NULL;
        }
        RENDER_FAIL(0x19d, kRenderSystemH);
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
