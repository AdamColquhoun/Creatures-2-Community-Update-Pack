// BreedersKit.exe reproductive page: the "Reproductive" tab (dialog template 0x83), which lets the player watch the
// selected creature's sex hormones and fertility. While a creature is selected it samples the creature's sex hormones
// and reproductive loci once a second (timer 0x2a): a CGrapher plots five or six of the hormone levels, a CLevelBar shows the
// estimated fertility (a female's: the receptive locus while fertile and not pregnant, averaged over the last 16
// samples; a male's: the arousal potential while fertile), a picture shows the creature (Male / Female / Grendel / Ettin
// .bmp) and, once a female is pregnant, the pregnant picture with the pregnancy stage drawn from Reproductive.s16; the
// age and the life stage are refreshed every five seconds. The gender icon is drawn from Reproductive.s16 too. Two hidden
// check boxes of the template ("fert" 0x3f7 / "preg" 0x3f8) force a fertile / pregnant creature, apparently a
// developer testing aid.
// Code range 0x00409f80..0x0040b9b0. DECLARE_DYNCREATE and DECLARE_MESSAGE_MAP written out: CRuntimeClass 0x004105a0,
// CreateObject 0x00409f80, vtable 0x004105f0 (CBasePage's 62 slots; overrides GetRuntimeClass +0x00, the destructor
// +0x04, GetMessageMap +0x30, DoDataExchange +0x8c, OnInitDialog +0xc4, OnSetActive +0xe0, OnKillActive +0xe4 = the
// folded CAphrodisiacPage::OnKillActive 0x00401540), message map 0x004105b8 (WM_TIMER). 0x1acc bytes. Layout from the
// constructor 0x00409ff0 (construction order, one unwind state per member), the destructor 0x0040a360 and the member
// accesses of every member function; members are in src/reproductive_page.cpp.
#pragma once
#include "base_page.h"
#include "chemical_table.h"
#include "dib.h"
#include "grapher.h"
#include "icon_label.h"
#include "level_bar.h"
#include "sprite_file.h"
#include "layout_check.h"

class CBreedersSheet;

class CReproductivePage : public CBasePage {
public:
    enum { kFertilitySamples = 16 };  // the female fertility bar shows the mean of the last 16 samples

