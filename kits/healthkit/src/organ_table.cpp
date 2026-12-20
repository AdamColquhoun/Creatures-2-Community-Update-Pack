// HealthKit.exe organ table (the same code as ScienceKit.exe's): the selected creature's organs as the game reports them
// ("getb orgn": the organ count, then 16 fields per organ). The fitness page (CNewFitnessPage::m_organs) loads it when the
// creature changes and rereads it every 50th animation tick (the unused CFitnessPage every tenth; in ScienceKit.exe it is
// CPhysicalPage +0x44c). Declaration: src/organ.h.
// Compiler-generated, not reconstructed as source: the catch funclet 0x0040c037 (Load's catch block below).
#include <windows.h>
#include "organ.h"
#include "game_link.h"
#include "macro_reply.h"
#include "kit.h"

// RE_CLASS(OrganTable)
// RE_HOOK(OrganTable, 0x0040bed0)
// RE_HOOK(~OrganTable, 0x0040bee0)
// RE_HOOK(Clear, 0x0040bef0)
// RE_HOOK(Load, 0x0040bf30)
// RE_HOOK(Update, 0x0040c0c0)

// ORIGINAL QUIRK: the macro lacks the comma after "inst" that every other macro of the kit has
static const char kOrganMacro[] = "inst dde: getb orgn,endm";

// An empty table.
// 0x0040bed0
OrganTable::OrganTable()
{
    m_organs = NULL;
    m_count = 0;
}

// Frees the organs.
// 0x0040bee0
OrganTable::~OrganTable()
{
    Clear();
}

// Frees the organs and empties the table.
// 0x0040bef0
void OrganTable::Clear()
{
    if (m_organs != NULL)
    {
        delete[] m_organs;
        m_organs = NULL;
        m_count = 0;
    }
}

// Asks the game for every organ of the selected creature.
// 0x0040bf30
void OrganTable::Load(GameLink* game)
{
    CString unused;  // ORIGINAL QUIRK: constructed and never used
    try
    {
        // ORIGINAL BUG: tests m_count, not m_organs, so the array of an empty table (new Organ[0]) leaks here
        if (m_count != 0)
            Clear();
        // ORIGINAL QUIRK: the macro goes through a temporary CString
        LPCSTR reply = game->SendMacro(CString(kOrganMacro));
        m_count = ReadReplyInt(&reply);
        m_organs = new Organ[m_count];
        for (int i = 0; i < m_count; i++)
            m_organs[i].Read(&reply);
    }
    catch (CMemoryException* e)
    {
        m_count = 0;
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatString(buffer, "Error: Out of memory"));
    }
}

// Rereads the organs' current values.
// 0x0040c0c0: the same number of organs is reread in place; a changed number reloads the table
void OrganTable::Update(GameLink* game)
{
    // ORIGINAL QUIRK: the macro goes through a temporary CString
    LPCSTR reply = game->SendMacro(CString(kOrganMacro));
    if (!IsReplyValid(reply))
        return;
    if (ReadReplyInt(&reply) != m_count)
    {
        Load(game);
        return;
    }
    for (int i = 0; i < m_count; i++)
        m_organs[i].Read(&reply);
}

