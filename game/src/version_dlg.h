// Creatures2.exe "About" dialog (CVersionDlg).
//
// The About box: the version line ("1.0.38   (Release)"), the copyright warning (string 0xe147) and a number
// from the application object (+0xb48, DDX 0x411, 4..40; its meaning is not known). Built on CBitmapDialog (template
// 0x64, the wallpaper.bmp of directory 6). Members are in src/version_dlg.cpp.
#pragma once
#include "bitmap_dialog.h"
#include "layout_check.h"

// The About box.
class CVersionDlg : public CBitmapDialog {  // vtable 0x00466e7c, RTTI .?AVCVersionDlg@@, 0xc0 bytes
public:
    CString m_version;    // +0x94 DDX_Text 0x3f2, at most 64 characters ("%s.%s   (%s)")
    CString m_copyright;  // +0x98 DDX_Text 0x40e, at most 512 characters (string 0xe147)
    UINT m_appValue;      // +0x9c DDX_Text 0x411, 4..40 (the application object's +0xb48)
    Dib m_dib;            // +0xa0 constructed and destroyed only (ORIGINAL QUIRK: unused)

    CVersionDlg(CWnd* pParentWnd);                     // 0x0045c3f0
    virtual ~CVersionDlg();                            // 0x00457c30 (scalar deleting destructor 0x0045c4f0)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // 0x0045c580, vtable +0x30
    virtual void DoDataExchange(CDataExchange* pDX);   // 0x0045c510, vtable +0x8c
    virtual BOOL OnInitDialog();                       // 0x0045c590, vtable +0xc4
    virtual void OnOK();                               // 0x0045c5f0, vtable +0xcc

    static const AFX_MSGMAP messageMap;                // 0x00466e58
};
VALIDATE_SIZE(CVersionDlg, 0xc0);
VALIDATE_OFFSET(CVersionDlg, m_version, 0x94);
VALIDATE_OFFSET(CVersionDlg, m_copyright, 0x98);
VALIDATE_OFFSET(CVersionDlg, m_appValue, 0x9c);
VALIDATE_OFFSET(CVersionDlg, m_dib, 0xa0);
