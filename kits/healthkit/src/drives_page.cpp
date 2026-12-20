// HealthKit.exe drives page: five bars showing the selected creature's pain, hunger, exhaustion, sleepiness and
// boredom, refreshed twice a second. Class declaration: src/drives_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CDrivesPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00408290 the scalar deleting destructor, the catch funclets
// 0x004085eb / 0x0040872f / 0x004088ca.
// Identical-code folding: CDrivesPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401070),
// CDrivesPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401140).
#include <windows.h>
#include "drives_page.h"
#include "health_sheet.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CDrivesPage)
// RE_HOOK(CreateObject, 0x004080f0)
// RE_HOOK(GetRuntimeClass, 0x00408150)
// RE_HOOK(CDrivesPage, 0x00408160)
// RE_HOOK(~CDrivesPage, 0x004082b0)
// RE_HOOK(SetSheet, 0x004083d0)
// RE_HOOK(DoDataExchange, 0x004083e0)
// RE_HOOK(GetMessageMap, 0x004084b0)
// RE_HOOK(OnInitDialog, 0x004084c0)
// RE_HOOK(OnTimer, 0x00408600)
// RE_HOOK(Update, 0x00408630)
// RE_HOOK(EnableTimer, 0x00408750)
// RE_HOOK(OnSetActive, 0x004087a0)
// RE_HOOK(OnKillActive, 0x004087c0)
// RE_HOOK(OnCreatureChanged, 0x004087e0)

static const UINT IDD_DRIVES = 0x82;
static const UINT IDC_BOREDOM_LABEL = 0x3ff;
static const UINT IDC_SLEEPINESS_LABEL = 0x3fe;
static const UINT IDC_EXHAUSTION_LABEL = 0x3fd;
static const UINT IDC_HUNGER_LABEL = 0x3fc;
static const UINT IDC_PAIN_LABEL = 0x3fb;
static const UINT IDC_BOREDOM_BAR = 0x3f0;
static const UINT IDC_SLEEPINESS_BAR = 0x3ef;
static const UINT IDC_EXHAUSTION_BAR = 0x3ee;
static const UINT IDC_HUNGER_BAR = 0x3ed;
static const UINT IDC_PAIN_BAR = 0x3ec;
static const UINT IDB_BAR_FULL = 0x8a;
static const UINT IDB_BAR_EMPTY = 0x89;

static const UINT kDrivesTimer = 0x3f;
static const UINT kTimerPeriod = 500;               // ms
static const int kMinLevel = 0;
static const int kMaxLevel = 255;

// The game's numbers of the five drives the macro asks for; the reply lists their levels in this order
static const int kPainDrive = 1;
static const int kHungerDrive = 3;
static const int kExhaustionDrive = 6;
static const int kSleepinessDrive = 7;
static const int kBoredomDrive = 11;
static const char kDriveLevelsMacro[] =
    "inst,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,endm";
static const char kIsDeadMacro[] = "inst,dde: putv dead,endm";

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CDrivesPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CDrivesPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CDrivesPage::classCDrivesPage = {
    "CDrivesPage", sizeof(CDrivesPage), 0xFFFF, &CDrivesPage::CreateObject, &CDrivesPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CDrivesPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CDrivesPage::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CDrivesPage::messageMap = {&CDrivesPage_GetBaseMessageMap, &CDrivesPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x004080f0
CObject* __stdcall CDrivesPage::CreateObject()
{
    return new CDrivesPage;
}

// MFC runtime-class plumbing.
// 0x00408150
CRuntimeClass* CDrivesPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CDrivesPage);
}

// Page for dialog template 0x82, no sheet, timer stopped.
// 0x00408160
CDrivesPage::CDrivesPage() : CBasePage(IDD_DRIVES, 0)
{
    m_sheet = NULL;
    m_timerId = 0;
}

// Nothing to do here.
// 0x004082b0
CDrivesPage::~CDrivesPage()
{
    // Intentionally empty: the compiler destroys the members, then the CBasePage base. The timer is not killed here
    // (the window is gone by now).
}

// Remembers the owning sheet.
// 0x004083d0
void CDrivesPage::SetSheet(CHealthSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the five labels and the five bars.
// 0x004083e0
void CDrivesPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_BOREDOM_LABEL, m_boredomLabel);
    DDX_Control(pDX, IDC_SLEEPINESS_LABEL, m_sleepinessLabel);
    DDX_Control(pDX, IDC_EXHAUSTION_LABEL, m_exhaustionLabel);
    DDX_Control(pDX, IDC_HUNGER_LABEL, m_hungerLabel);
    DDX_Control(pDX, IDC_PAIN_LABEL, m_painLabel);
    DDX_Control(pDX, IDC_BOREDOM_BAR, m_boredomBar);
    DDX_Control(pDX, IDC_SLEEPINESS_BAR, m_sleepinessBar);
    DDX_Control(pDX, IDC_EXHAUSTION_BAR, m_exhaustionBar);
    DDX_Control(pDX, IDC_HUNGER_BAR, m_hungerBar);
    DDX_Control(pDX, IDC_PAIN_BAR, m_painBar);
}

