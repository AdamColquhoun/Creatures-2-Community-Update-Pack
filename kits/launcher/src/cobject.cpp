// Launcher.exe: MFC 4.2's CObject destructor (afx.inl `_AFX_INLINE CObject::~CObject { }`) as an out-of-line copy.
// Byte-identical library code: the compiler kept one COMDAT copy at 0x00402d20 (in launcher_app.obj's
// range) for the unwind funclets that destroy an inline-constructed exception object (CLauncherApp::StartGame's
// COleException, 0x00407e98) and for the scalar deleting destructor 0x00402da0 (compiler-generated, no row). Its only
// code is the vptr store of CObject's vtable 0x00409410.
#include <windows.h>
#include "mfc_min.h"

// RE_CLASS(CObject)
// RE_HOOK(~CObject, 0x00402d20)

// Empty: its only work is resetting the vtable pointer to CObject's.
// 0x00402d20
CObject::~CObject()
{
}
