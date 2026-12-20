// Minimal stand-in for the MFC 4.2 afxwin.h geometry types (CSize, CRect) used by EcologyKit's graph and map code, all inline as in afxwin1.inl. Like mfc_min.h this is
// NOT the MFC header: only the members the reconstructed code uses. Kept apart from mfc_min.h / mfc_app.h because SIZE,
// PtInRect and SetRectEmpty are not in every test harness's fake <windows.h> (only behavior-test/fake_win's).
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
    void NormalizeRect();  // ordinal 4317 (used by CEcologySheet::ReadRooms)
    operator LPRECT() { return this; }
    operator const RECT*() const { return this; }
};

#ifdef _MSC_VER
// MSVC-ABI builds (the XP trace replay): afxwin1.inl's body (declared out of line in mfc_min.h; here, after CSize)
inline CSize CDC::GetOutputTextExtent(const CString& str) const { CSize size; ::GetTextExtentPoint32A(m_hDC, str, str.GetLength(), &size); return size; }  // afxwin1.inl (SIZE then CSize(size); this CSize has no constructor)
#endif
