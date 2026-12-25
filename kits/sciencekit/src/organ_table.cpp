// ScienceKit.exe organ table (the same code as HealthKit.exe's): the selected creature's organs as the game reports them
// ("getb orgn": the organ count, then 16 fields per organ). CPhysicalPage::m_organs (+0x44c) reloads it when the creature
// changes and updates it every second tick of its 2 s reading cycle; COrganList draws its rows. Declaration: src/organ.h.
// Compiler-generated, not reconstructed as source: the catch funclet 0x0040b737 (Load's catch block below).
#include <windows.h>
#include "organ.h"
#include "game_link.h"
#include "macro_reply.h"
#include "kit.h"

// RE_CLASS(OrganTable)
// RE_HOOK(OrganTable, 0x0040b5d0)
// RE_HOOK(~OrganTable, 0x0040b5e0)
// RE_HOOK(Clear, 0x0040b5f0)
// RE_HOOK(Load, 0x0040b630)
// RE_HOOK(Update, 0x0040b7c0)

// ORIGINAL QUIRK: the macro lacks the comma after "inst" that every other macro of the kit has
static const char kOrganMacro[] = "inst dde: getb orgn,endm";

// An empty table.
// 0x0040b5d0
OrganTable::OrganTable()
{
    m_organs = NULL;
    m_count = 0;
}

// Frees the organs.
// 0x0040b5e0
OrganTable::~OrganTable()
{
    Clear();
}

// Frees the organs and empties the table.
// 0x0040b5f0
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
// 0x0040b630
void OrganTable::Load(GameLink* game)
{
    if (game == NULL)
        return;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local
    try
    {
        // FIXED (was ORIGINAL BUG): always call Clear() (which checks m_organs != NULL) so an empty table's array does not leak
        Clear();
        // FIXED (was ORIGINAL QUIRK): pass kOrganMacro directly without a temporary CString
        LPCSTR reply = game->SendMacro(kOrganMacro);
        if (!IsReplyValid(reply))
            return;
        int count = ReadReplyInt(&reply);
        if (count <= 0)
            return;
        m_organs = new Organ[count];
        m_count = count;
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
// 0x0040b7c0: the same number of organs is reread in place; a changed number reloads the table
void OrganTable::Update(GameLink* game)
{
    if (game == NULL)
        return;
    // FIXED (was ORIGINAL QUIRK): pass kOrganMacro directly without a temporary CString
    LPCSTR reply = game->SendMacro(kOrganMacro);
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
