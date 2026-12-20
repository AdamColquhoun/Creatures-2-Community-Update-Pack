// Creatures2.exe "name this place" dialog (CPlaceDlg). Class declaration: src/place_dlg.h.
// Its message map is expanded by hand (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source: 0x004449e0
// scalar deleting destructor.
#include <windows.h>
#include "place_dlg.h"
#include "file_path.h"

// RE_CLASS(CPlaceDlg)
// RE_HOOK(CPlaceDlg, 0x00444920)
// RE_HOOK(~CPlaceDlg, 0x00444a00)
// RE_HOOK(GetMessageMap, 0x00444aa0)
// RE_HOOK(DoDataExchange, 0x00444a70)
// RE_HOOK(OnInitDialog, 0x00444ac0)
// RE_HOOK(OnChangeName, 0x00444ab0)

static const AFX_MSGMAP* __stdcall CPlaceDlg_GetBaseMessageMap()  // 0x0045af30 (folded with CBitmapDialog::GetMessageMap)
{
    return &CBitmapDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CPlaceDlg_messageEntries[] = {
    {WM_COMMAND, EN_CHANGE, 0x3f4, 0x3f4, 12, (AFX_PMSG)&CPlaceDlg::OnChangeName},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CPlaceDlg::messageMap = {&CPlaceDlg_GetBaseMessageMap, CPlaceDlg_messageEntries};

static const UINT IDD_PLACE = 0x8e;

// Uses the game's wallpaper.bmp as the background. g_app + 0x738 appears to hold the path of the game's image
// directory (directory 6), ending in a backslash.
// 0x00444920
CPlaceDlg::CPlaceDlg(CWnd* pParentWnd)
    : CBitmapDialog(IDD_PLACE, CString((LPCSTR)(g_app + 0x738)) + "wallpaper.bmp", pParentWnd)
{
    m_name = "";
}

// Nothing to do beyond the members.
// 0x00444a00
CPlaceDlg::~CPlaceDlg()
{
}

// MFC message map lookup: this class's map (EN_CHANGE of the name box).
// 0x00444aa0
const AFX_MSGMAP* CPlaceDlg::GetMessageMap() const
{
    return &CPlaceDlg::messageMap;
}

// Moves the name between m_name and the edit box. Filling the box also limits it to 20 characters, so the
// validation on the way back cannot fail.
// 0x00444a70
void CPlaceDlg::DoDataExchange(CDataExchange* pDX)
{
    CBitmapDialog::DoDataExchange(pDX);
    DDX_Text(pDX, 0x3f4, m_name);
    DDV_MaxChars(pDX, m_name, 20);
}

// Starts the name box off with the placeholder "< ? >".
// 0x00444ac0
BOOL CPlaceDlg::OnInitDialog()
{
    CBitmapDialog::OnInitDialog();
    m_name = "< ? >";
    UpdateData(FALSE);
    return TRUE;
}

// Every change in the name box is copied into m_name at once.
// 0x00444ab0
void CPlaceDlg::OnChangeName()
{
    UpdateData(TRUE);
}
