// NeuroscienceKit.exe: declaration of FindLocalisedFile (src/locale_file.cpp), the shared language-specific file lookup.
#pragma once
#include "mfc_app.h"

// 0x00408ab0: finds the localised variant of dir + subDir + <lang> + name using the user's
// 3-letter language abbreviation (LOCALE_SABBREVLANGNAME); returns FALSE if none exists.
BOOL __cdecl FindLocalisedFile(LPCSTR dir, LPCSTR subDir, LPCSTR name, CString& path);
