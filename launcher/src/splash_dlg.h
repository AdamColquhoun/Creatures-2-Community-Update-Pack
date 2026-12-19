// Launcher.exe splash dialog: the title picture shown while the launcher works. Launcher.exe has no RTTI and no
// DECLARE_DYNAMIC classes, so the class name is ours: the modeless dialog 0x66 ("" caption, set to "Creatures 2" by
// CLauncherApp::InitInstance 0x00402680) that shows the start picture (static 0x3e8, SS_BITMAP) and the first line of
// Version.txt (static 0x3e9, hidden until SetVersionText 0x004030a0). One global instance (0x0040c588, 0x108 bytes:
// the next global, its construction guard, is 0x0040c690); its destructor 0x00402810 runs at exit (0x00402800).
// Layout from the constructor 0x00402dc0 (CDialog(0x66, pParent), CStatic at +0x60 / +0xa0, Dib at +0xe4, the icon
// AfxGetApp->LoadIcon(IDR_MAINFRAME 128) at +0xe0: AfxFindResourceHandle(0x80, RT_GROUP_ICON) + LoadIconA, not
// "LoadImageA" as first recorded), DoDataExchange 0x00402e90 (DDX_Control 0x3e9 -> +0x60, 0x3e8 -> +0xa0) and
// OnInitDialog 0x00402ee0 (+0x104 set to 1, cleared by its catch (...) funclet 0x00402fb0).
// vtable 0x00409750 (CDialog's 54 slots; overrides +0x04 the scalar deleting destructor 0x00402e70, +0x30 GetMessageMap
// 0x00402ed0, +0x8c DoDataExchange 0x00402e90, +0xc4 OnInitDialog 0x00402ee0, +0xcc OnOK and +0xd0 OnCancel, both the
// one empty body 0x00403170), message map 0x00409700 (base getter 0x00402ec0: &CDialog::messageMap; WM_PAINT,
// WM_QUERYDRAGICON).
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

// The start picture's file name: a pointer variable (0x0040c128 -> "Title.bmp"), defined with the launcher's other
// file names in src/launcher_app.cpp; OnInitDialog loads it.
extern LPCSTR g_titleBitmapFile;

class CSplashDlg : public CDialog {  // vtable 0x00409750; 0x108 bytes
public:
    enum { IDD = 0x66 };
    CStatic m_version;    // +0x60 static 0x3e9: the Version.txt line (hidden until SetVersionText)
    CStatic m_picture;    // +0xa0 static 0x3e8 (SS_BITMAP): the start picture
    HICON m_hIcon;        // +0xe0 the small (16 x 16) application icon
    Dib m_image;          // +0xe4 the start picture's DIB
    BOOL m_imageLoaded;   // +0x104 OnInitDialog: 1 after the picture loaded, 0 when Dib::LoadBmp threw

    CSplashDlg(CWnd* pParent = NULL);                 // 0x00402dc0
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x00402e90 (the key function)
    virtual ~CSplashDlg();                            // 0x00402810 (scalar deleting destructor 0x00402e70)
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x00402ee0
    virtual void OnOK();                              // vtable +0xcc 0x00403170 (empty: Enter does not close the splash)
    virtual void OnCancel();                          // vtable +0xd0, the same empty body 0x00403170 (folded)
    void OnPaint();                                   // WM_PAINT 0x00402fd0
    HCURSOR OnQueryDragIcon();                        // WM_QUERYDRAGICON 0x00403090
    void SetVersionText(LPCSTR text);                 // 0x004030a0

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00402ec0 (CWorldSwitcherDlg's folded into it)
    virtual const AFX_MSGMAP* GetMessageMap() const;          // vtable +0x30 0x00402ed0
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x00409708
    static const AFX_MSGMAP messageMap;                       // 0x00409700
};
VALIDATE_SIZE(CSplashDlg, 0x108);
VALIDATE_OFFSET(CSplashDlg, m_version, 0x60);
VALIDATE_OFFSET(CSplashDlg, m_picture, 0xa0);
VALIDATE_OFFSET(CSplashDlg, m_hIcon, 0xe0);
VALIDATE_OFFSET(CSplashDlg, m_image, 0xe4);
VALIDATE_OFFSET(CSplashDlg, m_imageLoaded, 0x104);
