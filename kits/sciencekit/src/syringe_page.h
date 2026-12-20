// ScienceKit.exe syringe page: the "Syringe" tab (dialog template 0x84). It injects chemicals into the selected
// creature. In the normal mode the list shows the mixtures of <Applet Data>ChemMixtures (localised; one line per
// mixture: name|description|red|green|blue|chemical|amount|...|0) with the selected mixture's composition below;
// "Use advanced mode" swaps in the list of all 256 chemicals, but only when the game says the Advanced Science Kit
// was found (otherwise the "You need to find the Advanced Science Kit!" advert takes the list's place). The slider sets
// the dose (the fluid level of the syringe picture, 0..255); Inject sends the chemical or the scaled mixture to the game
// and empties the syringe in an accelerating 20 ms animation, the controls disabled; a double-click refills it.
// DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00417348 (0x5f0 bytes, CreateObject 0x0040ff80,
// base CBasePage through the folded 0x00401080), vtable 0x00417440 (GetRuntimeClass +0x00, GetMessageMap +0x30,
// DoDataExchange +0x8c, OnInitDialog +0xc4), message map 0x00417360 (base CBasePage::messageMap through the folded
// 0x00401170). Layout from the constructor 0x0040fff0 (member construction order and offsets), the destructor
// 0x00410250, DoDataExchange 0x00410460 (control ids) and the member accesses of every member function; members are in
// src/syringe_page.cpp.
#pragma once
#include "base_page.h"
#include "icon_label.h"
#include "dib.h"
#include "sprite_file.h"
#include "mixture.h"
#include "game_link.h"
#include "layout_check.h"

class CScienceSheet;
class CChemicalTable;

class CSyringePage : public CBasePage {  // vtable 0x00417440, CRuntimeClass 0x00417348; 0x5f0 bytes
public:
    CButton m_listFrame;              // +0x09c IDC 0x432 the group box around the list (shown with the advert)
    CIconLabel m_advertLine2;         // +0x0dc IDC 0x426 "the Advanced Science Kit!"
    CIconLabel m_advertLine1;         // +0x12c IDC 0x421 "You need to find"
    CStatic m_advertPicture;          // +0x17c IDC 0x42e shows m_advert (AdvSK.bmp)
    CIconLabel m_halfLabel;           // +0x1bc IDC 0x423 "50%"
    CIconLabel m_fullLabel;           // +0x20c IDC 0x422 "100%"
    CIconLabel m_emptyLabel;          // +0x25c IDC 0x424 "0%"
    CButton m_advancedCheck;          // +0x2ac IDC 0x41e "Use advanced mode"
    CIconLabel m_compositionLabel;    // +0x2ec IDC 0x41f "Composition"
    CIconLabel m_listLabel;           // +0x33c IDC 0x420 "Mixture" / "Chemical"
    CEdit m_composition;              // +0x38c IDC 0x41c the selected mixture's chemicals
    CListBox m_mixtureList;           // +0x3cc IDC 0x3ff
    CStatic m_syringe;                // +0x40c IDC 0x41a the syringe picture (shows m_backgroundWork)
    CButton m_injectButton;           // +0x44c IDC 0x405 "Inject"
    CSliderCtrl m_slider;             // +0x48c IDC 0x3f0 the dose: position 0 = full (m_level = 255 - position)
    CListBox m_chemicalList;          // +0x4cc IDC 0x3fe the 256 chemicals (advanced mode)
    CChemicalTable* m_chemicals;      // +0x50c the sheet's chemical table (SetSheet)
    CScienceSheet* m_sheet;           // +0x510 the owning sheet (SetSheet)
    CArray<CMixture*, CMixture*> m_mixtures;  // +0x514 vtable 0x00417538, from ChemMixtures (owned)
    UINT m_timerId;                   // +0x528 the injection animation's timer, 0 = none running
    BOOL m_advanced;                  // +0x52c advanced mode with the kit found (UpdateMode); not set by the constructor
    int m_level;                      // +0x530 the dose / fluid level 0..255
    int m_tick;                       // +0x534 animation steps so far (StartInjection); not set by the constructor
    int m_selected;                   // +0x538 the selected chemical / mixture, -1 = none; not set by the constructor
    SpriteFile m_bits;                // +0x53c SyringeBits.s16: the plunger (0) and the needle (1) (inline-constructed)
    Dib m_background;                 // +0x550 SyringeBG.bmp
    Dib m_fluid;                      // +0x570 SyringeFluid.bmp
    Dib m_fluidWork;                  // +0x590 m_fluid tinted in the selection's colour
    Dib m_backgroundWork;             // +0x5b0 the picture: m_background with the fluid, the plunger and the needle
    Dib m_advert;                     // +0x5d0 AdvSK.bmp (loaded once, when the advert is first shown)

