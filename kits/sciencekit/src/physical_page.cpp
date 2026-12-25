// ScienceKit.exe physical page: organs, heartbeat trace and body temperature of the selected creature.
// Class declaration: src/physical_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CPhysicalPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040ca60 the scalar deleting destructor; m_digits is constructed
// inline (SpriteFile's implicit constructor: the CArray vtable 0x00416cd8 and four zeroes).
// Identical-code folding: CPhysicalPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401080),
// CPhysicalPage::_GetBaseMessageMap is CBasePage::GetMessageMap (0x00401170).
#include <windows.h>
#include <stdlib.h>
#include "physical_page.h"
#include "science_sheet.h"
#include "wait_dialog.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CPhysicalPage)
// RE_HOOK(CreateObject, 0x0040c810)
// RE_HOOK(GetRuntimeClass, 0x0040c870)
// RE_HOOK(CPhysicalPage, 0x0040c880)
// RE_HOOK(~CPhysicalPage, 0x0040ca80)
// RE_HOOK(SetSheet, 0x0040cbf0)
// RE_HOOK(DoDataExchange, 0x0040cc10)
// RE_HOOK(GetMessageMap, 0x0040cd00)
// RE_HOOK(OnCreate, 0x0040cd10)
// RE_HOOK(OnSetActive, 0x0040cd20)
// RE_HOOK(OnKillActive, 0x0040cd40)
// RE_HOOK(OnInitDialog, 0x0040cd60)
// RE_HOOK(EnableTimer, 0x0040d090)
// RE_HOOK(OnCreatureChanged, 0x0040d0f0)
// RE_HOOK(OnTimer, 0x0040d2b0)
// RE_HOOK(OnOrganSelected, 0x0040d3e0)
// RE_HOOK(OnHeartbeat, 0x0040d3f0)
// RE_HOOK(ShowOrganDetails, 0x0040d400)
// RE_HOOK(UpdateTemperature, 0x0040d510)
// RE_HOOK(ShowTemperature, 0x0040d610)

// ---- resources -------------------------------------------------------------------------------------------------
static const UINT IDD_PHYSICAL = 0x83;
static const UINT IDD_READING_ORGANS = 0x92;      // CWaitDialog "Reading organ data - please wait..."
static const UINT IDC_ORGAN_FRAME = 0x40a;        // hidden: marks where the organ list goes
static const UINT IDC_HEART_MONITOR = 0x413;
static const UINT IDC_REACTION_COUNT = 0x414;
static const UINT IDC_RECEPTOR_COUNT = 0x415;
static const UINT IDC_EMITTER_COUNT = 0x416;
static const UINT IDC_EMITTERS_LABEL = 0x417;
static const UINT IDC_REACTIONS_LABEL = 0x418;
static const UINT IDC_RECEPTORS_LABEL = 0x419;
static const UINT IDC_TEMPERATURE = 0x42d;
static const UINT IDC_ORGAN_HEADER = 0x433;
static const UINT IDC_COST_HEADER = 0x434;
static const UINT IDC_VALUES_HEADER = 0x435;
static const UINT IDC_LIFE_FORCE_HEADER = 0x436;
static const UINT IDI_EMITTERS = 0x8e;
static const UINT IDI_REACTIONS = 0x8f;
static const UINT IDI_RECEPTORS = 0x90;
static const int kIconAtLeft = 1;                 // CIconLabel::SetIcon
static const int kAppletDataDirectory = 3;        // CBaseSheet::GetDirectory
static const char kDigitsFile[] = "led.s16";

static const UINT kPageTimer = 0x38;
static const UINT kTimerPeriod = 100;             // ms
static const int kTicksPerReading = 20;           // the organs and the temperature are read every 2 seconds
static const int kTraceStepsPerTick = 3;
static const int kDib24Bit = 6;                   // Dib::Create format
static const UINT kRedraw = RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE;

// The temperature display: three digits and a degree sign, images of led.s16
static const int kTemperatureWidth = 60;
static const int kTemperatureHeight = 32;
static const int kDigits = 3;
static const int kDigitWidth = 16;
static const int kBlankDigit = 10;
static const int kCelsiusSign = 12;
static const int kFahrenheitSign = 13;
static const int kMaxTemperature = 999;

// The body temperature: 32 degrees, raised by the hot chemical and lowered by the cold one (both 0..255 for 0..5 degrees)
static const int kHotChemical = 5;
static const int kColdChemical = 4;
static const int kBaseTemperature = 32;
static const int kDegreesPerLevel = 5;            // per 256 levels
static const int kLevels = 256;

