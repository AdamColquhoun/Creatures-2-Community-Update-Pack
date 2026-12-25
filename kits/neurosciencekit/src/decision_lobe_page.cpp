// NeuroscienceKit.exe Decisions page: bars showing the creature's sixteen decision-lobe neurons (one per possible
// action) and two chemical levels, refreshed from the game twice a second while the page is shown.
// Class declaration: src/decision_lobe_page.h; bars: src/level_bar.h.
#include <windows.h>
#include "decision_lobe_page.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(CDecisionLobePage)
// RE_HOOK(CreateObject, 0x00407730)
// RE_HOOK(GetRuntimeClass, 0x00407790)
// RE_HOOK(CDecisionLobePage, 0x004077a0)
// RE_HOOK(~CDecisionLobePage, 0x004078a0)
// RE_HOOK(DoDataExchange, 0x00407960)
// RE_HOOK(GetMessageMap, 0x00407ac0)
// RE_HOOK(SetSheet, 0x00407ad0)
// RE_HOOK(OnInitDialog, 0x00407af0)
// RE_HOOK(OnTimer, 0x00407cd0)
// RE_HOOK(OnSetActive, 0x00407cf0)
// RE_HOOK(OnKillActive, 0x00407d30)
// RE_HOOK(Refresh, 0x00407d60)

static const UINT kDialogDecisions = 0x83;  // dialog template
static const UINT kDecisionTimer = 0x2a;
static const UINT kDecisionTimerPeriod = 500;
static const int kDecisionCount = 16;  // neurons in the decision lobe (lobe 6), one per action
static const int kDecisionFields = 7;  // numbers per neuron in the "cell" reply; only the first two are shown

// MFC runtime-class / message-map plumbing: the base is CBasePage.
static CRuntimeClass* __stdcall CDecisionLobePage_GetBaseClass()
{
    return RUNTIME_CLASS(CBasePage);
}

static const AFX_MSGMAP* __stdcall CDecisionLobePage_GetBaseMessageMap()
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CDecisionLobePage::classCDecisionLobePage = {
    "CDecisionLobePage", sizeof(CDecisionLobePage), 0xFFFF, &CDecisionLobePage::CreateObject,
    &CDecisionLobePage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CDecisionLobePage::_messageEntries[] = {  // 0x0040d2d8 (WM_TIMER is first)
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CDecisionLobePage::OnTimer},
    {WM_DESTROY, 0, 0, 0, 12 /* AfxSig_vv */, (AFX_PMSG)&CDecisionLobePage::OnDestroy},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CDecisionLobePage::messageMap = {&CDecisionLobePage_GetBaseMessageMap,
                                                 &CDecisionLobePage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00407730
CObject* __stdcall CDecisionLobePage::CreateObject()
{
    return new CDecisionLobePage;
}

// MFC runtime-class plumbing.
// 0x00407790
CRuntimeClass* CDecisionLobePage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CDecisionLobePage);
}

// A page for dialog 0x83, not yet attached to the sheet or timer.
// 0x004077a0
CDecisionLobePage::CDecisionLobePage() : CBasePage(kDialogDecisions)
{
    m_sheet = NULL;
    m_game = NULL;
    m_timer = 0;
}

// Nothing to do: the bars and pictures are members and clean themselves up.
// 0x004078a0
CDecisionLobePage::~CDecisionLobePage()
{
    // C++ destroys the four Dibs, the 18 CLevelBars, then the CBasePage base.
}

// Ties the eighteen bars to their dialog controls (the decision ids are not in order).
// 0x00407960
void CDecisionLobePage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, 0x3ee, m_primary0);
    DDX_Control(pDX, 0x3ef, m_primary1);
    DDX_Control(pDX, 0x3eb, m_decisions[0]);
    DDX_Control(pDX, 0x3f1, m_decisions[1]);
    DDX_Control(pDX, 0x3f2, m_decisions[2]);
    DDX_Control(pDX, 0x3f3, m_decisions[3]);
    DDX_Control(pDX, 0x3f4, m_decisions[4]);
    DDX_Control(pDX, 0x3f5, m_decisions[5]);
    DDX_Control(pDX, 0x3f0, m_decisions[6]);
    DDX_Control(pDX, 0x3f6, m_decisions[7]);
    DDX_Control(pDX, 0x3f7, m_decisions[8]);
    DDX_Control(pDX, 0x3f8, m_decisions[9]);
    DDX_Control(pDX, 0x3f9, m_decisions[10]);
    DDX_Control(pDX, 0x3fa, m_decisions[11]);
    DDX_Control(pDX, 0x3fd, m_decisions[12]);
    DDX_Control(pDX, 0x3fe, m_decisions[13]);
    DDX_Control(pDX, 0x3fb, m_decisions[14]);
    DDX_Control(pDX, 0x3fc, m_decisions[15]);
}

// MFC message-map plumbing.
// 0x00407ac0
const AFX_MSGMAP* CDecisionLobePage::GetMessageMap() const
{
    return &CDecisionLobePage::messageMap;
}

// Attaches the page to the sheet and its game connection.
// 0x00407ad0
void CDecisionLobePage::SetSheet(CBaseSheet* sheet)
{
    m_sheet = sheet;
    m_game = &sheet->m_game;
}

