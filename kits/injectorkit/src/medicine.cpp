// InjectorKit.exe agents ("medicines", the name from HealthKit.exe's doctor's page; the same code as BreedersKit.exe's
// plus the InjectorKit-only members below): one agent of a COB file, its scripts and the files it needs. Class
// declarations: src/medicine.h. Compiler-generated neighbours: 0x00406020 (MedicineDependency's
// implicit constructor), 0x00401ca0 (CStringArray::GetAt), 0x00406bb0 / 0x00406ba0 (CTime / CTimeSpan operators).
#include <windows.h>
#include <string.h>
#include "medicine.h"
#include "game_link.h"
#include "kit.h"

// RE_CLASS(Medicine)
// RE_HOOK(~Medicine, 0x00405ed0)
// RE_HOOK(Medicine, 0x00405f70)
// RE_HOOK(IsAvailable, 0x00406030)
// RE_HOOK(Load, 0x004060a0)
// RE_HOOK(GetTimeRemaining, 0x00406330)
// RE_HOOK(Use, 0x00406390)
// RE_HOOK(GetEventScript, 0x00406420)
// RE_HOOK(Save, 0x00406450)
// InjectorKit.exe only (called by CInjectorPage::OnInject / OnRemove):
// RE_HOOK(GetDependency, 0x00406070)
// RE_HOOK(Remove, 0x00406590)
// RE_HOOK(InstallDependencies, 0x00406640)
// RE_HOOK(FindAttachment, 0x004068f0)

enum {
    IDS_ERROR_WRITING_FILE = 0x18c9,       // "Error writing to file "%s""
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_BAD_AGENT_BLOCK = 0x18ff,          // "Error: unexpected file format"
    IDS_MISSING_FILE = 0x1900,             // "A required file is missing: "%s""
};
// sent for every sprite file extracted: the game converts it to its display's pixel format
static const char kConvertMacro[] = "inst,sys: conv %c%c%c%c 0,endm";
enum { kMinAgentBlockSize = 0x2a };      // the header, four empty strings, two empty lists and an empty picture

// Nothing to do by hand: the strings, the script array and the sprite free themselves.
// 0x00405ed0
Medicine::~Medicine()
{
}

// An empty agent with no doses and no file.
// 0x00405f70
Medicine::Medicine()
{
    m_changed = FALSE;
    m_cob = NULL;
    m_blockOffset = 0;
    m_dosesLeft = 0;
    m_eventScriptCount = 0;
    m_dependencyCount = 0;
}

// TRUE when a dose is left and the reuse wait has passed.
// 0x00406030
BOOL Medicine::IsAvailable()
{
    if (m_dosesLeft == 0)
        return FALSE;
    if (GetTimeRemaining() != CTimeSpan(0))
        return FALSE;
    return TRUE;
}

// Copies out the name and type of one of the files the agent needs.
// 0x00406070
void Medicine::GetDependency(int index, CString& name, UINT& type)
{
    if (index < 0 || index >= m_dependencyCount)
    {
        name.Empty();
        type = 0;
        return;
    }
    name = m_dependencies[index].m_name;
    type = m_dependencies[index].m_type;
}

static void ReadBoundedString(const BYTE*& p, const BYTE* end, CString& out)
{
    if (p >= end)
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
    }
    const void* nul = memchr(p, '\0', (size_t)(end - p));
    if (nul == NULL)
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
    }
    out = (LPCSTR)p;
    p = (const BYTE*)nul + 1;
}

static WORD ReadBoundedWord(const BYTE*& p, const BYTE* end)
{
    if ((size_t)(end - p) < sizeof(WORD))
    {
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
    }
    WORD value = *(const WORD*)p;
    p += sizeof(WORD);
    return value;
}

