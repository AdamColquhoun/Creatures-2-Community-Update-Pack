// BreedersKit.exe level bar (shared with HealthKit.exe; the name is ours): a CStatic that shows a value between m_min and
// m_max as a bar, filled from the left (or from the bottom when m_vertical), the filled part from one picture and the
// rest from another (or plain blue / grey when there is no picture). Here it is the reproductive page's "Estimated
// Fertility" bar (CReproductivePage +0x22c); HealthKit.exe's CDrivesPage has five of them, 0x58 bytes apart (code there
// 0x004076c0..0x00407a30).
// No DECLARE_DYNAMIC (vtable slot 0 is CStatic::GetRuntimeClass); DECLARE_MESSAGE_MAP written out: vtable 0x004101f8
// (CStatic's 48 slots: the destructor +0x04, GetMessageMap +0x30, PreCreateWindow +0x64), message map 0x00410160
// (WM_TIMER, WM_PAINT, WM_SIZE, WM_SHOWWINDOW, WM_CREATE; base CWnd's through _GetBaseMessageMap 0x00407d10).
// OnCreate 0x00407fa0 (the map's only reference to it) and PreCreateWindow 0x00407fb0 (vtable +0x64, the only reference)
// are CLevelBar's own rows here (in HealthKit.exe the identical bodies are CDoctorsPage's / CWaitDialog's);
// _GetBaseMessageMap 0x00407d10 sits in this object (between the destructor and GetMessageMap) and is shared by
// identical-code folding with CMedicineShelf's, CGrapher's and CIconLabel's maps (they write their own copy).
// OnTimer 0x00407d80 is also CAphrodisiacPage's WM_TIMER handler (folded). 0x58 bytes. Definitions are in
// src/level_bar.cpp.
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

    CLevelBar();                                    // 0x00407cb0
    virtual ~CLevelBar();                           // 0x00407d00
    void SetImages(Dib* full, Dib* empty);          // 0x00407d30
    void SetValue(int value);                       // 0x00407d50
    void SetRange(int min, int max) { m_min = min; m_max = max; }  // inline (CReproductivePage::OnInitDialog)
    void SizeToImage();                             // 0x00407fc0

    void OnTimer(UINT nIDEvent);                    // WM_TIMER 0x00407d80
    void OnPaint();                                 // WM_PAINT 0x00407d90
    void OnSize(UINT nType, int cx, int cy);        // WM_SIZE 0x00407f80
    void OnShowWindow(BOOL bShow, UINT nStatus);    // WM_SHOWWINDOW 0x00407f90
    int OnCreate(LPCREATESTRUCT lpCreateStruct);    // WM_CREATE 0x00407fa0
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x64 0x00407fb0

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00407d10
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x00407d20
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // HealthKit.exe 0x00410eb8
    static const AFX_MSGMAP messageMap;               // 0x00410160
};
VALIDATE_SIZE(CLevelBar, 0x58);
VALIDATE_OFFSET(CLevelBar, m_min, 0x40);
VALIDATE_OFFSET(CLevelBar, m_max, 0x44);
VALIDATE_OFFSET(CLevelBar, m_value, 0x48);
VALIDATE_OFFSET(CLevelBar, m_vertical, 0x4c);
VALIDATE_OFFSET(CLevelBar, m_full, 0x50);
VALIDATE_OFFSET(CLevelBar, m_empty, 0x54);
