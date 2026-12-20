// ObservationKit.exe: declaration of FindLocalisedFile (src/locale_file.cpp), which finds the copy of a data or help
// file that matches the user's language.
#pragma once
#include "mfc_app.h"

// 0x00407450: finds the localised variant of dir + subDir + <lang> + name using the user's
// 3-letter language abbreviation (LOCALE_SABBREVLANGNAME); returns FALSE if none exists.
BOOL __cdecl FindLocalisedFile(LPCSTR dir, LPCSTR subDir, LPCSTR name, CString& path);
