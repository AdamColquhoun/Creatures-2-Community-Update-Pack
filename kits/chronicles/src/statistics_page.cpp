// ChroniclesKit.exe statistics page: loads its artwork, builds the score bars and polls the game for the
// time and scores. Class declaration: src/statistics_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CStatisticsPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004080b0 scalar deleting destructor; library code:
// 0x00407c70 the SpriteFile image CArray destructor and 0x00407cd0 its scalar deleting destructor.
// Identical-code folding: _GetBaseClass is CBasePage::GetRuntimeClass (0x00405d10) and _GetBaseMessageMap is
// CBasePage::GetMessageMap (0x004013a0).
#include <windows.h>
#include "statistics_page.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CStatisticsPage)
// RE_HOOK(CreateObject, 0x00407ed0)
// RE_HOOK(GetRuntimeClass, 0x00407f30)
// RE_HOOK(CStatisticsPage, 0x00407f40)
// RE_HOOK(~CStatisticsPage, 0x004080d0)
// RE_HOOK(SetSheet, 0x00408220)
// RE_HOOK(DoDataExchange, 0x00408230)
// RE_HOOK(GetMessageMap, 0x004082e0)
// RE_HOOK(OnInitDialog, 0x004082f0)
// RE_HOOK(OnTimer, 0x00408630)
// RE_HOOK(OnSetActive, 0x00408670)
// RE_HOOK(OnKillActive, 0x004086a0)
// RE_HOOK(EnableTimer, 0x004086c0)
// RE_HOOK(UpdateTime, 0x00408710)
// RE_HOOK(UpdateScores, 0x00408910)

// Dialog template, control, timer and string resource IDs (the binary has no resource header; named after their use).
enum {
    IDD_STATISTICS_PAGE = 0x82,
    IDC_TIME_TEXT = 0x3e8,
    IDC_SCORE5_FRAME = 0x3e9,  // placeholder controls the score bars are laid over
    IDC_SCORE1_FRAME = 0x3ea,
    IDC_SCORE0_FRAME = 0x3eb,
    IDC_SCORE3_FRAME = 0x3ec,
    IDC_SCORE4_FRAME = 0x3ed,
    IDC_SCORE2_FRAME = 0x3ee,
    IDC_LABEL_3F0 = 0x3f0,     // icon labels beside the score bars
    IDC_LABEL_3F1 = 0x3f1,
    IDC_LABEL_3F2 = 0x3f2,
    IDC_LABEL_3F3 = 0x3f3,
    IDC_LABEL_3F4 = 0x3f4,
    IDC_LABEL_3F5 = 0x3f5,
    IDC_LABEL_3F6 = 0x3f6,

    IDS_ONE_MINUTE = 0x65,     // "1 min"
    IDS_MINUTES = 0x66,        // "%d mins"
    IDS_ONE_HOUR = 0x67,       // "1 hour"
    IDS_HOURS = 0x68,          // "%d hours"
    IDS_ONE_DAY = 0x69,        // "1 day"
    IDS_DAYS = 0x6a,           // "%d days"
};
const UINT_PTR kPollTimerId = 0x2a;
const UINT kPollInterval = 10000;   // ms
const int kAppletDataDirectory = 3;  // CBaseSheet::GetDirectory index of the game's Applet Data directory
const int kOverflowSprite = 4;       // StatSprites.s16 image drawn after a bar's first unit when the units do not fit
const int kHoursPerDay = 24;

static CRuntimeClass* __stdcall CStatisticsPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CStatisticsPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CStatisticsPage::classCStatisticsPage = {
    "CStatisticsPage", sizeof(CStatisticsPage), 0xFFFF, &CStatisticsPage::CreateObject, &CStatisticsPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CStatisticsPage::_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CStatisticsPage::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CStatisticsPage::messageMap = {&CStatisticsPage_GetBaseMessageMap, &CStatisticsPage::_messageEntries[0]};

// MFC factory (DECLARE_DYNCREATE).
// 0x00407ed0
CObject* __stdcall CStatisticsPage::CreateObject()
{
    return new CStatisticsPage;
}

// Returns the class record for MFC run-time type checks.
// 0x00407f30
CRuntimeClass* CStatisticsPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CStatisticsPage);
}