// ---- class records ---------------------------------------------------------------------------------------------
static CRuntimeClass* __stdcall CPhysicalPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CPhysicalPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CPhysicalPage::classCPhysicalPage = {
    "CPhysicalPage", sizeof(CPhysicalPage), 0xFFFF, &CPhysicalPage::CreateObject, &CPhysicalPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CPhysicalPage::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPhysicalPage::OnCreate},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPhysicalPage::OnTimer},
    {WM_ORGAN_SELECTED, 0, 0, 0, 10 /* AfxSig_lwl */,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CPhysicalPage::OnOrganSelected},
    {WM_HEARTBEAT, 0, 0, 0, 10 /* AfxSig_lwl */,
     (AFX_PMSG)(LRESULT (CCmdTarget::*)(WPARAM, LPARAM))&CPhysicalPage::OnHeartbeat},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CPhysicalPage::messageMap = {&CPhysicalPage_GetBaseMessageMap, &CPhysicalPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x0040c810
CObject* __stdcall CPhysicalPage::CreateObject()
{
    return new CPhysicalPage;
}

// MFC runtime-class plumbing.
// 0x0040c870
CRuntimeClass* CPhysicalPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CPhysicalPage);
}

// A page on dialog template 0x83, not yet attached to a sheet.
// 0x0040c880
CPhysicalPage::CPhysicalPage() : CBasePage(IDD_PHYSICAL, 0)
{
    // FIXED (was ORIGINAL QUIRK): initialise m_tick and m_fahrenheit in the constructor
    m_game = NULL;
    m_sheet = NULL;
    m_timerId = 0;
    m_tick = 0;
    m_fahrenheit = FALSE;
}

// Nothing to do: the members clean themselves up.
// 0x0040ca80
CPhysicalPage::~CPhysicalPage()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (the organ list, the organs,
    // the digits, the two Dibs and the trace, the twelve controls) and then the CBasePage base.
}

// Attaches the page to the sheet and its game connection.
// 0x0040cbf0
void CPhysicalPage::SetSheet(CScienceSheet* sheet)
{
    m_sheet = sheet;
    m_game = &sheet->m_game;
}

// Binds the dialog's controls to the members.
// 0x0040cc10
void CPhysicalPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIFE_FORCE_HEADER, m_lifeForceHeader);
    DDX_Control(pDX, IDC_VALUES_HEADER, m_valuesHeader);
    DDX_Control(pDX, IDC_COST_HEADER, m_costHeader);
    DDX_Control(pDX, IDC_ORGAN_HEADER, m_organHeader);
    DDX_Control(pDX, IDC_TEMPERATURE, m_temperature);
    DDX_Control(pDX, IDC_RECEPTORS_LABEL, m_receptorsLabel);
    DDX_Control(pDX, IDC_REACTIONS_LABEL, m_reactionsLabel);
    DDX_Control(pDX, IDC_EMITTERS_LABEL, m_emittersLabel);
    DDX_Control(pDX, IDC_REACTION_COUNT, m_reactionCount);
    DDX_Control(pDX, IDC_RECEPTOR_COUNT, m_receptorCount);
    DDX_Control(pDX, IDC_EMITTER_COUNT, m_emitterCount);
    DDX_Control(pDX, IDC_HEART_MONITOR, m_heartMonitor);
}

// MFC message-map plumbing.
// 0x0040cd00
const AFX_MSGMAP* CPhysicalPage::GetMessageMap() const
{
    return &CPhysicalPage::messageMap;
}

// WM_CREATE: the base page's handling only.
// 0x0040cd10
int CPhysicalPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CBasePage::OnCreate(lpCreateStruct) == -1)
        return -1;
    return 0;
}

// Page shown: starts the timer and puts the focus in the organ list.
// 0x0040cd20
BOOL CPhysicalPage::OnSetActive()
{
    EnableTimer(TRUE);
    m_organList.SetFocus();
    return CBasePage::OnSetActive();
}

// Page hidden: stops the timer.
// 0x0040cd40
BOOL CPhysicalPage::OnKillActive()
{
    EnableTimer(FALSE);
    return CBasePage::OnKillActive();
}