// Loads the bar pictures from the game's Applet Data directory and sets every bar to the range 0..255.
// 0x00407af0
BOOL CDecisionLobePage::OnInitDialog()
{
    CString directory;
    CBasePage::OnInitDialog();  // outside the try (FuncInfo 0x40edd0: try states 1..6 begin after it)
    try {
        SetBackground(m_sheet->m_background.hBitmap);
        directory = m_sheet->GetDirectory(3);

        m_smallBar.LoadBmp((directory + "SmallBar.bmp"));
        m_smallBarBack.LoadBmp((directory + "SmallBarBack.bmp"));
        m_smallBar2.LoadBmp((directory + "SmallBar2.bmp"));
        m_smallBarBack2.LoadBmp((directory + "SmallBarBack2.bmp"));

        m_primary0.SetRange(0, 0xff);
        m_primary0.SetImages(&m_smallBar, &m_smallBarBack);
        m_primary1.SetRange(0, 0xff);
        m_primary1.SetImages(&m_smallBar, &m_smallBarBack);
        for (int i = 0; i < kDecisionCount; ++i) {
            m_decisions[i].SetRange(0, 0xff);
            m_decisions[i].SetImages(&m_smallBar, &m_smallBarBack);
        }
    } catch (CKitException e) {  // catch funclet 0x407c9a, continues at 0x407cab
        e.Show();
    }
    return TRUE;
}

// WM_TIMER: refreshes the bars twice a second while the page is showing.
// 0x00407cd0
void CDecisionLobePage::OnTimer(UINT nIDEvent)
{
    if (m_timer != 0 && nIDEvent == m_timer)
        Refresh();
    CWnd::Default();
}

// WM_DESTROY: default handling. The map's shared WM_DESTROY thunk is CWnd::OnDestroy (0x00404440).
void CDecisionLobePage::OnDestroy()
{
    if (m_timer != 0 && m_hWnd != NULL) {
        KillTimer(m_timer);
        m_timer = 0;
    }
    CWnd::OnDestroy();
}

// Page shown: starts the refresh timer so selecting a creature while on this tab updates immediately.
// FIXED (was ORIGINAL QUIRK): always start the timer on activation (Refresh already checks m_hasOwner and m_paused),
// so selecting a creature after opening the tab begins updating the bars without switching tabs.
// 0x00407cf0
BOOL CDecisionLobePage::OnSetActive()
{
    if (m_timer == 0)
        m_timer = SetTimer(kDecisionTimer, kDecisionTimerPeriod, NULL);
    return CPropertyPage::OnSetActive();
}

// Page hidden: stops the refresh timer.
// 0x00407d30
BOOL CDecisionLobePage::OnKillActive()
{
    if (m_timer != 0 && m_hWnd != NULL) {
        KillTimer(m_timer);
        m_timer = 0;
    }
    return CPropertyPage::OnKillActive();
}

// Asks the game for two chemical levels and the sixteen decision-lobe neurons, and updates the bars.
// Skipped while the game is paused or no creature is selected; on an error the timer stops and the error is shown.
// 0x00407d60
void CDecisionLobePage::Refresh()
{
    LPCSTR reply = NULL;
    CString macro;
    if (m_sheet == NULL || m_game == NULL || m_sheet->m_paused != 0 || m_sheet->m_hasOwner == 0)
        return;

    try {  // FuncInfo 0x40ee58: try state 1 covers the request and the reply check only
        // the reply: the creature's attention target ("_it_"), chemicals 57 and 58, then for each decision neuron the
        // seven numbers of "dde: cell 6 n 0"
        macro.Format("dde: putv _it_,dde: putv chem %d,dde: putv chem %d,setv var0 0,reps %d,dde: cell 6 var0 0,addv var0 1,repe,endm",
                     0x39, 0x3a, kDecisionCount);
        reply = m_game->SendMacro(macro);
        if (!IsReplyValid(reply))
            return;
    } catch (CKitException e) {  // catch funclet 0x407f18, continues at the epilogue 0x407ef8
        if (m_timer != 0) {
            KillTimer(m_timer);
            m_timer = 0;
        }
        e.Show();
        return;
    }

    char field[32];
    ReadReplyField(&reply, field, sizeof(field));  // _it_, not shown
    ReadReplyField(&reply, field, sizeof(field));
    m_primary0.SetValue(atoi(field));
    ReadReplyField(&reply, field, sizeof(field));
    m_primary1.SetValue(atoi(field));

    for (int i = 0; i < kDecisionCount; ++i) {
        for (int column = 0; column < kDecisionFields; ++column) {
            ReadReplyField(&reply, field, sizeof(field));
            if (column == 0) {  // non-zero: drawn with the second pair of pictures (appears to mark the winning decision)
                if (atoi(field) == 0)
                    m_decisions[i].SetImages(&m_smallBar, &m_smallBarBack);
                else
                    m_decisions[i].SetImages(&m_smallBar2, &m_smallBarBack2);
            } else if (column == 1) {  // the neuron's level
                m_decisions[i].SetValue(atoi(field));
            }
        }
    }
}
