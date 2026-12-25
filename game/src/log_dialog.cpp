// Creatures2.exe "Log information" window (CLogDialog). Class declaration: src/log_dialog.h.
//
// The message handlers of the developer log window. The log text itself is appended elsewhere (into m_text, setting
// m_dirty); UpdateLog then shows it.
//
// Its message map is expanded by hand (MFC 4.2, _AFXDLL). Compiler-generated, not reconstructed as source:
// 0x004198a0 a per-file static initializer, 0x00419cc0 the atexit destructor of OnLogToFile's static ofstream.
#include <windows.h>
#include "log_dialog.h"
#include "sfc_doc.h"

// RE_CLASS(CLogDialog)
// RE_HOOK(UpdateLog, 0x004198d0)
// RE_HOOK(OnClear, 0x00419960)
// RE_HOOK(OnContinue, 0x00419990)
// RE_HOOK(OnStepMode, 0x004199b0)
// RE_HOOK(OnFilterKillFocus, 0x00419a20)
// RE_HOOK(OnClose, 0x00419a40)
// RE_HOOK(OnCloseButton, 0x00419a70)
// RE_HOOK(OnFilterToggle, 0x00419a80)
// RE_HOOK(OnTopMostToggle, 0x00419ac0)
// RE_HOOK(OnCopyAll, 0x00419b00)
// RE_HOOK(OnCopyVisible, 0x00419b50)
// RE_HOOK(OnLogToFile, 0x00419bc0)
// RE_HOOK(OnTimer, 0x00419ce0)

extern unsigned char* g_doc;           // 0x00481e04 the SFCDoc
unsigned int g_value479bec;            // 0x00479bec
UINT_PTR g_logFlashTimer;              // 0x00475d18

