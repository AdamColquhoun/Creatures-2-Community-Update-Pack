// HealthKit.exe old fitness page (unused: CNewFitnessPage replaced it, see src/fitness_page.h). Class declaration:
// src/fitness_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CFitnessPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00408c50 the scalar deleting destructor, the catch funclets
// 0x00408e91 / 0x0040923d / 0x004092f0, and CWaitDialog's implicit destructor 0x00409260 (a jump to CDialog::~CDialog) /
// scalar deleting destructor 0x00409270, emitted here for OnCreatureChanged's stack CWaitDialog.
// Identical-code folding: CFitnessPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070),
// CFitnessPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140).
#include <windows.h>
#include "fitness_page.h"
#include "health_sheet.h"
#include "kit.h"
#include "wait_dialog.h"

// RE_CLASS(CFitnessPage)
// RE_HOOK(CreateObject, 0x00408a90)
// RE_HOOK(GetRuntimeClass, 0x00408af0)
// RE_HOOK(CFitnessPage, 0x00408b00)
// RE_HOOK(~CFitnessPage, 0x00408c70)
// RE_HOOK(DoDataExchange, 0x00408d20)
// RE_HOOK(GetMessageMap, 0x00408d50)
// RE_HOOK(OnInitDialog, 0x00408d60)
// RE_HOOK(EnableTimer, 0x00408ed0)
// RE_HOOK(OnTimer, 0x00408f30)
// RE_HOOK(OnSetActive, 0x00408f80)
// RE_HOOK(OnKillActive, 0x00408fa0)
// RE_HOOK(Animate, 0x00408fc0)
// RE_HOOK(OnCreatureChanged, 0x00409130)
// RE_HOOK(UpdateOrgans, 0x00409290)

static const UINT IDD_FITNESS = 0x81;
static const UINT IDC_PICTURE = 0x3fa;
static const UINT IDD_WAIT = 0x8c;                  // CWaitDialog's template
static const int kAppletDataDirectory = 3;          // CBaseSheet::GetDirectory
static const char kOrganImagesFile[] = "testorgan.s16";
static const char kBackgroundFile[] = "fitness.bmp";

static const UINT kFitnessTimer = 0x1a7;
static const UINT kTimerPeriod = 100;               // ms
static const int kTicksPerUpdate = 10;              // the organs are reread every tenth tick

// The body: the part of the picture redrawn every tick, under the lights and the overlay
static const int kBodyX = 0xa2;
static const int kBodyY = 0x7f;
static const int kBodyWidth = 0x42;
static const int kBodyHeight = 0x36;
// testorgan.s16: images 0..3 a light's flash, image 4 the overlay (drawn half-transparent over the lights)
static const int kOverlayImage = 4;
static const WORD kTransparent = 0;                 // the overlay's transparent colour
static const BYTE kOverlayAlpha = 0x80;
// The heartbeat trace
static const int kTraceX = 0x17;
static const int kTraceY = 0x7f;
static const int kTraceWidth = 0x68;
static const int kTraceHeight = 0x4c;
static const int kTraceStepsPerTick = 4;
// The lights: light i shows organ kFirstLightOrgan + i; the first one's flash restarts the heartbeat trace
static const int kFirstLightOrgan = 7;
static const int kHeartLight = 0;
static const int kNoOrgan = -1;
static const int kMaxClockRate = 255;
static const int kClockRateDivisor = 8;
static const int kMinFlashInterval = 4;             // ticks
static const POINT kLightPositions[CFitnessPage::kLights] = {
    {0xaf, 0x82}, {0xc4, 0x81}, {0xd0, 0x92}, {0xc5, 0x9f}, {0xae, 0xa1}, {0xa2, 0x92}};

// The flash animation sequence.
// 0x004154b0 (.data): the image of each step of a light's flash; a light whose phase is past the flash shows the first
static int s_flashImages[4] = {0, 1, 2, 3};
static const int kFlashSteps = sizeof(s_flashImages) / sizeof(s_flashImages[0]);

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CFitnessPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CFitnessPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CFitnessPage::classCFitnessPage = {
    "CFitnessPage", sizeof(CFitnessPage), 0xFFFF, &CFitnessPage::CreateObject, &CFitnessPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CFitnessPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CFitnessPage::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CFitnessPage::messageMap = {&CFitnessPage_GetBaseMessageMap, &CFitnessPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00408a90
CObject* __stdcall CFitnessPage::CreateObject()
{
    return new CFitnessPage;
}

// MFC runtime-class plumbing.
// 0x00408af0
CRuntimeClass* CFitnessPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CFitnessPage);
}

// Page for dialog template 0x81; places the six organ lights.
// 0x00408b00
CFitnessPage::CFitnessPage() : CBasePage(IDD_FITNESS, 0)
{
    for (int i = 0; i < kLights; i++) {
        m_lights[i].x = kLightPositions[i].x;
        m_lights[i].y = kLightPositions[i].y;
        m_lights[i].organ = kNoOrgan;
        m_lights[i].phase = 0;
    }
    // ORIGINAL QUIRK: m_sheet is never set afterwards (the class has no SetSheet; the sheet does not use this page)
    m_sheet = NULL;
    m_timerId = 0;
    m_ticks = 0;
}

// Nothing to do here.
// 0x00408c70
CFitnessPage::~CFitnessPage()
{
    // Intentionally empty: the compiler destroys the members, then the CBasePage base. The timer is not killed here
    // (the window is gone by now).
}

// Binds the picture control.
// 0x00408d20
void CFitnessPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_PICTURE, m_picture);
}

// MFC message-map plumbing.
// 0x00408d50
const AFX_MSGMAP* CFitnessPage::GetMessageMap() const
{
    return &CFitnessPage::messageMap;
}

