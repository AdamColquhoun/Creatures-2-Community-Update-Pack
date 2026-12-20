// NeuroscienceKit.exe brain activity page: the "Activity" page (dialog 0x82) of the property
// sheet. Once a second it asks the game for the creature's firing neurons ("inst,dde: lneu %d,endm", Creatures2.exe's
// macro "lneu": CBrain::DumpFiring) and draws them as green squares on a 64 x 64 neuron grid of 5-pixel cells in a
// 320 x 320 DIB, with the lobes of the "inst,dde: lobe,endm" reply as grey rectangles (src/brain_lobes.h), the optional
// grid and, per checked class, each firing neuron's firing dendrites as lines to their source neurons (class 0 red,
// class 1 blue). The neuron under the mouse is outlined and named in a tooltip (CTipWnd, src/tip_wnd.h); a click on a
// neuron of a lobe fires it in the game ("inst,fire %d %d %d,endm") with the strength set on the slider.
// IMPLEMENT_DYNCREATE(CBrainActivityPage, CBasePage): class record 0x0040c958 ("CBrainActivityPage", 0x642c, schema
// 0xffff, CreateObject 0x00403d30, base getter 0x00401080 = CBasePage::GetRuntimeClass, folded), vtable 0x0040ca20 (62
// slots: +0x00 GetRuntimeClass, +0x04 the scalar deleting destructor 0x00403fa0 (CG), +0x30 GetMessageMap, +0x8c
// DoDataExchange, +0xc4 OnInitDialog, +0xe0 OnSetActive, +0xe4 OnKillActive), message map 0x0040c970.
// Layout from the constructor 0x00403da0 / destructor 0x00403fc0 (member order and sizes), DoDataExchange 0x00404110
// (the control ids) and every member's accesses. Names ours (no string names a member). Members are in
// src/brain_activity_page.cpp; DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out.
#pragma once
#include "base_page.h"
#include "base_sheet.h"
#include "brain_lobes.h"
#include "dib.h"
#include "game_link.h"
#include "icon_label.h"
#include "layout_check.h"
#include "mfc_app.h"
#include "tip_wnd.h"

static const int kActivityNeurons = 64 * 64;    // one byte per neuron of the 64 x 64 brain grid
static const int kMaxActivityDendrites = 128;   // per class: ReadFiring ignores the rest

// One firing dendrite of a firing neuron (ReadFiring; DrawBrain draws it as a line).
struct ActivityDendrite {  // 0x14 bytes
    int m_x;         // +0x00 the neuron's grid cell
    int m_y;         // +0x04
    int m_sourceX;   // +0x08 the source neuron's grid cell
    int m_sourceY;   // +0x0c
    int m_strength;  // +0x10 4 * the reply's digit: the line's brightness (at least 128)
};
VALIDATE_SIZE(ActivityDendrite, 0x14);
VALIDATE_OFFSET(ActivityDendrite, m_y, 0x04);
VALIDATE_OFFSET(ActivityDendrite, m_sourceX, 0x08);
VALIDATE_OFFSET(ActivityDendrite, m_sourceY, 0x0c);
VALIDATE_OFFSET(ActivityDendrite, m_strength, 0x10);

