// BreedersKit.exe reproductive page: hormone graph, fertility bar, creature picture and pregnancy stage of the selected
// creature. Class declaration: src/reproductive_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CReproductivePage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040a330 the scalar deleting destructor, 0x0040a290 / 0x0040a2c0
// CChemicalGroup's constructor / destructor (m_chemicals' arrays, through the CRT eh vector iterators), 0x0040a350
// GraphTrace's implicit destructor, the catch funclets 0x0040ab29 / 0x0040af24 / 0x0040b700, and the CArray template
// code emitted in this object (0x0040b720 .. 0x0040b950).
// Identical-code folding: CReproductivePage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401060),
// CReproductivePage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401930), OnKillActive is
// CAphrodisiacPage::OnKillActive (0x00401540, that row's: the body sits in aphrodisiac_page.obj; this is its own copy,
// without a row). CChemicalTable::GetName 0x0040ab40 is a comdat emitted in this object (chemical_table.cpp's row).
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "reproductive_page.h"
#include "breeders_sheet.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CReproductivePage)
// RE_HOOK(CreateObject, 0x00409f80)
// RE_HOOK(GetRuntimeClass, 0x00409fe0)
// RE_HOOK(CReproductivePage, 0x00409ff0)
// RE_HOOK(~CReproductivePage, 0x0040a360)
// RE_HOOK(SetSheet, 0x0040a5a0)
// RE_HOOK(DoDataExchange, 0x0040a5b0)
// RE_HOOK(GetMessageMap, 0x0040a660)
// RE_HOOK(OnInitDialog, 0x0040a670)
// RE_HOOK(OnSetActive, 0x0040ab70)
// RE_HOOK(OnTimer, 0x0040aba0)
// RE_HOOK(EnableTimer, 0x0040abe0)
// RE_HOOK(Update, 0x0040ac40)
// RE_HOOK(UpdateFertility, 0x0040af40)
// RE_HOOK(UpdatePregnancy, 0x0040b020)
// RE_HOOK(UpdateAge, 0x0040b290)
// RE_HOOK(OnCreatureChanged, 0x0040b3d0)

static const UINT IDD_REPRODUCTIVE = 0x83;
static const UINT IDC_GRAPH = 0x3eb;                 // the placeholder the graph is created over
static const UINT IDC_CREATURE_VIEW = 0x3ed;
static const UINT IDC_FERTILITY_BAR = 0x3ef;
static const UINT IDC_AGE = 0x3f0;
static const UINT IDC_GENDER_ICON = 0x3f1;
static const UINT IDC_LIFE_STAGE = 0x3f2;
static const UINT IDC_FORCE_FERTILE = 0x3f7;
static const UINT IDC_FORCE_PREGNANT = 0x3f8;
static const UINT IDC_FERTILITY_LABEL = 0x3f9;
static const UINT IDS_ONE_MINUTE = 2;                // "1 minute"
static const UINT IDS_MINUTES = 3;                   // "%d minutes"
static const UINT IDS_ONE_HOUR = 4;                  // "1 hour, %d min"
static const UINT IDS_HOURS = 5;                     // "%d hours, %d min"
static const UINT IDS_FIRST_LIFE_STAGE = 0x1901;     // "Baby" .. 0x1907 "Senile"
static const int kLifeStages = 7;
static const char kUnknownLifeStage[] = "?";

static const int kMainDirectory = 0;                 // CBaseSheet::GetDirectory
static const int kAppletDataDirectory = 3;
static const UINT kSampleTimer = 0x2a;
static const int kDefaultSamplePeriod = 1000;        // ms
static const int kAgeUpdatePeriod = 5000;            // ms of samples between two age updates
static const int kGraphRange = 250;                  // samples across the graph
static const int kMinLevel = 0;
static const int kMaxLevel = 255;
static const int kMinutesPerHour = 60;

// The genders and genera the game reports ("dde: putv gend" / "dde: putv gnus")
static const int kMale = 1;
static const int kFemale = 2;
static const int kNorn = 1;
static const int kGrendel = 2;
static const int kEttin = 3;

