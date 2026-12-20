// HealthKit.exe fitness page (dead code; code range 0x00408a90..0x00409310): an older "Fitness"
// tab that CHealthSheet does not use (CNewFitnessPage replaced it; CHealthSheet has no CFitnessPage member and nothing
// sets m_sheet: only the class record reaches CreateObject). Into a copy of fitness.bmp (shown by the picture control
// 0x3fa) it draws six organ lights from testorgan.s16 that flash at the rate of their organ's clock, a heartbeat trace
// (HeartTrace, restarted by the first light's flash) and a half-transparent overlay, every 100 ms (timer 0x1a7); every
// tenth tick it rereads the organs from the game.
// DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x00411388, CreateObject 0x00408a90, vtable 0x004113d8
// (CBasePage's 62 slots; overrides GetRuntimeClass +0x00, the destructor +0x04, GetMessageMap +0x30, DoDataExchange +0x8c,
// OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4), message map 0x004113a0 (WM_TIMER). 0x1bc bytes.
// Layout from the constructor 0x00408b00, the destructor 0x00408c70 and the member accesses of every member function;
// members are in src/fitness_page.cpp.
#pragma once
#include "base_page.h"
#include "dib.h"
#include "heart_trace.h"
#include "organ.h"
#include "sprite_file.h"
#include "layout_check.h"

class CHealthSheet;

class CFitnessPage : public CBasePage {
public:
    enum { kLights = 6 };             // organ lights drawn over the body

    // One organ light: it flashes (images 0..3 of testorgan.s16) every (255 - clock rate) / 8 + 4 ticks
    struct OrganLight {
        int organ;                    // +0x00 index into m_organs, -1 = no organ (not drawn)
        int x;                        // +0x04 position in the picture
        int y;                        // +0x08
        int phase;                    // +0x0c ticks since the light last flashed
    };

    CStatic m_picture;                // +0x9c  IDC 0x3fa shows m_buffer (inline-constructed: vtable 0x00411180)
    CHealthSheet* m_sheet;            // +0xdc  the owning sheet (no SetSheet: never set)
    OrganTable m_organs;              // +0xe0  the creature's organs
    UINT m_timerId;                   // +0xe8  the animation timer, 0 = stopped (EnableTimer)
    int m_ticks;                      // +0xec  timer ticks since the organs were last reread
    Dib m_buffer;                     // +0xf0  what the picture control shows
    Dib m_background;                 // +0x110 fitness.bmp
    SpriteFile m_organImages;         // +0x130 testorgan.s16 (inline-constructed: CArray vtable 0x00410b00)
    HeartTrace m_heart;               // +0x144 drawn at (0x17, 0x7f)
    OrganLight m_lights[kLights];     // +0x15c

    CFitnessPage();                                        // 0x00408b00
    virtual ~CFitnessPage();                               // 0x00408c70 (scalar deleting destructor 0x00408c50)
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x00408d20
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x00408d60
    virtual BOOL OnSetActive();                            // vtable +0xe0 0x00408f80
    virtual BOOL OnKillActive();                           // vtable +0xe4 0x00408fa0
    void EnableTimer(BOOL enable);                         // 0x00408ed0
    void Animate();                                        // 0x00408fc0 one animation step, drawn to the screen
    void OnCreatureChanged();                              // 0x00409130 loads the organs (a CWaitDialog shows meanwhile)
    void UpdateOrgans();                                   // 0x00409290 rereads them

    void OnTimer(UINT nIDEvent);                           // WM_TIMER 0x00408f30

    static CObject* __stdcall CreateObject();              // 0x00408a90
    static const CRuntimeClass classCFitnessPage;          // 0x00411388 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00408af0

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x00408d50
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x004113a8
    static const AFX_MSGMAP messageMap;                    // 0x004113a0 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CFitnessPage::OrganLight, 0x10);
VALIDATE_OFFSET(CFitnessPage::OrganLight, organ, 0x0);
VALIDATE_OFFSET(CFitnessPage::OrganLight, x, 0x4);
VALIDATE_OFFSET(CFitnessPage::OrganLight, y, 0x8);
VALIDATE_OFFSET(CFitnessPage::OrganLight, phase, 0xc);
VALIDATE_SIZE(CFitnessPage, 0x1bc);
VALIDATE_OFFSET(CFitnessPage, m_picture, 0x9c);
VALIDATE_OFFSET(CFitnessPage, m_sheet, 0xdc);
VALIDATE_OFFSET(CFitnessPage, m_organs, 0xe0);
VALIDATE_OFFSET(CFitnessPage, m_timerId, 0xe8);
VALIDATE_OFFSET(CFitnessPage, m_ticks, 0xec);
VALIDATE_OFFSET(CFitnessPage, m_buffer, 0xf0);
VALIDATE_OFFSET(CFitnessPage, m_background, 0x110);
VALIDATE_OFFSET(CFitnessPage, m_organImages, 0x130);
VALIDATE_OFFSET(CFitnessPage, m_heart, 0x144);
VALIDATE_OFFSET(CFitnessPage, m_lights, 0x15c);
