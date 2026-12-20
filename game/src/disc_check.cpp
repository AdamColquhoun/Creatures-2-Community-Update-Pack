// Creatures2.exe game disc check.
// Creatures 2 expects its CD in a CD-ROM drive (the registry value "IntroPath" names a file on it). This file has the
// one free function that checks for it. It is declared in, and only called from, src/background.cpp. It reads the
// game's registry settings through CRegistry (src/registry.h).
#include <windows.h>
#include <string.h>
#include "registry.h"
#include "mfc_min.h"

// RE_HOOK(IsDiscPresent, 0x0040ca30)

BOOL g_discFound;                                             // 0x004754cc set once the disc has been found
// The name of a registry value that switches the check off, lightly hidden: reading every other character backwards
// gives "No CD-ROM Needed".
static const char* s_noCdKey = "dreodbeienN  lMaOuRx-rDiCe pofNm";  // 0x00470964 "No CD-ROM Needed": every other character, backwards

// Reports whether the game disc is in a CD-ROM drive. The answer is remembered once the disc is found.
// A value named by the decoded key (in the HKEY_LOCAL_MACHINE settings) skips the check altogether. Otherwise each
// CD-ROM drive is tried in turn: the "IntroPath" value with its drive letter replaced by the drive's must name an
// existing file. The path that worked is written back to "IntroPath".
// 0x0040ca30
BOOL __cdecl IsDiscPresent()
{
    if (!g_discFound) {
        CRegistry registry("CyberLife Technology", "Creatures 2", "1.0");
        // decode the hidden value name: characters 30, 28, ..., 0 of the 32-character string
        char key[256];
        int length = strlen(s_noCdKey) / 2;
        for (int k = 0; k < length; ++k)
            key[k] = s_noCdKey[(length - 1 - k) * 2];
        key[length] = '\0';
        char flag;
        // LOGIC NOTE: only the value's presence matters, but the query asks for at most one byte. A value with
        // more data (a DWORD, or a non-empty string) makes RegQueryValueEx fail with ERROR_MORE_DATA, so the check
        // is only skipped when the value holds one byte or less.
        if (registry.Query(TRUE, key, (BYTE*)&flag, 1)) {
            g_discFound = TRUE;
        } else {
            char path[260];
            char drives[260];
            char drive[4];
            CFileStatus status;
            // ORIGINAL BUG: if "IntroPath" is missing it is created empty, so path is "". Writing the drive letter
            // into path[0] below then leaves path[1] onwards as uninitialised stack bytes, and GetStatus is given
            // a garbage file name, so the check is then very likely to fail.
            registry.GetString(TRUE, "IntroPath", path, 0x104, "");
            // the drive list is "C:\<NUL>D:\<NUL>...<NUL>": four characters per drive
            GetLogicalDriveStringsA(0x104, drives);
            const char* next = drives;
            while (*next != '\0') {
                if (g_discFound)
                    break;
                strncpy(drive, next, 4);
                next += 4;
                if (GetDriveTypeA(drive) == DRIVE_CDROM) {
                    path[0] = drive[0];  // swap in this drive's letter
                    g_discFound = CFile::GetStatus(path, status);
                }
            }
            if (g_discFound) {
                // ORIGINAL QUIRK: writes a second terminator after the existing one. It has no effect, except that
                // for a path of the maximum 259 characters it writes one byte past the end of path.
                path[strlen(path) + 1] = '\0';
                registry.SetString(TRUE, "IntroPath", path);
            }
        }
    }
    return g_discFound;
}
