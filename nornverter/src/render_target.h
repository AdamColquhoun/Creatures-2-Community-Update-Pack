// The Creatures 2 DirectDraw layer (Creatures2.exe declaration; the original's RenderSystem.h). RenderTarget is the
// off-screen surface a window's view is drawn into: a 0x24 byte object owned by a ViewCamera (m_value68). Its members
// (Creatures2.exe 0x446de0..0x4484e0) are not reconstructed in this folder. Also declared here: the minimal DirectDraw COM
// interfaces, the render system's globals and the 555 / 565 gallery conversion.
// NornVerter.exe links none of this code: the declaration is kept from the Creatures 2 source because the ported
// files include it (via src/object.h and src/weather_effect.cpp), and the addresses are Creatures2.exe's.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// RenderSystem.h's DirectDraw (COM, stdcall)
struct DdSurfaceDesc;
struct DdSurface {  // IDirectDrawSurface (COM, stdcall); the slots in order
    virtual long __stdcall QueryInterface(const void* iid, void** out);  // +0x00
    virtual unsigned long __stdcall AddRef();                             // +0x04
    virtual unsigned long __stdcall Release();                            // +0x08
    virtual long __stdcall AddAttachedSurface(DdSurface* surface);        // +0x0c
    virtual long __stdcall AddOverlayDirtyRect(RECT* rect);               // +0x10
    virtual long __stdcall Blt(RECT* dest, DdSurface* source, RECT* sourceRect, DWORD flags, void* fx);  // +0x14
    virtual long __stdcall BltBatch(void* batch, DWORD count, DWORD flags);                   // +0x18
    virtual long __stdcall BltFast(DWORD x, DWORD y, DdSurface* source, RECT* sourceRect, DWORD flags); // +0x1c
    virtual long __stdcall DeleteAttachedSurface(DWORD flags, DdSurface* surface);            // +0x20
    virtual long __stdcall EnumAttachedSurfaces(void* context, void* callback);               // +0x24
    virtual long __stdcall EnumOverlayZOrders(DWORD flags, void* context, void* callback);    // +0x28
    virtual long __stdcall Flip(DdSurface* target, DWORD flags);                              // +0x2c
    virtual long __stdcall GetAttachedSurface(void* caps, DdSurface** surface);               // +0x30
    virtual long __stdcall GetBltStatus(DWORD flags);                                         // +0x34
    virtual long __stdcall GetCaps(void* caps);                                               // +0x38
    virtual long __stdcall GetClipper(void** clipper);                                        // +0x3c
    virtual long __stdcall GetColorKey(DWORD flags, void* key);                               // +0x40
    virtual long __stdcall GetDC(HDC* dc);                                                    // +0x44
    virtual long __stdcall GetFlipStatus(DWORD flags);                                        // +0x48
    virtual long __stdcall GetOverlayPosition(LONG* x, LONG* y);                              // +0x4c
    virtual long __stdcall GetPalette(void** palette);                                        // +0x50
    virtual long __stdcall GetPixelFormat(struct DdPixelFormat* format);                      // +0x54
    virtual long __stdcall GetSurfaceDesc(void* desc);                                        // +0x58
    virtual long __stdcall Initialize(void* dd, void* desc);                                  // +0x5c
    virtual long __stdcall IsLost();                                                          // +0x60
    virtual long __stdcall Lock(RECT* rect, struct DdSurfaceDesc* desc, DWORD flags, HANDLE event); // +0x64
    virtual long __stdcall ReleaseDC(HDC dc);                                                 // +0x68
    virtual long __stdcall Restore();                                                         // +0x6c
    virtual long __stdcall SetClipper(void* clipper);                                         // +0x70
    virtual long __stdcall SetColorKey(DWORD flags, void* key);                               // +0x74
    virtual long __stdcall SetOverlayPosition(LONG x, LONG y);                                // +0x78
    virtual long __stdcall SetPalette(void* palette);                                         // +0x7c
    virtual long __stdcall Unlock(void* bits);                                                // +0x80
};
struct DdSurfaceDesc {  // DDSURFACEDESC (0x6c bytes): the fields used
    DWORD dwSize;           // +0x00
    DWORD dwFlags;          // +0x04 which fields are valid (7: caps, height, width)
    DWORD dwHeight;         // +0x08
    DWORD dwWidth;          // +0x0c
    LONG lPitch;            // +0x10 bytes per row
    DWORD dwBackBufferCount;  // +0x14
    DWORD dwRefreshRate;    // +0x18
    DWORD dwAlphaBitDepth;  // +0x1c
    DWORD dwReserved;       // +0x20
    void* lpSurface;        // +0x24 the locked pixels
    DWORD ddckDestOverlay[2];  // +0x28
    BYTE m_rest[0x38];      // +0x30 the other colour keys and the pixel format
    DWORD ddsCaps;          // +0x68 (0x200 the primary surface, 0x800 system memory)
};
VALIDATE_SIZE(DdSurfaceDesc, 0x6c);
VALIDATE_OFFSET(DdSurfaceDesc, lPitch, 0x10);
VALIDATE_OFFSET(DdSurfaceDesc, lpSurface, 0x24);
VALIDATE_OFFSET(DdSurfaceDesc, ddsCaps, 0x68);
struct DDBltFx {  // DDBLTFX (100 bytes): only the colour fill is used
    DWORD dwSize;         // +0x00
    BYTE m_effects[0x4c];  // +0x04
    DWORD dwFillColor;    // +0x50
    BYTE m_colourKeys[0x10];  // +0x54
};
VALIDATE_SIZE(DDBltFx, 0x64);
VALIDATE_OFFSET(DDBltFx, dwFillColor, 0x50);
struct DdClipper {  // IDirectDrawClipper (COM, stdcall)
    virtual long __stdcall QueryInterface(const void* iid, void** out);  // +0x00
    virtual unsigned long __stdcall AddRef();                             // +0x04
    virtual unsigned long __stdcall Release();                            // +0x08
    virtual long __stdcall GetClipList(RECT* rect, void* list, DWORD* size);  // +0x0c
    virtual long __stdcall GetHWnd(HWND* window);                         // +0x10
    virtual long __stdcall Initialize(void* dd, DWORD flags);             // +0x14
    virtual long __stdcall IsClipListChanged(BOOL* changed);              // +0x18
    virtual long __stdcall SetClipList(void* list, DWORD flags);          // +0x1c
    virtual long __stdcall SetHWnd(DWORD flags, HWND window);             // +0x20
};
struct DirectDraw {  // IDirectDraw (COM, stdcall): the slots used
    virtual long __stdcall QueryInterface(const void* iid, void** out);  // +0x00
    virtual unsigned long __stdcall AddRef();                             // +0x04
    virtual unsigned long __stdcall Release();                            // +0x08
    virtual long __stdcall Compact();                                     // +0x0c
    virtual long __stdcall CreateClipper(DWORD flags, DdClipper** clipper, void* outer);  // +0x10
    virtual long __stdcall CreatePalette(DWORD flags, void* entries, void** palette, void* outer);  // +0x14
    virtual long __stdcall CreateSurface(DdSurfaceDesc* desc, DdSurface** surface, void* outer);  // +0x18
    virtual long __stdcall DuplicateSurface(DdSurface* surface, DdSurface** copy);  // +0x1c
    virtual long __stdcall EnumDisplayModes(DWORD flags, DdSurfaceDesc* desc, void* context, void* callback);  // +0x20
    virtual long __stdcall EnumSurfaces(DWORD flags, DdSurfaceDesc* desc, void* context, void* callback);  // +0x24
    virtual long __stdcall FlipToGDISurface();                            // +0x28
    virtual long __stdcall GetCaps(void* driverCaps, void* helCaps);      // +0x2c
    virtual long __stdcall GetDisplayMode(DdSurfaceDesc* desc);           // +0x30
    virtual long __stdcall GetFourCCCodes(DWORD* count, DWORD* codes);    // +0x34
    virtual long __stdcall GetGDISurface(DdSurface** surface);            // +0x38
    virtual long __stdcall GetMonitorFrequency(DWORD* frequency);         // +0x3c
    virtual long __stdcall GetScanLine(DWORD* line);                      // +0x40
    virtual long __stdcall GetVerticalBlankStatus(BOOL* inBlank);         // +0x44
    virtual long __stdcall Initialize(void* guid);                        // +0x48
    virtual long __stdcall RestoreDisplayMode();                          // +0x4c
    virtual long __stdcall SetCooperativeLevel(HWND window, DWORD flags);  // +0x50
};
struct DdPixelFormat {  // DDPIXELFORMAT (0x20 bytes)
    DWORD dwSize;           // +0x00
    DWORD dwFlags;          // +0x04 (0x40 DDPF_RGB)
    DWORD dwFourCC;         // +0x08
    DWORD dwRGBBitCount;    // +0x0c
    DWORD dwRBitMask;       // +0x10
    DWORD dwGBitMask;       // +0x14
    DWORD dwBBitMask;       // +0x18
    DWORD dwRGBAlphaBitMask;  // +0x1c
};
VALIDATE_SIZE(DdPixelFormat, 0x20);
// C linkage, as the Windows library that provides it exports it (htmlhelp.lib, ddraw.lib or dsound.lib).
extern "C" long __stdcall DirectDrawCreate(void* guid, DirectDraw** directDraw, void* outer);  // DDRAW.DLL
// DD_OK and the four results the render system lets pass
#define DD_ACCEPTABLE(hr) ((DWORD)(hr) == 0 || (DWORD)(hr) == 0x88760096 || (DWORD)(hr) == 0x887601ae || \
                           (DWORD)(hr) == 0x8876024b || (DWORD)(hr) == 0x887601c2)