// Reproductive.s16: the gender icon's background, the male and female signs, then the nine pregnancy stages
static const int kIconBackgroundSprite = 0;
static const int kMaleSprite = 1;
static const int kFemaleSprite = 2;
static const int kFirstStageSprite = 3;
static const int kPregnancyStages = 9;
static const int kStageX = 0x31;                     // where the stage is drawn on the picture
static const int kStageY = 0x42;
static const int kGonadotrophinPerStages = 223;      // stage = gonadotrophin * 9 / 223, at most 8
static const int kGenderIconSize = 32;
static const int kGenderIconFormat = 6;              // Dib::Create: 24-bit
static const BYTE kForcedLocus = 0xff;

// The chemicals the page samples (the game's chemical numbers)
static const BYTE kSexDrive = 13;
static const BYTE kOestrogen = 105;
static const BYTE kTestosterone = 106;
static const BYTE kGonadotrophin = 107;
static const BYTE kProgesterone = 108;
static const BYTE kLH = 110;
static const BYTE kArousalPotential = 114;
static const char kSampleMacro[] =
    "inst,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,"
    "dde: putv chem %d,dde: putv lcus 1 1 2 0,dde: putv lcus 1 1 2 1,dde: putv lcus 0 1 2 0,dde: putv lcus 0 1 2 1,endm";
static const char kAgeMacro[] = "inst,dde: putv cage,dde: putv camn,endm";
static const char kGenderMacro[] = "inst,dde: putv gend,dde: putv gnus,endm";

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CReproductivePage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CReproductivePage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CReproductivePage::classCReproductivePage = {
    "CReproductivePage", sizeof(CReproductivePage), 0xFFFF, &CReproductivePage::CreateObject,
    &CReproductivePage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CReproductivePage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CReproductivePage::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CReproductivePage::messageMap = {&CReproductivePage_GetBaseMessageMap,
                                                  &CReproductivePage::_messageEntries[0]};

// Creates the page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00409f80
CObject* __stdcall CReproductivePage::CreateObject()
{
    return new CReproductivePage;
}

// MFC runtime-class plumbing.
// 0x00409fe0
CRuntimeClass* CReproductivePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CReproductivePage);
}

// A page on dialog template 0x83 that samples once a second; no sheet and no timer yet.
// 0x00409ff0
CReproductivePage::CReproductivePage() : CBasePage(IDD_REPRODUCTIVE, 0)
{
    m_sheet = NULL;
    m_timerId = 0;
    m_samplePeriod = kDefaultSamplePeriod;
    m_showingPregnant = FALSE;
    m_gender = 0;
    m_genus = 0;
    m_pregnancyStage = -1;
    m_oestrogen = 0;
    m_sexDrive = 0;
    m_gonadotrophin = 0;
    m_progesterone = 0;
    m_testosterone = 0;
    m_lh = 0;
    m_arousalPotential = 0;
    m_previousProgesterone = -1;
    m_fertile = 0;
    m_pregnantLocus = 0;
    m_ovulate = 0;
    m_receptive = 0;
    memset(m_fertilityHistory, 0, sizeof(m_fertilityHistory));
    m_fertilityIndex = -1;
    m_sampleCount = 0;
}

// Nothing to do: the members clean themselves up.
// 0x0040a360
CReproductivePage::~CReproductivePage()
{
    // Intentionally empty: the compiler destroys the members, then the CBasePage base. The timer is not killed here
    // (the window is gone by now).
}

// Remembers the owning sheet (for the game link and the directories).
// 0x0040a5a0
void CReproductivePage::SetSheet(CBreedersSheet* sheet)
{
    m_sheet = sheet;
}

// Attaches the dialog's controls to their member objects.
// 0x0040a5b0
void CReproductivePage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_FERTILITY_LABEL, m_fertilityLabel);
    DDX_Control(pDX, IDC_FORCE_PREGNANT, m_forcePregnant);
    DDX_Control(pDX, IDC_FORCE_FERTILE, m_forceFertile);
    DDX_Control(pDX, IDC_LIFE_STAGE, m_lifeStageText);
    DDX_Control(pDX, IDC_GENDER_ICON, m_genderIcon);
    DDX_Control(pDX, IDC_AGE, m_ageText);
    DDX_Control(pDX, IDC_FERTILITY_BAR, m_fertilityBar);
    DDX_Control(pDX, IDC_CREATURE_VIEW, m_creatureView);
}

