// InjectorKit.exe "Agents" property page: the agent list, the agent's description, picture and doses, and the Inject /
// Remove buttons. Class declaration: src/injector_page.h.
// Expanded from IMPLEMENT_DYNCREATE(CInjectorPage, CBasePage) and BEGIN_MESSAGE_MAP (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407ba0 the scalar deleting destructor,
// the catch funclets 0x00407e2f (OnInitDialog), 0x00408656 (OnInject) and 0x00408703 (OnRemove), the eh tails 0x0040866a
// / 0x00408717 (OnInject's / OnRemove's code after the try block, the catch continuations jump there), 0x00408740
// CStatic's scalar deleting destructor (its vtable copy 0x0040d1e0 is emitted here because the statics are constructed
// inline).
// Identical-code folding: CInjectorPage::_GetBaseClass is CBasePage::GetRuntimeClass (0x00401060) and
// _GetBaseMessageMap is CBasePage::GetMessageMap (0x004013b0); both bodies lie in the first object file (CAnalysisPage's
// listings), so the class record and the message map reference unlisted file-static copies (as src/cover_page.cpp).
// OnKeyDown 0x00408690 (only the afxwin2.inl default, Default()) is also the map's WM_LBUTTONDOWN handler: OnLButtonDown's
// identical body was folded into it by the linker; it is listed as OnKeyDown (OwnerKit.exe's COwnerPage::OnKeyDown, the
// same bytes, is listed too), OnLButtonDown is written out without a listing.
#include <windows.h>
#include <stdlib.h>
#include "injector_page.h"
#include "mfc_gdi.h"
#include "injector_sheet.h"
#include "medicine.h"
#include "kit.h"

// RE_CLASS(CInjectorPage)
// RE_HOOK(CreateObject, 0x00407a10)
// RE_HOOK(GetRuntimeClass, 0x00407a70)
// RE_HOOK(CInjectorPage, 0x00407a80)
// RE_HOOK(~CInjectorPage, 0x00407bc0)
// RE_HOOK(SetSheet, 0x00407c90)
// RE_HOOK(DoDataExchange, 0x00407ca0)
// RE_HOOK(GetMessageMap, 0x00407d20)
// RE_HOOK(OnInitDialog, 0x00407d30)
// RE_HOOK(EnableTimer, 0x00407e40)
// RE_HOOK(RefreshAgentList, 0x00407e90)
// RE_HOOK(FillAgentList, 0x00407f00)
// RE_HOOK(OnSelchangeAgentList, 0x00407f70)
// RE_HOOK(SelectAgent, 0x00407fc0)
// RE_HOOK(UpdatePicture, 0x00408020)
// RE_HOOK(OnSetActive, 0x004083b0)
// RE_HOOK(OnKillActive, 0x004083d0)
// RE_HOOK(OnTimer, 0x004083f0)
// RE_HOOK(UpdateControls, 0x00408430)
// RE_HOOK(OnInject, 0x004085a0)
// RE_HOOK(OnKeyDown, 0x00408690)
// RE_HOOK(OnRemove, 0x004086a0)

enum {
    IDD_AGENTS = 0x82,            // DIALOG 0x82 "Agents"
    IDC_AGENT_LIST = 0x3e8,       // list box
    IDC_DESCRIPTION = 0x3e9,      // static: the agent's description
    IDC_INJECT = 0x3eb,           // button "Inject"
    IDC_REMOVE = 0x3ec,           // button "Remove"
    IDC_QUANTITY = 0x3ee,         // static: the doses left
    IDC_PICTURE_FRAME = 0x3f0,    // hidden frame: the picture's place
    IDC_QUANTITY_LABEL = 0x3f7,   // static "Quantity remaining:"
};
enum {  // string table (English texts)
    IDS_DAYS = 0x80,              // "Day(s)"
    IDS_INFINITE = 0x81,          // "Infinite"
};
static const UINT kPictureTimer = 0x26d;     // SetTimer id
static const UINT kTimerPeriod = 100;        // ms
static const int kTicksPerUpdate = 10;       // the picture (and its countdown) is redrawn once a second
static const int kCanvasFormat = 6;          // Dib::Create: 24-bit BGR
static const DWORD kPictureStyle = WS_CHILD | WS_VISIBLE | WS_BORDER | SS_BITMAP;
static const UINT kRedrawFlags = RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW;
static const COLORREF kBackground = RGB(0, 0, 0);
static const COLORREF kTextColour = RGB(255, 255, 255);
static const BYTE kUnavailableAlpha = 0x80;  // Sprite::DrawBlended: the thumbnail of an agent that is not available
static const int kPlainSecondsLimit = 10;    // the last 10 seconds are shown as a plain number
static const WORD kUnlimitedDoses = 0xffff;  // Medicine::m_dosesLeft
static const int kImagesDirectory = 4;       // CBaseSheet::GetDirectory
static const int kSoundsDirectory = 5;

