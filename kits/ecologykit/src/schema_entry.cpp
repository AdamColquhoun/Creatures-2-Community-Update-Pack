// EcologyKit.exe: one entry of the agent schema (a named object kind: family, genus, species). Class
// declaration: src/agent_schema.h. Its code lies in the
// first object file with AgentSchema's and CAdvancedDialog's (GetName between CAdvancedDialog's members).
#include <windows.h>
#include "agent_schema.h"

// RE_CLASS(SchemaEntry)
// RE_HOOK(GetName, 0x004011d0)
// RE_HOOK(SchemaEntry, 0x004019a0)

// Returns the entry's display name.
// 0x004011d0
CString SchemaEntry::GetName() const
{
    return m_name;
}

// Builds an entry from a name and the family/genus/species that classify the object kind in the game.
// 0x004019a0
SchemaEntry::SchemaEntry(CString name, int family, int genus, int species)
    : m_name(name)
{
    m_family = family;
    m_genus = genus;
    m_species = species;
}