extern DirectDraw* g_directDraw;     // Creatures2.exe 0x00480450 the render system's DirectDraw (NULL until it is set up)
extern DdSurface* g_renderPrimary;   // Creatures2.exe 0x0048045c the render system's screen surface
extern DdClipper* g_renderClipper;   // Creatures2.exe 0x00480460 its clipper (set to the presenting window)
extern int g_pixelFormat;            // Creatures2.exe 0x00480458 the screen's pixel format: 1 RGB 555, 2 RGB 565 (also in src/image.h)
extern int g_value480454;            // Creatures2.exe 0x00480454 the world ticks once InitRenderSystem is done (also in src/sfc_doc.h)
extern int g_renderTargetCount;  // Creatures2.exe 0x00480464 live render targets
extern long g_renderResult;      // Creatures2.exe 0x00480448 the last DirectDraw result
extern int g_renderErrorLine;    // Creatures2.exe 0x0048044c the RenderSystem.h line of the last failure
extern char g_renderErrorFile[];  // Creatures2.exe 0x00480238 its file
// thrown by the render system (ThrowLastError): the message, by value (0x400 bytes)
class CRenderException {  // TypeDescriptor Creatures2.exe 0x00471588
public:
    char m_message[0x400];
};
// Creatures2.exe 0x00446790 the last render error shown (message box), written to the registry ("Last Error"), autosaving and drawing
// stopped, then a CRenderException with the message thrown (a CMemoryException meanwhile is reported instead)
void __cdecl ThrowLastError();
void __cdecl GetRenderErrorText(long result, char* text);  // Creatures2.exe 0x00445a20 the DDERR_ / C2ERR_ name of a result
// Shutdown: frees every DirectDraw object the render system holds.
// Creatures2.exe 0x00448650 the cursor sprite surfaces, the screen (while render targets are live), the clipper and DirectDraw released
void __cdecl ReleaseRenderSystem();
// Called when the application exits.
// Creatures2.exe 0x00449060 (SFCApp's exit) ReleaseRenderSystem (a tail call)
void __cdecl ShutdownDisplay();
// the gallery conversion between RGB 555 (1) and RGB 565 (2) (RenderSystem.cpp), with a progress dialog
class CProgressDialog;
extern CProgressDialog* g_progressDialog;  // Creatures2.exe 0x00480468 the conversion's progress dialog (NULL: none shown)
extern const char* g_conversionDataKey;    // Creatures2.exe 0x004736ec "Conversion Data": the file being converted (cleared when done)
// Creatures2.exe 0x004479d0 the gallery file's pixels converted in place (mapped) from one format to the other when its header (bit 0:
// RGB 565) says it is not in the wanted one; FALSE when it cannot be opened or mapped. (The callers pass a fourth
// argument, unused.)
BOOL __cdecl ConvertGalleryPixels(LPCSTR path, int from, int to);
// Creatures2.exe 0x00447870 the gallery file converted to the format when it is in the other one, a copy kept in backup first and the
// registry's "Conversion Data" naming it meanwhile; TRUE (a fourth argument is passed on, unused)
BOOL __cdecl ConvertGalleryFile(LPCSTR path, LPCSTR backup, int to);
void __cdecl ShowConversionProgress();   // Creatures2.exe 0x004483f0 the progress dialog created (modeless, topmost)
void __cdecl CloseConversionProgress();  // Creatures2.exe 0x004484c0 the progress dialog destroyed
// Creatures2.exe 0x00447ca0 DirectDraw, the screen surface and its clipper set up for the main window, the screen's pixel format
// (g_pixelFormat, the bubble colours) taken; when it differs from the registry's "Display Type" (default RGB 565) the
// images directory's galleries are converted to it (an interrupted conversion's file restored from Tmp.s16 first).
// Then the type is stored and the world may tick (g_value480454); FALSE on failure
BOOL __cdecl InitRenderSystem();