// MFC message-map plumbing.
// 0x0040a660
const AFX_MSGMAP* CReproductivePage::GetMessageMap() const
{
    return &CReproductivePage::messageMap;
}

// Page set-up: loads everything the page draws and starts on the selected creature.
// 0x0040a670: loads the chemical names, the pictures and the sprites, creates the graph over its placeholder (the six
// traces are named after their chemicals), sets up the fertility bar and shows the selected creature. Always TRUE.
BOOL CReproductivePage::OnInitDialog()
{
    CString directory;
    CBasePage::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        m_chemicals.Load(m_sheet->GetDirectory(kMainDirectory));
        directory = m_sheet->GetDirectory(kAppletDataDirectory);
        m_male.LoadBmp(directory + "Male.bmp");
        m_female.LoadBmp(directory + "Female.bmp");
        m_pregnant.LoadBmp(directory + "Pregnant.bmp");
        m_grendel.LoadBmp(directory + "Grendel.bmp");
        m_ettin.LoadBmp(directory + "Ettin.bmp");
        m_pregnantGrendel.LoadBmp(directory + "PregGrendel.bmp");
        m_pregnantEttin.LoadBmp(directory + "PregEttin.bmp");
        m_picture.CopyFrom(&m_female, TRUE);
        m_creatureView.SetBitmap(m_picture.hBitmap);
        m_barFull.LoadBmp(directory + "BigBarFront.bmp");
        m_barEmpty.LoadBmp(directory + "StatBack.bmp");
        m_sprites.Load(directory + "Reproductive.s16");
        m_genderPicture.Create(kGenderIconSize, kGenderIconSize, kGenderIconFormat);
        m_genderIcon.SetBitmap(m_genderPicture.hBitmap);

        CWnd* placeholder = GetDlgItem(IDC_GRAPH);
        if (placeholder != NULL)
        {
            RECT rect;
            placeholder->GetWindowRect(&rect);
            ScreenToClient(&rect);
            if (m_graph.Create(WS_CHILD | WS_VISIBLE, rect, this, 0, NULL))
            {
                m_sampleCount = 0;
                m_graph.m_range = kGraphRange;
                m_graph.m_samplePeriod = m_samplePeriod;
                m_oestrogenTrace.SetName(m_chemicals.GetName(kOestrogen));
                m_sexDriveTrace.SetName(m_chemicals.GetName(kSexDrive));
                m_gonadotrophinTrace.SetName(m_chemicals.GetName(kGonadotrophin));
                m_progesteroneTrace.SetName(m_chemicals.GetName(kProgesterone));
                m_testosteroneTrace.SetName(m_chemicals.GetName(kTestosterone));
                m_lhTrace.SetName(m_chemicals.GetName(kLH));
            }
        }
        m_fertilityBar.SetImages(&m_barFull, &m_barEmpty);
        m_fertilityBar.SetRange(kMinLevel, kMaxLevel);
        m_fertilityBar.SetValue(kMinLevel);
        OnCreatureChanged();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Page shown: picks the creature up again if sampling had stopped.
// 0x0040ab70: a page shown while no sampling runs looks at the creature again (only with a creature selected)
BOOL CReproductivePage::OnSetActive()
{
    if (m_sheet != NULL && m_timerId == 0 && m_sheet->m_hasOwner)
        OnCreatureChanged();
    return CBasePage::OnSetActive();
}

// vtable +0xe4: identical-code folded into CAphrodisiacPage::OnKillActive 0x00401540 (that row's); no row of its own.
// The sampling goes on while the page is hidden.
BOOL CReproductivePage::OnKillActive()
{
    return CBasePage::OnKillActive();
}

// WM_TIMER: takes one sample unless the game is paused.
// 0x0040aba0
void CReproductivePage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId && m_sheet != NULL && !m_sheet->m_paused)
        Update();
    CBasePage::OnTimer(nIDEvent);
}

