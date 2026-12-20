// Creatures 2 "better bitmap".
//
// An MFC CBitmap that remembers its own size and can draw itself onto a device context, either as it is or with
// the colour of its top-left pixel treated as transparent. Transparency uses a one-bit mask made the first time it
// is needed. It belongs to the small user-interface library linked at the bottom of the executable; the status bar
// panes draw their icons with it.
//
// Member functions are in src/better_bitmap.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A bitmap with cached width/height and opaque or colour-keyed drawing.
class CBetterBitmap : public CBitmap {  // vtable 0x00463064 (GetRuntimeClass is CBitmap's: no DECLARE_DYNAMIC), 0x14 bytes
public:
    int m_width;     // +0x08 0 until measured (GetObject on m_hObject)
    int m_height;    // +0x0c
    HBITMAP m_mask;  // +0x10 the transparency mask, NULL until CreateMask

    CBetterBitmap();                                            // 0x00401f00 everything 0
    // vtable +0x04 (scalar deleting 0x00401f50), body 0x00401f70: the mask deleted, then ~CGdiObject's DeleteObject
    virtual ~CBetterBitmap();
    // The two Draw overloads in this order: the MSVC ABI groups a class's overloaded virtuals in reverse declaration
    // order, which puts Draw(CDC*) at +0x14 and Draw(HDC) at +0x18, as in the exe. The other order (until 2026-12-14,
    // static_vcalls.py) gave Draw(CDC*)'s own call to Draw(HDC) the slot +0x14: itself, so a rebuilt game recursed.
    // RECONSTRUCTION NOTE: the declaration order above is deliberate; do not swap the two overloads.
    // vtable +0x18 0x00402050 opaque: a memory DC with the bitmap selected, BitBlt SRCCOPY at (x, y); else DrawTransparent
    virtual void Draw(HDC dc, int x, int y, BOOL transparent);
    // vtable +0x14 0x00401f20 Draw(HDC) on the CDC's m_hDC (NULL for no CDC)
    virtual void Draw(CDC* dc, int x, int y, BOOL transparent);
    virtual int GetWidth();   // vtable +0x1c 0x00401fd0 GetObject fills both sizes while either is 0
    virtual int GetHeight();  // vtable +0x20 0x00402010
    // 0x004020e0 the 1 bit mask: the top-left pixel's colour as the background, the bitmap blitted onto it
    void CreateMask(HDC dc);
    // 0x004021a0 the mask made when missing; the background at (x, y) copied, the bitmap and mask combined over it (SRCINVERT,
    // SRCAND, SRCINVERT), the result blitted back
    void DrawTransparent(HDC dc, int x, int y);
};
VALIDATE_SIZE(CBetterBitmap, 0x14);
VALIDATE_OFFSET(CBetterBitmap, m_width, 0x08);
VALIDATE_OFFSET(CBetterBitmap, m_mask, 0x10);