class CBrainActivityPage : public CBasePage {  // vtable 0x0040ca20, CRuntimeClass 0x0040c958; 0x642c bytes
public:
    CIconLabel m_strengthLabel;       // +0x9c   0x42f "Strength:"
    CStatic m_frame;                  // +0xec   0x42c the brain picture's placeholder (OnInitDialog centres the DIB in it)
    CStatic m_gridIcon;               // +0x12c  0x421 icon 0xa3 (next to "Grid")
    CStatic m_fireIcon;               // +0x16c  0x423 icon 0xa7 (next to "Strength:")
    CStatic m_class1Icon;             // +0x1ac  0x420 icon 0xa4 (next to "Class 1 dendrites"; the template says 0xa6)
    CStatic m_class0Icon;             // +0x1ec  0x41f icon 0xa6 (next to "Class 0 dendrites"; the template says 0xa4)
    CStatic m_strengthText;           // +0x22c  0x414 "<n>%" (UpdateStrength)
    CSliderCtrl m_strengthSlider;     // +0x26c  0x410 the fire strength in percent, 0..125 (100 at the start)
    CButton m_grid;                   // +0x2ac  0x40e "Grid" (check box)
    CButton m_class1;                 // +0x2ec  0x402 "Class 1 dendrites" (check box)
    CButton m_class0;                 // +0x32c  0x401 "Class 0 dendrites" (check box)
    CBaseSheet* m_sheet;              // +0x36c  the owning sheet (SetSheet)
    GameLink* m_game;                 // +0x370  &m_sheet->m_game
    CImageList m_images;              // +0x374  never used
    CTipWnd m_tip;                    // +0x37c  the neuron name under the mouse
    UINT m_timer;                     // +0x3d4  the refresh timer (id 0x49, 1 s), 0: stopped
    int m_unused3d8;                  // +0x3d8  cleared by the constructor, otherwise unused
    BYTE m_unused3dc[0x1000];         // +0x3dc  never used
    BOOL m_canFire;                   // +0x13dc TRUE once the lobes were read (Refresh) or the page activated: clicks fire
    BYTE* m_current;                  // +0x13e0 the firing neurons just read (one level byte per neuron, 0: quiet)
    BYTE* m_previous;                 // +0x13e4 the reading before (ReadFiring swaps the two buffers)
    BYTE m_neurons[2][kActivityNeurons];  // +0x13e8 the two buffers
    BYTE m_unused33e8[0x1000];        // +0x33e8 never used
    int m_ticks;                      // +0x43e8 timer ticks since the last reading (ReadFiring every second tick)
    int m_cellX;                      // +0x43ec the neuron under the mouse (grid cell), -1: none
    int m_cellY;                      // +0x43f0
    int m_strength;                   // +0x43f4 the fire strength: slider position * 255 / 100
    Dib m_dib;                        // +0x43f8 the 320 x 320 picture (only its top 240 rows are shown)
    int m_dibX;                       // +0x4418 the picture's client position (centred in m_frame)
    int m_dibY;                       // +0x441c
    BrainLobes m_lobes;               // +0x4420 the lobes of the "inst,dde: lobe,endm" reply
    ActivityDendrite m_dendrites0[kMaxActivityDendrites];  // +0x5024 class 0
    int m_dendrite0Count;             // +0x5a24
    ActivityDendrite m_dendrites1[kMaxActivityDendrites];  // +0x5a28 class 1
    int m_dendrite1Count;             // +0x6428

    CBrainActivityPage();
    virtual ~CBrainActivityPage();
    void SetSheet(CBaseSheet* sheet);
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c
    virtual BOOL OnInitDialog();                      // vtable +0xc4
    virtual BOOL OnSetActive();                       // vtable +0xe0
    virtual BOOL OnKillActive();                      // vtable +0xe4
    void EnableFiring();                              // m_canFire = TRUE
    void ReadFiring();                                // "inst,dde: lneu %d,endm" -> m_current, the dendrite lists
    void DrawBrain();                                 // the picture from the readings, then painted
    void Refresh();                                   // the lobes again ("inst,dde: lobe,endm"); the sheet calls it too
    void EnableTimer(BOOL enable);                    // the 1-second refresh timer
    void DrawMarker(int x, int y, BOOL show);         // a neuron's outline on the window, or the picture back (show FALSE)
    void UpdateStrength();                            // m_strength and its text from the slider

