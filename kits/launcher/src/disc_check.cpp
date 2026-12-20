// Launcher.exe: checks that the Creatures 2 CD-ROM is in a drive (0x00401800; byte-identical to Creatures2.exe's
// 0x0040ca30). A hidden registry flag skips the check; otherwise every CD-ROM drive is tried for the intro file named
// by the "IntroPath" setting. Called through ConfirmDiscPresent (src/disc_prompt.cpp).
#include <windows.h>
#include <string.h>
#include "registry.h"
#include "mfc_min.h"

// RE_HOOK(IsDiscPresent, 0x00401800)
BOOL g_discFound;  // 0x0040c468 (Launcher.exe global; the link binds it to the original); caches a success
static const char* s_noCdKey = "dreodbeienN  lMaOuRx-rDiCe pofNm";  // every other letter, reversed: "No CD-ROM Needed"

// TRUE when the disc is found, or when the "No CD-ROM Needed" value exists in the machine settings.
// 0x00401800
BOOL __cdecl IsDiscPresent()
{
    if (!g_discFound) {
        CRegistry registry("CyberLife Technology", "Creatures 2", "1.0");
        char key[256];
        int length = (int)strlen(s_noCdKey) / 2;
        for (int k = 0; k < length; ++k)
            key[k] = s_noCdKey[(length - 1 - k) * 2];
        key[length] = '\0';
        char flag;
        if (registry.Query(TRUE, key, (BYTE*)&flag, 1)) {
            g_discFound = TRUE;
        } else {
            char path[MAX_PATH], drives[MAX_PATH], drive[4];
            CFileStatus status;
            registry.GetString(TRUE, "IntroPath", path, MAX_PATH, "");
            GetLogicalDriveStringsA(MAX_PATH, drives);  // "C:\", "D:\", ... each NUL-terminated: 4 bytes per drive
            const char* next = drives;
            while (*next != '\0') {
                if (g_discFound)
                    break;
                strncpy(drive, next, 4);
                next += 4;
                if (GetDriveTypeA(drive) == DRIVE_CDROM) {
                    path[0] = drive[0];  // the intro file's path on this drive
                    g_discFound = CFile::GetStatus(path, status);
                }
            }
            if (g_discFound) {
                // ORIGINAL QUIRK: a second terminator one past the end (0x00401960); SetString stops at the first
                path[strlen(path) + 1] = '\0';
                registry.SetString(TRUE, "IntroPath", path);
            }
        }
    }
    return g_discFound;
}
