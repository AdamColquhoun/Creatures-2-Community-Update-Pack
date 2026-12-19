// Creatures2.exe file dialog (CSFCFileDialog).
//
// The standard Windows Open / Save dialog, with its "Open as read-only" check box relabelled "Filter Swear Words:"
// (string 0xee) and ticked. AskFileName (src/file_path.cpp) reads the player's choice back through OFN_READONLY. The check box (0x410)
// is found in the dialog or, for the Explorer-style dialog, its parent. Members are in src/sfc_file_dialog.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A file dialog whose read-only box is reused as a "filter swear words" option.
class CSFCFileDialog : public CFileDialog {  // vtable 0x00466584, CRuntimeClass 0x00466548, 0x1fc bytes
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSFCFileDialog;    // 0x00466548 (schema 0xffff; its _GetBaseClass, 0x00451380,
                                                       // returns RUNTIME_CLASS(CFileDialog))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00451390

    CSFCFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt = NULL, LPCSTR lpszFileName = NULL,
                   DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, LPCSTR lpszFilter = NULL,
                   CWnd* pParentWnd = NULL);           // 0x004513a0
    // the destructor is implicit: 0x004206d0 (shared, ~CFileDialog inlined) and the scalar deleting destructor
    // 0x004513e0 are compiler-generated
    virtual const AFX_MSGMAP* GetMessageMap() const;   // 0x00451410, vtable +0x30
    virtual BOOL OnInitDialog();                       // 0x00451420, vtable +0xc4

    static const AFX_MSGMAP messageMap;                // 0x00466560 (no entries)
};
VALIDATE_SIZE(CSFCFileDialog, 0x1fc);
