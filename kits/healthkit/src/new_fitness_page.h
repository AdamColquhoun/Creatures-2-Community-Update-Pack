// HealthKit.exe new fitness page (code range 0x0040a950..0x0040bc80): the fitness tab the
// sheet uses (CHealthSheet::m_newFitness +0xa84; it replaced CFitnessPage, src/fitness_page.h). Dialog template 0x8d (no
// controls). The body picture fitness.bmp is drawn straight onto the page, centred, with six body parts over it (left lung,
// right lung, heart, pancreas, intestine (stomach), brain; images of fitness.s16), each lit while the creature has an
// organ of its kind and flashing at the mean rate of those organs' clocks (a part with an organ in trouble stays lit
// without flashing; the brain cycles through three images), a heartbeat trace (HeartTrace, restarted when the heart
// flashes) and a thermometer (Thermometer.s16) showing 32 + (hotness - coldness) * 5 / 256 degrees. A 100 ms timer (12)
// animates while the game is not paused; every 4th tick the thermometer and every 50th the organs are reread. Hovering a
// lit part shows its name in a tooltip (CTipWnd, strings 2..7).
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00411ab0, CreateObject 0x0040a950, vtable 0x00411b30
// (CBasePage's 62 slots; overrides GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30, DoDataExchange +0x8c
// (folded: 0x00404320), OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message map 0x00411ac8 (WM_TIMER,
// WM_PAINT, WM_MOUSEMOVE). 0x2f0 bytes.
// Layout from the constructor 0x0040a9c0, the destructor 0x0040acd0 and the member accesses of every member function;
// members are in src/new_fitness_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "heart_trace.h"
#include "organ.h"
#include "sprite_file.h"
#include "tip_wnd.h"
#include "mfc_gdi.h"
#include "layout_check.h"

class CHealthSheet;

class CNewFitnessPage : public CBasePage {
public:
    enum { kParts = 6 };
    enum { kLeftLung, kRightLung, kHeart, kPancreas, kIntestine, kBrain };  // m_parts

    // One body part: the organs of its kind light it (images m_firstImage + 0 off, + 1 lit, + 2 flash; the brain cycles
    // + 1..+ 3)
    struct BodyPart {
        CArray<int, int> m_organs;    // +0x00 indices into m_organs (vtable 0x00411c28)
        CRect m_rect;                 // +0x14 where it is drawn in the picture (the tooltip's hot spot too)
        int m_state;                  // +0x24 OrganState of its last organ not working (UpdateParts), else ORGAN_WORKING
        int m_phase;                  // +0x28 ticks since its last flash
        int m_period;                 // +0x2c ticks between two flashes (UpdateParts)
        int m_firstImage;             // +0x30 its first image in fitness.s16
        int m_shownImage;             // +0x34 the image last drawn, -1 = none
        // BodyPart() / ~BodyPart() are implicit (0x0040ac50 / 0x0040ac70: the CArray's, inline)
    };

    CHealthSheet* m_sheet;            // +0x9c  the owning sheet (SetSheet)
    UINT m_timerId;                   // +0xa0  the animation timer, 0 = stopped (EnableTimer)
    Dib m_picture;                    // +0xa4  fitness.bmp, the parts and the thermometer drawn into it
    SpriteFile m_partImages;          // +0xc4  fitness.s16 (inline-constructed: CArray vtable 0x00410b00)
    int m_ticks;                      // +0xd8  timer ticks while not paused
    OrganTable m_organs;              // +0xdc  the creature's organs
    int m_offsetX;                    // +0xe4  m_picture's position on the page (centred)
    int m_offsetY;                    // +0xe8
    SpriteFile m_thermometerImages;   // +0xec  Thermometer.s16 (inline-constructed)
    CRect m_thermometerRect;          // +0x100 where the thermometer is drawn in the picture
    int m_thermometerImage;           // +0x110 the image last drawn, -1 = none
    int m_temperature;                // +0x114 degrees (UpdateTemperature)
    CRect m_heartRect;                // +0x118 the heartbeat trace (its background is fitness.s16 image 15)
    HeartTrace m_heart;               // +0x128
    DWORD m_unused140;                // +0x140 never read or written
    CTipWnd m_tip;                    // +0x144 the name of the part under the mouse
    int m_tipPart;                    // +0x19c the part m_tip names, -1 = none
    BodyPart m_parts[kParts];         // +0x1a0

