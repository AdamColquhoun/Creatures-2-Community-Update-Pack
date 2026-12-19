// Creatures 2 display mode check.
//
// The game draws everything in 16-bit high colour. At start-up this check makes sure the desktop is in a 16-bit
// mode, and if it is not, offers to switch to one (or, when Windows needs a restart for that, to restart).
//
// Declared in src/sfc_app.h; called from the application start-up code (src/sfc_app.cpp).
#include <windows.h>
#include "sfc_app.h"
#include "mfc_app.h"

// RE_HOOK(CheckDisplayMode, 0x00449070)

// Makes sure the screen is in 16-bit colour, offering to change it. Returns TRUE when the game can start.
// 0x00449070
// (class 255) TRUE when the desktop runs at 16 bits per pixel. Otherwise the display modes are enumerated for a 16-bit mode
// of the desktop's size (else the largest 16-bit mode seen); the change is tested (CDS_TEST) and, when the player agrees
// (message 0x73), made (TRUE when it succeeded); when it needs a restart (message 0xd6) it is written to the registry and
// Windows restarts (EWX_REBOOT). FALSE otherwise. Quirks kept: `best` is uninitialised except for dmSize, so the first
// size comparison reads stack contents; dmSize is a WORD, so the "no 16-bit mode" test against -1 is never true.
// ORIGINAL BUG: because of those two quirks, when no 16-bit mode is found (or the stack garbage in `best` happens to
// be larger than every 16-bit mode) the "no suitable mode" message 0x7f is never shown. Instead the code goes on to
// test, and may offer to switch to, a mode made of uninitialised stack data. ChangeDisplaySettings(CDS_TEST) will
// normally reject it, so in practice the function just returns FALSE without telling the player why.
// ORIGINAL QUIRK: mode.dmDriverExtra is never set before EnumDisplaySettings, although the Windows documentation
// asks callers to set it. It worked on the systems of the day.
// LOGIC NOTE: when EnumDisplaySettings fails (the end of the list) `mode` still holds the last entry, so that entry
// is examined twice; if it is the exact match on the second look, the loop breaks out and `best` is used instead.
BOOL __cdecl CheckDisplayMode()
{
    HWND desktop = GetDesktopWindow();
    HDC dc = GetDC(desktop);
    int width = GetDeviceCaps(dc, HORZRES);
    int height = GetDeviceCaps(dc, VERTRES);
    int bits = GetDeviceCaps(dc, BITSPIXEL);
    ReleaseDC(desktop, dc);
    if (bits == 16) {
        return TRUE;
    }
    DEVMODE mode;
    DEVMODE best;
    mode.dmSize = sizeof(DEVMODE);
    best.dmSize = 0xffff;  // meant as "no 16-bit mode found yet" (see the quirk above)
    BOOL more;
    for (DWORD index = 0;; index++) {
        more = EnumDisplaySettings(NULL, index, &mode);
        if (mode.dmBitsPerPel == 16) {
            if (mode.dmPelsWidth == (DWORD)width && mode.dmPelsHeight == (DWORD)height) {
                if (more) {
                    goto found;
                }
                break;
            }
            if (mode.dmPelsWidth > best.dmPelsWidth || mode.dmPelsHeight > best.dmPelsHeight) {
                best = mode;
            }
        }
        if (!more) {
            break;
        }
    }
    if ((int)best.dmSize == -1) {  // never true: a WORD 0xffff widens to 65535, not -1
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
