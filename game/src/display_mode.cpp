// Creatures 2 display mode check.
//
// The game draws everything in 16-bit high colour. At start-up this check makes sure the desktop is in a 16-bit
// mode, and if it is not, offers to switch to one (or, when Windows needs a restart for that, to restart).
//
// Declared in src/sfc_app.h; called from the application start-up code (src/sfc_app.cpp).
#include <windows.h>
#include <string.h>
#include "sfc_app.h"
#include "mfc_app.h"

// RE_HOOK(CheckDisplayMode, 0x00449070)

// Makes sure the screen is in 16-bit colour, offering to change it. Returns TRUE when the game can start.
// 0x00449070
// (class 255) TRUE when the desktop runs at 16 bits per pixel. Otherwise the display modes are enumerated for a 16-bit mode
// of the desktop's size (else the largest 16-bit mode seen); the change is tested (CDS_TEST) and, when the player agrees
// (message 0x73), made (TRUE when it succeeded); when it needs a restart (message 0xd6) it is written to the registry and
// Windows restarts (EWX_REBOOT). FALSE otherwise.
// FIXED (was ORIGINAL BUG): zero-initialize mode and best, track whether a 16-bit mode was found with a boolean flag
// instead of comparing WORD dmSize == -1, and stop immediately when EnumDisplaySettings returns FALSE.
// FIXED (was ORIGINAL QUIRK): set mode.dmDriverExtra = 0 (via memset) before EnumDisplaySettings.
BOOL __cdecl CheckDisplayMode()
{
    HWND desktop = GetDesktopWindow();
    HDC dc = GetDC(desktop);
    if (dc == NULL) {
        return FALSE;
    }
    int width = GetDeviceCaps(dc, HORZRES);
    int height = GetDeviceCaps(dc, VERTRES);
    int bits = GetDeviceCaps(dc, BITSPIXEL);
    ReleaseDC(desktop, dc);
    if (bits == 16) {
        return TRUE;
    }
    DEVMODE mode;
    DEVMODE best;
    memset(&mode, 0, sizeof(mode));
    memset(&best, 0, sizeof(best));
    mode.dmSize = sizeof(DEVMODE);
    mode.dmDriverExtra = 0;
    BOOL hasBest = FALSE;
    for (DWORD index = 0; EnumDisplaySettings(NULL, index, &mode); index++) {
        if (mode.dmBitsPerPel == 16) {
            if (mode.dmPelsWidth == (DWORD)width && mode.dmPelsHeight == (DWORD)height) {
                goto found;
            }
            if (!hasBest ||
                (unsigned __int64)mode.dmPelsWidth * (unsigned __int64)mode.dmPelsHeight >
                    (unsigned __int64)best.dmPelsWidth * (unsigned __int64)best.dmPelsHeight) {
                best = mode;
                hasBest = TRUE;
            }
        }
    }
    if (!hasBest) {
        // Message 0x7f: the display has no 16-bit mode the game can use.
        AfxMessageBox(0x7f, MB_TASKMODAL | MB_ICONHAND, (UINT)-1);
        return FALSE;
    }
    mode = best;
found:
    // Only depth and size are to change; the refresh rate and the rest are left as they are.
    mode.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
    LONG result = ChangeDisplaySettings(&mode, CDS_TEST);
    if (result == DISP_CHANGE_SUCCESSFUL) {
        // Message 0x73: asks whether to switch the display to 16-bit colour now.
        if (AfxMessageBox(0x73, MB_TASKMODAL | MB_ICONEXCLAMATION | MB_YESNO, (UINT)-1) == IDYES) {
            return ChangeDisplaySettings(&mode, 0) == DISP_CHANGE_SUCCESSFUL;
        }
    } else if (result == DISP_CHANGE_RESTART) {
        // Message 0xd6: the change needs Windows to restart; asks whether to save it and restart now.
        if (AfxMessageBox(0xd6, MB_TASKMODAL | MB_ICONEXCLAMATION | MB_YESNO, (UINT)-1) == IDYES) {
            ChangeDisplaySettings(&mode, CDS_UPDATEREGISTRY);
            ExitWindowsEx(EWX_REBOOT, 0);
        }
    }
    return FALSE;
}
