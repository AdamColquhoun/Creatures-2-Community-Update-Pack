// HealthKit.exe fitness page: a body picture whose organs light and pulse with the selected creature's organs, a
// heartbeat trace, a thermometer and name tooltips. Class declaration: src/new_fitness_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CNewFitnessPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040ac30 the scalar deleting destructor; BodyPart's implicit
// constructor 0x0040ac50 / destructor 0x0040ac70 (the eh vector constructor / destructor iterators of m_parts use them);
// CArray<int, int>'s scalar deleting destructor 0x0040bac0, destructor 0x0040bae0 and SetSize 0x0040bb40 (mfc-template);
// the catch funclets 0x0040af5a / 0x0040b0ec / 0x0040b48c / 0x0040b4a7.
// Identical-code folding: CNewFitnessPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070),
// CNewFitnessPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140), DoDataExchange is the body at 0x00404320
// (CCoverPage::DoDataExchange's row), and SetSheet 0x0040ad90 is also CBrainMonitorPage::SetSheet (one body, this row).
#include <windows.h>
#include <stdlib.h>
#include "new_fitness_page.h"
#include "health_sheet.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CNewFitnessPage)
// RE_HOOK(CreateObject, 0x0040a950)
// RE_HOOK(GetRuntimeClass, 0x0040a9b0)
// RE_HOOK(CNewFitnessPage, 0x0040a9c0)
// RE_HOOK(~CNewFitnessPage, 0x0040acd0)
// RE_HOOK(SetSheet, 0x0040ad90)
// RE_HOOK(GetMessageMap, 0x0040ada0)
// RE_HOOK(OnInitDialog, 0x0040adb0)
// RE_HOOK(OnSetActive, 0x0040afa0)
// RE_HOOK(OnKillActive, 0x0040afd0)
// RE_HOOK(EnableTimer, 0x0040b000)
// RE_HOOK(OnTimer, 0x0040b050)
// RE_HOOK(OnPaint, 0x0040b130)
// RE_HOOK(OnCreatureChanged, 0x0040b1b0)
// RE_HOOK(UpdateOrgans, 0x0040b500)
// RE_HOOK(UpdateParts, 0x0040b530)
// RE_HOOK(UpdateTemperature, 0x0040b5c0)
// RE_HOOK(Animate, 0x0040b760)
// RE_HOOK(OnMouseMove, 0x0040b960)

static const UINT IDD_NEW_FITNESS = 0x8d;
static const int kAppletDataDirectory = 3;            // CBaseSheet::GetDirectory
static const char kPictureFile[] = "fitness.bmp";
static const char kPartImagesFile[] = "fitness.s16";
static const char kThermometerImagesFile[] = "Thermometer.s16";
// FIXED (was ORIGINAL QUIRK): wrap in inst,...,endm to match the drives page and ensure atomic execution.
static const char kIsDeadMacro[] = "inst,dde: putv dead,endm";
static const char kTemperatureMacro[] = "inst,dde: putv chem %d,dde: putv chem %d,endm";

static const UINT kAnimationTimer = 12;
static const UINT kTimerPeriod = 100;                 // ms
static const int kTicksPerTemperature = 4;            // the thermometer is reread on every 4th tick ...
static const int kTicksPerOrganUpdate = 50;           // ... the organs on every 50th

// Organ::m_type of the organs the parts show (Creatures 2's organ types; names: strings 0x18d8 + type)
static const int kBrainOrgan = 1;
static const int kHeartOrgan = 9;
static const int kLungOrgan = 10;
static const int kPancreasAlphaOrgan = 12;
static const int kPancreasBetaOrgan = 13;
static const int kStomachOrgan = 14;

// A part's period: the mean over its organs of (255 - clock rate) / 8, at least 4 ticks
static const int kMaxClockRate = 255;
static const int kClockRateDivisor = 8;
static const int kMinPeriod = 4;
static const int kFlashTicks = 3;                     // a healthy part flashes in the last 3 ticks of its period
static const int kLitImage = 1;                       // a part's images: + 0 off, + 1 lit, + 2 flash
static const int kFlashImage = 2;
static const int kBrainCycleTicks = 3;                // the brain shows + 1, + 2, + 3 in the first 3 ticks of its period
static const int kHeartBackgroundImage = 15;          // fitness.s16: under the heartbeat trace
static const int kNoPart = -1;
static const int kNotShown = -1;

static const int kTraceStepsPerTick = 4;
static const BYTE kTraceBrightGreen = 0xff;
static const BYTE kTraceDimGreen = 0x60;

