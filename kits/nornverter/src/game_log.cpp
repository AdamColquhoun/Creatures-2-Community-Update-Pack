// NornVerter.exe's copy of the Creatures2.exe game log (the creature register directory and event log); only the
// constructor, destructor and serialization plumbing are linked. Class declaration: src/game_log.h.
// Expanded from IMPLEMENT_SERIAL(CGameLog, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: Creatures2.exe 0x0040de40 scalar deleting destructor. Library code (afxtempl.h):
// Creatures2.exe 0x0040e210 CArray<DWORD, DWORD> destructor, inlined into the constructor / destructor of the class.
#include <windows.h>
#include <string.h>
#include "game_log.h"

// RE_CLASS(CGameLog)
// RE_HOOK(CreateObject, 0x004046d0)
// RE_HOOK(GetRuntimeClass, 0x00404730)
// (not linked into NornVerter.exe: SetDirectory, Creatures2.exe 0x0040d8f0)
// (not linked into NornVerter.exe: MonikerString, Creatures2.exe 0x0040d9b0)
// (not linked into NornVerter.exe: Load, Creatures2.exe 0x0040da50)
// (not linked into NornVerter.exe: Save, Creatures2.exe 0x0040db70)
// (not linked into NornVerter.exe: Exists, Creatures2.exe 0x0040dcb0)
// RE_HOOK(CGameLog, 0x00404760)
// RE_HOOK(~CGameLog, 0x00404800)
// (not linked into NornVerter.exe: AppendLine, Creatures2.exe 0x0040e0d0)
// (not linked into NornVerter.exe: SaveBorn, Creatures2.exe 0x0040dee0)
// (not linked into NornVerter.exe: SaveImported, Creatures2.exe 0x0040df10)
// (not linked into NornVerter.exe: Update, Creatures2.exe 0x0040df40)

static CRuntimeClass* __stdcall CGameLog_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CGameLog::classCGameLog = {
    "CGameLog", sizeof(CGameLog), 1, &CGameLog::CreateObject, &CGameLog_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGameLog(RUNTIME_CLASS(CGameLog));

// MFC factory used when a game log is read from an archive.
// 0x004046d0
CObject* __stdcall CGameLog::CreateObject()
{
    return new CGameLog;
}

// Returns the CGameLog runtime class.
// 0x00404730
CRuntimeClass* CGameLog::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGameLog::classCGameLog;
}

// Starts with no directory and nothing scanned.
// 0x00404760
CGameLog::CGameLog()
{
    m_directory.Empty();
    m_scanned = FALSE;
}

// Nothing to free beyond the members' own destructors.
// 0x00404800
CGameLog::~CGameLog()
{
}