// Reads one agent from its block in a COB file; throws CKitException on a short block or when out of memory.
// 0x004060a0: parses an "agnt" block (CobAgentHeader, then the strings, the event scripts, the dependencies and the
// thumbnail: width, height, 16-bit pixels)
void Medicine::Load(const BYTE* data, UINT size, CobFile* cob, DWORD blockOffset)
{
    m_cob = cob;
    try
    {
        m_blockOffset = blockOffset;
        // FIXED (was ORIGINAL BUG): bounds-check all strings, counts, dependencies and thumbnail pixels against `size`
        if (size < kMinAgentBlockSize)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }

        const BYTE* end = data + size;
        const CobAgentHeader* header = (const CobAgentHeader*)data;
        m_dosesLeft = header->dosesLeft;
        m_lastUsed.m_time = header->lastUsed;
        m_reuseInterval.m_timeSpan = header->reuseInterval;
        m_useByDay = header->useByDay;
        m_useByMonth = header->useByMonth;
        m_useByYear = header->useByYear;
        m_reserved1 = header->reserved1;
        m_reserved2 = header->reserved2;
        m_reserved3 = header->reserved3;
        m_reserved4 = header->reserved4;

        const BYTE* p = data + sizeof(CobAgentHeader);
        ReadBoundedString(p, end, m_name);
        ReadBoundedString(p, end, m_description);
        ReadBoundedString(p, end, m_installScript);
        ReadBoundedString(p, end, m_removeScript);

        m_eventScriptCount = ReadBoundedWord(p, end);
        if ((size_t)m_eventScriptCount > (size_t)(end - p))
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }
        m_eventScripts.SetSize(m_eventScriptCount);
        for (int i = 0; i < m_eventScriptCount; i++)
        {
            ReadBoundedString(p, end, m_eventScripts[i]);
        }

        WORD depCount = ReadBoundedWord(p, end);
        // FIXED (was ORIGINAL BUG): reject dependency counts exceeding kMaxDependencies (128)
        if (depCount > kMaxDependencies)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }
        m_dependencyCount = depCount;
        for (int i = 0; i < m_dependencyCount; i++)
        {
            m_dependencies[i].m_type = ReadBoundedWord(p, end);
            ReadBoundedString(p, end, m_dependencies[i].m_name);
        }

        int width = ReadBoundedWord(p, end);
        int height = ReadBoundedWord(p, end);
        if (width != 0 && height != 0)
        {
            size_t pixelBytes = (size_t)width * (size_t)height * sizeof(WORD);
            if (pixelBytes / sizeof(WORD) / (size_t)width != (size_t)height ||
                pixelBytes > (size_t)(end - p))
            {
                char buffer[512];
                throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
            }
            m_sprite.Create((const WORD*)p, width, height, TRUE, TRUE);
        }
    }
    catch (CMemoryException* e)
    {
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    }
}

// How long until the agent can be given again; zero when it is ready.
// 0x00406330
CTimeSpan Medicine::GetTimeRemaining()
{
    CTimeSpan elapsed = CTime::GetCurrentTime() - m_lastUsed;
    CTimeSpan remaining = m_reuseInterval - elapsed;
    if (remaining.GetTotalSeconds() < 0)
        return CTimeSpan(0);
    return remaining;
}

// Injects the agent into the game: sends its event scripts, then its install script; with takeDose, uses up a dose.
// 0x00406390
void Medicine::Use(GameLink* game, BOOL takeDose)
{
    if (game == NULL || (!IsAvailable() && takeDose))
        return;

    for (int i = 0; i < m_eventScripts.GetSize(); i++)
        game->SendMacro(GetEventScript(i));
    game->SendMacro(m_installScript);

    if (takeDose)
    {
        m_lastUsed = CTime::GetCurrentTime();
        if (m_dosesLeft != 0 && m_dosesLeft != 0xffff)
            m_dosesLeft--;
        m_changed = TRUE;
        Save();
    }
}

// One of the agent's event scripts.
// 0x00406420
LPCSTR Medicine::GetEventScript(int index)
{
    // FIXED (was ORIGINAL QUIRK): return the array element's buffer directly without a temporary CString copy
    if (index < 0 || index >= m_eventScripts.GetSize())
        return "";
    return (LPCSTR)m_eventScripts.ElementAt(index);
}

