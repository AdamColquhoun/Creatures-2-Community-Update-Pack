// Launcher.exe splash dialog: shows Title.bmp and the Version.txt line. Class declaration: src/splash_dlg.h.
// Expanded from BEGIN_MESSAGE_MAP(CSplashDlg, CDialog) (MFC 4.2, _AFXDLL).
// Identical-code folding:
// - OnOK and OnCancel are both empty; the vtable's +0xcc and +0xd0 slots hold the one body 0x00403170. The same bytes
//   are also called directly (non-virtual, ecx = this) by CWorldSwitcherDlg::DeleteWorldFiles 0x00406c20 at 0x00406d9d, 0x00406f40 and
//   0x00406fb3, so a third empty member (CWorldSwitcherDlg::OnRemoveFailed) was folded into them too. The kept copy lies in this unit (0x00402dc0..0x00403170),
//   so the row is CSplashDlg's (folded-body rule); OnOK, the first slot, carries it and OnCancel is written out without a
//   row.
// - CWorldSwitcherDlg::_GetBaseMessageMap is this unit's _GetBaseMessageMap 0x00402ec0 (both return &CDialog::messageMap).
// Compiler-generated, not reconstructed as source: 0x00402e70 scalar deleting destructor, 0x00403180 the scalar deleting
// destructor of the module-local CStatic vtable copy 0x00409828.
#include <windows.h>
#include <stdlib.h>
#include "splash_dlg.h"
#include "mfc_gdi.h"

// RE_CLASS(CSplashDlg)
// RE_HOOK(CSplashDlg, 0x00402dc0)
// RE_HOOK(~CSplashDlg, 0x00402810)
// RE_HOOK(DoDataExchange, 0x00402e90)
// RE_HOOK(OnInitDialog, 0x00402ee0)
// RE_HOOK(OnPaint, 0x00402fd0)
// RE_HOOK(OnQueryDragIcon, 0x00403090)
// RE_HOOK(SetVersionText, 0x004030a0)
// RE_HOOK(_GetBaseMessageMap, 0x00402ec0)
// RE_HOOK(GetMessageMap, 0x00402ed0)
// RE_HOOK(OnOK, 0x00403170)

const AFX_MSGMAP_ENTRY CSplashDlg::_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CSplashDlg::OnPaint},
    {WM_QUERYDRAGICON, 0, 0, 0, 35 /* AfxSig_hv */, (AFX_PMSG)(HCURSOR (CCmdTarget::*)())&CSplashDlg::OnQueryDragIcon},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CSplashDlg::messageMap = {&CSplashDlg::_GetBaseMessageMap, &CSplashDlg::_messageEntries[0]};

static const UINT IDR_MAINFRAME = 128;     // the application icon (group icon resource)
static const UINT IDC_PICTURE = 0x3e8;     // SS_BITMAP static: the start picture
static const UINT IDC_VERSION = 0x3e9;     // static: the Version.txt line
static const int kVersionMargin = 15;      // gap between the version text and the dialog's left, right and bottom edges

// Constructor: loads the application icon.
// 0x00402dc0
CSplashDlg::CSplashDlg(CWnd* pParent)
    : CDialog(CSplashDlg::IDD, pParent)
{
    CWinApp* app = AfxGetApp();
    m_hIcon = (app != NULL) ? app->LoadIcon(IDR_MAINFRAME) : NULL;
    m_imageLoaded = FALSE;
}

// Destroys the members (m_image, m_picture, m_version) and the CDialog base. The original's is implicit, emitted with
// CLauncherApp::InitInstance's static splash dialog (hence its address in launcher_app.cpp's range).
// 0x00402810
CSplashDlg::~CSplashDlg()
{
}

// Binds the two statics to their members.
// 0x00402e90
void CSplashDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, IDC_VERSION, m_version);
    DDX_Control(pDX, IDC_PICTURE, m_picture);
}

// The base class's message map (MFC message-map plumbing).
// 0x00402ec0
const AFX_MSGMAP* __stdcall CSplashDlg::_GetBaseMessageMap()
{
    return &CDialog::messageMap;
}

// This class's message map (WM_PAINT, WM_QUERYDRAGICON).
// 0x00402ed0
const AFX_MSGMAP* CSplashDlg::GetMessageMap() const
{
    return &CSplashDlg::messageMap;
}

// Ignores OK.
// 0x00403170: the splash cannot be closed with Enter
void CSplashDlg::OnOK()
{
}

// folded into OnOK's body 0x00403170 by the linker (identical code), no row of its own: Escape does not close it either
void CSplashDlg::OnCancel()
{
}

// Shows the start picture and sizes the dialog to it, on top of every other window.
// 0x00402ee0
BOOL CSplashDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);
    try {
        m_image.LoadBmp(g_titleBitmapFile);
        m_picture.SetBitmap(m_image.hBitmap);
        if (m_image.info != NULL) {
            SetWindowPos(&wndTopMost, 0, 0, m_image.info->bmiHeader.biWidth, abs(m_image.info->bmiHeader.biHeight), SWP_NOMOVE);
        }
        m_imageLoaded = TRUE;
    } catch (...) {
        m_imageLoaded = FALSE;
    }
    return TRUE;
}

// The AppWizard minimised-dialog painter (the icon centred in the client area).
// 0x00402fd0
void CSplashDlg::OnPaint()
{
    if (IsIconic()) {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;
        dc.DrawIcon(x, y, m_hIcon);
    } else {
        CDialog::OnPaint();
    }
}

// The cursor shown while the minimised dialog is dragged.
// 0x00403090
HCURSOR CSplashDlg::OnQueryDragIcon()
{
    return (HCURSOR)m_hIcon;
}

// Shows text in the version static, wrapped to the dialog's width and pinned to its bottom edge.
// 0x004030a0
void CSplashDlg::SetVersionText(LPCSTR text)
{
    if (text == NULL)
        text = "";
    m_version.SetWindowText(text);
    CSize extent;
    extent.cx = 0;
    extent.cy = 0;
    CDC* pDC = GetDC();
    if (pDC != NULL) {
        // FIXED (was ORIGINAL QUIRK): measure with the static control's font and guarantee ReleaseDC even on throw
        CFont* pFont = m_version.GetFont();
        CFont* pOldFont = (pFont != NULL) ? pDC->SelectObject(pFont) : NULL;
        try {
            extent = pDC->GetTextExtent(text);
        } catch (...) {
            if (pOldFont != NULL)
                pDC->SelectObject(pOldFont);
            ReleaseDC(pDC);
            throw;
        }
        if (pOldFont != NULL)
            pDC->SelectObject(pOldFont);
        ReleaseDC(pDC);
    }
    CRect client;
    GetClientRect(&client);
    int width = client.Width() - 2 * kVersionMargin;
    // FIXED (was ORIGINAL BUG): guard against width <= 0 to prevent division by zero
    if (width <= 0)
        return;
    int height = (extent.cx / width + 1) * extent.cy;
    m_version.SetWindowPos(&wndTop, kVersionMargin, client.Height() - height - kVersionMargin, width, height, 0);
    m_version.ShowWindow(SW_SHOWNORMAL);
}