static CRuntimeClass* __stdcall CInjectorPage_GetBaseClass()  // folded into CBasePage::GetRuntimeClass in the binary
{
    return RUNTIME_CLASS(CBasePage);
}
static const AFX_MSGMAP* __stdcall CInjectorPage_GetBaseMessageMap()  // folded into CBasePage::GetMessageMap
{
    return &CBasePage::messageMap;
}

const CRuntimeClass CInjectorPage::classCInjectorPage = {
    "CInjectorPage", sizeof(CInjectorPage), 0xFFFF, &CInjectorPage::CreateObject, &CInjectorPage_GetBaseClass, NULL};

const AFX_MSGMAP_ENTRY CInjectorPage::_messageEntries[] = {
    {WM_COMMAND, (WORD)LBN_SELCHANGE, IDC_AGENT_LIST, IDC_AGENT_LIST, 12 /* AfxSig_vv */,
     (AFX_PMSG)&CInjectorPage::OnSelchangeAgentList},
    {WM_TIMER, 0, 0, 0, 13 /* AfxSig_vw */, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CInjectorPage::OnTimer},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_INJECT, IDC_INJECT, 12 /* AfxSig_vv */, (AFX_PMSG)&CInjectorPage::OnInject},
    {WM_KEYDOWN, 0, 0, 0, 16 /* AfxSig_vwww */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&CInjectorPage::OnKeyDown},
    {WM_LBUTTONDOWN, 0, 0, 0, 49 /* AfxSig_vwp */,
     (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CInjectorPage::OnLButtonDown},
    {WM_COMMAND, (WORD)BN_CLICKED, IDC_REMOVE, IDC_REMOVE, 12 /* AfxSig_vv */, (AFX_PMSG)&CInjectorPage::OnRemove},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CInjectorPage::messageMap = {&CInjectorPage_GetBaseMessageMap, &CInjectorPage::_messageEntries[0]};

// Creates a page from its runtime class (IMPLEMENT_DYNCREATE).
// 0x00407a10
CObject* __stdcall CInjectorPage::CreateObject()
{
    return new CInjectorPage;
}

// MFC runtime-class plumbing.
// 0x00407a70
CRuntimeClass* CInjectorPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CInjectorPage);
}

// The page for dialog 0x82 "Agents", with no agent selected and no timer.
// 0x00407a80
CInjectorPage::CInjectorPage()
    : CBasePage(IDD_AGENTS, 0)
{
    m_sheet = NULL;
    m_selected = kNoAgent;
    m_timer = 0;
    m_ticks = 0;
    m_spriteX = 0;
    m_spriteY = 0;
}

// Nothing to do by hand: the members clean themselves up.
// 0x00407bc0
CInjectorPage::~CInjectorPage()
{
    // Intentionally empty: the compiler destroys the members in reverse declaration order (m_picture, m_canvas, m_agents,
    // m_description, m_quantity, m_injectButton, m_removeButton, m_quantityLabel) and the CBasePage base. The timer is
    // not killed here (OnKillActive stops it).
}

// Attaches the page to the kit window (for the cabinet, the wallpaper and the game link).
// 0x00407c90
void CInjectorPage::SetSheet(CInjectorSheet* sheet)
{
    m_sheet = sheet;
}

