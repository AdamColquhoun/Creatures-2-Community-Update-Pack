// InjectorKit.exe agent list ("medicine cabinet", the same code as BreedersKit.exe's): the COB files of the game's Objects
// directory and all their agents (CInjectorSheet +0xd4c; in HealthKit.exe the doctor's page's medicines,
// CDoctorsPage +0x140, shown by CMedicineShelf). Class declarations: src/medicine.h.
// Compiler-generated neighbour: the catch funclet 0x00405387 of AddFile.
#include <windows.h>
#include "medicine.h"
#include "kit.h"

// RE_CLASS(MedicineCabinet)
// RE_HOOK(MedicineCabinet, 0x004050d0)
// RE_HOOK(AddFile, 0x00405160)
// RE_HOOK(LoadDirectory, 0x004053e0)
// RE_HOOK(RemoveAll, 0x00405660)
// RE_HOOK(~MedicineCabinet, 0x00408850)  // from HealthKit.exe

enum {
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_ERROR_FINDING_COB_FILES = 0x18fe,  // "Error while looking for cob files"
};
enum { kGrowBy = 20 };

// An empty cabinet; both lists grow 20 at a time.
// 0x004050d0
MedicineCabinet::MedicineCabinet()
{
    m_medicines.SetSize(0, kGrowBy);
    m_cobFiles.SetSize(0, kGrowBy);
}

// Adds one COB file and its agents; throws CKitException if the file cannot be read.
// 0x00405160: reads one COB file; its medicines are added after the others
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

// Adds every *.cob file in a directory.
// 0x004053e0
// ORIGINAL QUIRK: the second parameter is never read (every caller passes 0)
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
            // FIXED (was ORIGINAL BUG): catch per-file errors so one bad COB file does not abort loading or leak `search`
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
    // FIXED (was ORIGINAL BUG): close the search handle before throwing on search failure
    FindClose(search);
    if (lastError != ERROR_NO_MORE_FILES)
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_FINDING_COB_FILES));
    }
}

// Empties the cabinet, freeing every COB file and with them their agents.
// 0x00405660
void MedicineCabinet::RemoveAll()
{
    m_medicines.RemoveAll();
    for (int i = 0; i < m_cobFiles.GetSize(); i++)
        delete m_cobFiles[i];
    m_cobFiles.RemoveAll();
}

// Frees everything in the cabinet.
// 0x00408850: inline in the original (an out-of-line copy for the owner's constructor unwinding, as for HealthKit.exe's
// CDoctorsPage; the owner's destructor inlines it)
MedicineCabinet::~MedicineCabinet()
{
    RemoveAll();
}
