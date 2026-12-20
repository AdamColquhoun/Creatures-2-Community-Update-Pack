// Launcher.exe: MFC 4.2's CFileException destructor (afx.inl `_AFX_INLINE CFileException::~CFileException() { }`),
// as an out-of-line copy. Byte-identical library code: the COMDAT copy 0x00402d50 (in launcher_app.obj's
// range) destroys CLauncherApp::InitInstance's local CFileException (unwind funclet 0x00407df8) and backs the scalar
// deleting destructor 0x00402d30 (compiler-generated, no row). The vptr store of the module's CFileException vtable copy
// 0x004096c4, ~CString on m_strFileName (+0x10), then CException's / CObject's inline destructors (CObject's vtable
// 0x00409410). FuncInfo 0x0040a220: one state, whose action 0x00407eb0 runs ~CObject when ~CString throws.
#include <windows.h>
#include "mfc_min.h"

// RE_CLASS(CFileException)
// RE_HOOK(~CFileException, 0x00402d50)

// Empty: the compiler adds the destruction of m_strFileName and the base classes.
// 0x00402d50
CFileException::~CFileException()
{
}
