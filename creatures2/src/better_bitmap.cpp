// Creatures 2 "better bitmap": a CBitmap that caches its size and can draw itself with a transparent colour.
// The class description is in src/better_bitmap.h.
// RE_HOOK(CBetterBitmap, 0x00401f00)
// RE_HOOK(~CBetterBitmap, 0x00401f70)
// RE_HOOK(Draw, 0x00401f20)
// RE_HOOK(Draw, 0x00402050)
// RE_HOOK(GetWidth, 0x00401fd0)
// RE_HOOK(GetHeight, 0x00402010)
// RE_HOOK(CreateMask, 0x004020e0)
// RE_HOOK(DrawTransparent, 0x004021a0)
#include <windows.h>
#include "better_bitmap.h"

// Starts with no size measured and no transparency mask.
// 0x00401f00
CBetterBitmap::CBetterBitmap()
{
    m_width = 0;
    m_height = 0;
    m_mask = NULL;
}

// Frees the transparency mask; the bitmap itself is freed by the CGdiObject base destructor.
// 0x00401f70
CBetterBitmap::~CBetterBitmap()
{
    if (m_mask != NULL) {
        ::DeleteObject(m_mask);
    }
}

// MFC convenience form: draws onto the CDC's Windows device context (or a NULL DC when there is no CDC).
// 0x00401f20
void CBetterBitmap::Draw(CDC* dc, int x, int y, BOOL transparent)
{
    Draw(dc != NULL ? dc->m_hDC : (HDC)NULL, x, y, transparent);
}

// Draws the bitmap with its top-left corner at (x, y). Opaque drawing is a straight copy; transparent drawing goes
// through DrawTransparent.
// 0x00402050
void CBetterBitmap::Draw(HDC dc, int x, int y, BOOL transparent)
{
    if (!transparent) {
        HDC memory = CreateCompatibleDC(dc);
        HGDIOBJ old = SelectObject(memory, m_hObject);
        const int height = GetHeight();
        const int width = GetWidth();
        BitBlt(dc, x, y, width, height, memory, 0, 0, SRCCOPY);
        SelectObject(memory, old);
        DeleteDC(memory);
        return;
    }
    DrawTransparent(dc, x, y);
}

// Returns the bitmap's width, asking Windows for both sizes the first time (while either is still 0).
// 0x00401fd0
// ORIGINAL QUIRK: GetObject's result is not checked. With no bitmap attached it fails, and the uninitialised BITMAP on
// the stack is copied into m_width / m_height (seen on real XP in session 78: 0x0d and 0xe1602000). GetHeight the same.
int CBetterBitmap::GetWidth()
{
    if (m_width == 0 || m_height == 0) {
        BITMAP bm;
        GetObject(m_hObject, sizeof bm, &bm);
        m_width = bm.bmWidth;
        m_height = bm.bmHeight;
    }
    return m_width;
}

// Returns the bitmap's height; same lazy measuring as GetWidth (and the same unchecked GetObject).
// 0x00402010
int CBetterBitmap::GetHeight()
{
    if (m_width == 0 || m_height == 0) {
        BITMAP bm;
        GetObject(m_hObject, sizeof bm, &bm);
        m_width = bm.bmWidth;
        m_height = bm.bmHeight;
    }
    return m_height;
}

// Builds the one-bit transparency mask. Blitting a colour bitmap to a monochrome one turns pixels that match the
// source's background colour white and everything else black, so setting the background colour to the top-left
// pixel makes that colour the transparent one.
// 0x004020e0
void CBetterBitmap::CreateMask(HDC dc)
{
    if (m_mask != NULL) {
        ::DeleteObject(m_mask);
    }
    HDC maskDC = CreateCompatibleDC(dc);
    HDC imageDC = CreateCompatibleDC(dc);
    int height = GetHeight();
    int width = GetWidth();
    m_mask = CreateBitmap(width, height, 1, 1, NULL);
    HGDIOBJ oldMask = SelectObject(maskDC, m_mask);
    HGDIOBJ oldImage = SelectObject(imageDC, m_hObject);
    SetBkColor(imageDC, GetPixel(imageDC, 0, 0));
    height = GetHeight();  // RECONSTRUCTION NOTE: sizes fetched again, as in the original
    width = GetWidth();
    BitBlt(maskDC, 0, 0, width, height, imageDC, 0, 0, SRCCOPY);
    SelectObject(maskDC, oldMask);
    SelectObject(imageDC, oldImage);
    DeleteDC(maskDC);
    DeleteDC(imageDC);
}

// Draws the bitmap at (x, y) with its transparent colour showing what is already on the screen. The screen area is
// copied into an off-screen bitmap, the image and mask are combined over it there with the classic XOR / AND / XOR
// trick, and the result is copied back in one go (which avoids flicker).
// 0x004021a0
void CBetterBitmap::DrawTransparent(HDC dc, int x, int y)
{
    if (m_mask == NULL) {
        CreateMask(dc);
    }
    const int width = GetWidth();
    const int height = GetHeight();
    HDC backDC = CreateCompatibleDC(dc);
    const BYTE bits = (BYTE)GetDeviceCaps(dc, BITSPIXEL);
    HBITMAP back = CreateBitmap(width, height, (BYTE)GetDeviceCaps(dc, PLANES), bits, NULL);
    HGDIOBJ oldBack = SelectObject(backDC, back);
    BitBlt(backDC, 0, 0, width, height, dc, x, y, SRCCOPY);
    HDC imageDC = CreateCompatibleDC(dc);
    HGDIOBJ oldImage = SelectObject(imageDC, m_hObject);
    HDC maskDC = CreateCompatibleDC(dc);
    HGDIOBJ oldMask = SelectObject(maskDC, m_mask);
    SetBkColor(backDC, RGB(255, 255, 255));
    BitBlt(backDC, 0, 0, width, height, imageDC, 0, 0, SRCINVERT);  // background XOR image
    BitBlt(backDC, 0, 0, width, height, maskDC, 0, 0, SRCAND);      // mask: keep only where transparent
    BitBlt(backDC, 0, 0, width, height, imageDC, 0, 0, SRCINVERT);  // XOR again: image where opaque, background elsewhere
    BitBlt(dc, x, y, width, height, backDC, 0, 0, SRCCOPY);
    SelectObject(backDC, oldBack);
    SelectObject(imageDC, oldImage);
    SelectObject(maskDC, oldMask);
    ::DeleteObject(back);
    DeleteDC(backDC);
    DeleteDC(imageDC);
    DeleteDC(maskDC);
}
