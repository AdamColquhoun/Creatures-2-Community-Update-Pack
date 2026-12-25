// GraveyardKit.exe: the game log, the folder of per-creature register files the Graveyard reads
// its dead creatures from. Same code as OwnerKit.exe. Class declaration: src/game_log.h.
// Expanded from IMPLEMENT_SERIAL(CGameLog, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404a10 scalar deleting destructor. Library code (afxtempl.h):
// 0x00404d40 CArray<DWORD, DWORD> destructor, inlined into the constructor / destructor of the class.
#include <windows.h>
#include <string.h>
#include "game_log.h"
#include "creature_register.h"

// RE_CLASS(CGameLog)
// RE_HOOK(CreateObject, 0x004043d0)
// RE_HOOK(GetRuntimeClass, 0x00404440)
// RE_HOOK(SetDirectory, 0x00404470)  // the same code as ChroniclesKit.exe's 0x004046f0
// RE_HOOK(MonikerString, 0x00404580)
// RE_HOOK(Load, 0x00404620)
// RE_HOOK(Exists, 0x00404880)
// RE_HOOK(CGameLog, 0x00404990)
// RE_HOOK(~CGameLog, 0x00404a30)
// RE_HOOK(Scan, 0x00404ab0)  // the same code as ChroniclesKit.exe's 0x00404ae0
// RE_HOOK(_GetBaseClass, 0x00404430)
// RE_HOOK(Clear, 0x00404bb0)
// RE_HOOK(GetCount, 0x00404be0)
// RE_HOOK(GetMoniker, 0x00404bf0)
// RE_HOOK(Save, 0x00404740)  // from Creatures2.exe
// (not paired in GraveyardKit.exe: AppendLine, Creatures2.exe 0x0040e0d0)
// (not paired in GraveyardKit.exe: SaveBorn, Creatures2.exe 0x0040dee0)
// (not paired in GraveyardKit.exe: SaveImported, Creatures2.exe 0x0040df10)
// (not paired in GraveyardKit.exe: Update, Creatures2.exe 0x0040df40)

static const char kRegisterPattern[] = "cr_????";  // FindFirstFile pattern of the register files
static const int kRegisterPrefixLength = 3;          // strlen("cr_")
static const int kMonikerGrowBy = 100;               // Scan's m_monikers grow-by

const CRuntimeClass CGameLog::classCGameLog = {
    "CGameLog", sizeof(CGameLog), 1, &CGameLog::CreateObject, &CGameLog::_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGameLog(RUNTIME_CLASS(CGameLog));

// MFC factory (IMPLEMENT_SERIAL).
// 0x004043d0
CObject* __stdcall CGameLog::CreateObject()
{
    return new CGameLog;
}

// MFC runtime-class boilerplate: base class is CObject.
// 0x00404430
CRuntimeClass* __stdcall CGameLog::_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x00404440
CRuntimeClass* CGameLog::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGameLog::classCGameLog;
}

// Sets the folder that holds the register files.
// 0x00404470: the directory always ends in a path separator afterwards
void CGameLog::SetDirectory(LPCSTR directory)
{
    m_directory = (directory != NULL) ? directory : "";
    if (strcmp(m_directory.Right(1), "/") != 0 && strcmp(m_directory.Right(1), "\\") != 0)
        m_directory += '\\';
}

// Turns a moniker (four characters packed into a DWORD) back into its four-letter text.
// 0x00404580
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
// 0x00404620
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

// Writes a creature's register file.
// 0x00404740: writes the creature's register file "<directory>cr_<moniker>" (created / truncated) through a storing
// CArchive; a CFileException passes on. Ported from Creatures2.exe's 0x0040db70 (identical bytes);
// the c2_log test suite's Save scenarios are bound to 0x00404740.
void CGameLog::Save(CCreatureRegister* creature)
{
    if (creature == NULL)
        return;
    CString path;
    path = m_directory + "cr_" + MonikerString(creature->m_value04);
    CFile file(path, CFile::modeCreate | CFile::modeWrite);
    CArchive ar(&file, CArchive::store, 0x1000);
    creature->Serialize(ar);
    ar.Close();
}

// TRUE if a register file exists for this moniker (0 = no creature).
// 0x00404880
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
// 0x00404990
CGameLog::CGameLog()
{
    m_directory.Empty();
    m_scanned = FALSE;
}

// Members clean themselves up.
// 0x00404a30
CGameLog::~CGameLog()
{
}

// Builds the list of creatures that have a register file.
// 0x00404ab0: lists the monikers of the register files ("cr_" + four characters) in the directory. m_scanned stays FALSE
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
    } catch (...) {
        FindClose(search);
        throw;
    }

    FindClose(search);
    m_scanned = TRUE;
}

// Empties the moniker list.
// 0x00404bb0
void CGameLog::Clear()
{
    m_monikers.RemoveAll();
    m_scanned = FALSE;
}

// Number of monikers found by Scan.
// 0x00404be0
int CGameLog::GetCount()
{
    return m_monikers.m_nSize;
}

// The moniker at `index` (returns 0 if out of range).
// 0x00404bf0
DWORD CGameLog::GetMoniker(int index)
{
    if (index < 0 || index >= m_monikers.m_nSize)
        return 0;
    return m_monikers.m_pData[index];
}