    void OnDestroy();                                 // WM_DESTROY 0x00404440 (compiler-generated jmp CWnd::OnDestroy)
    void OnTimer(UINT nIDEvent);                      // WM_TIMER
    void OnClose();                                   // WM_CLOSE
    void OnLButtonDown(UINT nFlags, CPoint point);    // WM_LBUTTONDOWN
    void OnMouseMove(UINT nFlags, CPoint point);      // WM_MOUSEMOVE
    void OnPaint();                                   // WM_PAINT

    static CObject* __stdcall CreateObject();
    static const CRuntimeClass classCBrainActivityPage;  // 0x0040c958 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;      // vtable +0x00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x0040c978
    static const AFX_MSGMAP messageMap;               // 0x0040c970 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CBrainActivityPage, 0x642c);
VALIDATE_OFFSET(CBrainActivityPage, m_strengthLabel, 0x9c);
VALIDATE_OFFSET(CBrainActivityPage, m_frame, 0xec);
VALIDATE_OFFSET(CBrainActivityPage, m_gridIcon, 0x12c);
VALIDATE_OFFSET(CBrainActivityPage, m_fireIcon, 0x16c);
VALIDATE_OFFSET(CBrainActivityPage, m_class1Icon, 0x1ac);
VALIDATE_OFFSET(CBrainActivityPage, m_class0Icon, 0x1ec);
VALIDATE_OFFSET(CBrainActivityPage, m_strengthText, 0x22c);
VALIDATE_OFFSET(CBrainActivityPage, m_strengthSlider, 0x26c);
VALIDATE_OFFSET(CBrainActivityPage, m_grid, 0x2ac);
VALIDATE_OFFSET(CBrainActivityPage, m_class1, 0x2ec);
VALIDATE_OFFSET(CBrainActivityPage, m_class0, 0x32c);
VALIDATE_OFFSET(CBrainActivityPage, m_sheet, 0x36c);
VALIDATE_OFFSET(CBrainActivityPage, m_game, 0x370);
VALIDATE_OFFSET(CBrainActivityPage, m_images, 0x374);
VALIDATE_OFFSET(CBrainActivityPage, m_tip, 0x37c);
VALIDATE_OFFSET(CBrainActivityPage, m_timer, 0x3d4);
VALIDATE_OFFSET(CBrainActivityPage, m_unused3d8, 0x3d8);
VALIDATE_OFFSET(CBrainActivityPage, m_unused3dc, 0x3dc);
VALIDATE_OFFSET(CBrainActivityPage, m_canFire, 0x13dc);
VALIDATE_OFFSET(CBrainActivityPage, m_current, 0x13e0);
VALIDATE_OFFSET(CBrainActivityPage, m_previous, 0x13e4);
VALIDATE_OFFSET(CBrainActivityPage, m_neurons, 0x13e8);
VALIDATE_OFFSET(CBrainActivityPage, m_unused33e8, 0x33e8);
VALIDATE_OFFSET(CBrainActivityPage, m_ticks, 0x43e8);
VALIDATE_OFFSET(CBrainActivityPage, m_cellX, 0x43ec);
VALIDATE_OFFSET(CBrainActivityPage, m_cellY, 0x43f0);
VALIDATE_OFFSET(CBrainActivityPage, m_strength, 0x43f4);
VALIDATE_OFFSET(CBrainActivityPage, m_dib, 0x43f8);
VALIDATE_OFFSET(CBrainActivityPage, m_dibX, 0x4418);
VALIDATE_OFFSET(CBrainActivityPage, m_dibY, 0x441c);
VALIDATE_OFFSET(CBrainActivityPage, m_lobes, 0x4420);
VALIDATE_OFFSET(CBrainActivityPage, m_dendrites0, 0x5024);
VALIDATE_OFFSET(CBrainActivityPage, m_dendrite0Count, 0x5a24);
VALIDATE_OFFSET(CBrainActivityPage, m_dendrites1, 0x5a28);
VALIDATE_OFFSET(CBrainActivityPage, m_dendrite1Count, 0x6428);