// Starts or stops the one-second sampling timer.
// 0x0040abe0
void CReproductivePage::EnableTimer(BOOL enable)
{
    if (enable) {
        if (m_timerId == 0)
            m_timerId = SetTimer(kSampleTimer, m_samplePeriod, NULL);
    } else if (m_timerId != 0) {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
}

// One sample of the creature's hormones and reproductive state.
// 0x0040ac40: with the game running and a creature selected, reads the hormone levels and the reproductive loci (the
// hidden check boxes override the loci), adds a sample to the graph, updates the fertility bar and the pregnancy
// picture, and the age every five seconds of samples. A CKitException stops the sampling.
void CReproductivePage::Update()
{
    CString macro;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local
    try
    {
        if (m_sheet == NULL || m_sheet->m_paused || !m_sheet->m_hasOwner)
            return;
        macro.Format(kSampleMacro, kSexDrive, kOestrogen, kGonadotrophin, kProgesterone, kTestosterone, kLH,
                     kArousalPotential);
        LPCSTR reply = m_sheet->m_game.SendMacro(macro);
        if (!IsReplyValid(reply))
            return;
        m_previousProgesterone = m_progesterone;
        m_sexDrive = ReadReplyInt(&reply);
        m_oestrogen = ReadReplyInt(&reply);
        m_gonadotrophin = ReadReplyInt(&reply);
        m_progesterone = ReadReplyInt(&reply);
        m_testosterone = ReadReplyInt(&reply);
        m_lh = ReadReplyInt(&reply);
        m_arousalPotential = ReadReplyInt(&reply);
        m_fertile = (BYTE)ReadReplyInt(&reply);
        m_pregnantLocus = (BYTE)ReadReplyInt(&reply);
        m_ovulate = (BYTE)ReadReplyInt(&reply);
        m_receptive = (BYTE)ReadReplyInt(&reply);
        if (m_forceFertile.GetCheck() == BST_CHECKED) {
            m_fertile = kForcedLocus;
            m_receptive = kForcedLocus;
        }
        if (m_forcePregnant.GetCheck() == BST_CHECKED)
            m_pregnantLocus = kForcedLocus;

        m_oestrogenTrace.Add((BYTE)m_oestrogen);
        m_sexDriveTrace.Add((BYTE)m_sexDrive);
        m_gonadotrophinTrace.Add((BYTE)m_gonadotrophin);
        m_progesteroneTrace.Add((BYTE)m_progesterone);
        m_testosteroneTrace.Add((BYTE)m_testosterone);
        m_lhTrace.Add((BYTE)m_lh);
        // the graph shows at least its full range: the newest sample stays at the right edge once it is filled
        m_graph.m_position = m_sampleCount > m_graph.m_range ? m_sampleCount : m_graph.m_range;
        m_graph.RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        UpdateFertility();
        UpdatePregnancy();
        if (m_samplePeriod * m_sampleCount % kAgeUpdatePeriod == 0)
            UpdateAge();
        m_sampleCount++;
    }
    catch (CKitException e)
    {
        EnableTimer(FALSE);
        e.Show();
    }
}

// Updates the "Estimated Fertility" bar from the latest sample.
// 0x0040af40: a female's fertility is her receptive locus while she is fertile and not pregnant, shown as the mean of
// the last 16 samples (the first sample after a creature change fills them all); a male's is his arousal potential
// while he is fertile
void CReproductivePage::UpdateFertility()
{
    if (m_gender == kFemale) {
        int fertility = m_fertile != 0 && m_pregnantLocus == 0 ? m_receptive : 0;
        if (m_fertilityIndex == -1) {
            m_fertilityIndex = 0;
            for (int i = 0; i < kFertilitySamples; ++i)
                m_fertilityHistory[i] = fertility;
        }
        m_fertilityHistory[m_fertilityIndex] = fertility;
        m_fertilityIndex = (m_fertilityIndex + 1) % kFertilitySamples;
        int total = 0;
        for (int i = 0; i < kFertilitySamples; ++i)
            total += m_fertilityHistory[i];
        m_fertilityBar.SetValue(total / kFertilitySamples);
    } else if (m_fertile != 0) {
        m_fertilityBar.SetValue(m_arousalPotential);
    } else {
        m_fertilityBar.SetValue(kMinLevel);
    }
}

// Shows or updates the pregnant picture and the pregnancy stage.
// 0x0040b020: a female's picture follows her pregnancy: when it starts, the pregnant picture of her genus replaces the
// normal one (the fertility bar and its label are hidden); the stage sprite (from the gonadotrophin level) is drawn
// on it whenever the stage grows; when it ends, the normal picture comes back with the bar
void CReproductivePage::UpdatePregnancy()
{
    if (m_gender != kFemale || !m_picture.IsValid())
        return;
    if (m_pregnantLocus == 0) {
        if (!m_showingPregnant)
            return;
        if (m_genus == kNorn && m_female.IsValid())
            m_female.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        else if (m_genus == kGrendel && m_grendel.IsValid())
            m_grendel.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        else if (m_genus == kEttin && m_ettin.IsValid())
            m_ettin.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        m_showingPregnant = FALSE;
        m_creatureView.InvalidateRect(NULL, TRUE);
        m_fertilityBar.ShowWindow(SW_SHOW);
        m_fertilityLabel.ShowWindow(SW_SHOW);
        return;
    }
    if (!m_showingPregnant) {
        if (m_genus == kNorn && m_pregnant.IsValid())
            m_pregnant.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        else if (m_genus == kGrendel && m_pregnantGrendel.IsValid())
            m_pregnantGrendel.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        else if (m_genus == kEttin && m_pregnantEttin.IsValid())
            m_pregnantEttin.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        m_showingPregnant = TRUE;
        m_pregnancyStage = -1;
        m_creatureView.InvalidateRect(NULL, TRUE);
        m_fertilityBar.ShowWindow(SW_HIDE);
        m_fertilityLabel.ShowWindow(SW_HIDE);
    }
    int stage = m_gonadotrophin * kPregnancyStages / kGonadotrophinPerStages;
    if (stage < 0)
        stage = 0;
    else if (stage >= kPregnancyStages)
        stage = kPregnancyStages - 1;
    if (stage > m_pregnancyStage) {
        // the stage sprites cover each other: the pregnant picture is drawn again under the new one
        if (m_genus == kNorn && m_pregnant.IsValid())
            m_pregnant.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        else if (m_genus == kGrendel && m_pregnantGrendel.IsValid())
            m_pregnantGrendel.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        else if (m_genus == kEttin && m_pregnantEttin.IsValid())
            m_pregnantEttin.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        m_pregnancyStage = stage;
        // FIXED (was ORIGINAL BUG): bounds-check sprite index against m_sprites.images before drawing
        int spriteIndex = kFirstStageSprite + stage;
        if (spriteIndex >= 0 && spriteIndex < m_sprites.images.GetSize() && m_sprites.images[spriteIndex] != NULL)
            m_sprites.images[spriteIndex]->Draw(&m_picture, kStageX, kStageY);
        m_creatureView.InvalidateRect(NULL, TRUE);
    }
}

// Updates the age and life-stage texts.
// 0x0040b290: shows the creature's age ("1 minute", "%d minutes", "1 hour, %d min", "%d hours, %d min") and its life
// stage ("?" outside Baby .. Senile)
void CReproductivePage::UpdateAge()
{
    CString text;
    LPCSTR reply = m_sheet->m_game.SendMacro(kAgeMacro);
    if (!IsReplyValid(reply))
        return;
    int lifeStage = ReadReplyInt(&reply);
    int minutes = ReadReplyInt(&reply);
    int hours = minutes / kMinutesPerHour;
    if (hours == 0) {
        if (minutes == 1)
            text.LoadString(IDS_ONE_MINUTE);
        else
            text.Format(IDS_MINUTES, minutes % kMinutesPerHour);
    } else if (hours == 1) {
        text.Format(IDS_ONE_HOUR, minutes % kMinutesPerHour);
    } else {
        text.Format(IDS_HOURS, hours, minutes % kMinutesPerHour);
    }
    m_ageText.SetWindowText(text);
    if (lifeStage >= 0 && lifeStage < kLifeStages)
        text.LoadString(IDS_FIRST_LIFE_STAGE + lifeStage);
    else
        text = kUnknownLifeStage;
    m_lifeStageText.SetWindowText(text);
}

// Starts the page again on the currently selected creature (or on none).
// 0x0040b3d0: once the page has a window: with a creature selected, reads its gender and genus, restarts the graph
// (a male's shows testosterone, sex drive, gonadotrophin and progesterone, a female's oestrogen, sex drive,
// gonadotrophin, progesterone and LH), draws the gender icon and the picture and restarts the sampling with a first
// sample; with none, clears the picture and stops the sampling.
void CReproductivePage::OnCreatureChanged()
{
    if (m_hWnd == NULL || m_sheet == NULL)
        return;
    try
    {
        m_fertilityIndex = -1;
        m_pregnancyStage = -1;
        // FIXED (was ORIGINAL BUG): bounds-check sprite indices against m_sprites.images and check Dib validity
        if (m_genderPicture.IsValid() && kIconBackgroundSprite < m_sprites.images.GetSize() &&
            m_sprites.images[kIconBackgroundSprite] != NULL)
            m_sprites.images[kIconBackgroundSprite]->DrawOpaque(&m_genderPicture, 0, 0);
        if (!m_sheet->m_hasOwner) {
            m_fertilityBar.ShowWindow(SW_SHOW);
            m_fertilityLabel.ShowWindow(SW_SHOW);
            if (m_picture.IsValid())
                m_picture.FillRect(0, 0, m_picture.info->bmiHeader.biWidth, abs(m_picture.info->bmiHeader.biHeight), 0);
            EnableTimer(FALSE);
            return;
        }
        LPCSTR reply = m_sheet->m_game.SendMacro(kGenderMacro);
        if (!IsReplyValid(reply))
            return;
        m_gender = ReadReplyInt(&reply);
        m_genus = ReadReplyInt(&reply);
        m_sampleCount = 0;
        m_oestrogenTrace.Reset();
        m_sexDriveTrace.Reset();
        m_gonadotrophinTrace.Reset();
        m_progesteroneTrace.Reset();
        m_testosteroneTrace.Reset();
        m_lhTrace.Reset();
        if (m_gender == kMale) {
            m_graph.SetTrace(0, &m_testosteroneTrace);
            m_graph.SetTrace(1, &m_sexDriveTrace);
            m_graph.SetTrace(2, &m_gonadotrophinTrace);
            m_graph.SetTrace(3, &m_progesteroneTrace);
            m_graph.SetTrace(4, NULL);
            if (m_genderPicture.IsValid() && kMaleSprite < m_sprites.images.GetSize() && m_sprites.images[kMaleSprite] != NULL)
                m_sprites.images[kMaleSprite]->Draw(&m_genderPicture, 0, 0);
            if (m_genus == kNorn && m_picture.IsValid() && m_male.IsValid())
                m_male.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        } else {
            // ORIGINAL QUIRK: any gender other than male (also an unknown one) is shown as a female
            m_graph.SetTrace(0, &m_oestrogenTrace);
            m_graph.SetTrace(1, &m_sexDriveTrace);
            m_graph.SetTrace(2, &m_gonadotrophinTrace);
            m_graph.SetTrace(3, &m_progesteroneTrace);
            m_graph.SetTrace(4, &m_lhTrace);
            if (m_genderPicture.IsValid() && kFemaleSprite < m_sprites.images.GetSize() && m_sprites.images[kFemaleSprite] != NULL)
                m_sprites.images[kFemaleSprite]->Draw(&m_genderPicture, 0, 0);
            if (m_genus == kNorn && m_picture.IsValid() && m_female.IsValid())
                m_female.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        }
        if (m_genus == kGrendel && m_picture.IsValid() && m_grendel.IsValid())
            m_grendel.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        if (m_genus == kEttin && m_picture.IsValid() && m_ettin.IsValid())
            m_ettin.BlitTo(&m_picture, 0, 0, 0, 0, -1, -1);
        // FIXED (was ORIGINAL QUIRK): invalidate m_creatureView after grendel / ettin picture has been blitted
        m_creatureView.InvalidateRect(NULL, TRUE);
        m_showingPregnant = FALSE;
        m_genderIcon.InvalidateRect(NULL, TRUE);
        m_fertilityBar.ShowWindow(SW_SHOW);
        m_fertilityLabel.ShowWindow(SW_SHOW);
        m_previousProgesterone = -1;
        EnableTimer(TRUE);
        Update();
    }
    catch (CKitException e)
    {
        EnableTimer(FALSE);
        e.Show();
    }
}
