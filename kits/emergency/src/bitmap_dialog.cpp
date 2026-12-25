// Emergency.exe dialog with a tiled bitmap background: the base of the About box and the main dialog. Declaration:
// bitmap_dialog.h. Same code as Creatures2.exe's CBitmapDialog (0x00406900..0x00406cb0 there); its message map is
// expanded by hand (MFC 4.2, _AFXDLL).
// Identical-code folding: GetMessageMap (`return &CBitmapDialog::messageMap`, vtable +0x30) has the same bytes as
// CAboutDlg::_GetBaseMessageMap and CEmergencyDlg::_GetBaseMessageMap (the base getter of the maps 0x00404208 and
// 0x00404228); the linker kept one copy, 0x00402220, which lies where CEmergencyDlg's would (between its DoDataExchange
// and GetMessageMap). The row is this class's, the only one a vtable points to; the two others are written out in their
// units without a row.
// Compiler-generated, not reconstructed as source: 0x004018c0 scalar deleting destructor, 0x004018e0 the implicit
// destructor, 0x004019d9 / 0x004019e2 OnInitDialog's catch funclet and continuation label.
#include <windows.h>
#include <stdlib.h>
#include "bitmap_dialog.h"
#include "mfc_gdi.h"
#include "kit.h"

// RE_CLASS(CBitmapDialog)
// RE_HOOK(CBitmapDialog, 0x00401830)
// RE_HOOK(DoDataExchange, 0x00401940)
// RE_HOOK(_GetBaseMessageMap, 0x00401950)
// RE_HOOK(OnInitDialog, 0x00401960)
// RE_HOOK(SetBackground, 0x00401a10)
// RE_HOOK(OnEraseBkgnd, 0x00401a70)
// RE_HOOK(OnCtlColor, 0x00401bf0)
// RE_HOOK(GetMessageMap, 0x00402220)

static const int AfxSig_bD = 1;    // afxmsg_.h: BOOL (CDC*)
static const int AfxSig_hDWw = 4;  // afxmsg_.h: HBRUSH (CDC*, CWnd*, UINT)

const AFX_MSGMAP_ENTRY CBitmapDialog::_messageEntries[] = {
    {WM_CTLCOLOR, 0, 0, 0, AfxSig_hDWw,
     (AFX_PMSG)(HBRUSH (CCmdTarget::*)(CDC*, CWnd*, UINT))&CBitmapDialog::OnCtlColor},  // ON_WM_CTLCOLOR
    {WM_ERASEBKGND, 0, 0, 0, AfxSig_bD, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CBitmapDialog::OnEraseBkgnd},  // ON_WM_ERASEBKGND
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBitmapDialog::messageMap = {&CBitmapDialog::_GetBaseMessageMap, &CBitmapDialog::_messageEntries[0]};

// Stores the dialog template and the wallpaper path; the bitmap is loaded later, in OnInitDialog.
// 0x00401830
CBitmapDialog::CBitmapDialog(UINT nIDTemplate, LPCSTR path, CWnd* pParentWnd)
    : CDialog(nIDTemplate, pParentWnd)
{
    // FIXED (was ORIGINAL QUIRK): initialise m_hBrush in the constructor
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
    m_hBrush = NULL;
    m_path = (path != NULL) ? path : "";
}

// Default data exchange (no controls to bind).
// 0x00401940
void CBitmapDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

// Base-class link for the message map chain: CDialog's map.
// 0x00401950
const AFX_MSGMAP* __stdcall CBitmapDialog::_GetBaseMessageMap()
{
    return &CDialog::messageMap;
}

// Loads the wallpaper, tints it with the button-face colour and makes it the background. A missing or unreadable file
// (Dib::LoadBmp throws a CKitException) leaves the dialog without one.
// 0x00401960
BOOL CBitmapDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
    try {
        m_dib.LoadBmp(m_path);
        if (m_dib.info != NULL) {
            const BITMAPINFOHEADER& header = m_dib.info->bmiHeader;
            m_dib.Tint(0, 0, header.biWidth, abs(header.biHeight), ::GetSysColor(COLOR_BTNFACE));
            SetBackground(m_dib.hBitmap);
        }
    } catch (const CKitException&) {
    }
    m_hBrush = ::GetStockObject(NULL_BRUSH);
    return TRUE;
}

// Makes hBitmap the tile of the background (NULL: none). A handle GetObject cannot read is ignored.
// 0x00401a10
void CBitmapDialog::SetBackground(HBITMAP hBitmap)
{
    if (hBitmap == NULL) {
        m_tileWidth = 0;
        m_tileHeight = 0;
        m_hBackground = NULL;
        return;
    }
    BITMAP bm;
    if (::GetObject(hBitmap, sizeof(BITMAP), &bm) != 0 && bm.bmWidth > 0 && bm.bmHeight > 0) {
        // FIXED (was ORIGINAL BUG): store bmWidth in m_tileWidth and bmHeight in m_tileHeight
        m_tileWidth = bm.bmWidth;
        m_tileHeight = bm.bmHeight;
        m_hBackground = hBitmap;
    }
}

// Tiles the background over the client area, from its top left corner, row by row.
// 0x00401a70
BOOL CBitmapDialog::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (pDC == NULL || m_hBackground == NULL || m_tileWidth <= 0 || m_tileHeight <= 0)
        return (BOOL)Default();  // FIXED (was ORIGINAL QUIRK): fall back to default dialog background erase

    if (!memDC.CreateCompatibleDC(pDC))
        return (BOOL)Default();
    CBitmap* pOldBitmap = memDC.SelectObject(CBitmap::FromHandle(m_hBackground));
    CRect rect;
    GetClientRect(&rect);
    for (int y = 0; y < rect.Height(); y += m_tileHeight) {
        for (int x = 0; x < rect.Width(); x += m_tileWidth)
            pDC->BitBlt(x, y, m_tileWidth, m_tileHeight, &memDC, 0, 0, SRCCOPY);
    }
    if (pOldBitmap != NULL)
        memDC.SelectObject(pOldBitmap);
    return TRUE;
}

// WM_CTLCOLOR handler; simply defers to CDialog.
// 0x00401bf0
HBRUSH CBitmapDialog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    // ORIGINAL QUIRK: m_hBrush (the NULL_BRUSH OnInitDialog stores) is never returned; every control gets the default
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

// MFC message-map getter (also serves as the derived dialogs' base getter, see header).
// 0x00402220
const AFX_MSGMAP* CBitmapDialog::GetMessageMap() const
{
    return &CBitmapDialog::messageMap;
}
