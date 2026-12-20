// HealthKit.exe brain monitor page: the "Brain" tab. It shows Brain.bmp (Applet Data) centred
// in the page with seven lit regions drawn over it from lobes.s16, one per monitored lobe: every half second (timer 0x4f)
// it asks the game for the neuron activity of the creature's brain lobes ("inst,dde: nact,endm") and picks for each
// region one of its six images (dark .. bright) from the activity of one or two lobes; only the regions whose image
// changed are drawn into the picture and copied to the screen.
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00410988, CreateObject 0x004040e0, vtable 0x00410a08
// (CBasePage's 62 slots; overrides GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30, DoDataExchange +0x8c,
// OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message map 0x004109a0. 0x16c bytes.
// Layout from the constructor 0x00404150 and the member accesses of every member function; members are in
// src/brain_monitor_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "sprite_file.h"
#include "layout_check.h"

class CHealthSheet;

class CBrainMonitorPage : public CBasePage {
public:
    enum { kLobes = 7 };              // lit regions of the picture
    enum { kLobeImages = 6 };         // images per region in lobes.s16 (region i: images 6 * i .. 6 * i + 5)

    // One lit region of the brain picture
    struct Lobe {
        int x;                        // +0x00 position in Brain.bmp
        int y;                        // +0x04
        int firstImage;               // +0x08 its first image in lobes.s16
        int image;                    // +0x0c the image to show (Update)
        int shownImage;               // +0x10 the image drawn last, -1 = none yet (DrawLobes)
    };

    CHealthSheet* m_sheet;            // +0x9c the owning sheet (SetSheet)
    UINT m_timerId;                   // +0xa0 the update timer, 0 = stopped (EnableTimer)
    Lobe m_lobes[kLobes];             // +0xa4
    Dib m_brain;                      // +0x130 Brain.bmp; the regions are drawn into it
    SpriteFile m_lobeImages;          // +0x150 lobes.s16 (inline-constructed: CArray vtable 0x00410b00)
    int m_offsetX;                    // +0x164 the picture's position in the page (centred by OnInitDialog)
    int m_offsetY;                    // +0x168

    CBrainMonitorPage();                                   // 0x00404150
    virtual ~CBrainMonitorPage();                          // 0x004042b0 (scalar deleting destructor 0x00404290)
    // 0x0040ad90 is CNewFitnessPage::SetSheet's body: identical-code folded (the same store at +0x9c), no row of its own
    void SetSheet(CHealthSheet* sheet);
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x00404320 (folded: CCoverPage::DoDataExchange's row)
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x00404340
    virtual BOOL OnSetActive();                            // vtable +0xe0 0x004044b0
    virtual BOOL OnKillActive();                           // vtable +0xe4 0x004044d0
    void EnableTimer(BOOL enable);                         // 0x00404520
    void Update();                                         // 0x00404570 reads the lobes' activity, then DrawLobes
    void DrawLobes();                                      // 0x00404800

    void OnTimer(UINT nIDEvent);                           // WM_TIMER 0x004044f0
    int OnCreate(LPCREATESTRUCT lpCreateStruct);           // WM_CREATE, folded into 0x00407d50 (CDoctorsPage's range)
    void OnPaint();                                        // WM_PAINT 0x004048d0

    static CObject* __stdcall CreateObject();              // 0x004040e0
    static const CRuntimeClass classCBrainMonitorPage;     // 0x00410988 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00404140

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x00404330
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x004109a8
    static const AFX_MSGMAP messageMap;                    // 0x004109a0 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CBrainMonitorPage::Lobe, 0x14);
VALIDATE_OFFSET(CBrainMonitorPage::Lobe, x, 0x0);
VALIDATE_OFFSET(CBrainMonitorPage::Lobe, y, 0x4);
VALIDATE_OFFSET(CBrainMonitorPage::Lobe, firstImage, 0x8);
VALIDATE_OFFSET(CBrainMonitorPage::Lobe, image, 0xc);
VALIDATE_OFFSET(CBrainMonitorPage::Lobe, shownImage, 0x10);
VALIDATE_SIZE(CBrainMonitorPage, 0x16c);
VALIDATE_OFFSET(CBrainMonitorPage, m_sheet, 0x9c);
VALIDATE_OFFSET(CBrainMonitorPage, m_timerId, 0xa0);
VALIDATE_OFFSET(CBrainMonitorPage, m_lobes, 0xa4);
VALIDATE_OFFSET(CBrainMonitorPage, m_brain, 0x130);
VALIDATE_OFFSET(CBrainMonitorPage, m_lobeImages, 0x150);
VALIDATE_OFFSET(CBrainMonitorPage, m_offsetX, 0x164);
VALIDATE_OFFSET(CBrainMonitorPage, m_offsetY, 0x168);