    CIconLabel m_fertilityLabel;      // +0x9c  IDC 0x3f9 "Estimated Fertility" (hidden with the bar during a pregnancy)
    CButton m_forcePregnant;          // +0xec  IDC 0x3f8 hidden check box "preg": a checked box reads as pregnant
    CButton m_forceFertile;           // +0x12c IDC 0x3f7 hidden check box "fert": a checked box reads as fertile and receptive
    CStatic m_lifeStageText;          // +0x16c IDC 0x3f2 the life stage (strings 0x1901..0x1907, "?" otherwise)
    CStatic m_genderIcon;             // +0x1ac IDC 0x3f1 shows m_genderPicture
    CStatic m_ageText;                // +0x1ec IDC 0x3f0 the age ("%d minutes", "%d hours, %d min" ...)
    CLevelBar m_fertilityBar;         // +0x22c IDC 0x3ef the estimated fertility, 0..255
    CStatic m_creatureView;           // +0x284 IDC 0x3ed shows m_picture
    UINT m_timerId;                   // +0x2c4 the sampling timer, 0 = stopped (EnableTimer)
    CBreedersSheet* m_sheet;          // +0x2c8 the owning sheet (SetSheet)
    Dib m_barFull;                    // +0x2cc BigBarFront.bmp: the bar's filled part
    Dib m_barEmpty;                   // +0x2ec StatBack.bmp: the rest of the bar
    Dib m_genderPicture;              // +0x30c 32x32: sprite 0 with the male / female sign (sprite 1 / 2) over it
    int m_samplePeriod;               // +0x32c milliseconds between samples (1000; also the graph's time scale)
    SpriteFile m_sprites;             // +0x330 Reproductive.s16: icon background, male, female, pregnancy stages 0..8
    Dib m_picture;                    // +0x344 the creature picture shown (a copy of Female.bmp's size and pixels)
    BOOL m_showingPregnant;           // +0x364 m_picture shows a pregnant creature
    Dib m_male;                       // +0x368 Male.bmp      (norns)
    Dib m_female;                     // +0x388 Female.bmp
    Dib m_pregnant;                   // +0x3a8 Pregnant.bmp
    Dib m_grendel;                    // +0x3c8 Grendel.bmp
    Dib m_ettin;                      // +0x3e8 Ettin.bmp
    Dib m_pregnantGrendel;            // +0x408 PregGrendel.bmp
    Dib m_pregnantEttin;              // +0x428 PregEttin.bmp
    int m_gender;                     // +0x448 "dde: putv gend": 1 male, 2 female
    int m_genus;                      // +0x44c "dde: putv gnus": 1 norn, 2 grendel, 3 ettin
    int m_pregnancyStage;             // +0x450 the stage sprite drawn on m_picture, -1 = none yet
    int m_oestrogen;                  // +0x454 chemical 105 (Update reads the levels in the macro's order:
    int m_sexDrive;                   // +0x458 chemical 13   chemical 13 first, then 105, 107, 108, 106, 110, 114)
    int m_gonadotrophin;              // +0x45c chemical 107 (sets the pregnancy stage)
    int m_progesterone;               // +0x460 chemical 108
    int m_testosterone;               // +0x464 chemical 106
    int m_lh;                         // +0x468 chemical 110 (LH)
    int m_arousalPotential;           // +0x46c chemical 114 (a male's fertility)
    int m_previousProgesterone;       // +0x470 the progesterone level before the last sample, -1 after a creature change (never read)
    BYTE m_fertile;                   // +0x474 "lcus 1 1 2 0" (forced to 0xff by "fert")
    BYTE m_pregnantLocus;             // +0x475 "lcus 1 1 2 1" (forced to 0xff by "preg")
    BYTE m_ovulate;                   // +0x476 "lcus 0 1 2 0" (read, not used)
    BYTE m_receptive;                 // +0x477 "lcus 0 1 2 1" (forced to 0xff by "fert")
    int m_fertilityHistory[kFertilitySamples];  // +0x478 a female's last fertility samples (ring buffer)
    int m_fertilityIndex;             // +0x4b8 next slot of m_fertilityHistory, -1 = empty (refilled by the next sample)
    CGrapher m_graph;                 // +0x4bc over the placeholder 0x3eb
    int m_sampleCount;                // +0xd64 samples since the creature changed
    GraphTrace m_oestrogenTrace;      // +0xd68
    GraphTrace m_sexDriveTrace;       // +0xe78
    GraphTrace m_gonadotrophinTrace;  // +0xf88
    GraphTrace m_progesteroneTrace;   // +0x1098
    GraphTrace m_testosteroneTrace;   // +0x11a8 (plotted for males instead of the oestrogen trace)
    GraphTrace m_lhTrace;             // +0x12b8 (plotted for females)
    CChemicalTable m_chemicals;       // +0x13c8 the chemical names (the traces' names)

    CReproductivePage();                                   // 0x00409ff0
    virtual ~CReproductivePage();                          // 0x0040a360 (scalar deleting destructor 0x0040a330)
    void SetSheet(CBreedersSheet* sheet);                  // 0x0040a5a0
    virtual void DoDataExchange(CDataExchange* pDX);       // vtable +0x8c 0x0040a5b0
    virtual BOOL OnInitDialog();                           // vtable +0xc4 0x0040a670
    virtual BOOL OnSetActive();                            // vtable +0xe0 0x0040ab70
    virtual BOOL OnKillActive();                           // vtable +0xe4 (folded: CAphrodisiacPage::OnKillActive 0x00401540)
    void EnableTimer(BOOL enable);                         // 0x0040abe0
    void Update();                                         // 0x0040ac40 one sample (the timer's)
    void UpdateFertility();                                // 0x0040af40 the fertility bar
    void UpdatePregnancy();                                // 0x0040b020 the pregnant picture and its stage
    void UpdateAge();                                      // 0x0040b290 the age and the life stage
    void OnCreatureChanged();                              // 0x0040b3d0 (also CBreedersSheet's game messages 6 / 8)

    void OnTimer(UINT nIDEvent);                           // WM_TIMER 0x0040aba0

