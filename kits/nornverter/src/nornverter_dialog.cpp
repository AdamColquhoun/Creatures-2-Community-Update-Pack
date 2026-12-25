// NornVerter.exe's main window, the converter dialog. Class declaration: src/nornverter_dialog.h. Its message map
// expanded (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x00409230 static initializer of the unit,
// 0x00409430 scalar deleting destructor, 0x00409450 C1CreatureData's implicit destructor, 0x00409530 C1Word's implicit
// constructor, 0x00409cc0 CSFCFileDialog's implicit destructor (inlined ~CFileDialog), 0x0040a050 CButton's scalar deleting
// destructor, 0x0040a070 CWaitCursor's destructor, 0x0040a080 the ~CDialog thunk. The dialog's own implicit destructor is
// 0x004090a0 (in the application unit).
#include <windows.h>
#include <stdlib.h>
#include "nornverter_dialog.h"
#include "about_dialog.h"
#include "splash_wnd.h"
#include "sfc_file_dialog.h"
#include "dib.h"
#include "kit.h"

// RE_CLASS(CNornVerterDlg)
// RE_HOOK(CNornVerterDlg, 0x004092a0)
// RE_HOOK(DoDataExchange, 0x00409580)
// RE_HOOK(_GetBaseMessageMap, 0x004095c0)
// RE_HOOK(GetMessageMap, 0x004095d0)
// RE_HOOK(OnInitDialog, 0x004095e0)
// RE_HOOK(OnSysCommand, 0x00409740)
// RE_HOOK(OnPaint, 0x004097c0)
// RE_HOOK(OnQueryDragIcon, 0x00409880)
// RE_HOOK(OnOK, 0x00409890)
// RE_HOOK(OnBrowse, 0x004098a0)
// RE_HOOK(ConvertFile, 0x00409d10)
// RE_HOOK(OnDestroy, 0x00409e60)
// RE_HOOK(OnEraseBkgnd, 0x00409e70)
// RE_HOOK(OnCreate, 0x0040a020)

const AFX_MSGMAP_ENTRY CNornVerterDlg::_messageEntries[] = {
    {WM_SYSCOMMAND, 0, 0, 0, 0x12 /* AfxSig_vwl */,
     (AFX_PMSG)(void (CWnd::*)(UINT, LPARAM))(void (CNornVerterDlg::*)(UINT, LPARAM))&CNornVerterDlg::OnSysCommand},
    {WM_PAINT, 0, 0, 0, 0x0c /* AfxSig_vv */, (AFX_PMSG)(void (CWnd::*)())(void (CNornVerterDlg::*)())&CNornVerterDlg::OnPaint},
    {WM_QUERYDRAGICON, 0, 0, 0, 0x23 /* AfxSig_hv */,
     (AFX_PMSG)(HCURSOR (CWnd::*)())(HCURSOR (CNornVerterDlg::*)())&CNornVerterDlg::OnQueryDragIcon},
    {WM_COMMAND, BN_CLICKED, IDC_BROWSE, IDC_BROWSE, 0x0c /* AfxSig_vv */, (AFX_PMSG)&CNornVerterDlg::OnBrowse},
    {WM_DESTROY, 0, 0, 0, 0x0c /* AfxSig_vv */, (AFX_PMSG)(void (CWnd::*)())(void (CNornVerterDlg::*)())&CNornVerterDlg::OnDestroy},
    {WM_ERASEBKGND, 0, 0, 0, 0x01 /* AfxSig_bD */,
     (AFX_PMSG)(BOOL (CWnd::*)(CDC*))(BOOL (CNornVerterDlg::*)(CDC*))&CNornVerterDlg::OnEraseBkgnd},
    {WM_CREATE, 0, 0, 0, 0x09 /* AfxSig_is */,
     (AFX_PMSG)(int (CWnd::*)(LPCREATESTRUCT))(int (CNornVerterDlg::*)(LPCREATESTRUCT))&CNornVerterDlg::OnCreate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNornVerterDlg::messageMap = {&CNornVerterDlg::_GetBaseMessageMap, &CNornVerterDlg::_messageEntries[0]};

// Builds the dialog: the converter is tied to the dialog's record (m_data), and the icon is loaded.
// LOGIC NOTE: m_batch is left uninitialised; OnBrowse sets it before any use.
// 0x004092a0
CNornVerterDlg::CNornVerterDlg(CWnd* pParent) : CDialog(CNornVerterDlg::IDD, pParent), m_converter(&m_data), m_batch(false)
{
    m_instructions = "";
    CWinApp* app = AfxGetApp();
    m_hIcon = (app != NULL) ? app->LoadIcon(IDR_MAINFRAME) : NULL;
}

// Ties the Close and Browse buttons and the instructions text to their controls.
// 0x00409580
void CNornVerterDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDOK, m_closeButton);
    DDX_Control(pDX, IDC_BROWSE, m_browseButton);
    DDX_Text(pDX, IDC_INSTRUCTIONS, m_instructions);
}

