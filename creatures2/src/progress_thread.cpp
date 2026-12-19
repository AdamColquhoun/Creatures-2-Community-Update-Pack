// Creatures2.exe progress user-interface thread (CProgressThread). Class declaration: src/progress_thread.h.
// Its runtime class and message map are expanded by hand (MFC 4.2, _AFXDLL, IMPLEMENT_DYNCREATE; no message entries).
// Compiler-generated, not reconstructed as source: 0x00445100 scalar deleting destructor.
#include <windows.h>
#include "progress_thread.h"

// RE_CLASS(CProgressThread)
// RE_HOOK(CreateObject, 0x00444ff0)
// RE_HOOK(GetRuntimeClass, 0x00445060)
// RE_HOOK(CProgressThread, 0x00445070)
// RE_HOOK(~CProgressThread, 0x00445120)
// RE_HOOK(GetMessageMap, 0x00445150)
// RE_HOOK(ExitInstance, 0x00445130)

static CRuntimeClass* __stdcall CProgressThread_GetBaseClass()  // 0x00445050
{
    return RUNTIME_CLASS(CWinThread);
}

const CRuntimeClass CProgressThread::classCProgressThread = {
    "CProgressThread", sizeof(CProgressThread), 0xFFFF, &CProgressThread::CreateObject, &CProgressThread_GetBaseClass, NULL};

static const AFX_MSGMAP* __stdcall CProgressThread_GetBaseMessageMap()  // 0x00445140
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CProgressThread_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CProgressThread::messageMap = {&CProgressThread_GetBaseMessageMap, CProgressThread_messageEntries};

// MFC dynamic creation (DECLARE_DYNCREATE): a new thread object (with its dialog).
// 0x00444ff0
CObject* __stdcall CProgressThread::CreateObject()
{
    return new CProgressThread;
}

// MFC run-time type information: this class's CRuntimeClass.
// 0x00445060
CRuntimeClass* CProgressThread::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CProgressThread::classCProgressThread;
}

// Creates the progress dialog and makes it the thread's main window. Auto-delete is off, so the caller owns the thread
// object.
// LOGIC NOTE: the dialog window is created here, in the constructor, which runs on the thread that creates the
// CProgressThread, not on the new thread. Windows ties a window to the thread that created it, so the dialog's
// messages are actually handled by the creating thread.
// 0x00445070
CProgressThread::CProgressThread()
{
    m_bAutoDelete = FALSE;
    CProgressDialog* dialog = new CProgressDialog(NULL, (UINT)-1);
    m_pMainWnd = dialog;
    dialog->Create(0xcd, NULL);
}

// Nothing to do. The dialog is not deleted here.
// 0x00445120
CProgressThread::~CProgressThread()
{
}

// MFC message map lookup: this class's (empty) map.
// 0x00445150
const AFX_MSGMAP* CProgressThread::GetMessageMap() const
{
    return &CProgressThread::messageMap;
}

// folded at 0x0041ec80 (return TRUE); the row is CEyeView::OnQueryNewPalette (eye_view.cpp)
// Nothing to initialise: returning TRUE starts the message loop.
BOOL CProgressThread::InitInstance()
{
    return TRUE;
}

// Only the default clean-up.
// 0x00445130
int CProgressThread::ExitInstance()
{
    return CWinThread::ExitInstance();
}
