// Emergency.exe's bitmap-background dialog base. No RTTI, so the name is Creatures2.exe's CBitmapDialog, whose code
// this repeats byte for byte (constructor, OnInitDialog, SetBackground, OnEraseBkgnd, OnCtlColor). The background is
// m_path, a .bmp loaded into m_dib, tinted with the button-face colour and tiled over the client area by WM_ERASEBKGND.
// Used by about_dlg.h and emergency_dlg.h.
// vtable 0x00404050 (CDialog's 54 slots): +0x30 GetMessageMap 0x00402220, +0x8c DoDataExchange 0x00401940, +0xc4
// OnInitDialog 0x00401960; no new virtual functions. Message map 0x00404000 (base getter 0x00401950): WM_CTLCOLOR ->
// OnCtlColor 0x00401bf0, WM_ERASEBKGND -> OnEraseBkgnd 0x00401a70.
// Compiler-generated: the destructor 0x004018e0 is implicit (m_path, m_dib and the CDialog base only, no vptr store;
// CEmergencyApp::InitInstance and CEmergencyDlg::OnSysCommand inline exactly that sequence, and the unwind funclets
// 0x004035a0 / 0x00403600 / 0x00403650 jump to it); 0x004018c0 is its scalar deleting destructor.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

// The wallpaper file (in the game's Applet Data directory) the About box and the main dialog show (0x004051c4)
static const char kWallpaperFile[] = "wallpaper.bmp";

// A dialog whose background is a tiled, tinted bitmap.
class CBitmapDialog : public CDialog {  // vtable 0x00404050; 0x94 bytes
public:
    HBITMAP m_hBackground;  // +0x60 the tile bitmap (m_dib's), NULL: no background
    Dib m_dib;              // +0x64
    int m_tileWidth;        // +0x84
    int m_tileHeight;       // +0x88
    HGDIOBJ m_hBrush;       // +0x8c NULL_BRUSH, set by OnInitDialog and never used
    CString m_path;         // +0x90 the .bmp file

    CBitmapDialog(UINT nIDTemplate, LPCSTR path, CWnd* pParentWnd = NULL);  // 0x00401830
    void SetBackground(HBITMAP hBitmap);                                     // 0x00401a10

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x00401940
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x00401960
    BOOL OnEraseBkgnd(CDC* pDC);                      // 0x00401a70 (WM_ERASEBKGND)
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);  // 0x00401bf0 (WM_CTLCOLOR)

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00401950
    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00402220
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00404008
    static const AFX_MSGMAP messageMap;                       // 0x00404000
};
VALIDATE_SIZE(CBitmapDialog, 0x94);
VALIDATE_OFFSET(CBitmapDialog, m_hBackground, 0x60);
VALIDATE_OFFSET(CBitmapDialog, m_dib, 0x64);
VALIDATE_OFFSET(CBitmapDialog, m_tileWidth, 0x84);
VALIDATE_OFFSET(CBitmapDialog, m_tileHeight, 0x88);
VALIDATE_OFFSET(CBitmapDialog, m_hBrush, 0x8c);
VALIDATE_OFFSET(CBitmapDialog, m_path, 0x90);