// The thermometer: chemicals 5 (hotness) and 4 (coldness), 0..255 each
static const int kHotnessChemical = 5;
static const int kColdnessChemical = 4;
static const int kBodyTemperature = 32;               // degrees at no hotness and no coldness
static const int kDegreesPerChemical = 5;             // per 256 of a chemical
static const int kChemicalScale = 256;
static const int kLowestTemperature = 24;             // Thermometer.s16 image 0 .. image 15 (39 degrees and up)
static const int kThermometerImages = 16;

// The tooltip: at the mouse, this far right / up
static const int kTipOffsetX = 8;
static const int kTipOffsetY = -16;

static const RECT kPartRects[CNewFitnessPage::kParts] = {
    {0x81, 0x39, 0xa5, 0x71}, {0xc5, 0x39, 0xe9, 0x71}, {0xa5, 0x2c, 0xc5, 0x50},
    {0xa7, 0x5c, 0xc3, 0x6c}, {0x9f, 0x71, 0xcb, 0xa9}, {0x23, 0x1a, 0x53, 0x5a}};
static const int kPartFirstImages[CNewFitnessPage::kParts] = {0, 3, 12, 6, 9, 16};
static const RECT kThermometerRect = {0x118, 0x57, 0x134, 0xdb};
static const RECT kHeartRect = {0x13, 0x98, 0x70, 0xd4};

// Tooltip names of the body parts.
// 0x00415614 (.data): the tooltip text of each part (string ids)
static UINT s_partNames[CNewFitnessPage::kParts] = {
    2 /* Left Lung */, 3 /* Right Lung */, 4 /* Heart */, 5 /* Pancreas */, 6 /* Intestine */, 7 /* Brain */};

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CNewFitnessPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CNewFitnessPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CNewFitnessPage::classCNewFitnessPage = {
    "CNewFitnessPage", sizeof(CNewFitnessPage), 0xFFFF, &CNewFitnessPage::CreateObject, &CNewFitnessPage_GetBaseClass,
    NULL};

const AFX_MSGMAP_ENTRY CNewFitnessPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CNewFitnessPage::OnTimer},
    {WM_PAINT, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)(void (CCmdTarget::*)())&CNewFitnessPage::OnPaint},
    {WM_MOUSEMOVE, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CNewFitnessPage::OnMouseMove},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CNewFitnessPage::messageMap = {&CNewFitnessPage_GetBaseMessageMap,
                                                &CNewFitnessPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x0040a950
CObject* __stdcall CNewFitnessPage::CreateObject()
{
    return new CNewFitnessPage;
}

// MFC runtime-class plumbing.
// 0x0040a9b0
CRuntimeClass* CNewFitnessPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CNewFitnessPage);
}

// Page for dialog template 0x8d; places the six body parts, the thermometer and the heart trace.
// 0x0040a9c0
CNewFitnessPage::CNewFitnessPage() : CBasePage(IDD_NEW_FITNESS, 0)
{
    for (int i = 0; i < kParts; i++) {
        const RECT& r = kPartRects[i];
        m_parts[i].m_rect = CRect(r.left, r.top, r.right, r.bottom);
        m_parts[i].m_firstImage = kPartFirstImages[i];
    }
    m_sheet = NULL;
    m_timerId = 0;
    m_ticks = 0;
    m_offsetX = 0;
    m_offsetY = 0;
    m_temperature = kBodyTemperature;
    m_thermometerRect = CRect(kThermometerRect.left, kThermometerRect.top, kThermometerRect.right, kThermometerRect.bottom);
    m_heartRect = CRect(kHeartRect.left, kHeartRect.top, kHeartRect.right, kHeartRect.bottom);
    m_tipPart = kNoPart;
    m_thermometerImage = kNotShown;
}

// Nothing to do here.
// 0x0040acd0
CNewFitnessPage::~CNewFitnessPage()
{
    // Intentionally empty: the compiler destroys m_parts, m_tip, m_heart, m_thermometerImages, m_organs, m_partImages and
    // m_picture, then the CBasePage base. The timer is not killed here (the window is gone by now).
}

// Remembers the owning sheet.
// 0x0040ad90 (CBrainMonitorPage::SetSheet is the same body: identical-code folded, this is the one row)
void CNewFitnessPage::SetSheet(CHealthSheet* sheet)
{
    m_sheet = sheet;
}

// identical-code folded into 0x00404320 (CCoverPage::DoDataExchange's row): the page has no controls
void CNewFitnessPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
}

