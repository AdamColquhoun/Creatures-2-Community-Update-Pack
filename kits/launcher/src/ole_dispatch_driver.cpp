// Launcher.exe: MFC 4.2's COleDispatchDriver destructor (afxdisp.inl `_AFXDISP_INLINE
// COleDispatchDriver::~COleDispatchDriver { ReleaseDispatch; }`), out-of-line copy.
// Byte-identical library code: the COMDAT copy 0x00402c40 (`jmp ReleaseDispatch`, in launcher_app.obj's range) is the
// unwind action 0x00407e90 of CLauncherApp::StartGame 0x00402b90; StartGame's normal exit inlines it.
#include <windows.h>
#include "mfc_min.h"

// RE_CLASS(COleDispatchDriver)
// RE_HOOK(~COleDispatchDriver, 0x00402c40)

// Releases the automation connection (here: the game's SFC2.OLE server).
// 0x00402c40
COleDispatchDriver::~COleDispatchDriver()
{
    ReleaseDispatch();
}
