// ObservationKit.exe alarm pop-up: the small window with a "gawking" picture that tells the player an alarm has gone
// off. Owned and shown by the Alarms page (src/alarms_page.cpp). Class declaration: src/alarm_dialog.h.
// Compiler-generated, not reconstructed as source: 0x00406fd0 scalar deleting destructor, 0x00407120 the CStatic
// scalar deleting destructor, 0x00406f10 the CListCtrl one.
#include <windows.h>
#include "alarm_dialog.h"
#include "base_sheet.h"
#include "kit.h"

// RE_CLASS(CAlarmDialog)
// RE_HOOK(CAlarmDialog, 0x00406f30)
// RE_HOOK(~CAlarmDialog, 0x00401590)
// RE_HOOK(DoDataExchange, 0x00406ff0)
// RE_HOOK(Show, 0x00407020)
// RE_HOOK(_GetBaseMessageMap, 0x00407040)
// RE_HOOK(GetMessageMap, 0x00407050)
// RE_HOOK(OnInitDialog, 0x00407060)

const AFX_MSGMAP_ENTRY CAlarmDialog::_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CAlarmDialog::messageMap = {&CAlarmDialog::_GetBaseMessageMap, &CAlarmDialog::_messageEntries[0]};

// Builds the pop-up from dialog template 0x89; the page sets m_sheet before creating it.
// 0x00406f30
CAlarmDialog::CAlarmDialog(CWnd* pParent)
    : CDialog(0x89, pParent)
{
    m_sheet = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x00401590
CAlarmDialog::~CAlarmDialog()
{
}

// Binds the picture (0x3f6) and text (0x3f5) controls.
// 0x00406ff0
void CAlarmDialog::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x3f6, m_picture);
    DDX_Control(pDX, 0x3f5, m_text);
}

// Shows the pop-up with the given alarm text.
// 0x00407020
void CAlarmDialog::Show(LPCSTR text)
{
    m_text.SetWindowText(text);
    ShowWindow(SW_SHOW);
}

// MFC message-map plumbing: the base map is CDialog's.
// 0x00407040
const AFX_MSGMAP* __stdcall CAlarmDialog::_GetBaseMessageMap()
{
    return &CDialog::messageMap;
}

// MFC message-map plumbing.
// 0x00407050
const AFX_MSGMAP* CAlarmDialog::GetMessageMap() const
{
    return &CAlarmDialog::messageMap;
}

// Loads Gawk.bmp from the Applet Data directory into the picture control.
// 0x00407060
BOOL CAlarmDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
    if (m_sheet == NULL)
        return TRUE;
    try
    {
        m_dib.LoadBmp(m_sheet->GetDirectory(3) + "Gawk.bmp");
        ::SendMessage(m_picture.m_hWnd, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)m_dib.hBitmap);
    }
    catch (CKitException e)
    {
        e.Show();  // no picture when the bitmap cannot be loaded
    }
    return TRUE;
}
