// Creatures2.exe game log: saves and loads the creature register files ("cr_<moniker>") and appends the event
// lines of the text file "GameLog" (births, imports, name changes, exports, deaths, life stages).
// Class declaration: src/game_log.h.
// Expanded from IMPLEMENT_SERIAL(CGameLog, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040de40 scalar deleting destructor. Library code (afxtempl.h):
// 0x0040e210 CArray<DWORD, DWORD> destructor, inlined into the constructor / destructor of the class.
#include <windows.h>
#include <string.h>
#include "game_log.h"

// RE_CLASS(CGameLog)
// RE_HOOK(CreateObject, 0x0040d860)
// RE_HOOK(GetRuntimeClass, 0x0040d8c0)
// RE_HOOK(SetDirectory, 0x0040d8f0)
// RE_HOOK(MonikerString, 0x0040d9b0)
// RE_HOOK(Load, 0x0040da50)
// RE_HOOK(Save, 0x0040db70)
// RE_HOOK(Exists, 0x0040dcb0)
// RE_HOOK(CGameLog, 0x0040ddc0)
// RE_HOOK(~CGameLog, 0x0040de60)
// RE_HOOK(AppendLine, 0x0040e0d0)
// RE_HOOK(SaveBorn, 0x0040dee0)
// RE_HOOK(SaveImported, 0x0040df10)
// RE_HOOK(Update, 0x0040df40)

static const UINT MODE_NO_TRUNCATE = 0x2000;  // CFile::modeNoTruncate (missing from the stand-in mfc_min.h)
// CCreatureRegister::m_state values
static const int STATE_ALIVE = 0;
static const int STATE_DEAD = 1;
static const int STATE_EXPORTED = 2;  // the creature has been exported out of the world

static CRuntimeClass* __stdcall CGameLog_GetBaseClass()  // 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CGameLog::classCGameLog = {
    "CGameLog", sizeof(CGameLog), 1, &CGameLog::CreateObject, &CGameLog_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGameLog(RUNTIME_CLASS(CGameLog));

// Creates an empty game log (part of DECLARE_SERIAL).
// 0x0040d860
CObject* __stdcall CGameLog::CreateObject()
{
    return new CGameLog;
}

// Returns the class record (part of DECLARE_SERIAL).
// 0x0040d8c0
CRuntimeClass* CGameLog::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGameLog::classCGameLog;
}

// Sets the folder the records live in, adding a trailing backslash unless it already ends in '/' or '\\'.
// LOGIC NOTE: an empty name becomes "\\", the root of the current drive.
// 0x0040d8f0
void CGameLog::SetDirectory(LPCSTR directory)
{
    m_directory = directory;
    if (_mbscmp((const unsigned char*)(LPCSTR)m_directory.Right(1), (const unsigned char*)"/") != 0 &&
        _mbscmp((const unsigned char*)(LPCSTR)m_directory.Right(1), (const unsigned char*)"\\") != 0) {
        m_directory += '\\';
    }
}

// Turns a moniker (a creature's unique four-character id, stored as a number) back into its four characters.
// 0x0040d9b0
CString __cdecl CGameLog::MonikerString(DWORD moniker)
{
    // the four characters of the moniker, lowest byte first
    CString text;
    text += (char)moniker;
    text += (char)(moniker >> 8);
    text += (char)(moniker >> 16);
    text += (char)(moniker >> 24);
    return CString(text);
}

// Loads the record of creature `moniker` into `object` (normally a CCreatureRegister).
// LOGIC NOTE: a missing file makes the CFile constructor throw a CFileException; the callers catch it.
// 0x0040da50
void CGameLog::Load(DWORD moniker, CObject* object)
{
    CString unused;  // ORIGINAL QUIRK: an unused local of the original (constructed and destroyed only)
    CFile file(m_directory + "cr_" + MonikerString(moniker), CFile::modeRead);
    CArchive ar(&file, CArchive::load, 0x1000);
    object->Serialize(ar);
    ar.Close();
}

