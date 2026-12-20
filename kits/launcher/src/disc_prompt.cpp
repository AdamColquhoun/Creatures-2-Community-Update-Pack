// Launcher.exe: the Retry / Cancel prompt shown while the Creatures 2 CD-ROM cannot be found (CLauncherApp::OnIdle 0x00402890 calls it
// before launching anything).
#include <windows.h>
#include "mfc_app.h"

// RE_HOOK(ConfirmDiscPresent, 0x004029d0)

BOOL __cdecl IsDiscPresent();  // 0x00401800 (src/disc_check.cpp)

static const UINT IDS_INSERT_CD = 1;  // "Please insert your Creatures 2 CD-ROM into any CD-ROM drive to continue."

// Holds up the launch until the Creatures 2 CD-ROM is in a drive.
// 0x004029d0: asks (Retry / Cancel) until the disc is found; FALSE when the user cancels
BOOL __cdecl ConfirmDiscPresent()
{
    while (!IsDiscPresent()) {
        if (AfxMessageBox(IDS_INSERT_CD, MB_RETRYCANCEL, (UINT)-1) == IDCANCEL)
            return FALSE;
    }
    return TRUE;
}
