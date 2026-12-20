// NornVerter.exe's copy of the Creatures2.exe dialog with a tiled bitmap background: loads m_path as a Dib, tints it
// with COLOR_BTNFACE and tiles it on WM_ERASEBKGND. In Creatures2.exe it is the base of CPlaceDlg and the other
// dialogs. NornVerter.exe links only its two message handlers (src/bitmap_dialog.cpp); the other addresses are
// Creatures2.exe's.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

class CBitmapDialog : public CDialog {  // vtable Creatures2.exe 0x00463744, RTTI .?AVCBitmapDialog@@ (no DECLARE_DYNAMIC), 0x94 bytes
public:
    HBITMAP m_hBackground;   // +0x60 the tiled bitmap (m_dib's after OnInitDialog)
    Dib m_dib;               // +0x64
    int m_tileWidth;         // +0x84 x step and BitBlt width; SetBackground stores BITMAP::bmHeight here
    int m_tileHeight;        // +0x88 y step and BitBlt height; SetBackground stores BITMAP::bmWidth here
    HGDIOBJ m_hBrush;        // +0x8c GetStockObject(NULL_BRUSH), set by OnInitDialog
    CString m_path;          // +0x90 the .bmp file

    CBitmapDialog(UINT nIDTemplate, LPCSTR path, CWnd* pParentWnd);  // Creatures2.exe 0x00406900
    virtual ~CBitmapDialog();                                        // Creatures2.exe 0x004069b0 (scalar deleting destructor Creatures2.exe 0x00406990)
    virtual const AFX_MSGMAP* GetMessageMap() const;                 // Creatures2.exe 0x0045af30, vtable +0x30
    virtual BOOL OnInitDialog();                                     // Creatures2.exe 0x00406a10
    void SetBackground(HBITMAP hBitmap);                             // Creatures2.exe 0x00406ac0
    BOOL OnEraseBkgnd(CDC* pDC);                                     // 0x004024c0 (WM_ERASEBKGND, AfxSig_bD)
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);         // 0x00402640 (WM_CTLCOLOR, AfxSig_hDWw)

    static const AFX_MSGMAP messageMap;                              // 0x004164e0
};
VALIDATE_SIZE(CBitmapDialog, 0x94);
VALIDATE_OFFSET(CBitmapDialog, m_hBackground, 0x60);
VALIDATE_OFFSET(CBitmapDialog, m_dib, 0x64);
VALIDATE_OFFSET(CBitmapDialog, m_tileWidth, 0x84);
VALIDATE_OFFSET(CBitmapDialog, m_hBrush, 0x8c);
VALIDATE_OFFSET(CBitmapDialog, m_path, 0x90);
