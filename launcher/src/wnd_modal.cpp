// Launcher.exe: CWnd's modal-state hooks (MFC 4.2 afxwin2.inl inlines), instantiated out of line in this module.
//
// RECONSTRUCTION NOTE: earlier recorded as "CBasePage" (a name borrowed from NeuroscienceKit.exe, where a CBasePage
// class exists). Launcher.exe has no CBasePage. 0x00402010 / 0x00402020 sit at vtable +0x90 / +0x94 of all
// eight CWnd-derived vtables of the module: the three Launcher classes (CTiledTabCtrl 0x00409460, CSplashDlg
// 0x00409750, CWorldSwitcherDlg 0x004099d0) and the module-local copies of MFC's own CTabCtrl (0x00409524), CStatic
// (0x00409828), CComboBox (0x00409aa8), CEdit (0x00409b78) and CButton (0x00409c38) vtables that MSVC emits for their
// inline constructors. None of those classes overrides the slots, so the bodies are CWnd::BeginModalState /
// CWnd::EndModalState themselves (afxwin2.inl: `{ ::EnableWindow(m_hWnd, FALSE / TRUE); }`). The linker kept the copy
// of the first unit that needed one (the CTiledTabCtrl unit, 0x00401d70..0x00402030). Creatures2.exe classifies its
// copies as mfc-inline; the kits kept them as rows of their CBasePage. Here they are rows of their real owner,
// CWnd. m_hWnd (+0x20) is CWnd's.
#include <windows.h>
#include "mfc_app.h"

// RE_CLASS(CWnd)
// RE_HOOK(BeginModalState, 0x00402010)
// RE_HOOK(EndModalState, 0x00402020)

// Disables the window while a modal child is open.
// 0x00402010
void CWnd::BeginModalState()
{
    ::EnableWindow(m_hWnd, FALSE);
}

// Enables it again afterwards.
// 0x00402020
void CWnd::EndModalState()
{
    ::EnableWindow(m_hWnd, TRUE);
}
