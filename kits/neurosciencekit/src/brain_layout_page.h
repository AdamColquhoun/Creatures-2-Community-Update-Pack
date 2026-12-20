// NeuroscienceKit.exe Layout property page (dialog 0x81). The page lists the lobes from the game's brain reply, draws
// their 64 x 64 layout (CBrainLayoutWnd), and lets the user select a neuron or lobe. Layout comes from the constructor /
// destructor, DDX, and the member accesses in this executable (record 0x40ccb0, vtable 0x40cdd8, message map 0x40ccc8).
// Members are in src/brain_layout_page.cpp.
#pragma once

#include "base_page.h"
#include "base_sheet.h"
#include "brain_layout_wnd.h"
#include "brain_lobes.h"
#include "icon_label.h"
#include "layout_check.h"
#include "tip_wnd.h"

class CBrainLayoutPage : public CBasePage {  // CRuntimeClass 0x40ccb0; 0x27d0 bytes
public:
    CButton m_zoomOut;             // +0x09c, control 0x416 "Out"
    CButton m_zoomIn;              // +0x0dc, control 0x404 "In"
    CStatic m_caption;             // +0x11c, control 0x415 placeholder: the brain picture is created over it
    CStatic m_class1Label;         // +0x15c, control 0x428, class 1 source/count
    CStatic m_class0Label;         // +0x19c, control 0x427, class 0 source/count
    CListCtrl m_lobeList;          // +0x1dc, control 0x406
    CIconLabel m_inIcon;           // +0x21c, control 0x426 the brain totals (lobes, neurons, dendrites)
    CIconLabel m_outIcon;          // +0x26c, control 0x42e
    CIconLabel m_layoutIcon;       // +0x2bc, control 0x42d
    CBaseSheet* m_sheet;           // +0x30c the owning sheet
    GameLink* m_game;              // +0x310, &m_sheet->m_game
    BrainLobes m_lobes;            // +0x314 the selected creature's lobes
    CBrainLayoutWnd m_layout;      // +0x0f18 the brain picture
    CTipWnd m_tip;                 // +0x2778 names the clicked neuron

    CBrainLayoutPage();
    virtual ~CBrainLayoutPage();
    void SetSheet(CBaseSheet* sheet);
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual BOOL OnSetActive();
    virtual BOOL OnKillActive();
    void Refresh();
    void UpdateLobeList();
    void OnPaint();
    void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    int OnCreate(LPCREATESTRUCT lpCreateStruct);
    void OnNotify(NMHDR* pNMHDR, LRESULT* pResult);
    void OnListNotify(NMHDR* pNMHDR, LRESULT* pResult);
    void OnListClick(NMHDR* pNMHDR, LRESULT* pResult);
    void OnIn();
    void OnOut();
    LRESULT OnNeuronSelected(WPARAM wParam, LPARAM lParam);
    LRESULT OnLobeSelected(WPARAM wParam, LPARAM lParam);
    void ShowNeuron(int lobe, int x, int y);

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCBrainLayoutPage;
    virtual CRuntimeClass* GetRuntimeClass() const;
    virtual const AFX_MSGMAP* GetMessageMap() const;
    static const AFX_MSGMAP_ENTRY _messageEntries[];
    static const AFX_MSGMAP messageMap;
    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();
};

VALIDATE_SIZE(CBrainLayoutPage, 0x27d0);
VALIDATE_OFFSET(CBrainLayoutPage, m_zoomOut, 0x09c);
VALIDATE_OFFSET(CBrainLayoutPage, m_zoomIn, 0x0dc);
VALIDATE_OFFSET(CBrainLayoutPage, m_caption, 0x11c);
VALIDATE_OFFSET(CBrainLayoutPage, m_class1Label, 0x15c);
VALIDATE_OFFSET(CBrainLayoutPage, m_class0Label, 0x19c);
VALIDATE_OFFSET(CBrainLayoutPage, m_lobeList, 0x1dc);
VALIDATE_OFFSET(CBrainLayoutPage, m_inIcon, 0x21c);
VALIDATE_OFFSET(CBrainLayoutPage, m_outIcon, 0x26c);
VALIDATE_OFFSET(CBrainLayoutPage, m_layoutIcon, 0x2bc);
VALIDATE_OFFSET(CBrainLayoutPage, m_sheet, 0x30c);
VALIDATE_OFFSET(CBrainLayoutPage, m_game, 0x310);
VALIDATE_OFFSET(CBrainLayoutPage, m_lobes, 0x314);
VALIDATE_OFFSET(CBrainLayoutPage, m_layout, 0x0f18);
VALIDATE_OFFSET(CBrainLayoutPage, m_tip, 0x2778);
