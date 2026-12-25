// NornVerter.exe's splash window: the Visual C++ component gallery's Splash.cpp. Class declaration:
// src/splash_wnd.h. Its message map expanded (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source:
// 0x0040f5a0 static initializer of the unit, 0x0040f5e0 scalar deleting destructor. The gallery's PreTranslateAppMessage is
// not linked (nothing calls it in a dialog application).
#include <windows.h>
#include "splash_wnd.h"

// RE_CLASS(CSplashWnd)
// RE_HOOK(CSplashWnd, 0x0040f5c0)
// RE_HOOK(~CSplashWnd, 0x0040f600)
// RE_HOOK(_GetBaseMessageMap, 0x0040f670)
// RE_HOOK(GetMessageMap, 0x0040f680)
// RE_HOOK(EnableSplashScreen, 0x0040f690)
// RE_HOOK(ShowSplashScreen, 0x0040f6a0)
// RE_HOOK(Create, 0x0040f780)
// RE_HOOK(HideSplashScreen, 0x0040f820)
// RE_HOOK(PostNcDestroy, 0x0040f850)
// RE_HOOK(OnCreate, 0x0040f860)
// RE_HOOK(OnPaint, 0x0040f8a0)
// RE_HOOK(OnTimer, 0x0040f9b0)

BOOL CSplashWnd::c_bShowSplashWnd;
CSplashWnd* CSplashWnd::c_pSplashWnd;

const AFX_MSGMAP_ENTRY CSplashWnd::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 0x09 /* AfxSig_is */,
     (AFX_PMSG)(int (CWnd::*)(LPCREATESTRUCT))(int (CSplashWnd::*)(LPCREATESTRUCT))&CSplashWnd::OnCreate},
    {WM_PAINT, 0, 0, 0, 0x0c /* AfxSig_vv */, (AFX_PMSG)(void (CWnd::*)())(void (CSplashWnd::*)())&CSplashWnd::OnPaint},
    {WM_TIMER, 0, 0, 0, 0x0d /* AfxSig_vw */, (AFX_PMSG)(void (CWnd::*)(UINT))(void (CSplashWnd::*)(UINT))&CSplashWnd::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CSplashWnd::messageMap = {&CSplashWnd::_GetBaseMessageMap, &CSplashWnd::_messageEntries[0]};

// Nothing to set up; Create loads the bitmap.
// 0x0040f5c0
CSplashWnd::CSplashWnd()
{
}

// Forgets the single instance so another could be shown.
// 0x0040f600
CSplashWnd::~CSplashWnd()
{
    c_pSplashWnd = NULL;
}

// MFC message map plumbing: the base map is CWnd's.
// 0x0040f670
const AFX_MSGMAP* __stdcall CSplashWnd::_GetBaseMessageMap()
{
    return &CWnd::messageMap;
}

// MFC message map lookup: this window's map.
// 0x0040f680
const AFX_MSGMAP* CSplashWnd::GetMessageMap() const
{
    return &CSplashWnd::messageMap;
}

// Allows or forbids the splash window (from the command line).
// 0x0040f690
void __cdecl CSplashWnd::EnableSplashScreen(BOOL bEnable)
{
    c_bShowSplashWnd = bEnable;
}

// Creates and shows the splash window over pParentWnd.
// 0x0040f6a0
// at most one splash window, and only when enabled; out of memory is reported (the gallery code has no handler)
void __cdecl CSplashWnd::ShowSplashScreen(CWnd* pParentWnd)
{
    if (!c_bShowSplashWnd || c_pSplashWnd != NULL)
        return;

    try {
        c_pSplashWnd = new CSplashWnd;
    } catch (CMemoryException* e) {
        e->Delete();
        AfxMessageBox("Not enough memory to create splash screen", MB_OK, 0);
        return;
    }
    if (!c_pSplashWnd->Create(pParentWnd))
        delete c_pSplashWnd;
    else
        c_pSplashWnd->UpdateWindow();
}

// Loads the bitmap and creates the window to fit it.
// 0x0040f780
// a visible pop-up window of the bitmap's size
BOOL CSplashWnd::Create(CWnd* pParentWnd)
{
    if (!m_bitmap.LoadBitmap(IDB_SPLASH))
        return FALSE;

    BITMAP bm;
    if (!m_bitmap.GetBitmap(&bm))
        return FALSE;

    CWinApp* app = AfxGetApp();
    HCURSOR cursor = (app != NULL) ? app->LoadStandardCursor(IDC_ARROW) : NULL;
    HWND parentHwnd = (pParentWnd != NULL) ? pParentWnd->GetSafeHwnd() : NULL;
    return CreateEx(0, AfxRegisterWndClass(0, cursor), NULL, WS_POPUP | WS_VISIBLE, 0, 0,
                    bm.bmWidth, bm.bmHeight, parentHwnd, NULL);
}

// Closes the splash window and repaints the main window beneath it.
// 0x0040f820
void CSplashWnd::HideSplashScreen()
{
    DestroyWindow();
    CWnd* mainWnd = AfxGetMainWnd();
    if (mainWnd != NULL)
        mainWnd->UpdateWindow();
}

// MFC's last call for the window.
// 0x0040f850
// the window is gone: so is the object
void CSplashWnd::PostNcDestroy()
{
    delete this;
}

// Centres the window and starts the timer that will hide it.
// 0x0040f860
int CSplashWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    CenterWindow();
    SetTimer(SPLASH_TIMER, SPLASH_DELAY, NULL);
    return 0;
}

// Draws the bitmap.
// 0x0040f8a0
void CSplashWnd::OnPaint()
{
    CPaintDC dc(this);

    CDC dcImage;
    if (!dcImage.CreateCompatibleDC(&dc))
        return;

    BITMAP bm;
    if (!m_bitmap.GetBitmap(&bm))
        return;

    CBitmap* pOldBitmap = dcImage.SelectObject(&m_bitmap);
    dc.BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &dcImage, 0, 0, SRCCOPY);
    if (pOldBitmap != NULL)
        dcImage.SelectObject(pOldBitmap);
}

// The delay is over: hide the window.
// 0x0040f9b0
void CSplashWnd::OnTimer(UINT nIDEvent)
{
    HideSplashScreen();
}
