// ChroniclesKit.exe game log: finds and loads the creature register files. Class declaration: src/game_log.h.
// Expanded from IMPLEMENT_SERIAL(CGameLog, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404a40 scalar deleting destructor,
// 0x004046e0 dynamic initializer of _init_CGameLog (AFX_CLASSINIT -> AfxClassInit).
// Library code (MFC afxtempl.h CArray<DWORD, DWORD>, modelled in src/mfc_min.h): 0x00404c30 SetSize,
// 0x00404d70 destructor, 0x00404f60 its scalar deleting destructor, 0x00404dd0 Serialize.
// _GetBaseClass (0x004046b0) is shared by identical-code folding with CCreatureRegister::_GetBaseClass
// (both return RUNTIME_CLASS(CObject)).
#include <windows.h>
#include "game_log.h"

// RE_CLASS(CGameLog)
// RE_HOOK(CreateObject, 0x00404650)
// RE_HOOK(_GetBaseClass, 0x004046b0)
// RE_HOOK(GetRuntimeClass, 0x004046c0)
// RE_HOOK(SetDirectory, 0x004046f0)
// RE_HOOK(MonikerString, 0x00404800)
// RE_HOOK(Load, 0x004048a0)
// RE_HOOK(CGameLog, 0x004049c0)
// RE_HOOK(~CGameLog, 0x00404a60)
// RE_HOOK(Scan, 0x00404ae0)
// RE_HOOK(Clear, 0x00404be0)
// RE_HOOK(GetCount, 0x00404c10)
// RE_HOOK(GetMoniker, 0x00404c20)

// Register files are "cr_" followed by the creature's four-character moniker.
static const char kRegisterPrefix[] = "cr_";
static const char kRegisterPattern[] = "cr_????";
static const int kRegisterPrefixLength = sizeof(kRegisterPrefix) - 1;
static const int kMonikerGrowBy = 100;  // Scan grows the moniker list 100 entries at a time

const CRuntimeClass CGameLog::classCGameLog = {
    "CGameLog", sizeof(CGameLog), 1, &CGameLog::CreateObject, &CGameLog::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGameLog(RUNTIME_CLASS(CGameLog));

// MFC factory for archive loading.
// 0x00404650
CObject* __stdcall CGameLog::CreateObject()
{
    return new CGameLog;
}

// The base class record (CObject); shared with CCreatureRegister by code folding.
// 0x004046b0
CRuntimeClass* __stdcall CGameLog::_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

// Returns the class record for MFC run-time type checks.
// 0x004046c0
CRuntimeClass* CGameLog::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CGameLog);
}

// Sets the log folder, adding a trailing backslash if it has no slash at the end.
// 0x004046f0
void CGameLog::SetDirectory(LPCSTR directory)
{
    m_directory = (directory != NULL) ? directory : "";
    if (strcmp(m_directory.Right(1), "/") != 0 && strcmp(m_directory.Right(1), "\\") != 0)
        m_directory += '\\';
}

// Turns a moniker number back into its four-letter text, as used in the file name.
// 0x00404800: the moniker's four characters, the lowest byte first
CString __cdecl CGameLog::MonikerString(DWORD moniker)
{
    CString name;
    name += (char)moniker;
    name += (char)(moniker >> 8);
    name += (char)(moniker >> 16);
    name += (char)(moniker >> 24);
    return CString(name);  // MSVC 5 has no NRVO: a copy for the return value, then ~name (F14 / F23)
}

// Loads one creature's register file into `object`; CFile throws if the file cannot be opened.
// 0x004048a0
void CGameLog::Load(DWORD moniker, CObject* object)
{
    if (object == NULL)
        return;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local
    CFile file(m_directory + kRegisterPrefix + MonikerString(moniker), CFile::modeRead);
    CArchive ar(&file, CArchive::load, 0x1000);
    object->Serialize(ar);
    ar.Close();
}

// An empty log with no folder set and nothing scanned.
// 0x004049c0
CGameLog::CGameLog()
{
    // FIXED (was ORIGINAL QUIRK): removed redundant m_directory.Empty() on freshly default-constructed CString
    m_scanned = FALSE;
}

// Nothing to free beyond the members.
// 0x00404a60
CGameLog::~CGameLog()
{
}

// Rebuilds the list of creatures that have register files.
// 0x00404ae0: lists the monikers of the register files ("cr_" + four characters) in the directory. m_scanned stays FALSE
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

    try {
        do {
            if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                strlen(found.cFileName) >= (size_t)(kRegisterPrefixLength + 4)) {
                // the four characters after "cr_", the first in the lowest byte (as MonikerString writes them)
                const char* name = found.cFileName + kRegisterPrefixLength;
                // FIXED (was ORIGINAL QUIRK): cast chars to BYTE before widening so bytes >= 0x80 are not sign-extended
                DWORD moniker = (DWORD)(BYTE)name[3];
                moniker = (moniker << 8) | (DWORD)(BYTE)name[2];
                moniker = (moniker << 8) | (DWORD)(BYTE)name[1];
                moniker = (moniker << 8) | (DWORD)(BYTE)name[0];
                m_monikers.Add(moniker);
            }
        } while (FindNextFile(search, &found));
    } catch (...) {
        FindClose(search);
        throw;
    }

    FindClose(search);
    m_scanned = TRUE;
}

// Forgets the scanned list.
// 0x00404be0
void CGameLog::Clear()
{
    m_monikers.RemoveAll();
    m_scanned = FALSE;
}

// Number of creatures found by Scan.
// 0x00404c10
int CGameLog::GetCount()
{
    return m_monikers.m_nSize;
}

// Moniker of the index-th creature found (no range check).
// 0x00404c20
DWORD CGameLog::GetMoniker(int index)
{
    if (index < 0 || index >= m_monikers.m_nSize)
        return 0;
    return m_monikers.m_pData[index];
}