// MFC message map plumbing: the base map is CDialog's.
// 0x004095c0
const AFX_MSGMAP* __stdcall CNornVerterDlg::_GetBaseMessageMap()
{
    return &CDialog::messageMap;
}

// MFC message map lookup: this dialog's map.
// 0x004095d0
const AFX_MSGMAP* CNornVerterDlg::GetMessageMap() const
{
    return &CNornVerterDlg::messageMap;
}

// Sets the dialog up when it opens: About menu item, icon, and the (translatable) texts.
// 0x004095e0
// the About item on the system menu, the icon, then the texts (caption, buttons, instructions) from the string table
BOOL CNornVerterDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL) {
        CString strAboutMenu;
        strAboutMenu.LoadString(IDS_ABOUTBOX);
        if (!strAboutMenu.IsEmpty()) {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    m_instructions.LoadString(IDS_INSTRUCTIONS);
    CString text;
    text.LoadString(IDS_TITLE);
    SetWindowText(text);
    text.LoadString(IDS_BROWSE);
    m_browseButton.SetWindowText(text);
    text.LoadString(IDS_CLOSE);
    m_closeButton.SetWindowText(text);
    UpdateData(FALSE);
    return TRUE;
}

// Shows the About box for its system menu item; other system commands go to MFC.
// 0x00409740
void CNornVerterDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX) {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    } else {
        CDialog::OnSysCommand(nID, lParam);
    }
}

// Standard AppWizard painting: draws the icon when minimised, else default painting.
// 0x004097c0
// minimized: the icon centred in the client area
void CNornVerterDlg::OnPaint()
{
    if (IsIconic()) {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        RECT rect;
        GetClientRect(&rect);
        int x = (rect.right - rect.left - cxIcon + 1) / 2;
        int y = (rect.bottom - rect.top - cyIcon + 1) / 2;
        dc.DrawIcon(x, y, m_hIcon);
    } else {
        CDialog::OnPaint();
    }
}

// The icon shown while a minimised window is dragged.
// 0x00409880
HCURSOR CNornVerterDlg::OnQueryDragIcon()
{
    return (HCURSOR)m_hIcon;
}

// Close: ends the dialog (and with it the program).
// 0x00409890
void CNornVerterDlg::OnOK()
{
    CDialog::OnOK();
}

// Browse: lets the player pick one or more Creatures 1 exports and converts each, showing progress and the result.
// Failures show the converter's messages in a message box.
// FIXED (was ORIGINAL QUIRK): release the filter and title buffers unconditionally after DoModal (both OK and Cancel).
// 0x004098a0
// the files chosen in the file dialog converted one by one (each a batch conversion: the converter keeps the list of
// converted files); after the last, the completion message (or, when nothing was converted, the messages with the
// instructions again) in the results box.
void CNornVerterDlg::OnBrowse()
{
    CString title;
    CString filter;
    CString extension;
    filter.LoadString(IDS_EXPORT_FILTER);
    extension.LoadString(IDS_EXPORT_EXTENSION);
    title.LoadString(IDS_CONVERT);
    char fileNames[FILE_NAMES_SIZE] = " ";

    CSFCFileDialog dlg(TRUE, extension, "", FILE_DIALOG_FLAGS, filter.GetBuffer(RESOURCE_TEXT_LENGTH));
    dlg.m_ofnTitle = title.GetBuffer(RESOURCE_TEXT_LENGTH);
    dlg.m_ofnFile = fileNames;
    dlg.m_ofnMaxFile = sizeof(fileNames);
    m_data.Reset(false);

    int result = dlg.DoModal();
    filter.ReleaseBuffer();
    title.ReleaseBuffer();

    if (result == IDOK) {
        CString path = dlg.GetPathName();
        m_data.m_sourcePath = path;
        POSITION pos = dlg.GetStartPosition();
        path = dlg.GetNextPathName(pos);
        while (!path.IsEmpty()) {
            CWaitCursor wait;
            m_batch = true;
            CString status;
            AfxFormatString1(status, IDS_CONVERTING, path);
            if (CWnd* results = GetDlgItem(IDC_RESULTS))
                results->SetWindowText(status);

            if (!ConvertFile(path) && m_data.m_messages.GetLength() > 0)
                AfxMessageBox(m_data.m_messages, MB_OK, 0);

            if (pos != NULL) {
                path = dlg.GetNextPathName(pos);
            } else {
                m_batch = false;
                path.Empty();
                if (m_data.m_converted.IsEmpty()) {
                    CString instructions;
                    instructions.LoadString(IDS_INSTRUCTIONS);
                    m_data.m_messages += "\r\n\r\n" + instructions;
                    if (CWnd* results = GetDlgItem(IDC_RESULTS))
                        results->SetWindowText(m_data.m_messages);
                } else {
                    CString complete;
                    AfxFormatString2(complete, IDS_COMPLETE, m_data.m_sourcePath, m_data.m_converted);
                    if (CWnd* results = GetDlgItem(IDC_RESULTS))
                        results->SetWindowText(complete);
                }
            }
        }
    } else {
        m_batch = false;
    }
}

