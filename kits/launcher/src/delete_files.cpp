// Launcher.exe DeleteFiles: removes every file of a directory that matches a wildcard pattern. The World Switcher's
// DeleteWorldFiles (0x00406c20) calls it eleven times when a world is removed
// (most of the directories are built from m_mainDirectory, this +0x654). The same body is Creatures2.exe's
// SFCDoc::DeleteFiles (0x0044faa0, byte-identical); here it is a free __cdecl function (no `this`, plain `ret`).
// It was verified against Launcher.exe alone.
// 0x00401cc1 is not a function: it is the label after the try block, where the normal path (jmp at 0x00401caa) and the
// catch continuation (0x00401cbe: mov esi, [ebp-0x18]) meet; Ghidra split it off because both reach it by jumps.
#include <windows.h>
#include "mfc_app.h"

// RE_HOOK(DeleteFiles, 0x00401c20)

// Deletes every file matching directory + pattern; directory must end in a backslash.
// 0x00401c20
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
