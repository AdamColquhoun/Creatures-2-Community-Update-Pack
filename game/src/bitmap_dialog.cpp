// Creatures2.exe dialog with a tiled bitmap background (CBitmapDialog). Class declaration: src/bitmap_dialog.h.
// Its message map is expanded by hand (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x00406990
// scalar deleting destructor.
#include <windows.h>
#include <stdlib.h>
#include "bitmap_dialog.h"
#include "kit.h"

// RE_CLASS(CBitmapDialog)
// RE_HOOK(CBitmapDialog, 0x00406900)
// RE_HOOK(~CBitmapDialog, 0x004069b0)
// RE_HOOK(GetMessageMap, 0x0045af30)
// RE_HOOK(OnInitDialog, 0x00406a10)
// RE_HOOK(SetBackground, 0x00406ac0)
// RE_HOOK(OnEraseBkgnd, 0x00406b20)
// RE_HOOK(OnCtlColor, 0x00406ca0)

static const AFX_MSGMAP* __stdcall CBitmapDialog_GetBaseMessageMap()  // 0x004198c0
{
    return &CDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CBitmapDialog_messageEntries[] = {
    {WM_CTLCOLOR, 0, 0, 0, 4, (AFX_PMSG)(HBRUSH (CWnd::*)(CDC*, CWnd*, UINT))(HBRUSH (CBitmapDialog::*)(CDC*, CWnd*, UINT))&CBitmapDialog::OnCtlColor},
    {WM_ERASEBKGND, 0, 0, 0, 1, (AFX_PMSG)(BOOL (CWnd::*)(CDC*))(BOOL (CBitmapDialog::*)(CDC*))&CBitmapDialog::OnEraseBkgnd},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CBitmapDialog::messageMap = {&CBitmapDialog_GetBaseMessageMap, CBitmapDialog_messageEntries};

// Remembers the dialog template and the background bitmap's file name; the bitmap itself is loaded when the dialog
// opens.
// 0x00406900
CBitmapDialog::CBitmapDialog(UINT nIDTemplate, LPCSTR path, CWnd* pParentWnd) : CDialog(nIDTemplate, pParentWnd)
{
    // ORIGINAL QUIRK: m_hBrush stays uninitialised until OnInitDialog
    m_tileWidth = 0;
    m_tileHeight = 0;
    m_hBackground = NULL;
    m_path = path;
}

// Nothing to do: the Dib member frees the bitmap.
// 0x004069b0
CBitmapDialog::~CBitmapDialog()
{
}

// MFC message map lookup: this class's map (WM_CTLCOLOR, WM_ERASEBKGND).
// 0x0045af30
const AFX_MSGMAP* CBitmapDialog::GetMessageMap() const
{
    return &CBitmapDialog::messageMap;
}

// Loads the background bitmap, tints the whole of it towards the button-face colour and makes it the tile. A missing
// or unreadable file (reported by the Dib code as a CKitException) is silently ignored: the dialog then has no
// background.
// 0x00406a10
BOOL CBitmapDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
    try {
        m_dib.LoadBmp(m_path);
        m_dib.Tint(0, 0, m_dib.info->bmiHeader.biWidth, abs(m_dib.info->bmiHeader.biHeight), ::GetSysColor(COLOR_BTNFACE));
        SetBackground(m_dib.hBitmap);
    } catch (CKitException exception) {
    }
    m_hBrush = ::GetStockObject(NULL_BRUSH);
    return TRUE;
}

// Makes `hBitmap` the tiled background, taking the tile size from the bitmap (NULL: no background).
// 0x00406ac0
void CBitmapDialog::SetBackground(HBITMAP hBitmap)
{
    BITMAP bm;

    if (hBitmap == NULL) {
        m_tileWidth = 0;
        m_tileHeight = 0;
        m_hBackground = NULL;
    }
    else {
        if (::GetObject(hBitmap, sizeof(BITMAP), &bm) != 0) {
            m_hBackground = hBitmap;
            // ORIGINAL BUG: width and height are swapped. For a bitmap that is not square, the tiles are stepped by the wrong
            // amounts, so they overlap (cutting part of each off) or leave gaps of unpainted background.
            m_tileWidth = bm.bmHeight;
            m_tileHeight = bm.bmWidth;
            return;
        }
    }
    return;
}

// WM_ERASEBKGND: covers the client area with copies of the background bitmap, left to right, top to bottom.
// 0x00406b20
BOOL CBitmapDialog::OnEraseBkgnd(CDC* pDC)
{
    CDC memDC;
    if (m_hBackground == NULL) {
        return FALSE;  // ORIGINAL QUIRK: without a background nothing erases the dialog (the default erase is not called)
    }

    memDC.CreateCompatibleDC(pDC);
    CBitmap* pOldBitmap = memDC.SelectObject(CBitmap::FromHandle(m_hBackground));
    RECT rect;
    GetClientRect(&rect);
    for (int y = 0; y < rect.bottom - rect.top; y += m_tileHeight) {
        for (int x = 0; x < rect.right - rect.left; x += m_tileWidth) {
            pDC->BitBlt(x, y, m_tileWidth, m_tileHeight, &memDC, 0, 0, SRCCOPY);
        }
    }
    memDC.SelectObject(pOldBitmap);
    return TRUE;
}

// WM_CTLCOLOR: just the default. It appears to be a leftover stub (the unused m_hBrush suggests transparent controls
// were planned); CTipDlg overrides it for its tip text.
// 0x00406ca0
HBRUSH CBitmapDialog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}
