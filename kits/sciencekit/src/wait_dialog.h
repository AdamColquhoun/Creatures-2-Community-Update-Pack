// ScienceKit.exe "please wait" box (the same code as HealthKit.exe's): a modeless CDialog (template 0x92) that
// CGeneticsPage (0x00407710) and CPhysicalPage (0x0040d0f0) show while they fetch a creature's data from the game; it
// centres itself on its parent when created and Cancel destroys it. The constructor is inline (CDialog() + the vtable
// store, in its users), the destructor 0x00407a80 is CDialog's (jmp; scalar deleting destructor 0x00407a90). vtable
// 0x004164a0, message map 0x004160d0 (its _GetBaseMessageMap 0x00405f50 is shared with CNameDialog's map 0x00416748,
// folded). No CRuntimeClass (GetRuntimeClass is CDialog's). Definitions are in src/wait_dialog.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CWaitDialog : public CDialog {
public:
    CWaitDialog() {}

    int OnCreate(LPCREATESTRUCT lpCreateStruct);   // WM_CREATE 0x00405f80
    virtual void OnCancel();                       // vtable +0xd0 0x00405f70
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x64 0x00406030

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00405f50
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00405f60
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x004160d8
    static const AFX_MSGMAP messageMap;               // 0x004160d0
};
VALIDATE_SIZE(CWaitDialog, 0x60);
