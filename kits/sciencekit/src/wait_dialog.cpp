// ScienceKit.exe "please wait" box shown while the genetics and physical pages fetch a creature's data (the same code
// as HealthKit.exe's). Class declaration: src/wait_dialog.h.
// BEGIN_MESSAGE_MAP(CWaitDialog, CDialog) written out (MFC 4.2, _AFXDLL); the overrides are ClassWizard's.
#include <windows.h>
#include "wait_dialog.h"

// RE_CLASS(CWaitDialog)
// RE_HOOK(_GetBaseMessageMap, 0x00405f50)
// RE_HOOK(GetMessageMap, 0x00405f60)
// RE_HOOK(OnCancel, 0x00405f70)
// RE_HOOK(OnCreate, 0x00405f80)
// RE_HOOK(PreCreateWindow, 0x00406030)

const AFX_MSGMAP_ENTRY CWaitDialog::_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, 9 /* AfxSig_is */, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CWaitDialog::OnCreate},
    {0, 0, 0, 0, 0, (AFX_PMSG)0}};
const AFX_MSGMAP CWaitDialog::messageMap = {&CWaitDialog::_GetBaseMessageMap, &CWaitDialog::_messageEntries[0]};

// MFC message-map plumbing: the base map is CDialog's.
// 0x00405f50
const AFX_MSGMAP* __stdcall CWaitDialog::_GetBaseMessageMap()
{
    return &CDialog::messageMap;
}

// MFC message-map plumbing.
// 0x00405f60
const AFX_MSGMAP* CWaitDialog::GetMessageMap() const
{
    return &CWaitDialog::messageMap;
}

// Esc closes the box.
// 0x00405f70: modeless, so Cancel (Esc) destroys the window instead of ending a modal loop
void CWaitDialog::OnCancel()
{
    DestroyWindow();
}

// WM_CREATE: centres the box on its parent.
// 0x00405f80: centres the box on its parent
int CWaitDialog::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CDialog::OnCreate(lpCreateStruct) == -1)
        return -1;

    CWnd* parent = GetParent();
    if (parent != NULL)
    {
        RECT parentRect;
        RECT rect;
        parent->GetWindowRect(&parentRect);
        GetWindowRect(&rect);
        int width = rect.right - rect.left;
        int height = rect.bottom - rect.top;
        MoveWindow(parentRect.left + ((parentRect.right - parentRect.left) - width) / 2,
                   parentRect.top + ((parentRect.bottom - parentRect.top) - height) / 2,
                   width, height, TRUE);
    }
    return 0;
}

// Default window creation.
// 0x00406030
BOOL CWaitDialog::PreCreateWindow(CREATESTRUCT& cs)
{
    return CDialog::PreCreateWindow(cs);
}