// Sets the page up the first time it is shown.
// 0x0040cd60: the organ list over the hidden frame with the column headers' widths, the label icons, the trace and
// temperature images, the degree sign of the user's measurement system, then the creature's data
BOOL CPhysicalPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    try
    {
        CWnd* frame = GetDlgItem(IDC_ORGAN_FRAME);
        if (frame == NULL)
            return TRUE;
        SetBackground(m_sheet->m_background.hBitmap);

        CRect listRect;
        frame->GetWindowRect(&listRect);
        ScreenToClient(&listRect);
        CRect organ;
        CRect cost;
        CRect values;
        CRect lifeForce;
        m_organHeader.GetWindowRect(&organ);
        m_costHeader.GetWindowRect(&cost);
        m_valuesHeader.GetWindowRect(&values);
        m_lifeForceHeader.GetWindowRect(&lifeForce);
        if (!m_organList.Create(listRect, this, organ.Width(), cost.Width(), values.Width(), lifeForce.Width()))
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatString(buffer, "Internal error: couldn't open organ window"));
        }
        m_reactionsLabel.SetIcon(IDI_REACTIONS, kIconAtLeft);
        m_emittersLabel.SetIcon(IDI_EMITTERS, kIconAtLeft);
        m_receptorsLabel.SetIcon(IDI_RECEPTORS, kIconAtLeft);

        CRect monitor;
        m_heartMonitor.GetClientRect(&monitor);
        m_heartDib.Create(monitor.Width(), monitor.Height(), kDib24Bit);
        m_heart.SetSize(monitor.Width(), monitor.Height());
        m_heartMonitor.ModifyStyle(0, SS_BITMAP);
        m_heartMonitor.SetBitmap(m_heartDib.hBitmap);

        m_temperatureDib.Create(kTemperatureWidth, kTemperatureHeight, kDib24Bit);
        m_digits.Load(m_sheet->GetDirectory(kAppletDataDirectory) + kDigitsFile);
        char measure[2];
        if (GetLocaleInfo(LOCALE_USER_DEFAULT, LOCALE_IMEASURE, measure, sizeof(measure)))
            m_fahrenheit = measure[0] != '0';  // "0" metric, "1" U.S.
        else
            m_fahrenheit = FALSE;
        int signIndex = m_fahrenheit ? kFahrenheitSign : kCelsiusSign;
        if (signIndex < m_digits.images.GetSize() && m_digits.images[signIndex] != NULL)
            m_digits.images[signIndex]->DrawOpaque(&m_temperatureDib, kDigits * kDigitWidth, 0);
        m_temperature.SetBitmap(m_temperatureDib.hBitmap);
        OnCreatureChanged();
        m_organList.SetFocus();
    }
    catch (CKitException e)
    {
        e.Show();
    }
    catch (CException* e)
    {
        e->ReportError();
        e->Delete();
    }
    return FALSE;
}

// Starts or stops the page's 100 ms timer.
// 0x0040d090: a new timer starts counting the ticks from 0 (an organ reading at the first tick)
void CPhysicalPage::EnableTimer(BOOL enable)
{
    if (enable)
    {
        if (m_timerId == 0)
        {
            m_tick = 0;
            m_timerId = SetTimer(kPageTimer, kTimerPeriod, NULL);
        }
    }
    else
    {
        if (m_timerId != 0)
            KillTimer(m_timerId);
        m_timerId = 0;
    }
}

