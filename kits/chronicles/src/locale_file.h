// Declaration of FindLocalisedFile (src/locale_file.cpp): picks the language-specific copy of a
// data file, such as a help or text file, for ChroniclesKit.exe. Shared library code, the same as in the other kits.
#pragma once
#include "mfc_app.h"

// 0x00406950: finds the localised variant of dir + subDir + <lang> + name using the user's
// 3-letter language abbreviation (LOCALE_SABBREVLANGNAME); returns FALSE if none exists.
BOOL __cdecl FindLocalisedFile(LPCSTR dir, LPCSTR subDir, LPCSTR name, CString& path);