// Binds the control members to their dialog controls.
// 0x00407ca0
void CInjectorPage::DoDataExchange(CDataExchange* pDX)
{
    CBasePage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_QUANTITY_LABEL, m_quantityLabel);
    DDX_Control(pDX, IDC_REMOVE, m_removeButton);
    DDX_Control(pDX, IDC_INJECT, m_injectButton);
    DDX_Control(pDX, IDC_QUANTITY, m_quantity);
    DDX_Control(pDX, IDC_DESCRIPTION, m_description);
    DDX_Control(pDX, IDC_AGENT_LIST, m_agents);
}

// MFC message-map plumbing.
// 0x00407d20
const AFX_MSGMAP* CInjectorPage::GetMessageMap() const
{
    return &CInjectorPage::messageMap;
}

// Sets the page up when it is first shown.
// 0x00407d30
// The sheet's wallpaper as background; the picture control is created over the hidden frame 0x3f0 (in the page's client
// coordinates) with a 24-bit canvas of its client size as its bitmap; only then are the list filled and the timer
// started. A CKitException is shown.
BOOL CInjectorPage::OnInitDialog()
{
    CBasePage::OnInitDialog();
    try
    {
        SetBackground(m_sheet->m_background.hBitmap);
        CRect rect;
        CWnd* frame = GetDlgItem(IDC_PICTURE_FRAME);
        if (frame != NULL)
        {
            frame->GetWindowRect(&rect);
            ScreenToClient(&rect);
            if (m_picture.Create("", kPictureStyle, rect, this))
            {
                m_picture.GetClientRect(&rect);
                m_canvas.Create(rect.Width(), rect.Height(), kCanvasFormat);
                m_picture.SetBitmap(m_canvas.hBitmap);
                RefreshAgentList();
                EnableTimer(TRUE);
            }
        }
    }
    catch (CKitException e)
    {
        e.Show();
    }
    return TRUE;
}

// Starts or stops the 100 ms timer that drives the picture's countdown.
// 0x00407e40
// Enabling starts the timer only when none runs; disabling kills a running one, and always clears the id.
void CInjectorPage::EnableTimer(BOOL enable)
{
    if (enable)
    {
        if (m_timer == 0)
            m_timer = SetTimer(kPictureTimer, kTimerPeriod, NULL);
    }
    else
    {
        if (m_timer != 0)
            KillTimer(m_timer);
        m_timer = 0;
    }
}

// Reloads the agent list and selects the first agent.
// 0x00407e90
// Only once the page has a window (the sheet calls it after reloading the cabinet): the list is refilled and its first
// entry (the list box sorts by name) selected; an empty list selects no agent.
void CInjectorPage::RefreshAgentList()
{
    if (m_hWnd == NULL)
        return;
    FillAgentList();
    int selected = kNoAgent;
    if (m_agents.GetItemData(0) != (DWORD)LB_ERR)
    {
        selected = (int)m_agents.GetItemData(0);
        m_agents.SetCurSel(0);
    }
    SelectAgent(selected);
}

// Lists the cabinet's agents by name.
// 0x00407f00
// One list entry per agent of the cabinet; the list box sorts them, so each keeps its cabinet index as item data.
void CInjectorPage::FillAgentList()
{
    if (m_sheet == NULL)
        return;
    MedicineCabinet& cabinet = m_sheet->m_cabinet;
    m_agents.ResetContent();
    for (int i = 0; i < cabinet.m_medicines.GetSize(); i++)
    {
        int index = m_agents.AddString(cabinet.m_medicines[i]->m_name);
        if (index != LB_ERR)
            m_agents.SetItemData(index, i);
    }
}

// LBN_SELCHANGE: shows the agent the player picked.
// 0x00407f70
void CInjectorPage::OnSelchangeAgentList()
{
    int index = m_agents.GetCurSel();
    if (index == LB_ERR)
        SelectAgent(kNoAgent);
    else
        SelectAgent(m_agents.GetItemData(index));
}

