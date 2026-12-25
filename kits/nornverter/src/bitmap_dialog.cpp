// NornVerter.exe's copy of the Creatures2.exe dialog with a tiled bitmap background: the converter dialog's base,
// which paints the tiled picture behind the controls. Class declaration: src/bitmap_dialog.h.
// Its message map expanded (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: Creatures2.exe 0x00406990 scalar
// deleting destructor.
#include <windows.h>
#include <stdlib.h>
#include "bitmap_dialog.h"
#include "kit.h"

// RE_CLASS(CBitmapDialog)
// (not linked into NornVerter.exe: CBitmapDialog, Creatures2.exe 0x00406900)
// (not linked into NornVerter.exe: ~CBitmapDialog, Creatures2.exe 0x004069b0)
// (not linked into NornVerter.exe: GetMessageMap, Creatures2.exe 0x0045af30)
// (not linked into NornVerter.exe: OnInitDialog, Creatures2.exe 0x00406a10)
// (not linked into NornVerter.exe: SetBackground, Creatures2.exe 0x00406ac0)
// RE_HOOK(OnEraseBkgnd, 0x004024c0)
// RE_HOOK(OnCtlColor, 0x00402640)

static const AFX_MSGMAP* __stdcall CBitmapDialog_GetBaseMessageMap()  // 0x004095c0 (shared)
{
    return &CDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CBitmapDialog_messageEntries[] = {
    {WM_CTLCOLOR, 0, 0, 0, 4, (AFX_PMSG)(HBRUSH (CWnd::*)(CDC*, CWnd*, UINT))(HBRUSH (CBitmapDialog::*)(CDC*, CWnd*, UINT))&CBitmapDialog::OnCtlColor},
    {WM_ERASEBKGND, 0, 0, 0, 1, (AFX_PMSG)(BOOL (CWnd::*)(CDC*))(BOOL (CBitmapDialog::*)(CDC*))&CBitmapDialog::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBitmapDialog::messageMap = {&CBitmapDialog_GetBaseMessageMap, CBitmapDialog_messageEntries};

// Tiles the background bitmap over the whole client area (nothing is drawn when there is no bitmap).
// 0x004024c0
BOOL CBitmapDialog::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (m_hBackground == NULL || pDC == NULL || m_tileWidth <= 0 || m_tileHeight <= 0) {
        return FALSE;
    }
    HDC hdc = pDC->m_hDC;
    HDC hMemDC = ::CreateCompatibleDC(hdc);
    if (hMemDC == NULL) {
        return FALSE;
    }
    memDC.Attach(hMemDC);
    CGdiObject* pBitmap = CGdiObject::FromHandle(m_hBackground);
    HGDIOBJ hBitmap = (pBitmap == NULL) ? (HGDIOBJ)NULL : pBitmap->m_hObject;
    CGdiObject* pOld = CDC::SelectGdiObject(memDC.m_hDC, hBitmap);
    RECT rect;
    ::GetClientRect(m_hWnd, &rect);
    int y = 0;
    if (0 < rect.bottom - rect.top) {
        do {
            int x = 0;
            if (0 < rect.right - rect.left) {
                do {
                    ::BitBlt(pDC->m_hDC, x, y, m_tileWidth, m_tileHeight, memDC.m_hDC, 0, 0, SRCCOPY);
                    x += m_tileWidth;
                } while (x < rect.right - rect.left);
            }
            y += m_tileHeight;
        } while (y < rect.bottom - rect.top);
    }
    HGDIOBJ hOld = NULL;
    if (pOld != NULL) {
        hOld = pOld->m_hObject;
    }
    CDC::SelectGdiObject(memDC.m_hDC, hOld);
    return TRUE;
}

// Makes control text transparent so the background shows through.
// 0x00402640
// NornVerter.exe draws the controls' text transparently over the tiled background, on the dialog's own brush
// (Creatures2.exe passes the message to CDialog)
HBRUSH CBitmapDialog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (pDC != NULL)
        pDC->SetBkMode(TRANSPARENT);
    return (HBRUSH)m_hBrush;
}
