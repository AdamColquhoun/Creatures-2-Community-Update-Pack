// Creatures2.exe "Log information" window (CLogDialog).
//
// A developer window that shows the text the game writes to its log (for example from scripts). It can pause the
// world each time the log changes ("step" mode, with a Continue button), filter, copy the text to the clipboard, stay
// on top, and save the log to Log.txt while flashing its caption as a reminder. Members are in src/log_dialog.cpp.
//
// No constructor, vtable or GetMessageMap of the class survives in the image (nothing references its message map,
// 0x004639f8): only the message-map handlers do. The class has no RTTI; the name is the reconstruction's.
#pragma once
#include "mfc_app.h"
#include "iostream_old.h"
#include "layout_check.h"

// The modeless log window. Member names and meanings are inferred from the handlers.
class CLogDialog : public CDialog {
public:
    CButton m_logToFileCheck;   // +0x060 checked while Log.txt is open
    CWnd m_control0a0;          // +0x0a0 (not used by the surviving members)
    CWnd m_control0e0;          // +0x0e0 (not used by the surviving members)
    CEdit m_filterEdit;         // +0x120 the filter text (enabled while m_filterOn)
    CButton m_pauseCheck;       // +0x160 checked: pause the world when the log updates
    CButton m_continueButton;   // +0x1a0 enabled while the world is paused by the log
    CWnd m_control1e0;          // +0x1e0 (not used by the surviving members)
    CEdit m_logEdit;            // +0x220 the log text
    int m_unknown260[2];        // +0x260
    CString m_text;             // +0x268 the log text shown by UpdateLog
    int m_unknown26c[2];        // +0x26c
    BOOL m_dirty;               // +0x274 m_text changed since the last UpdateLog
    CString m_filter;           // +0x278 the filter text (read on EN_KILLFOCUS)
    BOOL m_filterOn;            // +0x27c the filter box is in use (toggled by 0x405)
    BOOL m_stepMode;            // +0x280 pause on every log update (toggled by 0x3fe)
    BOOL m_topMost;             // +0x284 the window stays above the others (toggled by 0x404)
    ofstream m_logFile;         // +0x288 Log.txt

    void UpdateLog(BOOL scrollToEnd);  // 0x004198d0
    void OnClear();                    // 0x00419960 (WM_COMMAND 0x3f8)
    void OnContinue();                 // 0x00419990 (WM_COMMAND 0x3ff)
    void OnStepMode();                 // 0x004199b0 (WM_COMMAND 0x3fe)
    void OnFilterKillFocus();          // 0x00419a20 (EN_KILLFOCUS 0x401)
    void OnClose();                    // 0x00419a40 (WM_CLOSE)
    void OnCloseButton();              // 0x00419a70 (WM_COMMAND 0x402)
    void OnFilterToggle();             // 0x00419a80 (WM_COMMAND 0x405)
    void OnTopMostToggle();            // 0x00419ac0 (WM_COMMAND 0x404)
    void OnCopyAll();                  // 0x00419b00 (WM_COMMAND 0x406)
    void OnCopyVisible();              // 0x00419b50 (WM_COMMAND 0x407)
    void OnLogToFile();                // 0x00419bc0 (WM_COMMAND 0x409)
    void OnTimer(UINT nIDEvent);       // 0x00419ce0 (WM_TIMER)

    static const AFX_MSGMAP messageMap;  // 0x004639f8
};
VALIDATE_OFFSET(CLogDialog, m_logToFileCheck, 0x60);
VALIDATE_OFFSET(CLogDialog, m_filterEdit, 0x120);
VALIDATE_OFFSET(CLogDialog, m_pauseCheck, 0x160);
VALIDATE_OFFSET(CLogDialog, m_continueButton, 0x1a0);
VALIDATE_OFFSET(CLogDialog, m_logEdit, 0x220);
VALIDATE_OFFSET(CLogDialog, m_text, 0x268);
VALIDATE_OFFSET(CLogDialog, m_dirty, 0x274);
VALIDATE_OFFSET(CLogDialog, m_filter, 0x278);
VALIDATE_OFFSET(CLogDialog, m_filterOn, 0x27c);
VALIDATE_OFFSET(CLogDialog, m_stepMode, 0x280);
VALIDATE_OFFSET(CLogDialog, m_topMost, 0x284);
VALIDATE_OFFSET(CLogDialog, m_logFile, 0x288);

extern UINT_PTR g_logFlashTimer;    // 0x00475d18 the 500 ms timer that flashes the caption while Log.txt is open
extern unsigned int g_value479bec;  // 0x00479bec bit 0: OnStepMode leaves the world running once (cleared there)
