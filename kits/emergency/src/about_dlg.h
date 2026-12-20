// Emergency.exe's About box. No RTTI, so the name is the AppWizard's CAboutDlg (IDD_ABOUTBOX 100, opened by the main
// dialog's system-menu item). It sits on the bitmap-background base so it shows the game's wallpaper like the main
// dialog. The original keeps it in the main dialog's unit (its code lies between CEmergencyApp's and CEmergencyDlg's);
// here it has its own unit (one class per file).
// vtable 0x004042f0 (CDialog's 54 slots): +0x30 GetMessageMap 0x00402090, +0x8c DoDataExchange 0x00402080, +0xc4
// CBitmapDialog::OnInitDialog 0x00401960 (not overridden); no new virtual functions. Message map 0x00404208 (entries
// 0x00404210, none; base getter 0x00402220, folded with CBitmapDialog::GetMessageMap).
// Compiler-generated: the destructor 0x00402020 is implicit (CBitmapDialog's members and CDialog only, no vptr store;
// CEmergencyDlg::OnSysCommand inlines it for its stack About box, and that function's unwind funclet 0x004036b0 jumps
// to it); 0x00402000 is its scalar deleting destructor.
#pragma once
#include "bitmap_dialog.h"
#include "layout_check.h"

static const UINT IDD_ABOUTBOX = 100;  // resource.h (AppWizard)

class CAboutDlg : public CBitmapDialog {  // vtable 0x004042f0; 0x94 bytes (no members of its own)
public:
    enum { IDD = IDD_ABOUTBOX };

    CAboutDlg();  // 0x00401f60

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x00402080

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // folded into 0x00402220 (CBitmapDialog::GetMessageMap)
    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00402090
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00404210
    static const AFX_MSGMAP messageMap;                       // 0x00404208
};
VALIDATE_SIZE(CAboutDlg, 0x94);