// A statistics page using dialog template 0x82, with no sheet and no timer yet.
// 0x00407f40
CStatisticsPage::CStatisticsPage()
    : CBasePage(IDD_STATISTICS_PAGE)
{
    m_sheet = NULL;
    m_timer = 0;
}

// Frees the artwork through the members' destructors.
// 0x004080d0
CStatisticsPage::~CStatisticsPage()
{
}

// Sets the owning sheet (needed for the game link and directories).
// 0x00408220
void CStatisticsPage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the labels and the time text to their dialog controls.
// 0x00408230
void CStatisticsPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LABEL_3F2, m_label3f2);
    DDX_Control(pDX, IDC_LABEL_3F4, m_label3f4);
    DDX_Control(pDX, IDC_LABEL_3F3, m_label3f3);
    DDX_Control(pDX, IDC_LABEL_3F5, m_label3f5);
    DDX_Control(pDX, IDC_LABEL_3F0, m_label3f0);
    DDX_Control(pDX, IDC_LABEL_3F6, m_label3f6);
    DDX_Control(pDX, IDC_LABEL_3F1, m_label3f1);
    DDX_Control(pDX, IDC_TIME_TEXT, m_timeText);
}

// Returns this class's message map (WM_TIMER).
// 0x004082e0
const AFX_MSGMAP* CStatisticsPage::GetMessageMap() const
{
    return &CStatisticsPage::messageMap;
}

// Loads StatBack.bmp and StatSprites.s16, lays the six score bars over their placeholder controls and starts polling.
// 0x004082f0
BOOL CStatisticsPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    CString dir;
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        dir = m_sheet->GetDirectory(kAppletDataDirectory);
        m_background.LoadBmp(dir + "StatBack.bmp");
        m_sprites.Load(dir + "StatSprites.s16");

        // Lays a score bar over its placeholder control, if the dialog has it and the sprites loaded.
        if (m_sprites.images.GetSize() > kOverflowSprite)
        {
            Sprite* overflow = m_sprites.images[kOverflowSprite];
            auto createBar = [&](CScoreBar& bar, int frameId, int spriteIndex) {
                CWnd* frame = GetDlgItem(frameId);
                if (frame != NULL)
                {
                    RECT rect;
                    ::GetWindowRect(frame->m_hWnd, &rect);
                    ScreenToClient(&rect);
                    bar.Create(&m_background, m_sprites.images[spriteIndex], overflow, rect, this);
                }
            };
            // ORIGINAL QUIRK: scores 3, 4 and 5 all draw sprite image 3 (the file's images 0..3 are the units, 4 the overflow).
            createBar(m_score5, IDC_SCORE5_FRAME, 3);
            createBar(m_score1, IDC_SCORE1_FRAME, 1);
            createBar(m_score0, IDC_SCORE0_FRAME, 0);
            createBar(m_score2, IDC_SCORE2_FRAME, 2);
            createBar(m_score3, IDC_SCORE3_FRAME, 3);
            createBar(m_score4, IDC_SCORE4_FRAME, 3);
        }
        EnableTimer(TRUE);
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Poll timer: refreshes the time and scores unless the game is paused.
// 0x00408630
void CStatisticsPage::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timer && m_sheet != NULL && !m_sheet->m_paused)
    {
        UpdateTime();
        UpdateScores();
    }
    Default();
}

// Page shown: refreshes at once and starts the poll timer.
// 0x00408670
BOOL CStatisticsPage::OnSetActive()
{
    UpdateScores();
    UpdateTime();
    EnableTimer(TRUE);
    return CPropertyPage::OnSetActive();
}

// Page hidden: stops the poll timer.
// 0x004086a0
BOOL CStatisticsPage::OnKillActive()
{
    EnableTimer(FALSE);
    return CPropertyPage::OnKillActive();
}

