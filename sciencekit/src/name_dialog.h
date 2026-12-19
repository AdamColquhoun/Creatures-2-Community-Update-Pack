// ScienceKit.exe "name" dialog: the modal "New Theme" box (template 0x88: "Enter a name for the new theme:", one edit
// box IDC 0x404, OK / Cancel) that CBiochemPage::OnSaveTheme uses to ask for the name of a new theme. The caller may
// preset m_name; OnInitDialog shows it selected, OK reads the edit box back into m_name, Cancel empties it (the caller
// only adds a theme for a non-empty name). The dialog's code is 0x0040b1e0..0x0040b330 (its constructor stores the
// vtable 0x00416768 whose slots are the members below).
// No CRuntimeClass (GetRuntimeClass is CDialog's, vtable +0x00 0x00411f08). vtable 0x00416768 (54 slots: GetMessageMap
// +0x30, DoDataExchange +0x8c, OnInitDialog +0xc4, OnOK +0xcc, OnCancel +0xd0), message map 0x00416748 (no entries;
// its _GetBaseMessageMap is the folded 0x00405f50 = &CDialog::messageMap, shared with CWaitDialog).
// Definitions are in src/name_dialog.cpp, except GetName: an out-of-line copy of an inline accessor emitted in
// CBiochemPage's unit, defined in src/biochem_page.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CNameDialog : public CDialog {  // 0xa4 bytes
public:
    CEdit m_edit;      // +0x60 IDC 0x404 (inline-constructed: CWnd() + CEdit's vtable 0x00416840)
    CString m_name;    // +0xa0 shown on OnInitDialog, read back by OnOK, emptied by OnCancel

    CNameDialog(CWnd* pParent = NULL);  // 0x0040b1e0 (CDialog(0x88, pParent))
    // ~CNameDialog is implicit (0x004047c0, emitted in CBiochemPage's unit; scalar deleting destructor 0x0040b250)
    CString GetName() const;            // 0x00404790 (src/biochem_page.cpp)

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x0040b270
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x0040b2a0
    virtual void OnOK();                              // vtable +0xcc 0x0040b2f0
    virtual void OnCancel();                          // vtable +0xd0 0x0040b310

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x0040b290
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00416750
    static const AFX_MSGMAP messageMap;               // 0x00416748
};
VALIDATE_SIZE(CNameDialog, 0xa4);
VALIDATE_OFFSET(CNameDialog, m_edit, 0x60);
VALIDATE_OFFSET(CNameDialog, m_name, 0xa0);
