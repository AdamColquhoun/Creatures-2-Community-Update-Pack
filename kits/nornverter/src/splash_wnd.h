// NornVerter.exe's splash window, the Visual C++ component gallery's CSplashWnd ("Splash screen"
// component), showing bitmap 0x99 for two seconds when the converter dialog is created (unless the command line turned
// CCommandLineInfo::m_bShowSplash off: /Embedding, /Automation). Members are in src/splash_wnd.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A borderless pop-up showing the splash bitmap; it hides itself after SPLASH_DELAY and deletes itself.
class CSplashWnd : public CWnd {  // vtable 0x00416f70, 0x48 bytes, no CRuntimeClass
public:
    enum {
        IDB_SPLASH = 0x99,      // the bitmap
        SPLASH_TIMER = 1,       // the timer that hides it ...
        SPLASH_DELAY = 2000     // ... after 2 seconds (the gallery component's 750 ms changed)
    };

    CBitmap m_bitmap;           // +0x40

    CSplashWnd();                                             // 0x0040f5c0
    virtual ~CSplashWnd();                                    // 0x0040f600 (scalar deleting destructor 0x0040f5e0); the first
                                                              // virtual: owns the vtable

    static void __cdecl EnableSplashScreen(BOOL bEnable = TRUE);       // 0x0040f690
    static void __cdecl ShowSplashScreen(CWnd* pParentWnd = NULL);     // 0x0040f6a0
    BOOL Create(CWnd* pParentWnd = NULL);                     // 0x0040f780
    void HideSplashScreen();                                  // 0x0040f820
    virtual void PostNcDestroy();                             // 0x0040f850, vtable +0xac
    int OnCreate(LPCREATESTRUCT lpCreateStruct);              // 0x0040f860 WM_CREATE (AfxSig_is)
    void OnPaint();                                           // 0x0040f8a0 WM_PAINT (AfxSig_vv)
    void OnTimer(UINT nIDEvent);                              // 0x0040f9b0 WM_TIMER (AfxSig_vw)

    static BOOL c_bShowSplashWnd;                             // 0x0041fa94
    static CSplashWnd* c_pSplashWnd;                          // 0x0041fa90

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x0040f670
    virtual const AFX_MSGMAP* GetMessageMap() const;          // 0x0040f680, vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00416f10
    static const AFX_MSGMAP messageMap;                       // 0x00416f08
};
VALIDATE_OFFSET(CSplashWnd, m_bitmap, 0x40);
VALIDATE_SIZE(CSplashWnd, 0x48);