    CNewFitnessPage();                                     // 0x0040a9c0
    virtual ~CNewFitnessPage();                            // 0x0040acd0 (scalar deleting destructor 0x0040ac30)
    void SetSheet(CHealthSheet* sheet);                    // 0x0040ad90 (identical-code folded with CBrainMonitorPage::SetSheet)
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c (folded into 0x00404320)
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x0040adb0
    virtual BOOL OnSetActive();                            // vtable +0xe0 0x0040afa0
    virtual BOOL OnKillActive();                           // vtable +0xe4 0x0040afd0
    void EnableTimer(BOOL enable);                         // 0x0040b000
    void OnCreatureChanged();                              // 0x0040b1b0 (the sheet's game messages 6 / 8)
    void UpdateOrgans();                                   // 0x0040b500 rereads the organs
    void UpdateParts();                                    // 0x0040b530 each part's flash period and state
    void UpdateTemperature();                              // 0x0040b5c0 rereads and draws the thermometer
    void Animate();                                        // 0x0040b760 one animation step, drawn to the screen

    void OnTimer(UINT nIDEvent);                           // WM_TIMER 0x0040b050
    void OnPaint();                                        // WM_PAINT 0x0040b130
    void OnMouseMove(UINT nFlags, CPoint point);           // WM_MOUSEMOVE 0x0040b960

    static CObject* __stdcall CreateObject();              // 0x0040a950
    static const CRuntimeClass classCNewFitnessPage;       // 0x00411ab0 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x0040a9b0

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x0040ada0
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x00411ad0
    static const AFX_MSGMAP messageMap;                    // 0x00411ac8 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CNewFitnessPage::BodyPart, 0x38);
VALIDATE_OFFSET(CNewFitnessPage::BodyPart, m_organs, 0x00);
VALIDATE_OFFSET(CNewFitnessPage::BodyPart, m_rect, 0x14);
VALIDATE_OFFSET(CNewFitnessPage::BodyPart, m_state, 0x24);
VALIDATE_OFFSET(CNewFitnessPage::BodyPart, m_phase, 0x28);
VALIDATE_OFFSET(CNewFitnessPage::BodyPart, m_period, 0x2c);
VALIDATE_OFFSET(CNewFitnessPage::BodyPart, m_firstImage, 0x30);
VALIDATE_OFFSET(CNewFitnessPage::BodyPart, m_shownImage, 0x34);
VALIDATE_SIZE(CNewFitnessPage, 0x2f0);
VALIDATE_OFFSET(CNewFitnessPage, m_sheet, 0x9c);
VALIDATE_OFFSET(CNewFitnessPage, m_timerId, 0xa0);
VALIDATE_OFFSET(CNewFitnessPage, m_picture, 0xa4);
VALIDATE_OFFSET(CNewFitnessPage, m_partImages, 0xc4);
VALIDATE_OFFSET(CNewFitnessPage, m_ticks, 0xd8);
VALIDATE_OFFSET(CNewFitnessPage, m_organs, 0xdc);
VALIDATE_OFFSET(CNewFitnessPage, m_offsetX, 0xe4);
VALIDATE_OFFSET(CNewFitnessPage, m_offsetY, 0xe8);
VALIDATE_OFFSET(CNewFitnessPage, m_thermometerImages, 0xec);
VALIDATE_OFFSET(CNewFitnessPage, m_thermometerRect, 0x100);
VALIDATE_OFFSET(CNewFitnessPage, m_thermometerImage, 0x110);
VALIDATE_OFFSET(CNewFitnessPage, m_temperature, 0x114);
VALIDATE_OFFSET(CNewFitnessPage, m_heartRect, 0x118);
VALIDATE_OFFSET(CNewFitnessPage, m_heart, 0x128);
VALIDATE_OFFSET(CNewFitnessPage, m_unused140, 0x140);
VALIDATE_OFFSET(CNewFitnessPage, m_tip, 0x144);
VALIDATE_OFFSET(CNewFitnessPage, m_tipPart, 0x19c);
VALIDATE_OFFSET(CNewFitnessPage, m_parts, 0x1a0);
