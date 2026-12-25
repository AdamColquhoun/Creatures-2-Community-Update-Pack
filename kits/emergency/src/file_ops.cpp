// Emergency.exe file helpers: copy or delete every file matching a wildcard pattern in a directory. Free __cdecl
// functions the main dialog's restore / new-world handlers call with a directory (ending in '\'), a pattern and, for
// CopyFiles, a destination directory.
// DeleteFiles is Launcher.exe's DeleteFiles 0x00401c20 (= Creatures2.exe's SFCDoc::DeleteFiles 0x0044faa0) compiled
// with a different frame setup (push ecx + sub esp, 0x14c against sub esp, 0x150): same calls, same catch
// (CFileException*, FuncInfo 0x00404b00, handler 0x00402b4d). CopyFiles has no relative; its FuncInfo 0x00404a90 has one
// try block (state 3, the CopyFileA call) with an unnamed catch (CFileException*) (handler 0x00402a4e).
// 0x00402a63 / 0x00402b62 are not functions: they are the labels after each try block, where the normal path and the
// catch continuation meet.
#include <windows.h>
#include "mfc_app.h"

// RE_HOOK(CopyFiles, 0x00402990)
// RE_HOOK(DeleteFiles, 0x00402ac0)

// Copies every file of sourceDirectory that matches pattern into destinationDirectory, overwriting existing files.
// 0x00402990
BOOL __cdecl CopyFiles(LPCSTR sourceDirectory, LPCSTR destinationDirectory, LPCSTR pattern)
{
    if (sourceDirectory == NULL || destinationDirectory == NULL || pattern == NULL)
        return FALSE;
    BOOL result = TRUE;
    CString search(sourceDirectory);
    search += pattern;
    WIN32_FIND_DATA found;
    HANDLE find = FindFirstFile(search, &found);
    if (find != INVALID_HANDLE_VALUE) {
        try {
            do {
                if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    continue;
                CString source(sourceDirectory);
                source += found.cFileName;
                CString destination(destinationDirectory);
                destination += found.cFileName;
                // FIXED (was ORIGINAL BUG): check CopyFile's return value so failed copies return FALSE
                // FIXED (was ORIGINAL QUIRK): removed dead catch (CFileException*) around non-throwing Win32 CopyFile
                if (!CopyFile(source, destination, FALSE))
                    result = FALSE;
            } while (FindNextFile(find, &found));
        } catch (...) {
            FindClose(find);
            throw;
        }
        FindClose(find);
    }
    return result;
}

// Removes every file of directory that matches pattern.
// 0x00402ac0
void __cdecl DeleteFiles(LPCSTR directory, LPCSTR pattern)
{
    if (directory == NULL || pattern == NULL)
        return;
    CString search(directory);
    search += pattern;
    WIN32_FIND_DATA found;
    HANDLE find = FindFirstFile(search, &found);
    if (find == INVALID_HANDLE_VALUE)
        return;
    try {
        do {
            if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            CString path(directory);
            path += found.cFileName;
            // FIXED (was ORIGINAL BUG): outer try/catch(...) closes find if any unexpected exception is thrown
            try {
                CFile::Remove(path);
            } catch (CFileException* e) {
                // FIXED (was ORIGINAL BUG): delete the caught MFC exception to prevent leaking it
                e->ReportError(MB_OK, 0);
                e->Delete();
            }
        } while (FindNextFile(find, &found));
    } catch (...) {
        FindClose(find);
        throw;
    }
    FindClose(find);
}
