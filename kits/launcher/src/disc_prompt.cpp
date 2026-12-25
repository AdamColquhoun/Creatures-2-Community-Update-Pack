// Launcher.exe: CD-ROM prompt (disabled: CD-ROM is no longer required).
#include <windows.h>

// RE_HOOK(ConfirmDiscPresent, 0x004029d0)

// CD-ROM check removed: always succeeds immediately.
// 0x004029d0
BOOL __cdecl ConfirmDiscPresent()
{
    return TRUE;
}
