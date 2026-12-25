// NornVerter.exe's copy of CSFCFileDialog (the game's file dialog) from Creatures 2. Class declaration: src/sfc_file_dialog.h.
// Its runtime class and message map expanded (MFC 4.2, _AFXDLL, IMPLEMENT_DYNAMIC; no message entries).
// Compiler-generated, not reconstructed as source: 0x00409cc0 destructor, 0x0040e6e0 scalar deleting destructor.
#include <windows.h>
#include "sfc_file_dialog.h"

// RE_CLASS(CSFCFileDialog)
// RE_HOOK(GetRuntimeClass, 0x0040e690)
// RE_HOOK(CSFCFileDialog, 0x0040e6a0)
// RE_HOOK(GetMessageMap, 0x0040e710)
// RE_HOOK(OnInitDialog, 0x0040e720)

static CRuntimeClass* __stdcall CSFCFileDialog_GetBaseClass()  // 0x0040e680
{
    return RUNTIME_CLASS(CFileDialog);
}

const CRuntimeClass CSFCFileDialog::classCSFCFileDialog = {
    "CSFCFileDialog", sizeof(CSFCFileDialog), 0xFFFF, NULL, &CSFCFileDialog_GetBaseClass, NULL};

static const AFX_MSGMAP* __stdcall CSFCFileDialog_GetBaseMessageMap()  // 0x0040e700
{
    return &CFileDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CSFCFileDialog_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CSFCFileDialog::messageMap = {&CSFCFileDialog_GetBaseMessageMap, CSFCFileDialog_messageEntries};

// MFC run-time type information: this class's CRuntimeClass.
// 0x0040e690
CRuntimeClass* CSFCFileDialog::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSFCFileDialog::classCSFCFileDialog;
}

// Passes everything to CFileDialog.
// 0x0040e6a0
CSFCFileDialog::CSFCFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt, LPCSTR lpszFileName, DWORD dwFlags,
                               LPCSTR lpszFilter, CWnd* pParentWnd)
    : CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
}

// MFC message map lookup: this class's (empty) map.
// 0x0040e710
const AFX_MSGMAP* CSFCFileDialog::GetMessageMap() const
{
    return &CSFCFileDialog::messageMap;
}

// Relabels the read-only check box "Filter Swear Words:" and ticks it.
// FIXED (was ORIGINAL QUIRK): check parent and pCheck for NULL before calling SetWindowText/SetCheck, and call
// e->Delete() on CMemoryException*. (The check box itself remains unused in NornVerter.)
// 0x0040e720
// the label is NornVerter.exe's string IDS_FILTER_SWEAR_WORDS (Creatures2.exe loads it from 0xee)
BOOL CSFCFileDialog::OnInitDialog()
{
    CFileDialog::OnInitDialog();

    // The read-only check box: in the dialog itself, or (Explorer style) in its parent
    CWnd* pCheck = GetDlgItem(IDC_READ_ONLY);
    if (pCheck == NULL) {
        HWND hParent = ::GetParent(m_hWnd);
        if (hParent != NULL) {
            CWnd* pParent = CWnd::FromHandle(hParent);
            if (pParent != NULL)
                pCheck = pParent->GetDlgItem(IDC_READ_ONLY);
        }
    }
    if (pCheck != NULL) {
        CString strLabel;
        try {
            strLabel.LoadString(IDS_FILTER_SWEAR_WORDS);
        } catch (CMemoryException* e) {
            e->ReportError();
            e->Delete();
        }
        pCheck->SetWindowText(strLabel);
        ((CButton*)pCheck)->SetCheck(1);
    }
    return TRUE;
}
