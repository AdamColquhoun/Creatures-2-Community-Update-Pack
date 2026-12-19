// MFC 4.2 afxwin.h geometry types CSize and CRect (shared by every kit), all inline as in afxwin1.inl. Like mfc_min.h
// this is NOT the MFC header: only the members the reconstructed code uses. Kept apart from mfc_min.h / mfc_app.h
// because SIZE, PtInRect and SetRectEmpty are not in every test harness's fake <windows.h> (only behavior-test/fake_win's).
#pragma once
#include "mfc_app.h"

struct CSize : public tagSIZE {};

struct CRect : public tagRECT {
    CRect() {}
    CRect(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
    CRect(POINT point, SIZE size) { left = point.x; top = point.y; right = left + size.cx; bottom = top + size.cy; }
    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
    BOOL IsRectNull() const { return left == 0 && right == 0 && top == 0 && bottom == 0; }
    BOOL PtInRect(POINT point) const { return ::PtInRect(this, point); }
    void SetRectEmpty() { ::SetRectEmpty(this); }
    void NormalizeRect();  // ordinal 4317 (used by EcologyKit's CEcologySheet::ReadRooms)
    operator LPRECT() { return this; }
    operator const RECT*() const { return this; }
};
