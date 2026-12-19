// Launcher.exe: the World Switcher's tab control, meant to be drawn over a tiled bitmap. No RTTI: the class name is
// ours. A CTabCtrl whose WM_ERASEBKGND handler 0x00401e60 tiles a bitmap over
// the client area (BitBlt SRCCOPY in a loop over the bitmap's width / height); CWorldSwitcherDlg holds one (+0x260; its
// next member is constructed at +0x2c0, so the object is 0x60 bytes).
// Constructor 0x00401d70 (CWnd(), the module-local CTabCtrl vtable 0x00409524, Dib() at +0x40, own vtable 0x00409460),
// destructor 0x00401de0 (scalar deleting 0x00401dc0, compiler generated); vtable 0x00409460 overrides +0x04, +0x30
// GetMessageMap 0x00401e50 and +0x5c Create 0x00401fd0 (ClassWizard's override: forwards its seven arguments to
// CWnd::Create); message map 0x00409428 (base getter 0x00401e40: &CTabCtrl::messageMap; WM_ERASEBKGND).
// Layout evidence: the constructor builds a Dib at this+0x40 (lea ecx, [esi+0x40]; call 0x00401000) and the
// destructor destroys it there (call 0x00401020); OnEraseBkgnd reads this+0x50 = m_background.hBitmap (Dib +0x10, the
// FromHandle argument), this+0x58 = m_background.info (Dib +0x18; biWidth at +4, biHeight at +8) and this+0x20 =
// CWnd::m_hWnd (GetClientRect). CWnd is 0x40 bytes and Dib 0x20, so the class ends at 0x60, which the dialog's member
// offsets confirm. Nothing else of the object is read or written.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

class CTiledTabCtrl : public CTabCtrl {  // vtable 0x00409460; 0x60 bytes
public:
    // ORIGINAL QUIRK: nothing in Launcher.exe ever loads this picture, so OnEraseBkgnd always falls back on the default
    Dib m_background;  // +0x40 the tiled picture

    CTiledTabCtrl();               // 0x00401d70
    virtual ~CTiledTabCtrl();      // 0x00401de0 (scalar deleting destructor 0x00401dc0)
    BOOL OnEraseBkgnd(CDC* pDC);   // WM_ERASEBKGND 0x00401e60
    // vtable +0x5c 0x00401fd0: CWnd::Create is virtual in MFC (mfc_app.h declares it non-virtual, so the native tests
    // need not define it in every CWnd vtable); this override is the one the original's vtable holds
    virtual BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                        UINT nID, CCreateContext* pContext = NULL);

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00401e40
    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00401e50
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00409430
    static const AFX_MSGMAP messageMap;                       // 0x00409428
};
VALIDATE_SIZE(CTiledTabCtrl, 0x60);
VALIDATE_OFFSET(CTiledTabCtrl, m_background, 0x40);
