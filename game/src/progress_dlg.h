// Creatures2.exe file-conversion progress dialog (CProgressDialog).
//
// A modeless window with a progress bar that the game shows while it works through a batch of files (for example
// converting images): "Image 3 of 10:" followed by a label, an optional message and the bar. Built on CBitmapDialog
// (template 0xcd, the wallpaper.bmp of directory 6) with a counter text (0x40c, "Image %d of %d:" + tab + label), a
// message text (0x40b) and a progress bar (0x40a). Created modeless by CProgressThread (0x00445070). Members are in
// src/progress_dlg.cpp.
#pragma once
#include "bitmap_dialog.h"
#include "layout_check.h"

// The progress window. The caller drives it through SetRange, StepIt, NextFile and Close.
class CProgressDialog : public CBitmapDialog {  // vtable 0x0046570c, RTTI .?AVCProgressDialog@@, 0x16c bytes
public:
    CStatic m_counterText;     // +0x94  DDX_Control 0x40c (inline CStatic(): its vtable 0x004658ac)
    CStatic m_messageText;     // +0xd4  DDX_Control 0x40b
    CProgressCtrl m_progress;  // +0x114 DDX_Control 0x40a (inline CProgressCtrl(): its vtable 0x004657e8)
    CString m_message;         // +0x154 DDX_Text 0x40b, at most 255 characters
    BOOL m_closed;             // +0x158 set by Close
    int m_fileIndex;           // +0x15c the counter's first number
    int m_fileCount;           // +0x160 the counter's second number (also ShowFileCount's bar position)
    int m_range;               // +0x164 the bar's upper bound
    CString m_label;           // +0x168 appended to the counter after a tab

    CProgressDialog(CWnd* pParentWnd, UINT nMessageID);  // 0x00444af0 (nMessageID (UINT)-1: no message)
    virtual ~CProgressDialog();                          // 0x00444c70 (scalar deleting destructor 0x00444c50)
    virtual const AFX_MSGMAP* GetMessageMap() const;     // 0x00444d90, vtable +0x30
    virtual void DoDataExchange(CDataExchange* pDX);     // 0x00444d20, vtable +0x8c
    virtual BOOL OnInitDialog();                         // 0x00444e10, vtable +0xc4
    void SetLabel(UINT nID);                             // 0x00444da0
    void SetFileCount(int count);                        // 0x00444e20
    void SetRange(int range);                            // 0x00444e30
    void Close();                                        // 0x00444e80
    // F5: 0x00444e80 is referenced only by this class's vtable (+0xd0): it is the OnCancel override (Esc /
    // Cancel close the modeless dialog through Close's m_closed and DestroyWindow, not CDialog::OnCancel's EndDialog).
    // The override is kept as a call of Close so the hooked name stays. (F5, xpvalidate/NOTES.md) MSVC ABI only: the
    // native shim's MFC never dispatches OnCancel, and the gate drivers emit this vtable without Close.
#ifdef _MSC_VER
    virtual void OnCancel() { Close(); }                 // vtable +0xd0
#endif
    void StepIt();                                       // 0x00444e90
    void ShowFileCount();                                // 0x00444eb0
    void NextFile();                                     // 0x00444ed0
    void UpdateText();                                   // 0x00444ee0

    static const AFX_MSGMAP messageMap;                  // 0x004656e8 (no entries)
};
VALIDATE_SIZE(CProgressDialog, 0x16c);
VALIDATE_OFFSET(CProgressDialog, m_counterText, 0x94);
VALIDATE_OFFSET(CProgressDialog, m_progress, 0x114);
VALIDATE_OFFSET(CProgressDialog, m_message, 0x154);
VALIDATE_OFFSET(CProgressDialog, m_label, 0x168);
