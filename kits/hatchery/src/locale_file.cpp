// Hatchery.exe localised-file lookup: picks the help file matching the user's Windows language. Declaration:
// hatchery_wnd.h.
#include <windows.h>
#include "hatchery_wnd.h"

// RE_HOOK(FindLocalisedFile, 0x00404ed0)

// Tries dir + subDir + <3-letter language> + name, then the 2-letter and wildcard variants, then dir + subDir +
// name; TRUE (path set) for the first that exists. subDir is a file-name prefix here ("Help"), not a directory.
// FIXED (was ORIGINAL QUIRK): still try the unlocalised fallback name even if GetLocaleInfoA fails.
// 0x00404ed0
BOOL __cdecl FindLocalisedFile(LPCSTR dir, LPCSTR subDir, LPCSTR name, CString& path)
{
    if (dir == NULL || subDir == NULL || name == NULL)
        return FALSE;
    char lang[4] = {};
    WIN32_FIND_DATAA data;
    HANDLE hFind;

    int len = GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, lang, sizeof(lang));
    if (len >= 4) {
        path.Format("%s%s%c%c%c%s", dir, subDir, lang[0], lang[1], lang[2], name);
        hFind = FindFirstFileA(path, &data);
        if (hFind != INVALID_HANDLE_VALUE) {
            FindClose(hFind);
            return TRUE;
        }
    }
    if (len >= 3) {
        path.Format("%s%s%c%c%s", dir, subDir, lang[0], lang[1], name);
        hFind = FindFirstFileA(path, &data);
        if (hFind != INVALID_HANDLE_VALUE) {
            FindClose(hFind);
            return TRUE;
        }

        path.Format("%s%s%c%c?%s", dir, subDir, lang[0], lang[1], name);
        hFind = FindFirstFileA(path, &data);
        if (hFind != INVALID_HANDLE_VALUE) {
            FindClose(hFind);
            path.Format("%s%s", dir, data.cFileName);
            return TRUE;
        }
    }

    path.Format("%s%s%s", dir, subDir, name);
    hFind = FindFirstFileA(path, &data);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }
    return FALSE;
}
