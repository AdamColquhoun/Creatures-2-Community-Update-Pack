// HealthKit.exe medicines (the same code as BreedersKit.exe's): one agent of a COB file, as the doctor's page gives it
// to the creature. Class declarations: src/medicine.h. Compiler-generated neighbours (compiler_generated.txt):
// 0x00406a60 (MedicineDependency's implicit constructor), 0x00406e60 (CStringArray::GetAt), 0x00407010 / 0x00407030
// (CTime / CTimeSpan operators).
#include <windows.h>
#include <string.h>
#include "medicine.h"
#include "game_link.h"
#include "kit.h"

// RE_CLASS(Medicine)
// RE_HOOK(~Medicine, 0x00406910)
// RE_HOOK(Medicine, 0x004069b0)
// RE_HOOK(IsAvailable, 0x00406a70)
// RE_HOOK(Load, 0x00406ab0)
// RE_HOOK(GetTimeRemaining, 0x00406d40)
// RE_HOOK(Use, 0x00406da0)
// RE_HOOK(GetEventScript, 0x00406e30)
// RE_HOOK(Save, 0x00406e90)

enum {
    IDS_ERROR_WRITING_FILE = 0x18c9,       // "Error writing to file "%s""
    IDS_ERROR_ALLOCATING_MEMORY = 0x18ca,  // "Error allocating memory"
    IDS_BAD_AGENT_BLOCK = 0x18ff,          // "Error: unexpected file format"
};
enum { kMinAgentBlockSize = 0x2a };      // the header, four empty strings, two empty lists and an empty picture

// Nothing to do: the members clean themselves up.
// 0x00406910
Medicine::~Medicine()
{
}

// An empty medicine not tied to any file.
// 0x004069b0
Medicine::Medicine()
{
    m_changed = FALSE;
    m_cob = NULL;
    m_dosesLeft = 0;
}

// TRUE when a dose is left and the wait since the last one is over.
// 0x00406a70
BOOL Medicine::IsAvailable()
{
    if (m_dosesLeft == 0)
        return FALSE;
    if (GetTimeRemaining() != CTimeSpan(0))
        return FALSE;
    return TRUE;
}

// Reads the medicine from its block of a COB file.
// 0x00406ab0: parses an "agnt" block (CobAgentHeader, then the strings, the event scripts, the dependencies and the
// thumbnail: width, height, 16-bit pixels)
void Medicine::Load(const BYTE* data, UINT size, CobFile* cob, DWORD blockOffset)
{
    m_cob = cob;
    try
    {
        m_blockOffset = blockOffset;
        // ORIGINAL BUG: only the minimum size is checked: the strings and lists are read without the block's bounds
        if (size < kMinAgentBlockSize)
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_BAD_AGENT_BLOCK));
        }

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
        m_name = (LPCSTR)p;
        p += strlen((LPCSTR)p) + 1;
        m_description = (LPCSTR)p;
        p += strlen((LPCSTR)p) + 1;
        m_installScript = (LPCSTR)p;
        p += strlen((LPCSTR)p) + 1;
        m_removeScript = (LPCSTR)p;
        p += strlen((LPCSTR)p) + 1;

        m_eventScriptCount = *(const WORD*)p;
        p += sizeof(WORD);
        m_eventScripts.SetSize(m_eventScriptCount);
        for (int i = 0; i < m_eventScriptCount; i++)
        {
            m_eventScripts[i] = CString(p);
            p += strlen((LPCSTR)p) + 1;
        }

        m_dependencyCount = *(const WORD*)p;
        p += sizeof(WORD);
        // ORIGINAL BUG: the count is not checked against the 128 slots of m_dependencies
        for (int i = 0; i < m_dependencyCount; i++)
        {
            m_dependencies[i].m_type = *(const WORD*)p;
            p += sizeof(WORD);
            m_dependencies[i].m_name = CString(p);
            p += strlen((LPCSTR)p) + 1;
        }

        int width = *(const WORD*)p;
        p += sizeof(WORD);
        int height = *(const WORD*)p;
        p += sizeof(WORD);
        if (width != 0 && height != 0)
            m_sprite.Create((const WORD*)p, width, height, TRUE, TRUE);
    }
    catch (CMemoryException* e)
    {
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatResourceString(buffer, IDS_ERROR_ALLOCATING_MEMORY));
    }
}

// Time until it can be given again (zero when ready).
// 0x00406d40
CTimeSpan Medicine::GetTimeRemaining()
{
    CTimeSpan elapsed = CTime::GetCurrentTime() - m_lastUsed;
    CTimeSpan remaining = m_reuseInterval - elapsed;
    if (remaining.GetTotalSeconds() < 0)
        return CTimeSpan(0);
    return remaining;
}

// Gives the medicine to the game; with takeDose, only when available, and the dose is counted and saved.
// 0x00406da0
void Medicine::Use(GameLink* game, BOOL takeDose)
{
    if (!IsAvailable() && takeDose)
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
// 0x00406e30
LPCSTR Medicine::GetEventScript(int index)
{
    // ORIGINAL QUIRK: returns the buffer of a destroyed temporary copy (valid: the array still holds the string)
    return m_eventScripts.GetAt(index);
}

// Writes the remaining doses and the time of the last dose back into the COB file.
// 0x00406e90: rewrites the doses left and the time of the last dose in the agent's block header
void Medicine::Save()
{
    if (m_cob == NULL)
        return;

    try
    {
        CFile file(m_cob->m_path, CFile::modeReadWrite);
        file.Seek(m_blockOffset, CFile::begin);
        DWORD type;
        file.Read(&type, sizeof(type));
        if (type != kCobAgentBlock)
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
