// Creatures2.exe dialog with a tiled bitmap background (CBitmapDialog).
//
// The base class of the game's own dialogs (the About box, Tip of the Day, the place-name and progress dialogs). It
// loads a .bmp file (normally wallpaper.bmp from the game's image directory), tints it towards the Windows button-face
// colour so it suits the user's colour scheme, and tiles it over the dialog background. Members are in
// src/bitmap_dialog.cpp. Derived classes: CPlaceDlg, CProgressDialog, CTipDlg, CVersionDlg.
//
// Technical notes: loads m_path as a Dib (src/dib.h), tints it with COLOR_BTNFACE and tiles it on WM_ERASEBKGND.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

// A dialog whose background is a tiled, colour-tinted bitmap.
class CBitmapDialog : public CDialog {  // vtable 0x00463744, RTTI .?AVCBitmapDialog@@ (no DECLARE_DYNAMIC), 0x94 bytes
public:
    HBITMAP m_hBackground;   // +0x60 the tiled bitmap (m_dib's after OnInitDialog)
    Dib m_dib;               // +0x64
    int m_tileWidth;         // +0x84 x step and BitBlt width; SetBackground stores BITMAP::bmHeight here (ORIGINAL BUG)
    int m_tileHeight;        // +0x88 y step and BitBlt height; SetBackground stores BITMAP::bmWidth here
    HGDIOBJ m_hBrush;        // +0x8c GetStockObject(NULL_BRUSH), set by OnInitDialog but never used
    CString m_path;          // +0x90 the .bmp file

    CBitmapDialog(UINT nIDTemplate, LPCSTR path, CWnd* pParentWnd);  // 0x00406900
    virtual ~CBitmapDialog();                                        // 0x004069b0 (scalar deleting destructor 0x00406990)
    virtual const AFX_MSGMAP* GetMessageMap() const;                 // 0x0045af30, vtable +0x30
    virtual BOOL OnInitDialog();                                     // 0x00406a10
    void SetBackground(HBITMAP hBitmap);                             // 0x00406ac0
    BOOL OnEraseBkgnd(CDC* pDC);                                     // 0x00406b20 (WM_ERASEBKGND, AfxSig_bD)
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);         // 0x00406ca0 (WM_CTLCOLOR, AfxSig_hDWw)

    static const AFX_MSGMAP messageMap;                              // 0x004636f0
};
VALIDATE_SIZE(CBitmapDialog, 0x94);
VALIDATE_OFFSET(CBitmapDialog, m_hBackground, 0x60);
VALIDATE_OFFSET(CBitmapDialog, m_dib, 0x64);
VALIDATE_OFFSET(CBitmapDialog, m_tileWidth, 0x84);
VALIDATE_OFFSET(CBitmapDialog, m_hBrush, 0x8c);
VALIDATE_OFFSET(CBitmapDialog, m_path, 0x90);
