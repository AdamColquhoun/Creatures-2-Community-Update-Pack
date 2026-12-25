// OwnerKit.exe game log (the game's own class, as in Creatures2.exe and ChroniclesKit.exe): the folder of creature
// register files, which the kit lists and reads to fill its pages. Class declaration: src/game_log.h.
// Expanded from IMPLEMENT_SERIAL(CGameLog, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404df0 scalar deleting destructor. Library code (afxtempl.h):
// 0x00405120 CArray<DWORD, DWORD> destructor, inlined into the constructor / destructor of the class.
#include <windows.h>
#include <string.h>
#include "game_log.h"

// RE_CLASS(CGameLog)
// RE_HOOK(CreateObject, 0x004048f0)
// RE_HOOK(GetRuntimeClass, 0x00404960)
// RE_HOOK(SetDirectory, 0x00404990)  // the same code as ChroniclesKit.exe's 0x004046f0
// RE_HOOK(MonikerString, 0x00404aa0)
// RE_HOOK(Load, 0x00404b40)
// (not paired in OwnerKit.exe: Save, Creatures2.exe 0x0040db70)
// RE_HOOK(Exists, 0x00404c60)
// RE_HOOK(CGameLog, 0x00404d70)
// RE_HOOK(~CGameLog, 0x00404e10)
// RE_HOOK(Scan, 0x00404e90)  // the same code as ChroniclesKit.exe's 0x00404ae0
// RE_HOOK(_GetBaseClass, 0x00404950)  // from ChroniclesKit.exe
// RE_HOOK(Clear, 0x00404f90)  // from ChroniclesKit.exe
// RE_HOOK(GetCount, 0x00404fc0)  // from ChroniclesKit.exe
// RE_HOOK(GetMoniker, 0x00404fd0)  // from ChroniclesKit.exe
// (not paired in OwnerKit.exe: AppendLine, Creatures2.exe 0x0040e0d0)
// (not paired in OwnerKit.exe: SaveBorn, Creatures2.exe 0x0040dee0)
// (not paired in OwnerKit.exe: SaveImported, Creatures2.exe 0x0040df10)
// (not paired in OwnerKit.exe: Update, Creatures2.exe 0x0040df40)

static const char kRegisterPattern[] = "cr_????";  // FindFirstFile pattern of the register files
static const int kRegisterPrefixLength = 3;          // strlen("cr_")
static const int kMonikerGrowBy = 100;               // Scan's m_monikers grow-by

const CRuntimeClass CGameLog::classCGameLog = {
    "CGameLog", sizeof(CGameLog), 1, &CGameLog::CreateObject, &CGameLog::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGameLog(RUNTIME_CLASS(CGameLog));

// MFC factory (IMPLEMENT_SERIAL).
// 0x004048f0
CObject* __stdcall CGameLog::CreateObject()
{
    return new CGameLog;
}

// MFC runtime-class boilerplate: base class is CObject.
// 0x00404950
CRuntimeClass* __stdcall CGameLog::_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x00404960
CRuntimeClass* CGameLog::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGameLog::classCGameLog;
}

// Sets the folder that holds the register files.
// 0x00404990: the directory always ends in a path separator afterwards
void CGameLog::SetDirectory(LPCSTR directory)
{
    if (directory == NULL)
        return;
    m_directory = directory;
    if (strcmp(m_directory.Right(1), "/") != 0 && strcmp(m_directory.Right(1), "\\") != 0)
        m_directory += '\\';
}

// Turns a moniker (four characters packed into a DWORD) back into its four-letter text.
// 0x00404aa0
CString __cdecl CGameLog::MonikerString(DWORD moniker)
{
    CString local;
    local += (char)moniker;
    local += (char)(moniker >> 8);
    local += (char)(moniker >> 16);
    local += (char)(moniker >> 24);
    return CString(local);
}

// Reads one creature's register file into `object`; a missing file throws CFileException.
// 0x00404b40
void CGameLog::Load(DWORD moniker, CObject* object)
{
    if (object == NULL)
        return;
    // FIXED (was ORIGINAL QUIRK): removed unused local CString.
    CFile file(m_directory + "cr_" + MonikerString(moniker), CFile::modeRead);
    CArchive ar(&file, CArchive::load, 0x1000);
    object->Serialize(ar);
    ar.Close();
}

// TRUE if a register file exists for this moniker (0 = no creature).
// 0x00404c60
BOOL CGameLog::Exists(DWORD moniker)
{
    CFile file;
    if (moniker != 0) {
        if (file.Open(m_directory + "cr_" + MonikerString(moniker), 0, NULL)) {
            file.Close();
            return TRUE;
        }
    }
    return FALSE;
}

// An empty log; Scan() fills it.
// 0x00404d70
CGameLog::CGameLog()
{
    m_directory.Empty();
    m_scanned = FALSE;
}

// Members clean themselves up.
// 0x00404e10
CGameLog::~CGameLog()
{
}

// Builds the list of creatures that have a register file.
// 0x00404e90: lists the monikers of the register files ("cr_" + four characters) in the directory. m_scanned stays FALSE
// only when the search fails for a reason other than "no such file".
void CGameLog::Scan()
{
    if (m_scanned)
        Clear();
    m_monikers.SetSize(0, kMonikerGrowBy);

    WIN32_FIND_DATA found;
    HANDLE search = FindFirstFile(m_directory + kRegisterPattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        if (GetLastError() == ERROR_FILE_NOT_FOUND)
            m_scanned = TRUE;
        return;
    }

    do {
        if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            // the four characters after "cr_", the first in the lowest byte (as MonikerString writes them)
            // FIXED (was ORIGINAL QUIRK): require an exact 7-char "cr_XXXX" filename so shorter names are skipped, and cast chars to BYTE to avoid sign-extension.
            if (strlen(found.cFileName) == (size_t)(kRegisterPrefixLength + 4)) {
                const char* name = found.cFileName + kRegisterPrefixLength;
                DWORD moniker = (DWORD)(BYTE)name[3];
                moniker = (moniker << 8) | (DWORD)(BYTE)name[2];
                moniker = (moniker << 8) | (DWORD)(BYTE)name[1];
                moniker = (moniker << 8) | (DWORD)(BYTE)name[0];
                m_monikers.Add(moniker);
            }
        }
    } while (FindNextFile(search, &found));

    FindClose(search);
    m_scanned = TRUE;
}

// Empties the moniker list.
// 0x00404f90
void CGameLog::Clear()
{
    m_monikers.RemoveAll();
    m_scanned = FALSE;
}

// Number of monikers found by Scan.
// 0x00404fc0
int CGameLog::GetCount()
{
    return m_monikers.m_nSize;
}

// The moniker at `index` (no range check).
// 0x00404fd0
DWORD CGameLog::GetMoniker(int index)
{
    if (index < 0 || index >= m_monikers.m_nSize)
        return 0;
    return m_monikers.m_pData[index];
}