// Makes an agent (cabinet index, or kNoAgent) the current one and updates the page.
// 0x00407fc0
void CInjectorPage::SelectAgent(int index)
{
    if (m_sheet == NULL)
        return;
    // FIXED (was ORIGINAL QUIRK): validate index against the cabinet size
    if (index >= 0 && index < m_sheet->m_cabinet.m_medicines.GetSize())
    {
        m_selected = index;
        m_description.SetWindowText(m_sheet->m_cabinet.m_medicines[index]->m_description);
        UpdatePicture();
        UpdateControls();
    }
    else
    {
        m_selected = kNoAgent;
        m_description.SetWindowText("");
        // FIXED (was ORIGINAL QUIRK): clear the picture immediately instead of waiting for the next timer tick
        UpdatePicture();
        UpdateControls();
    }
}

// Redraws the agent's picture and its "ready again in" countdown.
// 0x00408020
// Black canvas; with an agent, its thumbnail centred (opaque when it is available, else blended at half strength) and,
// unless it is available with no time remaining, the time until it can be injected again in white, centred at the top:
// "<days> Day(s)", else "hh:mm:ss", else "mm:ss", the last 10 seconds as a plain number. Then the control repaints and
// (with an agent) the controls are updated.
void CInjectorPage::UpdatePicture()
{
    if (!m_canvas.IsValid() || m_sheet == NULL)
        return;

    CString text;
    if (m_selected < 0 || m_selected >= m_sheet->m_cabinet.m_medicines.GetSize())
    {
        m_canvas.FillRect(0, 0, m_canvas.info->bmiHeader.biWidth, abs(m_canvas.info->bmiHeader.biHeight), kBackground);
        m_picture.RedrawWindow(NULL, NULL, kRedrawFlags);
    }
    else
    {
        Medicine* medicine = m_sheet->m_cabinet.m_medicines[m_selected];
        CTimeSpan remaining = medicine->GetTimeRemaining();
        Sprite& sprite = medicine->m_sprite;
        m_spriteX = (m_canvas.info->bmiHeader.biWidth - sprite.width) / 2;
        m_spriteY = (abs(m_canvas.info->bmiHeader.biHeight) - sprite.height) / 2;
        m_canvas.FillRect(0, 0, m_canvas.info->bmiHeader.biWidth, abs(m_canvas.info->bmiHeader.biHeight), kBackground);
        if (medicine->IsAvailable())
            sprite.DrawOpaque(&m_canvas, m_spriteX, m_spriteY);
        else
            sprite.DrawBlended(&m_canvas, m_spriteX, m_spriteY, kUnavailableAlpha);

        // FIXED (was ORIGINAL QUIRK): only draw a countdown overlay when there is actual wait time remaining
        if (remaining.GetTotalSeconds() > 0)
        {
            CRect rect;
            m_picture.GetClientRect(&rect);
            int days = remaining.GetDays();
            int hours = remaining.GetHours();
            int minutes = remaining.GetMinutes();
            int seconds = remaining.GetSeconds();
            if (days > 0)
            {
                CString unit;
                unit.LoadString(IDS_DAYS);
                text.Format("%d %s", days, (LPCSTR)unit);
            }
            else if (hours > 0)
                text.Format("%02d:%02d:%02d", hours, minutes, seconds);
            else if (minutes > 0 || seconds > kPlainSecondsLimit)
                text.Format("%02d:%02d", minutes, seconds);
            else
                text.Format("%d", seconds);

            // the text is drawn into the canvas' DIB section through a memory DC
            CBitmap bitmap;
            CDC dc;
            if (dc.Attach(::CreateCompatibleDC(NULL)))
            {
                bitmap.Attach(m_canvas.hBitmap);
                CBitmap* old = dc.SelectObject(&bitmap);
                if (old != NULL)
                {
                    dc.SetBkMode(TRANSPARENT);
                    dc.SetTextColor(kTextColour);
                    dc.DrawText(text, &rect, DT_CENTER);
                    dc.SelectObject(old);
                }
                bitmap.Detach();
            }
        }
        m_picture.RedrawWindow(NULL, NULL, kRedrawFlags);
        UpdateControls();
    }
}

// The page is shown: restarts the picture timer.
// 0x004083b0
BOOL CInjectorPage::OnSetActive()
{
    EnableTimer(TRUE);
    return CBasePage::OnSetActive();
}

// The page is hidden: stops the picture timer.
// 0x004083d0
BOOL CInjectorPage::OnKillActive()
{
    EnableTimer(FALSE);
    return CBasePage::OnKillActive();
}

