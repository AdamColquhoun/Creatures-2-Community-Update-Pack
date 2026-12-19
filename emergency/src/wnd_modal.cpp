// Emergency.exe: CWnd's modal-state hooks (MFC 4.2 afxwin2.inl inlines), instantiated out of line in this module. They
// disable / re-enable a window while a modal dialog runs over it. Same code as Launcher.exe's 0x00402010 / 0x00402020
// and every kit's copy.
//
// 0x00401c10 / 0x00401c20 sit at vtable +0x90 / +0x94 of all four CWnd-derived vtables of the module: the three
// dialog vtables 0x00404050, 0x004042f0 and 0x004043c8 and the CButton vtable 0x004044a0. None of those classes
// overrides the slots, so the bodies are CWnd::BeginModalState / CWnd::EndModalState themselves (afxwin2.inl:
// `{ ::EnableWindow(m_hWnd, FALSE / TRUE); }`), kept as rows under their real owner as in Launcher.exe. m_hWnd (+0x20)
// is CWnd's.
#include <windows.h>
#include "mfc_app.h"

// RE_CLASS(CWnd)
// RE_HOOK(BeginModalState, 0x00401c10)
// RE_HOOK(EndModalState, 0x00401c20)

// Disables the window while a modal dialog is up.
// 0x00401c10
void CWnd::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Re-enables the window when the modal dialog closes.
// 0x00401c20
void CWnd::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}