// Another creature was selected (or the page was first shown).
// 0x0040d0f0: reads the organs of a living creature (with the "please wait" box up), or blanks the page
void CPhysicalPage::OnCreatureChanged()
{
    CWaitDialog wait;
    if (m_hWnd == NULL || m_sheet == NULL)  // the page's window is created the first time the page is shown
        return;

    try
    {
        EnableTimer(FALSE);
        BOOL alive = FALSE;
        if (m_sheet->m_hasOwner)
        {
            LPCSTR reply = m_sheet->m_game.SendMacro("dde: putv dead");
            alive = ReadReplyInt(&reply) == 0;
        }
        if (alive)
        {
            wait.Create(IDD_READING_ORGANS, this);
            m_organList.SetOrgans(NULL);
            m_organs.Load(m_game);
            m_organList.SetOrgans(&m_organs);
            EnableTimer(TRUE);
            wait.DestroyWindow();
        }
        else
        {
            if (m_heartDib.IsValid())
            {
                const BITMAPINFOHEADER& header = m_heartDib.info->bmiHeader;
                m_heartDib.FillRect(0, 0, header.biWidth, abs(header.biHeight), RGB(0, 0, 0));
                m_heartMonitor.RedrawWindow(NULL, NULL, kRedraw);
            }
            if (m_temperatureDib.IsValid() && kBlankDigit < m_digits.images.GetSize() && m_digits.images[kBlankDigit] != NULL)
            {
                for (int digit = 0; digit < kDigits; digit++)
                    m_digits.images[kBlankDigit]->DrawOpaque(&m_temperatureDib, digit * kDigitWidth, 0);
                m_temperature.RedrawWindow(NULL, NULL, kRedraw);
            }
            m_organList.SetOrgans(NULL);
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

// WM_TIMER: animates the page.
// 0x0040d2b0: while the game runs and has a creature: every 20th tick the organs and the temperature are reread; every
// tick moves the trace three steps
void CPhysicalPage::OnTimer(UINT nIDEvent)
{
    if (m_timerId != 0 && nIDEvent == m_timerId && m_sheet != NULL)
    {
        try
        {
            BOOL paused = m_sheet->m_paused;
            m_organList.m_paused = paused;
            if (!paused && m_sheet->m_hasOwner)
            {
                if (m_tick == 0)
                {
                    m_organs.Update(m_game);
                    UpdateTemperature();
                }
                if (++m_tick >= kTicksPerReading)
                    m_tick = 0;
                for (int step = 0; step < kTraceStepsPerTick; step++)
                    m_heart.Step();
                m_heart.Draw(&m_heartDib, 0, 0);
                m_heartMonitor.RedrawWindow(NULL, NULL, kRedraw);
            }
        }
        catch (CKitException e)
        {
            EnableTimer(FALSE);
            e.Show();
        }
    }
    CBasePage::OnTimer(nIDEvent);
}

// WM_ORGAN_SELECTED: the list's selection changed.
// 0x0040d3e0
LRESULT CPhysicalPage::OnOrganSelected(WPARAM wParam, LPARAM lParam)
{
    ShowOrganDetails();
    return 0;
}

// WM_HEARTBEAT: the heart organ's LED flashed.
// 0x0040d3f0: the trace starts a beat
LRESULT CPhysicalPage::OnHeartbeat(WPARAM wParam, LPARAM lParam)
{
    m_heart.m_phase = 0;
    return 0;
}

// Shows the selected organ's reaction, emitter and receptor counts, or blanks them when none is selected.
// 0x0040d400
void CPhysicalPage::ShowOrganDetails()
{
    CString text;
    int row = m_organList.m_selected;
    if (row >= 0 && row < m_organs.m_count && m_organs.m_organs != NULL)
    {
        const Organ& organ = m_organs.m_organs[row];
        text.Format("%d", organ.m_reactionCount);
        m_reactionCount.SetWindowText(text);
        text.Format("%d", organ.m_emitterCount);
        m_emitterCount.SetWindowText(text);
        text.Format("%d", organ.m_receptorCount);
        m_receptorCount.SetWindowText(text);
    }
    else
    {
        m_reactionCount.SetWindowText("");
        m_emitterCount.SetWindowText("");
        m_receptorCount.SetWindowText("");
    }
}

// Asks the game for the two temperature chemicals and shows the resulting body temperature.
// 0x0040d510
void CPhysicalPage::UpdateTemperature()
{
    if (m_sheet == NULL)
        return;
    CString macro;
    macro.Format("inst,dde: putv chem %d,dde: putv chem %d,endm", kHotChemical, kColdChemical);
    LPCSTR reply = m_sheet->m_game.SendMacro(macro);
    if (!IsReplyValid(reply))
        return;
    int hot = ReadReplyInt(&reply);
    int cold = ReadReplyInt(&reply);
    ShowTemperature(kBaseTemperature + hot * kDegreesPerLevel / kLevels - cold * kDegreesPerLevel / kLevels);
}

// Draws a temperature into the LED display.
// 0x0040d610: up to three digits, without leading zeros (but at least the units)
void CPhysicalPage::ShowTemperature(int celsius)
{
    int value = celsius;
    if (m_fahrenheit)
        value = celsius * 9 / 5 + 32;
    if (value < 0)
        value = 0;
    else if (value > kMaxTemperature)
        value = kMaxTemperature;
    int hundreds = value / 100;
    int tens = value / 10 % 10;
    int units = value % 10;
    if (hundreds == 0)
    {
        hundreds = kBlankDigit;
        if (tens == 0)
            tens = kBlankDigit;
    }
    // FIXED (was ORIGINAL BUG): check m_digits.images bounds and non-NULL pointers before drawing digits
    if (m_temperatureDib.IsValid() && m_digits.images.GetSize() > kBlankDigit &&
        m_digits.images[hundreds] != NULL && m_digits.images[tens] != NULL && m_digits.images[units] != NULL)
    {
        m_digits.images[hundreds]->DrawOpaque(&m_temperatureDib, 0, 0);
        m_digits.images[tens]->DrawOpaque(&m_temperatureDib, kDigitWidth, 0);
        m_digits.images[units]->DrawOpaque(&m_temperatureDib, 2 * kDigitWidth, 0);
        m_temperature.RedrawWindow(NULL, NULL, kRedraw);
    }
}
