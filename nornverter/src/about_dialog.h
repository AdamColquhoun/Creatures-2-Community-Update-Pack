// NornVerter.exe About box: AppWizard's CAboutDlg (dialog template 100: the icon, "NornVerter
// Version 1.0", the copyright and OK), opened from the system menu of the converter dialog. Members are in
// src/about_dialog.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CAboutDlg : public CDialog {  // vtable 0x00416838, 0x60 bytes, no CRuntimeClass
public:
    enum { IDD = 100 };  // IDD_ABOUTBOX

    CAboutDlg();                                              // 0x00409250
    // the destructor is implicit (~CDialog: its scalar deleting destructor 0x00409270 calls the 0x0040a080 thunk of it)
    virtual void DoDataExchange(CDataExchange* pDX);          // vtable +0x8c: no data; folded into the shared empty `ret 4` 0x0040b070
    virtual const AFX_MSGMAP* GetMessageMap() const;          // 0x00409290, vtable +0x30

    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00416758 (no entries)
    static const AFX_MSGMAP messageMap;                       // 0x00416750 (base map: the shared CDialog getter 0x004095c0)
};
VALIDATE_SIZE(CAboutDlg, 0x60);
