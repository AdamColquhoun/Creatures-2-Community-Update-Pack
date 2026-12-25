// Creatures2.exe game disc check (disabled: CD-ROM is no longer required).
#include <windows.h>

// RE_HOOK(IsDiscPresent, 0x0040ca30)

BOOL g_discFound = TRUE;  // 0x004754cc always TRUE with CD check removed

// CD-ROM check removed: always reports the disc as present.
// 0x0040ca30
BOOL __cdecl IsDiscPresent()
{
    g_discFound = TRUE;
    return TRUE;
}