// Starts or stops the 10-second poll timer (does nothing if it is already in that state).
// 0x004086c0
void CStatisticsPage::EnableTimer(BOOL enable)
{
    if (enable)
    {
        if (m_timer == 0)
            m_timer = ::SetTimer(m_hWnd, kPollTimerId, kPollInterval, NULL);
    }
    else if (m_timer != 0)
    {
        ::KillTimer(m_hWnd, m_timer);
        m_timer = 0;
    }
}

// Asks the game for the time it has run and shows it as "n days, n hours, n mins".
// 0x00408710
// FIXED (was ORIGINAL QUIRK): check m_hWnd and m_sheet before polling the game and updating the text control
void CStatisticsPage::UpdateTime()
{
    if (m_hWnd == NULL || m_sheet == NULL)
        return;

    // FIXED (was ORIGINAL QUIRK): removed unused CString local
    CString days;
    CString hours;
    CString mins;

    try
    {
        LPCSTR reply = m_sheet->m_game.SendMacro("inst,dde: putv hour,dde: putv mins,endm");
        if (!IsReplyValid(reply))
            return;
        int totalHours = ReadReplyInt(&reply);
        int minutes = ReadReplyInt(&reply);
        int dayCount = totalHours / kHoursPerDay;
        int hourCount = totalHours % kHoursPerDay;

        // "[n days, ][n hours, ]n mins": the hours show (even as "0 hours") whenever there are days
        mins.Empty();
        if (minutes == 1)
            mins.LoadString(IDS_ONE_MINUTE);
        else
            mins.Format(IDS_MINUTES, minutes);

        hours.Empty();
        if (hourCount == 1)
        {
            hours.LoadString(IDS_ONE_HOUR);
            hours += ", ";
        }
        else if (hourCount > 0 || dayCount > 0)
        {
            hours.Format(IDS_HOURS, hourCount);
            hours += ", ";
        }

        days.Empty();
        if (dayCount == 1)
        {
            days.LoadString(IDS_ONE_DAY);
            days += ", ";
        }
        else if (dayCount > 0)
        {
            days.Format(IDS_DAYS, dayCount);
            days += ", ";
        }

        m_timeText.SetWindowText(days + hours + mins);
    }
    catch (CKitException e)
    {
        e.Show();
    }
}

// Asks the game for the six scores and passes them to the score bars.
// FIXED (was ORIGINAL BUG): check each bar's window / image validity before calling SetScore (and read all six
// values in order so a missing bar does not shift the remaining scores)
// 0x00408910
void CStatisticsPage::UpdateScores()
{
    if (m_hWnd == NULL || m_sheet == NULL)
        return;

    try
    {
        LPCSTR reply = m_sheet->m_game.SendMacro(
            "inst,dde: putv scor 0,dde: putv scor 1,dde: putv scor 2,dde: putv scor 3,dde: putv scor 4,dde: putv scor 5,endm");
        if (IsReplyValid(reply))
        {
            int s0 = ReadReplyInt(&reply);
            int s1 = ReadReplyInt(&reply);
            int s2 = ReadReplyInt(&reply);
            int s3 = ReadReplyInt(&reply);
            int s4 = ReadReplyInt(&reply);
            int s5 = ReadReplyInt(&reply);
            if (m_score0.m_hWnd != NULL && m_score0.m_image.IsValid())
                m_score0.SetScore(s0);
            if (m_score1.m_hWnd != NULL && m_score1.m_image.IsValid())
                m_score1.SetScore(s1);
            if (m_score2.m_hWnd != NULL && m_score2.m_image.IsValid())
                m_score2.SetScore(s2);
            if (m_score3.m_hWnd != NULL && m_score3.m_image.IsValid())
                m_score3.SetScore(s3);
            if (m_score4.m_hWnd != NULL && m_score4.m_image.IsValid())
                m_score4.SetScore(s4);
            if (m_score5.m_hWnd != NULL && m_score5.m_image.IsValid())
                m_score5.SetScore(s5);
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
}
