// ObservationKit.exe localised-file lookup (byte-identical to Hatchery.exe's): finds the language-specific copy of a data
// or help file (for example "allchemicals" + "fra" + ".str"). Declaration: src/locale_file.h.
#include <windows.h>
#include "locale_file.h"

// RE_HOOK(FindLocalisedFile, 0x00407450)

// Picks the file that best matches the user's Windows language, falling back to the plain name.
// 0x00407450: tries dir + subDir + <3-letter language> + name, then the 2-letter and wildcard
// variants, then dir + subDir + name; TRUE (path set) for the first that exists.
// RECONSTRUCTION NOTE: despite its name, `subDir` is a file-name prefix ("Help", "allchemicals"), which is why the
// wildcard match below can rebuild the path from dir and the found file name alone.
// FIXED (was ORIGINAL QUIRK): always fall back to the plain name even if GetLocaleInfoA fails.
BOOL __cdecl FindLocalisedFile(LPCSTR dir, LPCSTR subDir, LPCSTR name, CString& path)
{
    if (dir == NULL) dir = "";
    if (subDir == NULL) subDir = "";
    if (name == NULL) name = "";
    char lang[4] = {0, 0, 0, 0};
    WIN32_FIND_DATAA data;
    HANDLE hFind;

    if (GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, lang, sizeof(lang)) != 0) {
        if (lang[0] != '\0' && lang[1] != '\0' && lang[2] != '\0') {
            path.Format("%s%s%c%c%c%s", dir, subDir, lang[0], lang[1], lang[2], name);
            hFind = FindFirstFileA(path, &data);
            if (hFind != INVALID_HANDLE_VALUE) {
                FindClose(hFind);
                return TRUE;
            }
        }

        if (lang[0] != '\0' && lang[1] != '\0') {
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
    }

    path.Format("%s%s%s", dir, subDir, name);
    hFind = FindFirstFileA(path, &data);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return TRUE;
    }
    return FALSE;
}
