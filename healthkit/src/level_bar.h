// HealthKit.exe level bar (code range 0x004076c0..0x00407a30; the name is ours): a CStatic that shows a value between
// m_min and m_max as a bar, filled from the left (or from the bottom when m_vertical), the filled part from one picture
// and the rest from another (or plain blue / grey when there is no picture). CDrivesPage has five of them (+0x22c, 0x58
// bytes apart; its constructor / destructor are their only users).
// No DECLARE_DYNAMIC (vtable slot 0 is CStatic::GetRuntimeClass); DECLARE_MESSAGE_MAP written out: vtable 0x00410f48
// (CStatic's 48 slots: the destructor +0x04, GetMessageMap +0x30, PreCreateWindow +0x64), message map 0x00410eb0
// (WM_TIMER, WM_PAINT, WM_SIZE, WM_SHOWWINDOW, WM_CREATE; base CWnd's through the folded 0x0040d830). Identical-code
// folding: PreCreateWindow is CWaitDialog's 0x00405b00, OnCreate is CDoctorsPage's 0x00407d50 (both rows are those
// classes'). 0x58 bytes. Definitions are in src/level_bar.cpp.
#pragma once
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

class CLevelBar : public CStatic {
public:
    int m_min;          // +0x40 0
    int m_max;          // +0x44 0xff
    int m_value;        // +0x48 m_min..m_max (SetValue)
    BOOL m_vertical;    // +0x4c FALSE: the bar fills from the left; TRUE: from the bottom
    Dib* m_full;        // +0x50 picture of the filled part (NULL: blue); the window takes its size (SizeToImage)
    Dib* m_empty;       // +0x54 picture of the rest (NULL: grey)

    CLevelBar();                                    // 0x004076c0
    virtual ~CLevelBar();                           // 0x00407710
    void SetImages(Dib* full, Dib* empty);          // 0x00407730
    void SetValue(int value);                       // 0x00407750
    void SetRange(int min, int max) { m_min = min; m_max = max; }  // inline (CDrivesPage::OnInitDialog)
    void SizeToImage();                             // 0x004079a0

    void OnTimer(UINT nIDEvent);                    // WM_TIMER 0x00407780
    void OnPaint();                                 // WM_PAINT 0x00407790
    void OnSize(UINT nType, int cx, int cy);        // WM_SIZE 0x00407980
    void OnShowWindow(BOOL bShow, UINT nStatus);    // WM_SHOWWINDOW 0x00407990
    int OnCreate(LPCREATESTRUCT lpCreateStruct);    // WM_CREATE (folded: CDoctorsPage::OnCreate 0x00407d50)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x64 (folded: CWaitDialog::PreCreateWindow 0x00405b00)

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00407720
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00410eb8
    static const AFX_MSGMAP messageMap;               // 0x00410eb0
};
VALIDATE_SIZE(CLevelBar, 0x58);
VALIDATE_OFFSET(CLevelBar, m_min, 0x40);
VALIDATE_OFFSET(CLevelBar, m_max, 0x44);
VALIDATE_OFFSET(CLevelBar, m_value, 0x48);
VALIDATE_OFFSET(CLevelBar, m_vertical, 0x4c);
VALIDATE_OFFSET(CLevelBar, m_full, 0x50);
VALIDATE_OFFSET(CLevelBar, m_empty, 0x54);
