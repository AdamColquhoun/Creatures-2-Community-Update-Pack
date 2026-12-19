// ObservationKit.exe alarm pop-up: the modeless dialog (template 0x89) the Alarms page shows when
// alarms go off, with a picture (Gawk.bmp from the Applet Data directory) and the alarm text. It has no CRuntimeClass
// of its own. Definitions are in src/alarm_dialog.cpp.
#pragma once
#include <windows.h>
#include "mfc_app.h"
#include "dib.h"
#include "layout_check.h"

class CBaseSheet;

// The "an alarm went off" window.
class CAlarmDialog : public CDialog {  // vtable 0x0040c240, 0x104 bytes
public:
    CStatic m_picture;     // +0x60 control 0x3f6
    CEdit m_text;          // +0xa0 control 0x3f5
    CBaseSheet* m_sheet;   // +0xe0 set by the Alarms page
    Dib m_dib;             // +0xe4

    CAlarmDialog(CWnd* pParent = NULL);  // 0x00406f30
    virtual ~CAlarmDialog();             // 0x00401590 (members and base destroyed by compiler-generated code)
    void Show(LPCSTR text);              // 0x00407020

    virtual void DoDataExchange(CDataExchange* pDX);  // 0x00406ff0 (vtable +0x8c)
    virtual BOOL OnInitDialog();                      // 0x00407060 (vtable +0xc4)
    virtual void BeginModalState() {}                 // vtable +0x90 (folded with CBasePage's: 0x004035a0)
    virtual void EndModalState() {}                   // vtable +0x94 (folded: 0x004035b0)

    static const AFX_MSGMAP* __stdcall _GetBaseMessageMap();  // 0x00407040
    virtual const AFX_MSGMAP* GetMessageMap() const;          // 0x00407050 (vtable +0x30)
    static const AFX_MSGMAP_ENTRY _messageEntries[];          // 0x0040c228 (empty)
    static const AFX_MSGMAP messageMap;                       // 0x0040c220
};
VALIDATE_OFFSET(CAlarmDialog, m_sheet, 0xe0);
VALIDATE_OFFSET(CAlarmDialog, m_dib, 0xe4);
