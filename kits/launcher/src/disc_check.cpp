// Launcher.exe: CD-ROM check (disabled: CD-ROM is no longer required).
#include <windows.h>

// RE_HOOK(IsDiscPresent, 0x00401800)
BOOL g_discFound = TRUE;  // 0x0040c468 always TRUE with CD check removed

// CD-ROM check removed: always reports the disc as present.
// 0x00401800
BOOL __cdecl IsDiscPresent()
{
    g_discFound = TRUE;
    return TRUE;
}
