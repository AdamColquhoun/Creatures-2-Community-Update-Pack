// NornVerter.exe's version of the Creatures2.exe image (one sprite frame): a 0x18 byte saved frame of a gallery (Creatures2.exe's
// is 0x1c and owns a pixel buffer). Members are in src/image.cpp; the DECLARE_SERIAL members are written out. The free
// declarations after the class are Creatures2.exe module interfaces other headers still name (not linked into
// NornVerter.exe).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class RenderTarget;
class CGallery;

extern int g_imageCount;   // Creatures2.exe 0x00482c90 number of loaded images
extern int g_imagePixels;  // Creatures2.exe 0x00482c94 pixels held by the loaded images

class CImage : public CObject {  // vtable 0x00417058 (GetRuntimeClass, deleting destructor 0x0040fe40, Serialize), CRuntimeClass 0x0041ad50
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();         // 0x0040faa0
    static const CRuntimeClass classCImage;           // 0x0041ad50 (schema 0x80000001; its _GetBaseClass returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040fb00

    // NornVerter.exe's frame is 0x18 bytes: no pixel buffer (Creatures2.exe's m_data at +0x0c), every later field 6 bytes
    // earlier (the names stay Creatures2.exe's)
    CGallery* m_gallery;  // +0x04  the gallery the image belongs to (0 when constructed)
    enum { LOADED = 1 };  // m_flags bit 0
    BYTE m_flags;         // +0x08  bit 0: loaded (cleared by loading)
    WORD m_dim10;         // +0x0a  width (Creatures2.exe +0x10)
    WORD m_dim12;         // +0x0c  height (Creatures2.exe +0x12)
    DWORD m_field14;      // +0x10  (Creatures2.exe +0x14)
    DWORD m_field18;      // +0x14  0 when loaded (Creatures2.exe +0x18)

    CImage();                                         // 0x0040fea0
    // the destructor is implicit (0x0040dec0, shared: only CObject's vtable is restored)
    // 0x0040fec0, vtable +0x08: the gallery (m_gallery), m_flags, the two WORDs as DWORDs, m_field14; loading reads the WORDs
    // as DWORDs over the next field (sic), then clears m_field18 and the loaded bit (Creatures2.exe also allocates the pixels)
    virtual void Serialize(CArchive& ar);
};
extern int g_pixelFormat;  // Creatures2.exe 0x00480458 the screen's pixel format: 1 RGB 555, 2 RGB 565
WORD __cdecl ToPixel555(DWORD rgb);  // Creatures2.exe 0x004395b0 an 0x00bbggrr colour as a 555 pixel (src/pixel.cpp)
WORD __cdecl ToPixel565(DWORD rgb);  // Creatures2.exe 0x004395e0 an 0x00bbggrr colour as a 565 pixel (src/pixel.cpp)
// Creatures2.exe 0x00440be0 (src/blackboard.cpp; an inline helper of an image's pixel buffer, Ghidra's this = the image's m_data): the
// rectangle of a `pitch` pixels wide buffer gets the colour; TRUE
BOOL FillPixels(void** pixels, const RECT* rect, WORD colour, int pitch);
// RenderSystem.h's pixel block drawers (Ghidra's this = an image's m_data, its width and height passed): the width x
// height pixels at world (x, y) go into the target at (x - view.left, y - view.top), moved by a world width when more than
// half a world away; clipped to the view less its last column and row (sic); nothing when the view is empty
void DrawPixelsMasked(void** pixels, RenderTarget* target, int x, int y, int width, int height, const RECT* view);  // Creatures2.exe 0x0041bef0 zero pixels skipped
void DrawPixelsAt(void** pixels, RenderTarget* target, int x, int y, int width, int height, const RECT* view, int dx,
                  int dy);  // Creatures2.exe 0x0041c080 every pixel, (dx, dy) further into the target
// Creatures2.exe 0x0041c4d0 the width x height pixels read from the file into *pixels: TRUE when anything was read; a file exception is
// recorded as a render error and FALSE
BOOL ReadPixels(void** pixels, CFile* file, int width, int height);
void __cdecl ThrowLastError();       // Creatures2.exe 0x00446790 reports the last file error and throws (declared only)
// the font: 256 glyphs of 6 x 12 colour indexes (the buffer FreeImageCache frees) and their widths
extern BYTE* g_fontGlyphs;     // Creatures2.exe 0x00482c60
extern WORD g_fontWidths[256];  // Creatures2.exe 0x00482a60
// Creatures2.exe 0x0045ab20 the text's width in pixels up to its end or a '|' (each character its width + 1; _mbsinc steps)
short __cdecl TextWidth(const BYTE* text);
VALIDATE_SIZE(CImage, 0x18);
VALIDATE_OFFSET(CImage, m_gallery, 0x04);
VALIDATE_OFFSET(CImage, m_flags, 0x08);
VALIDATE_OFFSET(CImage, m_dim10, 0x0a);
VALIDATE_OFFSET(CImage, m_dim12, 0x0c);
VALIDATE_OFFSET(CImage, m_field14, 0x10);
VALIDATE_OFFSET(CImage, m_field18, 0x14);
