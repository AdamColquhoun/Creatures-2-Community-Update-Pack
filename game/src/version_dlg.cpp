// Creatures2.exe "About" dialog (CVersionDlg). Class declaration: src/version_dlg.h.
// Its message map is expanded by hand (MFC 4.2, _AFXDLL; no entries). Compiler-generated, not reconstructed as source:
// 0x0045c4f0 scalar deleting destructor.
#include <windows.h>
#include "version_dlg.h"
#include "file_path.h"

// RE_CLASS(CVersionDlg)
// RE_HOOK(CVersionDlg, 0x0045c3f0)
// RE_HOOK(~CVersionDlg, 0x00457c30)
// RE_HOOK(GetMessageMap, 0x0045c580)
// RE_HOOK(DoDataExchange, 0x0045c510)
// RE_HOOK(OnInitDialog, 0x0045c590)
// RE_HOOK(OnOK, 0x0045c5f0)

static const AFX_MSGMAP* __stdcall CVersionDlg_GetBaseMessageMap()  // 0x0045af30 (folded with CBitmapDialog::GetMessageMap)
{
    return &CBitmapDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CVersionDlg_messageEntries[] = {
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CVersionDlg::messageMap = {&CVersionDlg_GetBaseMessageMap, CVersionDlg_messageEntries};

static const UINT IDD_VERSION = 0x64;
static const UINT IDS_COPYRIGHT = 0xe147;

// Uses the game's wallpaper.bmp as the background; the texts are filled in when the dialog opens.
// 0x0045c3f0
CVersionDlg::CVersionDlg(CWnd* pParentWnd)
    : CBitmapDialog(IDD_VERSION, CString((LPCSTR)(g_app + 0x738)) + "wallpaper.bmp", pParentWnd)
{
    m_version = "";
    m_copyright = "";
    m_appValue = 0;
}

// Destroys the About box; the members clean themselves up.
// 0x00457c30
CVersionDlg::~CVersionDlg()
{
    // Intentionally empty: the compiler emits ~Dib (m_dib +0xa0), ~CString (m_copyright +0x98,
    // m_version +0x94), the inlined CBitmapDialog members (~CString m_path +0x90, ~Dib m_dib +0x64)
    // and ~CDialog, in reverse construction order.
}

// MFC message map lookup: this class's (empty) map.
// 0x0045c580
const AFX_MSGMAP* CVersionDlg::GetMessageMap() const
{
    return &CVersionDlg::messageMap;
}

// Moves the three texts into their controls.
// LOGIC NOTE: the 4..40 range check only runs when reading back (OK). If the application value were outside it,
// OK would show MFC's range message instead of closing the box.
// 0x0045c510
void CVersionDlg::DoDataExchange(CDataExchange* pDX)
{
    CBitmapDialog::DoDataExchange(pDX);
    DDX_Text(pDX, 0x3f2, m_version);
    DDV_MaxChars(pDX, m_version, 64);
    DDX_Text(pDX, 0x40e, m_copyright);
    DDV_MaxChars(pDX, m_copyright, 512);
    DDX_Text(pDX, 0x411, m_appValue);
    DDV_MinMaxUInt(pDX, m_appValue, 4, 40);
}

// Fills in the version line, the copyright warning and the application value, and shows them.
// 0x0045c590
BOOL CVersionDlg::OnInitDialog()
{
    CBitmapDialog::OnInitDialog();
    m_version.Format("%s.%s   (%s)", "1.0", "37", "Release");
    m_copyright.LoadString(IDS_COPYRIGHT);
    m_appValue = *(UINT*)(g_app + 0xb48);
    UpdateData(FALSE);
    return TRUE;
}

// OK: the default (read back the controls, then close).
// 0x0045c5f0
void CVersionDlg::OnOK()
{
    CDialog::OnOK();
}
