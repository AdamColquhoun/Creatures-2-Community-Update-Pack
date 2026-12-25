// HealthKit.exe medicine cabinet (the same code as BreedersKit.exe's): the COB files of the doctor's page's medicine
// directory and all their medicines (CDoctorsPage +0x140; CMedicineShelf shows m_medicines). Class declarations:
// src/medicine.h.
// Compiler-generated neighbour: the catch funclet 0x00405dc7 of AddFile.
#include <windows.h>
#include "medicine.h"
#include "kit.h"

// RE_CLASS(MedicineCabinet)
// RE_HOOK(MedicineCabinet, 0x00405b10)
// RE_HOOK(AddFile, 0x00405ba0)
// RE_HOOK(LoadDirectory, 0x00405e20)
// RE_HOOK(RemoveAll, 0x004060a0)
// RE_HOOK(~MedicineCabinet, 0x00407b50)

enum {
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_ERROR_FINDING_COB_FILES = 0x18fe,  // "Error while looking for cob files"
};
enum { kGrowBy = 20 };

// Empty cabinet; both arrays grow 20 entries at a time.
// 0x00405b10
MedicineCabinet::MedicineCabinet()
{
    m_medicines.SetSize(0, kGrowBy);
    m_cobFiles.SetSize(0, kGrowBy);
}

// 0x00407b50: inline in the original (an out-of-line copy for CDoctorsPage's constructor unwinding; its destructor
// inlines it)
MedicineCabinet::~MedicineCabinet()
{
    RemoveAll();
}

// Adds one COB file and its medicines.
// 0x00405ba0: reads one COB file; its medicines are added after the others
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
// 0x00405e20
// ORIGINAL QUIRK: the second parameter is never read (the doctor's page passes 0)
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

    DWORD lastError = GetLastError();
    // FIXED (was ORIGINAL BUG): always close the search handle and catch per-file COB errors so remaining files still load
    FindClose(search);
    if (lastError != ERROR_NO_MORE_FILES)
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_FINDING_COB_FILES));
    }
}

// Empties the cabinet, deleting the COB files (and with them their medicines).
// 0x004060a0
void MedicineCabinet::RemoveAll()
{
    m_medicines.RemoveAll();
    for (int i = 0; i < m_cobFiles.GetSize(); i++)
        delete m_cobFiles[i];
    m_cobFiles.RemoveAll();
}