static const AFX_MSGMAP* __stdcall CLogDialog_GetBaseMessageMap()  // 0x004198c0 (shared with CBitmapDialog's)
{
    return &CDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CLogDialog_messageEntries[] = {  // 0x00463a00
    {WM_COMMAND, 0, 0x3f8, 0x3f8, 12, (AFX_PMSG)&CLogDialog::OnClear},
    {WM_COMMAND, 0, 0x3ff, 0x3ff, 12, (AFX_PMSG)&CLogDialog::OnContinue},
    {WM_COMMAND, 0, 0x3fe, 0x3fe, 12, (AFX_PMSG)&CLogDialog::OnStepMode},
    {WM_COMMAND, EN_KILLFOCUS, 0x401, 0x401, 12, (AFX_PMSG)&CLogDialog::OnFilterKillFocus},
    {WM_CLOSE, 0, 0, 0, 12, (AFX_PMSG)&CLogDialog::OnClose},
    {WM_COMMAND, 0, 0x402, 0x402, 12, (AFX_PMSG)&CLogDialog::OnCloseButton},
    {WM_COMMAND, 0, 0x405, 0x405, 12, (AFX_PMSG)&CLogDialog::OnFilterToggle},
    {WM_COMMAND, 0, 0x404, 0x404, 12, (AFX_PMSG)&CLogDialog::OnTopMostToggle},
    {WM_COMMAND, 0, 0x406, 0x406, 12, (AFX_PMSG)&CLogDialog::OnCopyAll},
    {WM_COMMAND, 0, 0x407, 0x407, 12, (AFX_PMSG)&CLogDialog::OnCopyVisible},
    {WM_COMMAND, 0, 0x409, 0x409, 12, (AFX_PMSG)&CLogDialog::OnLogToFile},
    {WM_TIMER, 0, 0, 0, 13, (AFX_PMSG)(void (CWnd::*)(UINT))(void (CLogDialog::*)(UINT))&CLogDialog::OnTimer},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CLogDialog::messageMap = {&CLogDialog_GetBaseMessageMap, CLogDialog_messageEntries};

// Shows the log text if it has changed, optionally scrolled to the end. If "pause" is ticked the world is paused and
// the Continue button enabled, so the player can read each new entry before the game moves on.
// 0x004198d0
void CLogDialog::UpdateLog(BOOL scrollToEnd)
{
    if (m_dirty != 0) {
        m_logEdit.SetWindowText((LPCSTR)m_text);
        if (scrollToEnd != 0) {
            LRESULT lines = SendMessageA(m_logEdit.m_hWnd, EM_GETLINECOUNT, 0, 0);
            SendMessageA(m_logEdit.m_hWnd, EM_LINESCROLL, 0, lines);
        }
        LRESULT checked = SendMessageA(m_pauseCheck.m_hWnd, BM_GETCHECK, 0, 0);
        if (checked != 0 && g_doc != NULL) {
            reinterpret_cast<SFCDoc*>(g_doc)->SetPaused(TRUE);
            m_continueButton.EnableWindow(TRUE);
        }
        m_dirty = 0;
    }
}

// Clear button (0x3f8): empties the log.
// 0x00419960
void CLogDialog::OnClear()
{
    m_text.Empty();
    m_dirty = TRUE;
    UpdateLog(TRUE);
}

// Continue button (0x3ff): resumes the world after a log pause.
// 0x00419990
void CLogDialog::OnContinue()
{
    m_continueButton.EnableWindow(FALSE);
    if (g_doc != NULL) {
        reinterpret_cast<SFCDoc*>(g_doc)->SetPaused(FALSE);
    }
}

// Step mode button (0x3fe): turning it off resumes the world; turning it on pauses the world at once, unless bit 0 of
// g_value479bec asks for one more run, in which case that bit is just cleared.
// 0x004199b0
void CLogDialog::OnStepMode()
{
    m_stepMode = !m_stepMode;
    if (!m_stepMode) {
        m_continueButton.EnableWindow(FALSE);
        if (g_doc != NULL) {
            ((SFCDoc*)g_doc)->SetPaused(FALSE);
        }
        return;
    }
    if (!(g_value479bec & 1)) {
        m_continueButton.EnableWindow(TRUE);
        if (g_doc != NULL) {
            ((SFCDoc*)g_doc)->SetPaused(TRUE);
        }
        return;
    }
    g_value479bec &= ~1u;
}

// The filter box (0x401) losing the focus: its text becomes the filter.
// 0x00419a20
void CLogDialog::OnFilterKillFocus()
{
    m_filterEdit.GetWindowText(m_filter);
}

// WM_CLOSE: closes the window (it is modeless, so DestroyWindow rather than EndDialog).
// 0x00419a40
void CLogDialog::OnClose()
{
    // FIXED (was ORIGINAL BUG): close m_logFile when it IS open (fd() != -1), not when it is already closed.
    if (m_logFile.rdbuf() != NULL && m_logFile.rdbuf()->fd() != -1) {
        m_logFile.close();
    }
    if (g_logFlashTimer != 0) {
        ::KillTimer(m_hWnd, g_logFlashTimer);
        g_logFlashTimer = 0;
    }
    DestroyWindow();
}

// Close button (0x402): the same as closing the window.
// 0x00419a70
void CLogDialog::OnCloseButton()
{
    // the original is a lone `jmp 0x00419a40`: OnClose does the Log.txt check (m_logFile +0x288, its filebuf's _fd
    // at +0x4c through the virtual ios base) and the virtual DestroyWindow (vtable +0x60)
    OnClose();
}

// Filter check box (0x405): turns filtering on or off and enables the filter box to match.
// 0x00419a80
void CLogDialog::OnFilterToggle()
{
    m_filterOn = (m_filterOn == 0);
    if (m_filterOn == 0) {
        m_filterEdit.EnableWindow(FALSE);
        return;
    }
    m_filterEdit.EnableWindow(TRUE);
}

// Always-on-top check box (0x404): toggles whether the window stays above other windows.
// 0x00419ac0
void CLogDialog::OnTopMostToggle()
{
    int wasTopMost = m_topMost;
    m_topMost = (wasTopMost == 0);
    const CWnd* insertAfter = &wndTopMost;
    if (wasTopMost != 0) {
        insertAfter = &wndNoTopMost;
    }
    SetWindowPos(insertAfter, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
}

// Copy all button (0x406): selects the whole log and copies it to the clipboard.
// 0x00419b00
void CLogDialog::OnCopyAll()
{
    // m_logEdit is at +0x220 and CWnd::m_hWnd is at +0x20 within it, so this is the HWND at this+0x240.
    SendMessageA(m_logEdit.m_hWnd, EM_SETSEL, 0, -1);
    SendMessageA(m_logEdit.m_hWnd, EM_SCROLLCARET, 0, 0);
    SendMessageA(m_logEdit.m_hWnd, WM_COPY, 0, 0);
}

// Copy visible button (0x407): copies from the first line on screen to the end of the log.
// 0x00419b50
void CLogDialog::OnCopyVisible()
{
    WPARAM firstLine = SendMessageA(m_logEdit.m_hWnd, EM_GETFIRSTVISIBLELINE, 0, 0);
    WPARAM charIndex = SendMessageA(m_logEdit.m_hWnd, EM_LINEINDEX, firstLine, 0);
    SendMessageA(m_logEdit.m_hWnd, EM_SETSEL, charIndex, -1);
    SendMessageA(m_logEdit.m_hWnd, EM_SCROLLCARET, 0, 0);
    SendMessageA(m_logEdit.m_hWnd, WM_COPY, 0, 0);
}

// Log to file check box (0x409): starts or stops saving the log to Log.txt (in the current directory; other programs
// may read it while it is open). While saving, the caption says so and flashes twice a second.
// FIXED (was ORIGINAL QUIRK): only tick the box, update the caption and start the flash timer if Log.txt actually opened;
// also removed the unused static ofstream.
// 0x00419bc0
void CLogDialog::OnLogToFile()
{
    if (!m_logFile.is_open()) {
        m_logFile.open("Log.txt", ios::out | filebuf::sh_read);
        if (m_logFile.is_open()) {
            m_logToFileCheck.SetCheck(1);
            SetWindowText("Log information - saving to disk");
            g_logFlashTimer = ::SetTimer(m_hWnd, 1, 500, NULL);  // timer 1: flash every 500 ms
        } else {
            m_logToFileCheck.SetCheck(0);
        }
    } else {
        m_logFile.close();
        m_logToFileCheck.SetCheck(0);
        SetWindowText("Log information");
        if (g_logFlashTimer != 0) {
            ::KillTimer(m_hWnd, g_logFlashTimer);
            g_logFlashTimer = 0;
            ::FlashWindow(m_hWnd, FALSE);
        }
    }
}

// WM_TIMER: timer 1 flashes the caption while Log.txt is being written.
// 0x00419ce0
void CLogDialog::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == 1) {
        FlashWindow(m_hWnd, TRUE);
    }
    Default();
}
