// BreedersKit.exe medicine cabinet (shared with HealthKit.exe): the COB files of one directory and all their medicines;
// here the aphrodisiac page's (CAphrodisiacPage +0x40c; HealthKit's CDoctorsPage +0x140). CMedicineShelf shows
// m_medicines. Class declarations: src/medicine.h. Compiler-generated neighbour: the catch funclet 0x00406527 of AddFile.
#include <windows.h>
#include "medicine.h"
#include "kit.h"

// RE_CLASS(MedicineCabinet)
// RE_HOOK(MedicineCabinet, 0x00406270)
// RE_HOOK(AddFile, 0x00406300)
// RE_HOOK(LoadDirectory, 0x00406580)
// RE_HOOK(RemoveAll, 0x00406800)
// (not paired in BreedersKit.exe: ~MedicineCabinet, HealthKit.exe 0x00407b50)

enum {
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_ERROR_FINDING_COB_FILES = 0x18fe,  // "Error while looking for cob files"
};
enum { kGrowBy = 20 };

// Empty cabinet; both arrays grow 20 entries at a time.
// 0x00406270
MedicineCabinet::MedicineCabinet()
{
    m_medicines.SetSize(0, kGrowBy);
    m_cobFiles.SetSize(0, kGrowBy);
}

// Adds one COB file and its medicines.
// 0x00406300: reads one COB file; its medicines are added after the others
void MedicineCabinet::AddFile(LPCSTR path)
{
    CobFile* file = NULL;
    try
    {
        file = new CobFile(path);
        m_cobFiles.Add(file);
        CobFile* added = file;
        file = NULL;
        for (int i = 0; i < added->m_medicines.GetSize(); i++)
            m_medicines.Add(added->m_medicines[i]);
    }
    catch (CMemoryException* e)
    {
        delete file;
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    }
}

// Loads every *.cob file of a directory (subdirectories skipped).
// 0x00406580
// ORIGINAL QUIRK: the second parameter is never read (the aphrodisiac page passes 0)
void MedicineCabinet::LoadDirectory(LPCSTR directory, int unused)
{
    CString file;
    CString path;
    path = directory;
    if (path.Right(1) != "\\" && path.Right(1) != "/")
        path += '\\';

    WIN32_FIND_DATA found;
    HANDLE search = FindFirstFile(path + '*', &found);
    if (search == INVALID_HANDLE_VALUE)
        return;

    // FIXED (was ORIGINAL BUG): always close the search handle on error and report bad COB files without aborting the loop
    try
    {
        do
        {
            if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            file = found.cFileName;
            if (_stricmp(file.Right(4), ".cob") == 0)
            {
                try
                {
                    AddFile(path + file);
                }
                catch (CKitException e)
                {
                    e.Show();
                }
            }
        } while (FindNextFile(search, &found));
    }
    catch (...)
    {
        FindClose(search);
        throw;
    }

    DWORD lastError = GetLastError();
    FindClose(search);
    if (lastError != ERROR_NO_MORE_FILES)
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_FINDING_COB_FILES));
    }
}

// Empties the cabinet, deleting the COB files (and with them their medicines).
// 0x00406800
void MedicineCabinet::RemoveAll()
{
    m_medicines.RemoveAll();
    for (int i = 0; i < m_cobFiles.GetSize(); i++)
        delete m_cobFiles[i];
    m_cobFiles.RemoveAll();
}