// Writes the dose counter back into the COB file; throws CKitException on a file error.
// 0x00406450: rewrites the doses left and the time of the last dose in the agent's block header
void Medicine::Save()
{
    if (m_cob == NULL)
        return;

    try
    {
        CFile file(m_cob->m_path, CFile::modeReadWrite);
        file.Seek(m_blockOffset, CFile::begin);
        DWORD type = 0;
        if (file.Read(&type, sizeof(type)) != sizeof(type) || type != kCobAgentBlock)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }
        file.Seek(m_blockOffset + sizeof(CobBlockHeader), CFile::begin);
        file.Write(&m_dosesLeft, sizeof(m_dosesLeft));
        file.Write(&m_lastUsed, sizeof(DWORD));   // CobAgentHeader::lastUsed
        file.Close();
    }
    catch (CFileException* e)
    {
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_WRITING_FILE, (LPCSTR)m_cob->m_path));
    }
}

// Removes the agent from the game by sending its removal script (if it has one).
// 0x00406590
void Medicine::Remove(GameLink* game)
{
    if (game == NULL)
        return;
    CString script;
    script = (LPCSTR)m_removeScript;
    if (script != "")
        game->SendMacro(script);
}

// Makes sure the sprite and sound files the agent needs are in the game's directories before it is injected.
// 0x00406640
// For each dependency in order: the directory by its type (an unknown type throws); a file that is already there is kept
// when the COB file has no copy of it or the sizes agree, else it is deleted and replaced; a missing file must be in the
// COB file (else "A required file is missing" with its path) and is extracted, and an extracted sprite file is converted
// by the game ("sys: conv" with the first four characters of its name).
void Medicine::InstallDependencies(LPCSTR imagesDirectory, LPCSTR soundsDirectory, GameLink* game)
{
    CString directory;
    CString name;
    CString macro;
    for (int i = 0; i < m_dependencyCount; i++)
    {
        UINT type;
        GetDependency(i, name, type);
        if (type == MedicineDependency::kImage)
            directory = imagesDirectory;
        else if (type == MedicineDependency::kSound)
            directory = soundsDirectory;
        else
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }

        CobAttachment* attachment = FindAttachment(type, name);
        CFileStatus status;
        CString destPath = directory + name;
        if (CFile::GetStatus(destPath, status))
        {
            if (attachment == NULL || status.m_size == (LONG)attachment->m_size)
                continue;
            // FIXED (was ORIGINAL QUIRK): clear read-only if needed and report an error if the outdated file cannot be deleted
            if (!DeleteFile(destPath))
            {
                SetFileAttributes(destPath, FILE_ATTRIBUTE_NORMAL);
                if (!DeleteFile(destPath))
                {
                    char buffer[512];
                    throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_WRITING_FILE, (LPCSTR)destPath));
                }
            }
        }
        if (attachment == NULL)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_MISSING_FILE, (LPCSTR)destPath));
        }
        attachment->Extract(imagesDirectory, soundsDirectory);
        if (type == MedicineDependency::kImage)
        {
            // FIXED (was ORIGINAL BUG): check name length before indexing name[0..3]
            if (game != NULL && name.GetLength() >= 4)
            {
                macro.Format(kConvertMacro, name[0], name[1], name[2], name[3]);
                game->SendMacro(macro);
            }
        }
    }
}

// Finds the copy of a needed file stored in the agent's COB file.
// 0x004068f0
// The first attachment of the medicine's COB file with this type and the name (compared case-insensitively); NULL
// without a COB file.
CobAttachment* Medicine::FindAttachment(UINT type, CString name)
{
    if (m_cob != NULL)
    {
        for (int i = 0; i < m_cob->m_attachments.GetSize(); i++)
        {
            CobAttachment* attachment = m_cob->m_attachments[i];
            if (attachment->m_type == type && _stricmp(name, attachment->m_name) == 0)
                return attachment;
        }
    }
    return NULL;
}
