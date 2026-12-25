// Creatures2.exe file-conversion progress dialog (CProgressDialog). Class declaration: src/progress_dlg.h.
// Its message map is expanded by hand (MFC 4.2, _AFXDLL; no entries). Compiler-generated, not reconstructed as
// source: 0x00444c50 scalar deleting destructor; 0x00444fb0 / 0x00444fd0 the CStatic / CProgressCtrl scalar deleting
// destructors.
#include <windows.h>
#include "progress_dlg.h"
#include "file_path.h"

// RE_CLASS(CProgressDialog)
// RE_HOOK(CProgressDialog, 0x00444af0)
// RE_HOOK(~CProgressDialog, 0x00444c70)
// RE_HOOK(GetMessageMap, 0x00444d90)
// RE_HOOK(DoDataExchange, 0x00444d20)
// RE_HOOK(OnInitDialog, 0x00444e10)
// RE_HOOK(SetLabel, 0x00444da0)
// RE_HOOK(SetFileCount, 0x00444e20)
// RE_HOOK(SetRange, 0x00444e30)
// RE_HOOK(Close, 0x00444e80)
// RE_HOOK(StepIt, 0x00444e90)
// RE_HOOK(ShowFileCount, 0x00444eb0)
// RE_HOOK(NextFile, 0x00444ed0)
// RE_HOOK(UpdateText, 0x00444ee0)

static const AFX_MSGMAP* __stdcall CProgressDialog_GetBaseMessageMap()  // 0x0045af30 (folded with CBitmapDialog::GetMessageMap)
{
    return &CBitmapDialog::messageMap;
}

static const AFX_MSGMAP_ENTRY CProgressDialog_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CProgressDialog::messageMap = {&CProgressDialog_GetBaseMessageMap, CProgressDialog_messageEntries};

// Sets up an empty counter and, unless nMessageID is (UINT)-1, loads the message text. The window itself is created
// later (by CProgressThread).
// FIXED (was ORIGINAL QUIRK): delete caught CMemoryException objects after ReportError() here and in SetLabel/UpdateText.
// 0x00444af0
CProgressDialog::CProgressDialog(CWnd* pParentWnd, UINT nMessageID)
    : CBitmapDialog(0xcd, CString((LPCSTR)(g_app + 0x738)) + "wallpaper.bmp", pParentWnd)
{
    m_message = "";
    m_closed = FALSE;
    m_fileIndex = 0;
    m_fileCount = 0;
    m_range = 0;
    m_label = "";
    if (nMessageID != (UINT)-1) {
        try {
            m_message.LoadString(nMessageID);
        } catch (CMemoryException* e) {
            e->ReportError();
            e->Delete();
        }
    }
}

// Nothing to do beyond the members.
// 0x00444c70
CProgressDialog::~CProgressDialog()
{
}

// MFC message map lookup: this class's (empty) map.
// 0x00444d90
const AFX_MSGMAP* CProgressDialog::GetMessageMap() const
{
    return &CProgressDialog::messageMap;
}

// Connects the three controls and moves the message text into its static control.
// 0x00444d20
void CProgressDialog::DoDataExchange(CDataExchange* pDX)
{
    CBitmapDialog::DoDataExchange(pDX);
    DDX_Control(pDX, 0x40c, m_counterText);
    DDX_Control(pDX, 0x40b, m_messageText);
    DDX_Control(pDX, 0x40a, m_progress);
    DDX_Text(pDX, 0x40b, m_message);
    DDV_MaxChars(pDX, m_message, 255);
}

// Only the background set-up of CBitmapDialog.
// 0x00444e10
BOOL CProgressDialog::OnInitDialog()
{
    CBitmapDialog::OnInitDialog();
    return TRUE;
}

// Sets the label shown after the counter, from a string resource, and refreshes the counter.
// 0x00444da0
void CProgressDialog::SetLabel(UINT nID)
{
    try {
        m_label.LoadString(nID);
        UpdateText();
    } catch (CMemoryException* e) {
        e->ReportError();
        e->Delete();
    }
}

// Sets the total number of files shown in the counter. The counter is not refreshed until the next NextFile.
// 0x00444e20
void CProgressDialog::SetFileCount(int count)
{
    // m_fileCount is at +0x160 (src/progress_dlg.h); matches the store at this+0x160
    m_fileCount = count;
}

// Sets the progress bar to run from 0 to `range` in steps of 1.
// LOGIC NOTE: the range is passed as a short, so a range above 32767 would wrap.
// 0x00444e30
void CProgressDialog::SetRange(int range)
{
    m_range = range;
    m_progress.SetStep(1);
    m_progress.SetRange(0, (short)m_range);
}

// Marks the dialog closed and destroys its window. Also what Esc / Cancel do (see the header).
// 0x00444e80
void CProgressDialog::Close()
{
    m_closed = TRUE;
    DestroyWindow();
}

// Moves the progress bar on by one step.
// 0x00444e90
void CProgressDialog::StepIt()
{
    m_progress.StepIt();
}

// Sets the progress bar to the file total (m_fileCount), i.e. full when the range equals the file count.
// 0x00444eb0
void CProgressDialog::ShowFileCount()
{
    SendMessageA(m_progress.m_hWnd, PBM_SETPOS, (WPARAM)m_fileCount, 0);
}

// Counts one more file done and refreshes the counter.
// 0x00444ed0
void CProgressDialog::NextFile()
{
    ++m_fileIndex;
    UpdateText();
}

// Refreshes the counter text: string 0x88 ("Image %d of %d:") then a tab and the label.
// 0x00444ee0
void CProgressDialog::UpdateText()
{
    try {
        CString text;
        text.Format(0x88, m_fileIndex, m_fileCount);
        text += "\t" + m_label;
        m_counterText.SetWindowText(text);
    } catch (CMemoryException* e) {
        e->ReportError();
        e->Delete();
    }
}