    CSyringePage();                                                  // 0x0040fff0
    virtual ~CSyringePage();                                         // 0x00410250 (scalar deleting destructor 0x00410230)
    void SetSheet(CScienceSheet* sheet, CChemicalTable* chemicals);  // 0x004105b0

    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x8c 0x00410460
    virtual BOOL OnInitDialog();                      // vtable +0xc4 0x004105d0

    void DrawSyringe();                  // 0x00410a90 the fluid at m_level, the plunger, the needle
    void UpdateMode();                   // 0x00410be0 mixtures, chemicals (advanced) or the advert
    BOOL LoadMixtures(LPCSTR path);      // 0x00410fe0
    void StartInjection();               // 0x00411380
    void UpdateSelection();              // 0x004114b0 m_selected from the visible list, the fluid colour
    void ShowMixture();                  // 0x00411610 the selected mixture's composition

    void OnInject();                                                  // BN_CLICKED 0x405 0x004108d0
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // WM_VSCROLL 0x00410b50
    void OnAdvancedClicked();                                         // BN_CLICKED 0x41e 0x00410bc0
    void OnTimer(UINT nIDEvent);                                      // WM_TIMER 0x004113f0
    void OnSelchangeList();                                           // LBN_SELCHANGE 0x3ff / 0x3fe 0x00411760
    void OnDblclkList();                                              // LBN_DBLCLK 0x3ff / 0x3fe 0x00411770

    static CObject* __stdcall CreateObject();         // 0x0040ff80
    static const CRuntimeClass classCSyringePage;     // 0x00417348
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00 0x0040ffe0

    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30 0x004105a0
    static const AFX_MSGMAP_ENTRY _messageEntries[];  // 0x00417368
    static const AFX_MSGMAP messageMap;               // 0x00417360
};
VALIDATE_SIZE(CSyringePage, 0x5f0);
VALIDATE_OFFSET(CSyringePage, m_listFrame, 0x9c);
VALIDATE_OFFSET(CSyringePage, m_advertLine2, 0xdc);
VALIDATE_OFFSET(CSyringePage, m_advertLine1, 0x12c);
VALIDATE_OFFSET(CSyringePage, m_advertPicture, 0x17c);
VALIDATE_OFFSET(CSyringePage, m_halfLabel, 0x1bc);
VALIDATE_OFFSET(CSyringePage, m_fullLabel, 0x20c);
VALIDATE_OFFSET(CSyringePage, m_emptyLabel, 0x25c);
VALIDATE_OFFSET(CSyringePage, m_advancedCheck, 0x2ac);
VALIDATE_OFFSET(CSyringePage, m_compositionLabel, 0x2ec);
VALIDATE_OFFSET(CSyringePage, m_listLabel, 0x33c);
VALIDATE_OFFSET(CSyringePage, m_composition, 0x38c);
VALIDATE_OFFSET(CSyringePage, m_mixtureList, 0x3cc);
VALIDATE_OFFSET(CSyringePage, m_syringe, 0x40c);
VALIDATE_OFFSET(CSyringePage, m_injectButton, 0x44c);
VALIDATE_OFFSET(CSyringePage, m_slider, 0x48c);
VALIDATE_OFFSET(CSyringePage, m_chemicalList, 0x4cc);
VALIDATE_OFFSET(CSyringePage, m_chemicals, 0x50c);
VALIDATE_OFFSET(CSyringePage, m_sheet, 0x510);
VALIDATE_OFFSET(CSyringePage, m_mixtures, 0x514);
VALIDATE_OFFSET(CSyringePage, m_timerId, 0x528);
VALIDATE_OFFSET(CSyringePage, m_advanced, 0x52c);
VALIDATE_OFFSET(CSyringePage, m_level, 0x530);
VALIDATE_OFFSET(CSyringePage, m_tick, 0x534);
VALIDATE_OFFSET(CSyringePage, m_selected, 0x538);
VALIDATE_OFFSET(CSyringePage, m_bits, 0x53c);
VALIDATE_OFFSET(CSyringePage, m_background, 0x550);
VALIDATE_OFFSET(CSyringePage, m_fluid, 0x570);
VALIDATE_OFFSET(CSyringePage, m_fluidWork, 0x590);
VALIDATE_OFFSET(CSyringePage, m_backgroundWork, 0x5b0);
VALIDATE_OFFSET(CSyringePage, m_advert, 0x5d0);