// MFC message-map plumbing.
// 0x0040ada0
const AFX_MSGMAP* CNewFitnessPage::GetMessageMap() const
{
    return &CNewFitnessPage::messageMap;
}

// Loads the pictures, creates the tooltip and shows the current creature.
// 0x0040adb0: loads the pictures, sizes the trace, creates the tooltip, centres the picture and shows the creature.
// Always TRUE.
BOOL CNewFitnessPage::OnInitDialog()
{
    CString directory;
    CBasePage::OnInitDialog();
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        directory = m_sheet->GetDirectory(kAppletDataDirectory);
        m_picture.LoadBmp(directory + kPictureFile);
        m_partImages.Load(directory + kPartImagesFile);
        m_thermometerImages.Load(directory + kThermometerImagesFile);
        m_heart.SetSize(m_heartRect.Width(), m_heartRect.Height());
        m_heart.m_dimGreen = kTraceDimGreen;
        m_heart.m_brightGreen = kTraceBrightGreen;
        m_tip.Create(this);
        RECT client;
        GetClientRect(&client);
        const BITMAPINFOHEADER& picture = m_picture.info->bmiHeader;
        m_offsetX = (client.right - client.left - picture.biWidth) / 2;
        m_offsetY = (client.bottom - client.top - abs(picture.biHeight)) / 2;
        OnCreatureChanged();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// The page was brought to the front: starts the animation when a creature is selected.
// 0x0040afa0
BOOL CNewFitnessPage::OnSetActive()
{
    if (m_sheet != NULL && m_sheet->m_hasOwner)
        EnableTimer(TRUE);
    return CBasePage::OnSetActive();
}

// The page is being left: stops the animation and hides the tooltip.
// 0x0040afd0
BOOL CNewFitnessPage::OnKillActive()
{
    EnableTimer(FALSE);
    m_tip.Hide();
    m_tipPart = kNoPart;
    return CBasePage::OnKillActive();
}

// Starts or stops the 100 ms animation timer.
// 0x0040b000
void CNewFitnessPage::EnableTimer(BOOL enable)
{
    if (enable)
        // LOGIC NOTE: unlike the other pages, no check for a running timer; SetTimer with the same id just restarts it.
        m_timerId = SetTimer(kAnimationTimer, kTimerPeriod, NULL);
    else if (m_timerId != 0) {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
}

// WM_TIMER: animates (not while the game is paused) and rereads the thermometer and organs now and then.
// 0x0040b050
void CNewFitnessPage::OnTimer(UINT nIDEvent)
{
    try
    {
        if (nIDEvent == m_timerId && m_sheet != NULL && !m_sheet->m_paused) {
            m_ticks++;
            Animate();
            if (m_ticks % kTicksPerTemperature == kTicksPerTemperature - 1)
                UpdateTemperature();
            if (m_ticks % kTicksPerOrganUpdate == kTicksPerOrganUpdate - 1)
                UpdateOrgans();
        }
    }
    catch (CKitException e)
    {
        EnableTimer(FALSE);
        e.Show();
    }
    CBasePage::OnTimer(nIDEvent);
}

// WM_PAINT: draws the body picture.
// 0x0040b130
void CNewFitnessPage::OnPaint()
{
    CPaintDC dc(this);
    if (m_picture.IsValid())
        m_picture.Paint(&dc, m_offsetX, m_offsetY, 0, 0, -1, -1);
}

// Re-reads the selected creature and sorts its organs into the six body parts.
// 0x0040b1b0: once the page has a window: with a live creature, loads its organs, gives each part the organs of its kind
// (the first lung is the left one, the second the right one, more are ignored), reads the thermometer and starts the
// animation; without one, forgets the organs and draws every part off (the heartbeat trace erased).
void CNewFitnessPage::OnCreatureChanged()
{
    if (m_hWnd == NULL || m_sheet == NULL)
        return;
    int lungs = 0;
    try
    {
        EnableTimer(FALSE);
        for (int i = 0; i < kParts; i++) {
            m_parts[i].m_organs.RemoveAll();
            m_parts[i].m_shownImage = kNotShown;
            m_parts[i].m_phase = 0;
            m_parts[i].m_state = ORGAN_STOPPED;
        }
        BOOL alive = FALSE;
        if (m_sheet->m_hasOwner) {
            LPCSTR reply = m_sheet->m_game.SendMacro(kIsDeadMacro);
            // LOGIC NOTE: the reply is not checked with IsReplyValid: the error reply "0000" reads as 0, i.e. alive.
            alive = ReadReplyInt(&reply) == 0;
        }
        if (alive) {
            m_organs.Load(&m_sheet->m_game);
            for (int i = 0; i < m_organs.m_count; i++) {
                switch (m_organs.m_organs[i].m_type) {
                case kBrainOrgan:
                    m_parts[kBrain].m_organs.Add(i);
                    break;
                case kHeartOrgan:
                    m_parts[kHeart].m_organs.Add(i);
                    break;
                case kLungOrgan:
                    if (lungs == 0)
                        m_parts[kLeftLung].m_organs.Add(i);
                    else if (lungs == 1)
                        m_parts[kRightLung].m_organs.Add(i);
                    lungs++;
                    break;
                case kPancreasAlphaOrgan:
                case kPancreasBetaOrgan:
                    m_parts[kPancreas].m_organs.Add(i);
                    break;
                case kStomachOrgan:
                    m_parts[kIntestine].m_organs.Add(i);
                    break;
                }
            }
            UpdateParts();
            UpdateTemperature();
            EnableTimer(TRUE);
        } else {
            m_organs.Clear();
            if (m_picture.IsValid()) {
                int partImageCount = m_partImages.images.GetSize();
                for (int i = 0; i < kParts; i++) {
                    BodyPart& part = m_parts[i];
                    if (part.m_firstImage >= 0 && part.m_firstImage < partImageCount) {
                        m_partImages.images[part.m_firstImage]->DrawOpaque(&m_picture, part.m_rect.left, part.m_rect.top);
                        part.m_shownImage = part.m_firstImage;
                    }
                }
                if (kHeartBackgroundImage < partImageCount)
                    m_partImages.images[kHeartBackgroundImage]->DrawOpaque(&m_picture, m_heartRect.left, m_heartRect.top);
            }
            InvalidateRect(NULL, TRUE);
        }
    }
    catch (CKitException e)
    {
        EnableTimer(FALSE);
        e.Show();
    }
    catch (CException* e)
    {
        EnableTimer(FALSE);
        e->ReportError();
        e->Delete();
    }
}

// Rereads the organs' current values from the game.
// 0x0040b500
void CNewFitnessPage::UpdateOrgans()
{
    if (m_sheet != NULL && m_sheet->m_hasOwner) {
        m_organs.Update(&m_sheet->m_game);
        UpdateParts();
    }
}

// Works out each part's flash rate and whether one of its organs is in trouble.
// 0x0040b530: each part's period (the mean over its organs of (255 - clock rate) / 8, at least 4) and state (that of its
// last organ not working)
void CNewFitnessPage::UpdateParts()
{
    for (int i = 0; i < kParts; i++) {
        BodyPart& part = m_parts[i];
        part.m_period = 0;
        part.m_state = ORGAN_WORKING;
        int count = 0;
        for (int j = 0; j < part.m_organs.GetSize(); j++) {
            int organIndex = part.m_organs[j];
            if (organIndex < 0 || organIndex >= m_organs.m_count || m_organs.m_organs == NULL)
                continue;
            const Organ& organ = m_organs.m_organs[organIndex];
            part.m_period += (kMaxClockRate - organ.m_clockRate) / kClockRateDivisor;
            count++;
            int state = organ.GetState();
            if (state != ORGAN_WORKING)
                part.m_state = state;
        }
        if (count > 0) {
            part.m_period /= count;
            if (part.m_period < kMinPeriod)
                part.m_period = kMinPeriod;
        }
    }
}

// Asks the game for the creature's hotness and coldness and updates the thermometer.
// 0x0040b5c0: 32 + (hotness - coldness) * 5 / 256 degrees; the thermometer image (degrees - 24, 0..15) is drawn and copied
// to the screen when it changed
void CNewFitnessPage::UpdateTemperature()
{
    if (m_sheet == NULL)
        return;
    CString macro;
    macro.Format(kTemperatureMacro, kHotnessChemical, kColdnessChemical);
    LPCSTR reply = m_sheet->m_game.SendMacro(macro);
    if (!IsReplyValid(reply))
        return;
    int hotness = ReadReplyInt(&reply);
    int coldness = ReadReplyInt(&reply);
    m_temperature = hotness * kDegreesPerChemical / kChemicalScale - coldness * kDegreesPerChemical / kChemicalScale +
                    kBodyTemperature;
    int image = m_temperature - kLowestTemperature;
    if (image < 0)
        image = 0;
    else if (image > kThermometerImages - 1)
        image = kThermometerImages - 1;
    if (image != m_thermometerImage && m_picture.IsValid() && image < m_thermometerImages.images.GetSize()) {
        m_thermometerImages.images[image]->DrawOpaque(&m_picture, m_thermometerRect.left, m_thermometerRect.top);
        CDC* pDC = GetDC();
        if (pDC != NULL) {
            m_picture.Paint(pDC, m_offsetX + m_thermometerRect.left, m_offsetY + m_thermometerRect.top,
                            m_thermometerRect.left, m_thermometerRect.top, m_thermometerRect.Width(),
                            m_thermometerRect.Height());
            ReleaseDC(pDC);
        }
        m_thermometerImage = image;
    }
}

// One animation step: the body parts' flashes and the heartbeat trace.
// 0x0040b760: steps every part (a part without organs is off; with organs it is lit, a healthy one flashes in the last 3
// ticks of its period; the brain cycles three images instead), draws the changed ones, then steps and draws the heartbeat
// trace (restarted when the heart starts a flash); everything changed is copied to the screen
void CNewFitnessPage::Animate()
{
    if (!m_picture.IsValid())
        return;
    CDC* pDC = GetDC();
    if (pDC == NULL)
        return;
    int partImageCount = m_partImages.images.GetSize();
    for (int i = 0; i < kParts; i++) {
        BodyPart& part = m_parts[i];
        int image;
        if (part.m_organs.GetSize() > 0) {
            if (++part.m_phase > part.m_period)
                part.m_phase = 0;
            if (i == kBrain) {
                image = m_parts[kBrain].m_firstImage;
                if (m_parts[kBrain].m_phase < kBrainCycleTicks)
                    image += m_parts[kBrain].m_phase + 1;
            } else if (part.m_period - part.m_phase < kFlashTicks && part.m_state == ORGAN_WORKING) {
                image = part.m_firstImage + kFlashImage;
                if (i == kHeart && m_parts[kHeart].m_shownImage != image)
                    m_heart.m_phase = 0;
            } else
                image = part.m_firstImage + kLitImage;
        } else
            image = part.m_firstImage;
        // FIXED (was ORIGINAL BUG): bounds-check image against loaded m_partImages before indexing
        if (image != part.m_shownImage && image >= 0 && image < partImageCount) {
            m_partImages.images[image]->DrawOpaque(&m_picture, part.m_rect.left, part.m_rect.top);
            m_picture.Paint(pDC, m_offsetX + part.m_rect.left, m_offsetY + part.m_rect.top, part.m_rect.left,
                            part.m_rect.top, part.m_rect.Width(), part.m_rect.Height());
            part.m_shownImage = image;
        }
    }
    if (kHeartBackgroundImage < partImageCount)
        m_partImages.images[kHeartBackgroundImage]->DrawOpaque(&m_picture, m_heartRect.left, m_heartRect.top);
    for (int step = 0; step < kTraceStepsPerTick; step++)
        m_heart.Step();
    m_heart.Draw(&m_picture, m_heartRect.left, m_heartRect.top);
    m_picture.Paint(pDC, m_offsetX + m_heartRect.left, m_offsetY + m_heartRect.top, m_heartRect.left, m_heartRect.top,
                    m_heartRect.Width(), m_heartRect.Height());
    ReleaseDC(pDC);
}

// WM_MOUSEMOVE: shows the name of the body part under the mouse in a tooltip.
// 0x0040b960: the tooltip names the lit part under the mouse (the last one when parts overlap); none: it is hidden
void CNewFitnessPage::OnMouseMove(UINT nFlags, CPoint point)
{
    POINT inPicture;
    inPicture.x = point.x - m_offsetX;
    inPicture.y = point.y - m_offsetY;
    int hit = kNoPart;
    for (int i = 0; i < kParts; i++)
        if (m_parts[i].m_rect.PtInRect(inPicture) && m_parts[i].m_organs.GetSize() > 0)
            hit = i;
    if (!::IsWindowVisible(m_tip.m_hWnd))
        m_tipPart = kNoPart;
    if (hit != m_tipPart) {
        if (hit != kNoPart) {
            CString name;
            CPoint at = point;
            ClientToScreen(&at);
            at.x += kTipOffsetX;
            at.y += kTipOffsetY;
            name.LoadString(s_partNames[hit]);
            m_tip.Show(name, at.x, at.y, FALSE);
        } else
            m_tip.Hide();
        m_tipPart = hit;
    }
    CBasePage::OnMouseMove(nFlags, point);
}
