// Creatures2.exe "Tip of the Day" dialog (CTipDlg). Class declaration: src/tip_dlg.h.
//
// Closely follows the code Visual C++'s Component Gallery generated for its "Tip of the Day" component, with the
// registry access going through g_registry (src/registry.h) and the tips file chosen by language (FindLocalizedFile).
//
// Its message map is expanded by hand (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x0045ae20
// scalar deleting destructor; 0x0045b4f0 an in-image CBrush scalar deleting destructor.
#include <windows.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>
#include "tip_dlg.h"
#include "file_path.h"
#include "registry.h"

// RE_CLASS(CTipDlg)
// RE_HOOK(CTipDlg, 0x0045aba0)
// RE_HOOK(~CTipDlg, 0x0045ae40)
// RE_HOOK(GetMessageMap, 0x0045af40)
// RE_HOOK(DoDataExchange, 0x0045aef0)
// RE_HOOK(OnInitDialog, 0x0045b070)
// RE_HOOK(OnOK, 0x0045b040)
// RE_HOOK(GetNextTipString, 0x0045af80)
// RE_HOOK(FindLocalizedFile, 0x0045b360)
// RE_HOOK(OnNextTip, 0x0045af50)
// RE_HOOK(OnCtlColor, 0x0045b000)
// RE_HOOK(OnPaint, 0x0045b0a0)
// RE_HOOK(OnTimer, 0x0045b510)

static const char szIntStartup[] = "TipStartup";
static const char szIntFilePos[] = "TipFilePos";
static const char szTimeStamp[] = "TipTimeStamp";
static const UINT IDD_TIP = 0x6a;
static const UINT IDB_LIGHTBULB = 0x67;
static const UINT IDS_DIDYOUKNOW = 0x6d;
static const UINT IDS_FILE_ABSENT = 0x6e;
static const UINT IDS_FILE_CORRUPT = 0x6f;
static const int BULB_MARGIN = 16;  // the light bulb's inset from the static control's corner