// One window's off-screen drawing surface, plus the GDI state for the map overlay drawn on top of it.
class RenderTarget {
public:
    HWND m_window;       // +0x00
    DdSurface* m_surface;  // +0x04 the window's back surface (ViewCamera::Update locks it to draw)
    int m_pitch;         // +0x08 pixels per row while it is locked (the locked pitch / 2)
    WORD* m_bits;        // +0x0c the locked pixels (RGB 555 / 565)
    HBRUSH m_brush;      // +0x10 the overlay's brush and pen (BeginOverlay / EndOverlay)
    HGDIOBJ m_oldBrush;  // +0x14
    HGDIOBJ m_pen;       // +0x18 (an HPEN)
    HGDIOBJ m_oldPen;    // +0x1c
    HDC m_dc;            // +0x20 the window's DC while the overlay is drawn
    RenderTarget() {}                // Creatures2.exe 0x00407870 empty (folded with Dendrite's)
    ~RenderTarget();                 // Creatures2.exe 0x00446de0 g_renderTargetCount down; the surface released
    // Creatures2.exe 0x004468f0 the window's back surface (system memory, its client size); the first target also clears "Last Error",
    // sets up the render system (InitRenderSystem), publishes the screen to the cursor sprite and creates its two 64 x 64
    // surfaces (colour-keyed, cleared). FALSE on failure
    BOOL Create(HWND window);
    // Creatures2.exe 0x00446e10 the surface released and created again (system memory) at the window's client size; TRUE without
    // DirectDraw, FALSE on failure (Release's reference count is checked as a result)
    BOOL Resize();
    // Creatures2.exe 0x004484e0 the rectangle of the surface written to the file row by row (16-bit pixels); FALSE on failure
    BOOL WriteRect(CFile* file, RECT* rect);
    // Creatures2.exe 0x00446f60 the screen filled with the colour (Update's flash; only globals used). A lost screen is restored, the
    // fill retried and the cursor sprite's surfaces restored and the sprite drawn again; TRUE on DD_OK / 0x88760096
    BOOL Flash(DWORD colour);
    // Creatures2.exe 0x00447390 the surface onto the window's client area of the screen (the clipper set to the window first), the
    // surfaces restored as Flash when the screen was lost; FALSE on failure
    BOOL PresentWindow();
    BOOL PresentRect(RECT* rect);    // Creatures2.exe 0x004475f0 the rectangle of the surface onto the same place in the window; as PresentWindow
    // the GDI overlay (cyan pen and brush on the window's DC): Begin / End select and release them
    void BeginOverlay();             // Creatures2.exe 0x004470e0
    void EndOverlay();               // Creatures2.exe 0x004472e0
    // Creatures2.exe 0x00447140 the world rectangle's outline when it overlaps the view (both wrapped when more than half a world apart):
    // TRUE when drawn
    BOOL OutlineRect(RECT view, RECT rect);
    void MoveTo(POINT* origin, POINT* point);  // Creatures2.exe 0x00447260 both wrapped when half a world apart, then MoveToEx
    void LineTo(POINT origin, int x, int y);   // Creatures2.exe 0x00447230 LineTo(x - origin.x, y - origin.y)
    void OutlineRectOnce(RECT* rect, RECT* view);  // Creatures2.exe 0x00447330 BeginOverlay, OutlineRect, EndOverlay
};
VALIDATE_SIZE(RenderTarget, 0x24);
VALIDATE_OFFSET(RenderTarget, m_surface, 0x04);
VALIDATE_OFFSET(RenderTarget, m_pitch, 0x08);
VALIDATE_OFFSET(RenderTarget, m_bits, 0x0c);
VALIDATE_OFFSET(RenderTarget, m_dc, 0x20);
