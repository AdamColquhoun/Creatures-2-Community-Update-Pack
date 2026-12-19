// Creatures2.exe file dialog (CSFCFileDialog). Class declaration: src/sfc_file_dialog.h.
// Its runtime class and message map are expanded by hand (MFC 4.2, _AFXDLL, IMPLEMENT_DYNAMIC; no message entries).
// Compiler-generated, not reconstructed as source: 0x004206d0 destructor, 0x004513e0 scalar deleting destructor.
#include <windows.h>
#include "sfc_file_dialog.h"

// RE_CLASS(CSFCFileDialog)
// RE_HOOK(GetRuntimeClass, 0x00451390)
// RE_HOOK(CSFCFileDialog, 0x004513a0)
// RE_HOOK(GetMessageMap, 0x00451410)
// RE_HOOK(OnInitDialog, 0x00451420)

static CRuntimeClass* __stdcall CSFCFileDialog_GetBaseClass()  // 0x00451380
{
    return RUNTIME_CLASS(CFileDialog);
}

const CRuntimeClass CSFCFileDialog::classCSFCFileDialog = {
    "CSFCFileDialog", sizeof(CSFCFileDialog), 0xFFFF, NULL, &CSFCFileDialog_GetBaseClass, NULL};

static const AFX_MSGMAP* __stdcall CSFCFileDialog_GetBaseMessageMap()  // 0x00451400
{
    return &CFileDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CSFCFileDialog_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CSFCFileDialog::messageMap = {&CSFCFileDialog_GetBaseMessageMap, CSFCFileDialog_messageEntries};

// MFC run-time type information: this class's CRuntimeClass.
// 0x00451390
CRuntimeClass* CSFCFileDialog::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSFCFileDialog::classCSFCFileDialog;
}

// Passes everything to CFileDialog.
// 0x004513a0
CSFCFileDialog::CSFCFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt, LPCSTR lpszFileName, DWORD dwFlags,
                               LPCSTR lpszFilter, CWnd* pParentWnd)
    : CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
}

// MFC message map lookup: this class's (empty) map.
// 0x00451410
const AFX_MSGMAP* CSFCFileDialog::GetMessageMap() const
{
    return &CSFCFileDialog::messageMap;
}

static const int ID_READ_ONLY_CHECK = 0x410;  // chx1 (dlgs.h): the common dialog's read-only check box
static const UINT IDS_READ_ONLY_LABEL = 0xee;  // its new label

// Relabels the read-only check box and ticks it.
// LOGIC NOTE: the open dialog shows the box. The save dialog's flags include OFN_HIDEREADONLY, which only hides it,
// so it is still found (and ticked, unseen). If it were missing altogether, pCheck would be NULL and the calls below
// would crash.
// 0x00451420
BOOL CSFCFileDialog::OnInitDialog()
{
    CFileDialog::OnInitDialog();

    // The read-only check box: in the dialog itself, or (Explorer style) in its parent
    CWnd* pCheck = GetDlgItem(ID_READ_ONLY_CHECK);
    if (pCheck == NULL)
        pCheck = CWnd::FromHandle(::GetParent(m_hWnd))->GetDlgItem(ID_READ_ONLY_CHECK);
    CString strLabel;
    try {
        strLabel.LoadString(IDS_READ_ONLY_LABEL);
    } catch (CMemoryException* e) {
        e->ReportError();
    }
    pCheck->SetWindowText(strLabel);
    ((CButton*)pCheck)->SetCheck(1);
    return TRUE;
}