static const AFX_MSGMAP* __stdcall CTipDlg_GetBaseMessageMap()  // 0x0045af30 (folded with CBitmapDialog::GetMessageMap)
{
    return &CBitmapDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CTipDlg_messageEntries[] = {
    {WM_COMMAND, BN_CLICKED, 0x3ea, 0x3ea, 12, (AFX_PMSG)&CTipDlg::OnNextTip},
    {WM_CTLCOLOR, 0, 0, 0, 4, (AFX_PMSG)(HBRUSH (CWnd::*)(CDC*, CWnd*, UINT))(HBRUSH (CTipDlg::*)(CDC*, CWnd*, UINT))&CTipDlg::OnCtlColor},
    {WM_PAINT, 0, 0, 0, 12, (AFX_PMSG)&CTipDlg::OnPaint},
    {WM_TIMER, 0, 0, 0, 13, (AFX_PMSG)(void (CWnd::*)(UINT))(void (CTipDlg::*)(UINT))&CTipDlg::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CTipDlg::messageMap = {&CTipDlg_GetBaseMessageMap, CTipDlg_messageEntries};

// Reads the startup flag and the saved file position, opens the tips file and reads the first tip to show. If the file
// has changed since last time (its time stamp differs from the one saved), it starts again from the first tip.
// 0x0045aba0
CTipDlg::CTipDlg(CWnd* pParent)
    : CBitmapDialog(IDD_TIP, CString((LPCSTR)(g_app + 0x738)) + "wallpaper.bmp", pParent)
{
    CString strPath;
    m_bStartup = TRUE;
    // The startup flag and file position are kept in the registry (HKCU)
    g_registry.GetDword(FALSE, szIntStartup, (DWORD*)&m_bStartup, 1);
    UINT iFilePos;
    g_registry.GetDword(FALSE, szIntFilePos, (DWORD*)&iFilePos, 0);

    // Now try to open the tips file
    if (!FindLocalizedFile(".\\", "tips", ".txt", strPath)) {
        // ORIGINAL BUG: m_pStream is left uninitialised (OnInitDialog and the destructor then use it)
        m_strTip.LoadString(IDS_FILE_ABSENT);
        return;
    }
    m_pStream = fopen(strPath, "r");
    if (m_pStream == NULL) {
        m_strTip.LoadString(IDS_FILE_ABSENT);
        return;
    }

    // If the stored time stamp differs from the tips file's, the file has been modified: start again from the
    // beginning and store the new time stamp
    struct _stat buf;
    _fstat(_fileno(m_pStream), &buf);
    // LOGIC NOTE: on Windows st_ctime is the file's creation time, not its last change
    CString strCurrentTime = ctime(&buf.st_ctime);
    strCurrentTime.TrimRight();
    CString strStoredTime;
    char szStoredTime[256];
    g_registry.GetString(FALSE, szTimeStamp, szStoredTime, sizeof(szStoredTime), "NULL");
    strStoredTime = szStoredTime;
    if (strCurrentTime.Compare(strStoredTime) != 0) {
        iFilePos = 0;
        g_registry.SetString(FALSE, szTimeStamp, strCurrentTime);
    }

    if (fseek(m_pStream, iFilePos, SEEK_SET) != 0)
        AfxMessageBox(IDS_FILE_CORRUPT, MB_OK, (UINT)-1);
    else
        GetNextTipString(m_strTip);
}

// Saves where in the tips file it got to, so the next run starts with the next tip, and closes the file.
// 0x0045ae40
CTipDlg::~CTipDlg()
{
    if (m_pStream != NULL) {
        g_registry.SetDword(FALSE, szIntFilePos, ftell(m_pStream));
        fclose(m_pStream);
    }
}

// Moves the "show tips at startup" check box (0x3e9) and the tip text (0x3ec).
// 0x0045aef0
void CTipDlg::DoDataExchange(CDataExchange* pDX)
{
    CBitmapDialog::DoDataExchange(pDX);
    DDX_Check(pDX, 0x3e9, m_bStartup);
    DDX_Text(pDX, 0x3ec, m_strTip);
}

// MFC message map lookup: this class's map.
// 0x0045af40
const AFX_MSGMAP* CTipDlg::GetMessageMap() const
{
    return &CTipDlg::messageMap;
}

// Next Tip button (0x3ea): shows the following tip, keeping the check box state.
// 0x0045af50
void CTipDlg::OnNextTip()
{
    UpdateData(TRUE);
    GetNextTipString(m_strTip);
    UpdateData(FALSE);
}

// Reads the next tip into `strNext`: the next line that is not blank, indented or a ';' comment, going back to the
// start of the file at the end.
// ORIGINAL BUG: a tips file with no usable line (empty, or only comments) makes this loop for ever and hangs the game;
// so does one whose seek keeps failing (a message box each time round).
// 0x0045af80
void CTipDlg::GetNextTipString(CString& strNext)
{
    LPSTR lpsz = strNext.GetBuffer(1000);

    // Read lines until one is found that is not blank or a comment.
    do
    {
        while (fgets(lpsz, 1000, m_pStream) == NULL)
        {
            // End of file: wrap back to the start.
            if (fseek(m_pStream, 0, SEEK_SET) != 0)
                AfxMessageBox(0x6f, 0, (UINT)-1);  // IDS_FILE_CORRUPT
        }
    } while (*lpsz == ' ' || *lpsz == '\t' || *lpsz == '\n' || *lpsz == ';');

    strNext.ReleaseBuffer(-1);
}

// WM_CTLCOLOR: the tip text (0x3ec) gets a white background; everything else the default.
// 0x0045b000
HBRUSH CTipDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (pWnd->GetDlgCtrlID() == 0x3ec)
        return (HBRUSH)GetStockObject(WHITE_BRUSH);
    return CBitmapDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

// OK: closes the dialog and saves the "show tips at startup" choice. Cancel does not save it.
// 0x0045b040
void CTipDlg::OnOK()
{
    CDialog::OnOK();
    g_registry.SetDword(FALSE, szIntStartup, m_bStartup);
}

// Disables Next Tip when there is no tips file.
// 0x0045b070
BOOL CTipDlg::OnInitDialog()
{
    CBitmapDialog::OnInitDialog();
    if (m_pStream == NULL) {
        GetDlgItem(0x3ea)->EnableWindow(FALSE);
    }
    return TRUE;
}

// WM_PAINT: paints the white panel behind the tip (the static control with id 0xffff), the light bulb in its corner
// and "Did you know..." beside it in 14 point Times New Roman.
// 0x0045b0a0
void CTipDlg::OnPaint()
{
    CPaintDC dc(this);

    // Get paint area for the big static control
    RECT rect;
    CWnd* pStatic = GetDlgItem(0xffff);
    ::GetWindowRect(pStatic->m_hWnd, &rect);
    ScreenToClient(&rect);

    // Paint the background white.
    CBrush brush;
    brush.CreateStockObject(WHITE_BRUSH);
    dc.FillRect(&rect, &brush);

    // Load bitmap and get dimensions of the bitmap
    CBitmap bitmap;
    bitmap.LoadBitmap(IDB_LIGHTBULB);
    BITMAP bm;
    bitmap.GetBitmap(&bm);

    // Draw bitmap in top corner (inset by BULB_MARGIN)
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    memDC.SelectObject(&bitmap);
    // ORIGINAL QUIRK: the bulb's height is measured from the panel's top before the 16 pixel inset is added, so the bottom
    // 16 rows of the bulb are cut off. The copy is also as wide as the panel, not the bitmap.
    rect.bottom = bm.bmHeight + rect.top;
    rect.top += BULB_MARGIN;
    rect.left += BULB_MARGIN;
    dc.BitBlt(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, &memDC, 0, 0, SRCCOPY);

    // Draw out "Did you know..." message next to the bitmap
    CFont font;
    font.CreatePointFont(0x8c, "Times New Roman", &dc);  // 14 point
    CFont* pOldFont = dc.SelectObject(&font);
    CString strMessage;
    strMessage.LoadString(IDS_DIDYOUKNOW);
    rect.left += 8 + bm.bmWidth;
    dc.DrawText(strMessage, strMessage.GetLength(), &rect, DT_VCENTER | DT_SINGLELINE);
    dc.SelectObject(pOldFont);
}

// WM_TIMER: only passed on (a leftover; the dialog sets no timer).
// 0x0045b510
void CTipDlg::OnTimer(UINT nIDEvent)
{
    CBitmapDialog::OnTimer(nIDEvent);
}

// 0x0045b360
// Finds the tips file for the user's language: dir + name + <language> + ext, for the user's 3-letter language
// abbreviation (e.g. "ENU"): first the full name, then the first two letters, then the first two
// letters and any third, then no language. Returns TRUE with the path found.
BOOL CTipDlg::FindLocalizedFile(LPCSTR dir, LPCSTR name, LPCSTR ext, CString& path)
{
    char lang[4];
    WIN32_FIND_DATA fd;
    if (!GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, lang, sizeof(lang)))
        return FALSE;
    path.Format("%s%s%c%c%c%s", dir, name, lang[0], lang[1], lang[2], ext);
    HANDLE hFind = FindFirstFile(path, &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }
    path.Format("%s%s%c%c%s", dir, name, lang[0], lang[1], ext);
    hFind = FindFirstFile(path, &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }
    path.Format("%s%s%c%c?%s", dir, name, lang[0], lang[1], ext);
    hFind = FindFirstFile(path, &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        path.Format("%s%s", dir, fd.cFileName);
        return TRUE;
    }
    path.Format("%s%s%s", dir, name, ext);
    hFind = FindFirstFile(path, &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }
    return FALSE;
}