    static CObject* __stdcall CreateObject();              // 0x00409f80
    static const CRuntimeClass classCReproductivePage;     // 0x004105a0 (its _GetBaseClass is CBasePage::GetRuntimeClass, folded)
    virtual CRuntimeClass* GetRuntimeClass() const;        // vtable +0x00 0x00409fe0

    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30 0x0040a660
    static const AFX_MSGMAP_ENTRY _messageEntries[];       // 0x004105c0
    static const AFX_MSGMAP messageMap;                    // 0x004105b8 (its _GetBaseMessageMap is CBasePage::GetMessageMap, folded)
};
VALIDATE_SIZE(CReproductivePage, 0x1acc);
VALIDATE_OFFSET(CReproductivePage, m_fertilityLabel, 0x9c);
VALIDATE_OFFSET(CReproductivePage, m_forcePregnant, 0xec);
VALIDATE_OFFSET(CReproductivePage, m_forceFertile, 0x12c);
VALIDATE_OFFSET(CReproductivePage, m_lifeStageText, 0x16c);
VALIDATE_OFFSET(CReproductivePage, m_genderIcon, 0x1ac);
VALIDATE_OFFSET(CReproductivePage, m_ageText, 0x1ec);
VALIDATE_OFFSET(CReproductivePage, m_fertilityBar, 0x22c);
VALIDATE_OFFSET(CReproductivePage, m_creatureView, 0x284);
VALIDATE_OFFSET(CReproductivePage, m_timerId, 0x2c4);
VALIDATE_OFFSET(CReproductivePage, m_sheet, 0x2c8);
VALIDATE_OFFSET(CReproductivePage, m_barFull, 0x2cc);
VALIDATE_OFFSET(CReproductivePage, m_barEmpty, 0x2ec);
VALIDATE_OFFSET(CReproductivePage, m_genderPicture, 0x30c);
VALIDATE_OFFSET(CReproductivePage, m_samplePeriod, 0x32c);
VALIDATE_OFFSET(CReproductivePage, m_sprites, 0x330);
VALIDATE_OFFSET(CReproductivePage, m_picture, 0x344);
VALIDATE_OFFSET(CReproductivePage, m_showingPregnant, 0x364);
VALIDATE_OFFSET(CReproductivePage, m_male, 0x368);
VALIDATE_OFFSET(CReproductivePage, m_female, 0x388);
VALIDATE_OFFSET(CReproductivePage, m_pregnant, 0x3a8);
VALIDATE_OFFSET(CReproductivePage, m_grendel, 0x3c8);
VALIDATE_OFFSET(CReproductivePage, m_ettin, 0x3e8);
VALIDATE_OFFSET(CReproductivePage, m_pregnantGrendel, 0x408);
VALIDATE_OFFSET(CReproductivePage, m_pregnantEttin, 0x428);
VALIDATE_OFFSET(CReproductivePage, m_gender, 0x448);
VALIDATE_OFFSET(CReproductivePage, m_genus, 0x44c);
VALIDATE_OFFSET(CReproductivePage, m_pregnancyStage, 0x450);
VALIDATE_OFFSET(CReproductivePage, m_oestrogen, 0x454);
VALIDATE_OFFSET(CReproductivePage, m_sexDrive, 0x458);
VALIDATE_OFFSET(CReproductivePage, m_gonadotrophin, 0x45c);
VALIDATE_OFFSET(CReproductivePage, m_progesterone, 0x460);
VALIDATE_OFFSET(CReproductivePage, m_testosterone, 0x464);
VALIDATE_OFFSET(CReproductivePage, m_lh, 0x468);
VALIDATE_OFFSET(CReproductivePage, m_arousalPotential, 0x46c);
VALIDATE_OFFSET(CReproductivePage, m_previousProgesterone, 0x470);
VALIDATE_OFFSET(CReproductivePage, m_fertile, 0x474);
VALIDATE_OFFSET(CReproductivePage, m_pregnantLocus, 0x475);
VALIDATE_OFFSET(CReproductivePage, m_ovulate, 0x476);
VALIDATE_OFFSET(CReproductivePage, m_receptive, 0x477);
VALIDATE_OFFSET(CReproductivePage, m_fertilityHistory, 0x478);
VALIDATE_OFFSET(CReproductivePage, m_fertilityIndex, 0x4b8);
VALIDATE_OFFSET(CReproductivePage, m_graph, 0x4bc);
VALIDATE_OFFSET(CReproductivePage, m_sampleCount, 0xd64);
VALIDATE_OFFSET(CReproductivePage, m_oestrogenTrace, 0xd68);
VALIDATE_OFFSET(CReproductivePage, m_sexDriveTrace, 0xe78);
VALIDATE_OFFSET(CReproductivePage, m_gonadotrophinTrace, 0xf88);
VALIDATE_OFFSET(CReproductivePage, m_progesteroneTrace, 0x1098);
VALIDATE_OFFSET(CReproductivePage, m_testosteroneTrace, 0x11a8);
VALIDATE_OFFSET(CReproductivePage, m_lhTrace, 0x12b8);
VALIDATE_OFFSET(CReproductivePage, m_chemicals, 0x13c8);