// WM_TIMER: redraws the picture once every 10 ticks (once a second).
// 0x004083f0
void CInjectorPage::OnTimer(UINT nIDEvent)
{
    // FIXED (was ORIGINAL QUIRK): only count ticks from our own picture timer
    if (nIDEvent == m_timer)
    {
        if (++m_ticks >= kTicksPerUpdate)
        {
            m_ticks = 0;
            UpdatePicture();
        }
    }
    CBasePage::OnTimer(nIDEvent);
}

// Shows the doses left and enables the Inject / Remove buttons to suit the current agent.
// 0x00408430
// No agent: no quantity, both buttons disabled. Else the doses left ("Infinite" for 0xffff), Inject enabled when the
// agent is available, Remove when it has a removal script.
void CInjectorPage::UpdateControls()
{
    if (m_sheet == NULL)
        return;
    CString quantity;
    if (m_selected < 0 || m_selected >= m_sheet->m_cabinet.m_medicines.GetSize())
    {
        m_quantity.SetWindowText("");
        m_injectButton.EnableWindow(FALSE);
        m_removeButton.EnableWindow(FALSE);
    }
    else
    {
        Medicine* medicine = m_sheet->m_cabinet.m_medicines[m_selected];
        if (medicine->m_dosesLeft != kUnlimitedDoses)
            quantity.Format("%d", medicine->m_dosesLeft);
        else
            quantity.LoadString(IDS_INFINITE);
        bool noRemoveScript = CString((LPCSTR)medicine->m_removeScript) == "";
        if (medicine->IsAvailable())
        {
            m_quantity.SetWindowText(quantity);
            m_injectButton.EnableWindow(TRUE);
        }
        else
        {
            m_quantity.SetWindowText(quantity);
            m_injectButton.EnableWindow(FALSE);
        }
        m_removeButton.EnableWindow(!noRemoveScript);
    }
}

// "Inject" button: installs the agent's files, then puts the agent into the game and uses up a dose.
// 0x004085a0
// The agent's files are installed (Medicine::InstallDependencies), then it is given (a dose taken); a CKitException is
// shown. The picture is updated either way.
void CInjectorPage::OnInject()
{
    if (m_sheet == NULL)
        return;
    GameLink* game = &m_sheet->m_game;
    if (m_selected < 0 || m_selected >= m_sheet->m_cabinet.m_medicines.GetSize())
        return;
    try
    {
        Medicine* medicine = m_sheet->m_cabinet.m_medicines[m_selected];
        // The original passes both directories as temporaries; MSVC evaluates the arguments right to left, so the
        // sounds directory is asked for first.
        CString sounds = m_sheet->GetDirectory(kSoundsDirectory);
        CString images = m_sheet->GetDirectory(kImagesDirectory);
        medicine->InstallDependencies(images, sounds, game);
        medicine->Use(game, TRUE);
    }
    catch (CKitException e)
    {
        e.Show();
    }
    UpdatePicture();
}

// WM_KEYDOWN: default handling only.
// 0x00408690: the default handling only (the base handler is afxwin2.inl's inline Default())
void CInjectorPage::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CBasePage::OnKeyDown(nChar, nRepCnt, nFlags);
}

// WM_LBUTTONDOWN: default handling only.
// Folded into OnKeyDown's body 0x00408690 by the linker (identical code), so it has no listing of its own.
void CInjectorPage::OnLButtonDown(UINT nFlags, CPoint point)
{
    CBasePage::OnLButtonDown(nFlags, point);
}

// "Remove" button: sends the agent's removal script to the game.
// 0x004086a0
// The agent's removal script is sent; a CKitException is shown. The picture is updated either way.
void CInjectorPage::OnRemove()
{
    if (m_sheet == NULL)
        return;
    GameLink* game = &m_sheet->m_game;
    if (m_selected < 0 || m_selected >= m_sheet->m_cabinet.m_medicines.GetSize())
        return;
    try
    {
        m_sheet->m_cabinet.m_medicines[m_selected]->Remove(game);
    }
    catch (CKitException e)
    {
        e.Show();
    }
    UpdatePicture();
}
