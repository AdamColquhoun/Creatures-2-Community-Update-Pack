// HealthKit.exe "please wait" box (the same code as ScienceKit.exe's CWaitDialog, apart from the import / table
// addresses). A modeless CDialog that CFitnessPage::OnCreatureChanged 0x00409130 builds on the stack (inline CDialog()
// #326 + the vtable store, template 0x8c) while it loads; it centres itself on its parent when created and Cancel
// destroys it. vtable 0x004114d0, message map 0x00410cd8 (WM_CREATE only). Its PreCreateWindow 0x00405b00 is
// identical-code folded with CLevelBar's (vtable 0x00410f48 +0x64): one row, this class's (it sits in this object).
// No CRuntimeClass (GetRuntimeClass is CDialog's). Definitions are in src/wait_dialog.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CWaitDialog : public CDialog {
public:
    CWaitDialog() {}

    int OnCreate(LPCREATESTRUCT lpCreateStruct);   // WM_CREATE 0x00405a50
    virtual void OnCancel();                       // vtable +0xd0 0x00405a40
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x64 0x00405b00

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00405a20
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00405a30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00410ce0
    static const AFX_MSGMAP messageMap;               // 0x00410cd8
};
VALIDATE_SIZE(CWaitDialog, 0x60);
