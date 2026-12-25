// BreedersKit.exe medicines (shared with HealthKit.exe): one agent of a COB file, as the aphrodisiac page gives it to the
// game. Class declarations: src/medicine.h. Compiler-generated neighbours (compiler_generated.txt): 0x004071c0
// (MedicineDependency's implicit constructor), 0x00406240 (CStringArray::GetAt), 0x00407890 / 0x00407740 (CTime /
// CTimeSpan operators).
#include <windows.h>
#include <string.h>
#include "medicine.h"
#include "game_link.h"
#include "kit.h"

// RE_CLASS(Medicine)
// RE_HOOK(~Medicine, 0x00407070)
// RE_HOOK(Medicine, 0x00407110)
// RE_HOOK(IsAvailable, 0x004071d0)
// RE_HOOK(Load, 0x00407210)
// RE_HOOK(GetTimeRemaining, 0x004074a0)
// RE_HOOK(Use, 0x00407500)
// RE_HOOK(GetEventScript, 0x00407590)
// RE_HOOK(Save, 0x004075c0)

enum {
    IDS_ERROR_WRITING_FILE = 0x18c9,       // "Error writing to file "%s""
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_BAD_AGENT_BLOCK = 0x18ff,          // "Error: unexpected file format"
};
enum { kMinAgentBlockSize = 0x2a };      // the header, four empty strings, two empty lists and an empty picture

// Nothing to do: the members clean themselves up.
// 0x00407070
Medicine::~Medicine()
{
}

// An empty medicine not tied to any file.
// 0x00407110
Medicine::Medicine()
{
    m_changed = FALSE;
    m_cob = NULL;
    m_blockOffset = 0;
    m_dosesLeft = 0;
    m_lastUsed.m_time = 0;
    m_reuseInterval.m_timeSpan = 0;
    m_useByDay = 0;
    m_useByMonth = 0;
    m_useByYear = 0;
    m_reserved1 = 0;
    m_reserved2 = 0;
    m_reserved3 = 0;
    m_reserved4 = 0;
    m_eventScriptCount = 0;
    m_dependencyCount = 0;
}

// TRUE when a dose is left and the wait since the last one is over.
// 0x004071d0
BOOL Medicine::IsAvailable()
{
    if (m_dosesLeft == 0)
        return FALSE;
    if (GetTimeRemaining() != CTimeSpan(0))
        return FALSE;
    return TRUE;
}

// Reads the medicine from its block of a COB file.
// 0x00407210: parses an "agnt" block (CobAgentHeader, then the strings, the event scripts, the dependencies and the
// thumbnail: width, height, 16-bit pixels)
void Medicine::Load(const BYTE* data, UINT size, CobFile* cob, DWORD blockOffset)
{
    m_cob = cob;
    try
    {
        m_blockOffset = blockOffset;
        // FIXED (was ORIGINAL BUG): bounds-check every string, list, dependency count and thumbnail against the block size
        if (data == NULL || size < kMinAgentBlockSize)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }

        const BYTE* end = data + size;
        auto readString = [&](const BYTE*& cursor, CString& out) {
            const BYTE* nul = (const BYTE*)memchr(cursor, '\0', (size_t)(end - cursor));
            if (nul == NULL)
            {
                char buffer[512];
                throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
            }
            out = (LPCSTR)cursor;
            cursor = nul + 1;
        };
        auto readWord = [&](const BYTE*& cursor) -> WORD {
            if ((size_t)(end - cursor) < sizeof(WORD))
            {
                char buffer[512];
                throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
            }
            WORD value = *(const WORD*)cursor;
            cursor += sizeof(WORD);
            return value;
        };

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
        readString(p, m_name);
        readString(p, m_description);
        readString(p, m_installScript);
        readString(p, m_removeScript);

        m_eventScriptCount = readWord(p);
        m_eventScripts.SetSize(m_eventScriptCount);
        for (int i = 0; i < m_eventScriptCount; i++)
        {
            readString(p, m_eventScripts[i]);
        }

        WORD depCount = readWord(p);
        // FIXED (was ORIGINAL BUG): reject dependency counts exceeding the 128 slots of m_dependencies
        if (depCount > kMaxDependencies)
        {
            m_dependencyCount = 0;
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }
        m_dependencyCount = depCount;
        for (int i = 0; i < m_dependencyCount; i++)
        {
            m_dependencies[i].m_type = readWord(p);
            readString(p, m_dependencies[i].m_name);
        }

        int width = readWord(p);
        int height = readWord(p);
        if (width != 0 && height != 0)
        {
            size_t availBytes = (size_t)(end - p);
            if ((size_t)width > availBytes / sizeof(WORD) / (size_t)height)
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

// Time until it can be given again (zero when ready).
// 0x004074a0
CTimeSpan Medicine::GetTimeRemaining()
{
    CTimeSpan elapsed = CTime::GetCurrentTime() - m_lastUsed;
    CTimeSpan remaining = m_reuseInterval - elapsed;
    if (remaining.GetTotalSeconds() < 0)
        return CTimeSpan(0);
    return remaining;
}

// Gives the medicine to the game; with takeDose, only when available, and the dose is counted and saved.
// 0x00407500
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

// One of the event scripts sent before the install script.
// 0x00407590
LPCSTR Medicine::GetEventScript(int index)
{
    // FIXED (was ORIGINAL QUIRK): return the stored CString's buffer directly via ElementAt instead of a temporary copy
    if (index < 0 || index >= m_eventScripts.GetSize())
        return "";
    return (LPCSTR)m_eventScripts.ElementAt(index);
}

// Writes the remaining doses and the time of the last dose back into the COB file.
// 0x004075c0: rewrites the doses left and the time of the last dose in the agent's block header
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