// Loads the body picture and organ lights and shows the current creature.
// 0x00408d60: loads the pictures, shows the body in the picture control, sizes the trace and loads the organs.
// Always TRUE.
BOOL CFitnessPage::OnInitDialog()
{
    CString directory;
    CBasePage::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        directory = m_sheet->GetDirectory(kAppletDataDirectory);
        m_organImages.Load(directory + kOrganImagesFile);
        if (kOverlayImage < m_organImages.images.GetSize())
            m_organImages.images[kOverlayImage]->BuildMask(kTransparent);
        m_background.LoadBmp(directory + kBackgroundFile);
        m_buffer.CopyFrom(&m_background, TRUE);
        m_picture.SetBitmap(m_buffer.hBitmap);
        m_heart.SetSize(kTraceWidth, kTraceHeight);
        OnCreatureChanged();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Starts (from tick 0) or stops the 100 ms animation timer.
// 0x00408ed0
void CFitnessPage::EnableTimer(BOOL enable)
{
    if (enable) {
        if (m_timerId == 0) {
            m_timerId = SetTimer(kFitnessTimer, kTimerPeriod, NULL);
            m_ticks = 0;
        }
    } else if (m_timerId != 0) {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
}

// WM_TIMER: animates, and rereads the organs every tenth tick.
// 0x00408f30
void CFitnessPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId) {
        Animate();
        if (++m_ticks >= kTicksPerUpdate) {
            m_ticks = 0;
            UpdateOrgans();
        }
    }
    CBasePage::OnTimer(nIDEvent);
}

// The page was brought to the front: starts the animation.
// 0x00408f80
BOOL CFitnessPage::OnSetActive()
{
    EnableTimer(TRUE);
    return CBasePage::OnSetActive();
}

// The page is being left: stops the animation.
// 0x00408fa0
BOOL CFitnessPage::OnKillActive()
{
    EnableTimer(FALSE);
    return CBasePage::OnKillActive();
}

// One animation step: the flashing organ lights and the heartbeat trace.
// 0x00408fc0: redraws the body, steps each light (a light flashes again (255 - its organ's clock rate) / 8 + 4 ticks after
// its last flash), steps and draws the heartbeat trace, draws the overlay and copies the whole buffer to the picture control
void CFitnessPage::Animate()
{
    if (!m_background.IsValid() || !m_buffer.IsValid())
        return;
    int imageCount = m_organImages.images.GetSize();
    m_background.BlitTo(&m_buffer, kBodyX, kBodyY, kBodyX, kBodyY, kBodyWidth, kBodyHeight);
    for (int i = 0; i < kLights; i++) {
        OrganLight& light = m_lights[i];
        if (light.organ < 0 || light.organ >= m_organs.m_count)
            continue;
        light.phase++;
        const Organ& organ = m_organs.m_organs[light.organ];
        if (light.phase >= (kMaxClockRate - organ.m_clockRate) / kClockRateDivisor + kMinFlashInterval) {
            light.phase = 0;
            if (i == kHeartLight)
                m_heart.m_phase = 0;
        }
        int image = light.phase < kFlashSteps ? s_flashImages[light.phase] : s_flashImages[0];
        if (image >= 0 && image < imageCount)
            m_organImages.images[image]->Draw(&m_buffer, light.x, light.y);
    }
    // FIXED (was ORIGINAL BUG): check that GetDC succeeded before using or releasing pDC
    CDC* pDC = m_picture.GetDC();
    if (pDC == NULL)
        return;
    for (int step = 0; step < kTraceStepsPerTick; step++)
        m_heart.Step();
    m_heart.Draw(&m_buffer, kTraceX, kTraceY);
    if (kOverlayImage < imageCount)
        m_organImages.images[kOverlayImage]->DrawBlended(&m_buffer, kBodyX, kBodyY, kOverlayAlpha);
    m_buffer.Paint(pDC, 0, 0, 0, 0, -1, -1);
    m_picture.ReleaseDC(pDC);
}

// Loads the selected creature's organs and links them to the lights.
// 0x00409130: once the page has a window: with a creature, loads its organs (a "please wait" box shows meanwhile), starts
// the animation and gives the lights their organs; without one, forgets the organs and stops the animation.
void CFitnessPage::OnCreatureChanged()
{
    CWaitDialog wait;
    if (m_hWnd == NULL || m_sheet == NULL)
        return;
    try
    {
        if (m_sheet->m_hasOwner) {
            wait.Create(IDD_WAIT, this);
            m_organs.Load(&m_sheet->m_game);
            EnableTimer(TRUE);
            for (int i = 0; i < kLights; i++) {
                // FIXED (was ORIGINAL BUG): check the actual organ index kFirstLightOrgan + i against m_organs.m_count
                m_lights[i].organ = (kFirstLightOrgan + i < m_organs.m_count) ? kFirstLightOrgan + i : kNoOrgan;
                m_lights[i].phase = 0;
            }
            wait.DestroyWindow();
        } else {
            m_organs.Clear();
            EnableTimer(FALSE);
        }
    }
    catch (CKitException e)
    {
        if (wait.m_hWnd != NULL)
            wait.DestroyWindow();
        EnableTimer(FALSE);
        e.Show();
    }
}

// Rereads the organs' current values from the game; an error stops the animation.
// 0x00409290
void CFitnessPage::UpdateOrgans()
{
    if (m_sheet == NULL)
        return;
    try
    {
        if (m_sheet->m_hasOwner)
            m_organs.Update(&m_sheet->m_game);
    }
    catch (CKitException e)
    {
        EnableTimer(FALSE);
        e.Show();
    }
}