// Writes the creature's record to "cr_<moniker>", replacing any older one.
// 0x0040db70
void CGameLog::Save(CCreatureRegister* creature)
{
    CString path;
    path = m_directory + "cr_" + MonikerString(creature->m_value04);
    CFile file(path, CFile::modeCreate | CFile::modeWrite);
    CArchive ar(&file, CArchive::store, 0x1000);
    creature->Serialize(ar);
    ar.Close();
}

// Reports whether a record file exists (and can be opened) for `moniker`; moniker 0 never has one.
// 0x0040dcb0
BOOL CGameLog::Exists(DWORD moniker)
{
    CFile file;
    if (moniker != 0) {
        if (file.Open(m_directory + "cr_" + MonikerString(moniker), CFile::modeRead, NULL)) {
            file.Close();
            return TRUE;
        }
    }
    return FALSE;
}

// A new log has no folder yet; SetDirectory gives it one.
// 0x0040ddc0
CGameLog::CGameLog()
{
    m_directory.Empty();
    m_scanned = FALSE;
}

// Nothing to do by hand: the members' destructors free the folder name and the moniker array.
// 0x0040de60
CGameLog::~CGameLog()
{
}

// A creature was born: saves its first record and logs "B".
// 0x0040dee0
void CGameLog::SaveBorn(CCreatureRegister* creature)
{
    Save(creature);
    AppendLine(creature->m_value04, "B");
}

// A creature was imported into the world: saves its record and logs "I".
// 0x0040df10
void CGameLog::SaveImported(CCreatureRegister* creature)
{
    Save(creature);
    AppendLine(creature->m_value04, "I");
}

// Saves the creature's new record and logs what changed since the stored one: "N<name>" for a new name, "E" when a
// live creature was exported, "D" when it died, "A<stage>" when a live creature reached a new life stage.
// LOGIC NOTE: the old record must exist; if it does not, Load throws before anything is saved (callers catch it).
// 0x0040df40
void CGameLog::Update(CCreatureRegister* creature)
{
    CCreatureRegister old;
    CString name;
    CString line;

    Load(creature->m_value04, &old);
    Save(creature);
    name = (LPCSTR)creature->m_name;
    // names are compared ignoring case, so a change of capitals alone is not logged
    if (_mbsicmp((const unsigned char*)(LPCSTR)name, (const unsigned char*)(LPCSTR)old.m_name) != 0) {
        line.Format("N%s", (LPCSTR)name);
        AppendLine(creature->m_value04, line);
    }
    if (old.m_state == STATE_ALIVE && creature->m_state == STATE_EXPORTED) {
        AppendLine(creature->m_value04, "E");
    }
    if (old.m_state != STATE_DEAD && creature->m_state == STATE_DEAD) {
        AppendLine(creature->m_value04, "D");
    }
    if (creature->m_state == STATE_ALIVE && old.m_lifeStage != creature->m_lifeStage) {
        line.Format("A%d", creature->m_lifeStage);
        AppendLine(creature->m_value04, line);
    }
}

// Appends "<moniker>|<time>|<text>|" to the text file "GameLog", creating it if needed. The time is in seconds
// since 1970 (CTime). Failure to open the file is silently ignored.
// 0x0040e0d0
void CGameLog::AppendLine(DWORD moniker, LPCSTR text)
{
    CStdioFile file;
    CString path;
    CString line;
    CTime now = CTime::GetCurrentTime();
    line.Format("%s|%ld|%s|\n", (LPCSTR)MonikerString(moniker), (long)now.m_time, text);
    path = m_directory + "GameLog";
    if (file.Open(path, CFile::modeCreate | MODE_NO_TRUNCATE | CFile::typeText | CFile::modeWrite, NULL)) {
        file.Seek(0, CFile::end);
        file.WriteString(line);
        file.Close();
    }
}