// Converts one file and shows the completion text (with the files converted so far) on success.
// ORIGINAL QUIRK: OnBrowse sets m_batch before every call, so the !m_batch branch below is never taken.
// 0x00409d10
// a failed single conversion still shows the completion message (with the files converted so far); in a batch the caller
// shows the converter's messages
bool CNornVerterDlg::ConvertFile(CString path)
{
    m_data.Reset(m_batch);
    if (!m_converter.Convert(path)) {
        if (!m_batch) {
            CString text;
            AfxFormatString2(text, IDS_COMPLETE, m_data.m_sourcePath, m_data.m_converted);
            if (CWnd* results = GetDlgItem(IDC_RESULTS))
                results->SetWindowText(text);
        }
        return false;
    }

    CString text;
    AfxFormatString2(text, IDS_COMPLETE, m_data.m_sourcePath, m_data.m_converted);
    if (CWnd* results = GetDlgItem(IDC_RESULTS))
        results->SetWindowText(text);
    return true;
}

// Nothing beyond MFC's own clean-up (an AppWizard stub).
// 0x00409e60
void CNornVerterDlg::OnDestroy()
{
    CDialog::OnDestroy();
}

// Paints the background: bitmap 0x89, tinted to the system button colour, tiled over the dialog.
// LOGIC NOTE: the bitmap is loaded and tinted afresh on every erase.
// 0x00409e70
// the background bitmap, tinted with the button face colour, tiled over the client area
BOOL CNornVerterDlg::OnEraseBkgnd(CDC* pDC)
{
    if (pDC == NULL)
        return FALSE;
    CDC memDC;
    Dib background;
    try {
        background.LoadBmp(IDB_BACKGROUND);
    } catch (const CKitException&) {
        return FALSE;
    }
    if (background.info == NULL || background.hBitmap == NULL)
        return FALSE;
    const int tileWidth = background.info->bmiHeader.biWidth;
    const int tileHeight = abs(background.info->bmiHeader.biHeight);
    if (tileWidth <= 0 || tileHeight <= 0)
        return FALSE;
    background.Tint(0, 0, tileWidth, tileHeight, GetSysColor(COLOR_BTNFACE));
    HDC hMemDC = ::CreateCompatibleDC(pDC->GetSafeHdc());
    if (hMemDC == NULL)
        return FALSE;
    memDC.Attach(hMemDC);
    CBitmap* pOldBitmap = memDC.SelectObject(CBitmap::FromHandle(background.hBitmap));

    RECT rect;
    GetClientRect(&rect);
    for (int y = 0; y < rect.bottom - rect.top; y += tileHeight) {
        for (int x = 0; x < rect.right - rect.left; x += tileWidth) {
            pDC->BitBlt(x, y, tileWidth, tileHeight, &memDC, 0, 0, SRCCOPY);
        }
    }

    if (pOldBitmap != NULL)
        memDC.SelectObject(pOldBitmap);
    return TRUE;
}

// Shows the splash window as the dialog is created.
// 0x0040a020
int CNornVerterDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CDialog::OnCreate(lpCreateStruct) == -1)
        return -1;

    CSplashWnd::ShowSplashScreen(this);
    return 0;
}
