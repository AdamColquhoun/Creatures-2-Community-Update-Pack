// MFC 4.2 afxwin.h geometry types (CSize, CRect) and CDC::GetTextExtent, all inline as in afxwin1.inl. Shared with the
// other executables; Launcher.exe uses them in the splash dialog, the tiled tab control and the World Switcher. Like
// mfc_min.h this is NOT the MFC header: only the members the reconstructed code uses. Kept apart from mfc_min.h / mfc_app.h because SIZE,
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
    void NormalizeRect();  // ordinal 4317 (EcologyKit: CEcologySheet::ReadRooms)
    // afxwin1.inl (GraveyardKit: CGraveWnd::Create); CRect = CRect stays the implicit member-wise copy
    void operator=(const RECT& srcRect) { ::CopyRect(this, &srcRect); }
    // afxwin1.inl (GraveyardKit: CGraveWnd::OnPaint): a copy moved by the point
    CRect operator+(POINT point) const { CRect rect(*this); ::OffsetRect(&rect, point.x, point.y); return rect; }
    operator LPRECT() { return this; }
    operator const RECT*() const { return this; }
};

// afxwin1.inl (used by CSplashDlg::SetVersionText): measured on the attribute DC
inline CSize CDC::GetTextExtent(const CString& str) const
{
    CSize size;
    ::GetTextExtentPoint32(m_hAttribDC, str, str.GetLength(), &size);
    return size;
}
