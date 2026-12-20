// Creatures 2 image (one sprite frame).
//
// CImage is one picture: a block of 16-bit pixels belonging to a gallery (a sprite file holding many frames; see
// src/gallery.h). Most images are loaded from their gallery's file only when first drawn, and kept in a cache of
// about four million pixels; when the cache is full the least recently used image is unloaded. Some images own a
// plain buffer instead (bit 1 of m_flags), for pictures the game draws into itself, such as the blackboards.
//
// This header also declares the low-level pixel blitters, the text drawing helpers and the 16-bit colour packers
// used across the renderer. Members are in src/image.cpp (and src/pixel.cpp, src/blackboard.cpp); the
// DECLARE_SERIAL members are written out by hand. It is a 0x1c byte saved (serialised) object.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class RenderTarget;
class CGallery;

extern int g_imageCount;   // 0x00482c90 number of loaded images
extern int g_imagePixels;  // 0x00482c94 pixels held by the loaded images

// One sprite frame: size, place in its gallery's file, and (when loaded) its pixels.
class CImage : public CObject {  // vtable 0x00466c94, CRuntimeClass 0x00474e78
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x004597b0
    static const CRuntimeClass classCImage;           // 0x00474e78 (schema 0x80000001; its _GetBaseClass, 0x0044b0d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00459810

    CGallery* m_gallery;  // +0x04  the gallery the image belongs to (0 when constructed; its file holds the pixels)
    BYTE m_flags;       // +0x08  bit 0: loaded (counted in g_imageCount), bit 1: the buffer is owned plainly,
                        //        bit 2: pinned (never unloaded by FreeImageMemory)
    void* m_data;       // +0x0c  the pixel buffer
    WORD m_dim10;       // +0x10  width in pixels
    WORD m_dim12;       // +0x12  height; m_dim10 * m_dim12 pixels are counted in g_imagePixels
    DWORD m_field14;    // +0x14  where the pixels start in the gallery's file (0: none)
    DWORD m_field18;    // +0x18  use stamp: g_imageStamp at the last Lock (the cache unloads the lowest first)

    CImage();                                         // 0x0045a320
    virtual ~CImage();                                // vtable +0x04 (scalar deleting 0x00459dc0), body 0x0045a370
    // (class 146) 0x0045a410, vtable +0x08: the gallery (m_gallery), m_flags, the two WORDs as DWORDs, m_field14; loading reads
    // the WORDs as DWORDs over the next field (sic), clears m_field18 and the loaded bit, and allocates the pixels when bit 1.
    // ORIGINAL QUIRK: the DWORD loads overwrite m_dim12 and the low half of m_field14 with spare bytes, but both are
    // then read again in order, so the end result is right.
    virtual void Serialize(CArchive& ar);
    void Release();                                   // 0x0045a3e0
    void Unload();                                    // 0x0045a9d0
    BOOL Lock();                                      // 0x0041cb30 the pixels are loaded (stamps the use count)
    // RenderSystem.h's drawers (each with Lock inlined; nothing is drawn when it fails): the image at world (x, y) into
    // the target, placed against the view (a world rectangle) and clipped to it (see DrawPixelsMasked)
    void DrawMasked(RenderTarget* target, int x, int y, const RECT* view);                   // 0x0041c210 zero pixels skipped
    void Draw(RenderTarget* target, int x, int y, const RECT* view);                         // 0x0041c5a0 every pixel
    void DrawMaskedAt(RenderTarget* target, int x, int y, const RECT* view, int dx, int dy); // 0x0041c860 (dx, dy) further
    // 0x0045a7e0 Lock inlined (nothing when it fails), then every pixel replaced by its entry in the colour table (the
    // creature's tint)
    void Recolour(const WORD* lut);
    // 0x0045a5c0 Lock inlined (nothing when it fails), then the text drawn into the pixels at (x, y), unclipped: each
    // glyph is 6 x 12 pixels of colour indexes (0 paper, 1 ink, 2 shade) and advances x by its width + 1; a '\n' goes
    // 12 rows down, back to the first x.
    // ORIGINAL BUG: nothing is clipped, so text that runs past the right edge spills onto the next rows and text
    // that runs past the bottom writes beyond the end of the pixel buffer. Callers have to keep the text inside.
    void DrawText(int x, int y, const BYTE* text, WORD paper, WORD ink, WORD shade);
};
extern int g_pixelFormat;  // 0x00480458 the screen's pixel format: 1 RGB 555, 2 RGB 565
WORD __cdecl ToPixel555(DWORD rgb);  // 0x004395b0 an 0x00bbggrr colour as a 555 pixel (src/pixel.cpp)
WORD __cdecl ToPixel565(DWORD rgb);  // 0x004395e0 an 0x00bbggrr colour as a 565 pixel (src/pixel.cpp)
// 0x00440be0 (src/blackboard.cpp; an inline helper of an image's pixel buffer, Ghidra's this = the image's m_data): the
// rectangle of a `pitch` pixels wide buffer gets the colour; TRUE
// __thiscall: the original passes `pixels` (the image's pixel pointer field) in ECX and pops the rest (ret N)
BOOL __thiscall FillPixels(void** pixels, const RECT* rect, WORD colour, int pitch);
// RenderSystem.h's pixel block drawers (Ghidra's this = an image's m_data, its width and height passed): the width x
// height pixels at world (x, y) go into the target at (x - view.left, y - view.top), moved by a world width when more than
// half a world away; clipped to the view less its last column and row (sic); nothing when the view is empty
void __thiscall DrawPixelsMasked(void** pixels, RenderTarget* target, int x, int y, int width, int height, const RECT* view);  // 0x0041bef0 zero pixels skipped
void __thiscall DrawPixelsAt(void** pixels, RenderTarget* target, int x, int y, int width, int height, const RECT* view, int dx,
                  int dy);  // 0x0041c080 every pixel, (dx, dy) further into the target
// 0x0041c4d0 the width x height pixels read from the file into *pixels: TRUE when anything was read; a file exception is
// recorded as a render error and FALSE
BOOL __thiscall ReadPixels(void** pixels, CFile* file, int width, int height);
void __cdecl ThrowLastError();       // 0x00446790 reports the last file error and throws (declared only)
// the font: 256 glyphs of 6 x 12 colour indexes (the buffer FreeImageCache frees) and their widths
extern BYTE* g_fontGlyphs;     // 0x00482c60
extern WORD g_fontWidths[256];  // 0x00482a60
// 0x0045ab20 the text's width in pixels up to its end or a '|' (each character its width + 1; _mbsinc steps)
short __cdecl TextWidth(const BYTE* text);
VALIDATE_SIZE(CImage, 0x1c);
VALIDATE_OFFSET(CImage, m_gallery, 0x04);
VALIDATE_OFFSET(CImage, m_flags, 0x08);
VALIDATE_OFFSET(CImage, m_data, 0x0c);
VALIDATE_OFFSET(CImage, m_dim10, 0x10);
VALIDATE_OFFSET(CImage, m_dim12, 0x12);
VALIDATE_OFFSET(CImage, m_field14, 0x14);
VALIDATE_OFFSET(CImage, m_field18, 0x18);
