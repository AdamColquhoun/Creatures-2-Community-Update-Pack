// ScienceKit.exe "New Theme" name dialog of the biochemistry page. Class declaration: src/name_dialog.h.
// BEGIN_MESSAGE_MAP(CNameDialog, CDialog) written out (MFC 4.2, _AFXDLL); the overrides are ClassWizard's.
// Compiler-generated, not reconstructed as source: 0x0040b250 the scalar deleting destructor (around the implicit
// destructor 0x004047c0), 0x0040b330 CEdit's scalar deleting destructor (m_edit's vtable is emitted here).
// Identical-code folding: CNameDialog::_GetBaseMessageMap is CWaitDialog::_GetBaseMessageMap (0x00405f50).
#include <windows.h>
#include "name_dialog.h"

// RE_CLASS(CNameDialog)
// RE_HOOK(CNameDialog, 0x0040b1e0)
// RE_HOOK(DoDataExchange, 0x0040b270)
// RE_HOOK(GetMessageMap, 0x0040b290)
// RE_HOOK(OnInitDialog, 0x0040b2a0)
// RE_HOOK(OnOK, 0x0040b2f0)
// RE_HOOK(OnCancel, 0x0040b310)

static const UINT IDD_NEW_THEME = 0x88;
static const UINT IDC_NAME = 0x404;

static const AFX_MSGMAP* __stdcall CNameDialog_GetBaseMessageMap()  // folded into 0x00405f50 in the binary
{
    return &CDialog::messageMap;
}

const AFX_MSGMAP_ENTRY CNameDialog::_messageEntries[] = {
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNameDialog::messageMap = {&CNameDialog_GetBaseMessageMap, &CNameDialog::_messageEntries[0]};

// A dialog on template 0x88 with an empty name.
// 0x0040b1e0
CNameDialog::CNameDialog(CWnd* pParent) : CDialog(IDD_NEW_THEME, pParent)
{
}

// Binds m_edit to the name edit box.
// 0x0040b270
void CNameDialog::DoDataExchange(CDataExchange* pDX)
{
    // ORIGINAL QUIRK: CDialog::DoDataExchange is not called (it does nothing)
    DDX_Control(pDX, IDC_NAME, m_edit);
}

// MFC message-map plumbing.
// 0x0040b290
const AFX_MSGMAP* CNameDialog::GetMessageMap() const
{
    return &CNameDialog::messageMap;
}

// Shows the preset name ready to be typed over.
// 0x0040b2a0: the preset name, all of it selected, with the focus in the edit box
BOOL CNameDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
    m_edit.SetWindowText(m_name);
    m_edit.SetSel(0, -1);
    m_edit.SetFocus();
    return FALSE;  // the focus was set
}

// OK: keeps the typed name.
// 0x0040b2f0
void CNameDialog::OnOK()
{
    m_edit.GetWindowText(m_name);
    CDialog::OnOK();
}

// Cancel: an empty name means "no new theme".
// 0x0040b310
void CNameDialog::OnCancel()
{
    m_name.Empty();
    CDialog::OnCancel();
}
