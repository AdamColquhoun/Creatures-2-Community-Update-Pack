// Creatures2.exe "Tip of the Day" dialog (CTipDlg).
//
// Shown at start-up (unless the player turned it off): a light bulb, "Did you know..." and one tip, with a Next Tip
// button. It is Microsoft's Component Gallery "Tip of the Day" component on a CBitmapDialog (template 0x6a). The tips
// come from the localized tips file (.\tips<LNG>.txt), one per line, with blank lines and lines starting with ';'
// skipped. The startup flag, the file position (so the next run continues with the next tip) and the file's time stamp
// are kept in g_registry (HKCU). Members are in src/tip_dlg.cpp.
#pragma once
#include <stdio.h>
#include "bitmap_dialog.h"
#include "layout_check.h"

// The Tip of the Day dialog.
class CTipDlg : public CBitmapDialog {  // vtable 0x00466d2c, RTTI .?AVCTipDlg@@, 0xa0 bytes
public:
    BOOL m_bStartup;   // +0x94 DDX_Check 0x3e9 ("TipStartup")
    CString m_strTip;  // +0x98 DDX_Text 0x3ec
    FILE* m_pStream;   // +0x9c the tips file (not set when the file is not found)

    CTipDlg(CWnd* pParent);                                                  // 0x0045aba0
    virtual ~CTipDlg();                                                      // 0x0045ae40 (scalar deleting destructor 0x0045ae20)
    virtual const AFX_MSGMAP* GetMessageMap() const;                         // 0x0045af40, vtable +0x30
    virtual void DoDataExchange(CDataExchange* pDX);                         // 0x0045aef0, vtable +0x8c
    virtual BOOL OnInitDialog();                                             // 0x0045b070, vtable +0xc4
    virtual void OnOK();                                                     // 0x0045b040, vtable +0xcc
    void GetNextTipString(CString& strNext);                                 // 0x0045af80
    BOOL FindLocalizedFile(LPCSTR dir, LPCSTR name, LPCSTR ext, CString& path);  // 0x0045b360
    void OnNextTip();                                                        // 0x0045af50 (BN_CLICKED 0x3ea, AfxSig_vv)
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);                 // 0x0045b000 (WM_CTLCOLOR, AfxSig_hDWw)
    void OnPaint();                                                          // 0x0045b0a0 (WM_PAINT, AfxSig_vv)
    void OnTimer(UINT nIDEvent);                                             // 0x0045b510 (WM_TIMER, AfxSig_vw)

    static const AFX_MSGMAP messageMap;                                      // 0x00466ca8
};
VALIDATE_SIZE(CTipDlg, 0xa0);
VALIDATE_OFFSET(CTipDlg, m_bStartup, 0x94);
VALIDATE_OFFSET(CTipDlg, m_strTip, 0x98);
VALIDATE_OFFSET(CTipDlg, m_pStream, 0x9c);
