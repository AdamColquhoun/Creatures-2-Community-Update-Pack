// NornVerter.exe's copy of CSFCFileDialog from Creatures 2: a CFileDialog whose "Open as read-only" check box (0x410,
// in the dialog or its Explorer-style parent) is relabelled "Filter Swear Words:" (NornVerter.exe string 0x69;
// Creatures2.exe 0xee) and checked. NornVerter's converter dialog uses it to pick Creatures 1 exports. Members are in
// src/sfc_file_dialog.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

enum { IDC_READ_ONLY = 0x410 };           // the file dialog's "Open as read-only" check box (chx1)
enum { IDS_FILTER_SWEAR_WORDS = 0x69 };  // "Filter Swear Words:"

// A file dialog whose read-only box is reused as a "filter swear words" option.
class CSFCFileDialog : public CFileDialog {  // vtable 0x00416df8, CRuntimeClass 0x00416dc0, 0x1fc bytes
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSFCFileDialog;    // 0x00416dc0 (schema 0xffff; its _GetBaseClass, Creatures2.exe 0x00451380,
                                                       // returns RUNTIME_CLASS(CFileDialog))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040e690

    CSFCFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt = NULL, LPCSTR lpszFileName = NULL,
                   DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, LPCSTR lpszFilter = NULL,
                   CWnd* pParentWnd = NULL);           // 0x0040e6a0
    // the destructor is implicit: 0x00409cc0 (shared, ~CFileDialog inlined) and the scalar deleting destructor
    // 0x0040e6e0 are compiler-generated
    virtual const AFX_MSGMAP* GetMessageMap() const;   // 0x0040e710, vtable +0x30
    virtual BOOL OnInitDialog();                       // 0x0040e720, vtable +0xc4

    static const AFX_MSGMAP messageMap;                // 0x00416dd8 (no entries)
};
VALIDATE_SIZE(CSFCFileDialog, 0x1fc);