// MFC message-map plumbing.
// 0x004084b0
const AFX_MSGMAP* CDrivesPage::GetMessageMap() const
{
    return &CDrivesPage::messageMap;
}

// Sets up the bars and shows the current creature's drives.
// 0x004084c0: formats the macro, loads the bar pictures, sets every bar to 0..255 and shows the creature's drives.
// Always TRUE.
BOOL CDrivesPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        m_macro.Format(kDriveLevelsMacro, kPainDrive, kHungerDrive, kExhaustionDrive, kSleepinessDrive, kBoredomDrive);
        m_fullPicture.LoadBmp(IDB_BAR_FULL);
        m_emptyPicture.LoadBmp(IDB_BAR_EMPTY);
        m_painBar.SetImages(&m_fullPicture, &m_emptyPicture);
        m_hungerBar.SetImages(&m_fullPicture, &m_emptyPicture);
        m_exhaustionBar.SetImages(&m_fullPicture, &m_emptyPicture);
        m_sleepinessBar.SetImages(&m_fullPicture, &m_emptyPicture);
        m_boredomBar.SetImages(&m_fullPicture, &m_emptyPicture);
        m_painBar.SetRange(kMinLevel, kMaxLevel);
        m_hungerBar.SetRange(kMinLevel, kMaxLevel);
        m_exhaustionBar.SetRange(kMinLevel, kMaxLevel);
        m_sleepinessBar.SetRange(kMinLevel, kMaxLevel);
        m_boredomBar.SetRange(kMinLevel, kMaxLevel);
        OnCreatureChanged();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// WM_TIMER: refreshes the bars.
// 0x00408600
void CDrivesPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId)
        Update();
    CBasePage::OnTimer(nIDEvent);
}

// Reads the five drive levels from the game into the bars.
// 0x00408630: with an owner and the game running, sends the macro and shows the five levels of the reply. A
// CKitException stops the updates.
void CDrivesPage::Update()
{
    try
    {
        if (!m_sheet->m_hasOwner || m_sheet->m_paused)
            return;
        LPCSTR reply = m_sheet->m_game.SendMacro(m_macro);
        if (!IsReplyValid(reply))
            return;
        m_painBar.SetValue(ReadReplyInt(&reply));
        m_hungerBar.SetValue(ReadReplyInt(&reply));
        m_exhaustionBar.SetValue(ReadReplyInt(&reply));
        m_sleepinessBar.SetValue(ReadReplyInt(&reply));
        m_boredomBar.SetValue(ReadReplyInt(&reply));
    }
    catch (CKitException e)
    {
        EnableTimer(FALSE);
        e.Show();
    }
}

// Starts or stops the half-second refresh timer.
// 0x00408750
void CDrivesPage::EnableTimer(BOOL enable)
{
    if (enable) {
        if (m_timerId == 0)
            m_timerId = SetTimer(kDrivesTimer, kTimerPeriod, NULL);
    } else if (m_timerId != 0) {
        KillTimer(m_timerId);
        m_timerId = 0;
    }
}

// The page was brought to the front: re-reads the creature.
// 0x004087a0
BOOL CDrivesPage::OnSetActive()
{
    BOOL active = CBasePage::OnSetActive();
    if (active)
        OnCreatureChanged();
    return active;
}

// The page is being left: stops the refresh timer.
// 0x004087c0
BOOL CDrivesPage::OnKillActive()
{
    BOOL canLeave = CBasePage::OnKillActive();
    if (canLeave)
        EnableTimer(FALSE);
    return canLeave;
}

// Re-reads the selected creature: refreshes a live one, empties the bars otherwise.
// 0x004087e0: once the page has a window: a live creature restarts the updates and shows its drives at once; no
// creature or a dead one stops them and empties the bars.
void CDrivesPage::OnCreatureChanged()
{
    if (m_hWnd == NULL)
        return;
    try
    {
        EnableTimer(FALSE);
        BOOL alive = FALSE;
        if (m_sheet->m_hasOwner) {
            LPCSTR reply = m_sheet->m_game.SendMacro(kIsDeadMacro);
            // LOGIC NOTE: the reply is not checked with IsReplyValid: the error reply "0000" reads as 0, i.e. alive
            // (Update then ignores the error replies).
            alive = ReadReplyInt(&reply) == 0;
        }
        if (alive) {
            EnableTimer(TRUE);
            Update();
        } else {
            // ORIGINAL QUIRK: the timer is stopped a second time (it was stopped above)
            EnableTimer(FALSE);
            m_painBar.SetValue(kMinLevel);
            m_hungerBar.SetValue(kMinLevel);
            m_exhaustionBar.SetValue(kMinLevel);
            m_sleepinessBar.SetValue(kMinLevel);
            m_boredomBar.SetValue(kMinLevel);
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
}
