// EcologyKit.exe: the agent schema, the list of named plant and fruit kinds (family / genus / species) the kit can
// track on its Location page. Loaded from a text file, with a built-in table as fallback. Declaration: src/agent_schema.h.
// Compiler-generated, not reconstructed as source: 0x00401720 (the list member's implicit destructor, jmp
// CPtrList::~CPtrList), 0x00401fa0 (its scalar deleting destructor), 0x00401f90 (SchemaEntry's implicit destructor,
// jmp CString::~CString; Reset's deletes call it, the other deletes inline it), the catch funclets 0x00401956 / 0x00401af3.
#include <windows.h>
#include "agent_schema.h"
#include "kit.h"
#include "macro_reply.h"

// RE_CLASS(AgentSchema)
// RE_HOOK(AgentSchema, 0x004016b0)
// RE_HOOK(~AgentSchema, 0x00401730)
// RE_HOOK(Load, 0x004017b0)
// RE_HOOK(Read, 0x004017c0)
// RE_HOOK(Write, 0x00401a10)
// RE_HOOK(LoadDefaults, 0x00401b30)
// RE_HOOK(Add, 0x00401db0)
// RE_HOOK(Remove, 0x00401e50)
// RE_HOOK(Reset, 0x00401f50)

static const int LINE_LENGTH = 256;  // CStdioFile::ReadString buffer and the name field

// The plant classifiers used when the schema file cannot be opened (family 2 = plants).
struct DefaultEntry {
    const char* name;
    int family;
    int genus;
    int species;
};
static const DefaultEntry DEFAULT_ENTRIES[] = {
    {"Cactus", 2, 15, 1},
    {"Cactus Seed", 2, 21, 2},
    {"Carrots", 2, 23, 1},
    {"Hatchery Fungi", 2, 4, 3},
    {"Mushroom", 2, 25, 2},
    {"Mushroom Pot", 2, 4, 2},
    {"Pear Fruit", 2, 25, 4},
    {"Pear Plant", 2, 24, 1},
    {"Pear Plant Seed", 2, 21, 1},
    {"Pitcher Plant", 2, 15, 3},
    {"Spiney Catus Seed", 2, 21, 6},  // ORIGINAL QUIRK: "Spiney Catus Seed" is misspelt in the original
    {"Tomatoes", 2, 25, 1},
    {"Tomato Plant", 2, 4, 1},
    {"Triffid", 2, 24, 2},
    {"Triffid Fruit", 2, 25, 3},
    {"Triffid Seed", 2, 21, 3},
    {"Trumpet Fruit", 2, 25, 5},
    {"Trumpet Launcher Seed", 2, 21, 5},
    {"Trumpet Plant", 2, 24, 3},
    {"Trumpet Seed", 2, 21, 4},
    {"Venus Fly Trap", 2, 15, 2},
};
static const int DEFAULT_ENTRY_COUNT = sizeof(DEFAULT_ENTRIES) / sizeof(DEFAULT_ENTRIES[0]);

// Remembers the schema file path; entries are loaded later by Load().
// 0x004016b0
AgentSchema::AgentSchema(const CString& path, int capacity)
{
    m_path = path;
    m_capacity = capacity;
    // FIXED (was ORIGINAL QUIRK): initialise m_count to 0 and maintain it in Read() and Reset()
    m_count = 0;
}

// Deletes every entry.
// 0x00401730
AgentSchema::~AgentSchema()
{
    while (m_entries.GetHeadPosition() != NULL)
        delete m_entries.RemoveHead();
}

// Loads the schema (a single jump to Read()).
// 0x004017b0
void AgentSchema::Load()
{
    Read();
}

// Replaces the entries with the schema file's lines; the built-in table when the file cannot be opened. Nothing
// happens without a path.
// 0x004017c0
void AgentSchema::Read()
{
    CStdioFile file;
    // FIXED (was ORIGINAL QUIRK): removed unused CString local

    if (m_path.IsEmpty())
        return;
    try {
        while (m_entries.GetHeadPosition() != NULL)
            delete m_entries.RemoveHead();
        m_count = 0;
        if (!file.Open(m_path, CFile::modeRead | CFile::typeText)) {
            LoadDefaults();
            return;
        }
        char line[LINE_LENGTH];
        while (file.ReadString(line, LINE_LENGTH) != NULL) {
            char name[LINE_LENGTH];
            LPCSTR cursor = line;
            ReadReplyField(&cursor, name, LINE_LENGTH);
            int family = ReadReplyInt(&cursor);
            int genus = ReadReplyInt(&cursor);
            int species = ReadReplyInt(&cursor);
            Add(name, family, genus, species);
        }
        file.Close();
    } catch (CException* e) {
        // FIXED (was ORIGINAL QUIRK): delete the caught MFC exception to avoid leaking it
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatString(buffer, "Error while reading \"%s\"", (LPCSTR)m_path));
    }
}

// Writes every entry as "name|family|genus|species|".
// 0x00401a10
void AgentSchema::Write()
{
    if (m_path.IsEmpty())
        return;
    CString line;

    try {
        CStdioFile file(m_path, CFile::modeCreate | CFile::modeWrite | CFile::typeText);
        POSITION pos = m_entries.GetHeadPosition();
        while (pos != NULL) {
            SchemaEntry* entry = m_entries.GetNext(pos);
            line.Format("%s|%d|%d|%d|\n", (LPCSTR)entry->GetName(), entry->m_family, entry->m_genus, entry->m_species);
            file.WriteString(line);
        }
        file.Close();
    } catch (CException* e) {
        // FIXED (was ORIGINAL QUIRK): delete the caught MFC exception to avoid leaking it
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatString(buffer, "Error while writing file \"%s\"", (LPCSTR)m_path));
    }
}

// Fills the schema from the built-in plant table.
// 0x00401b30
void AgentSchema::LoadDefaults()
{
    for (int i = 0; i < DEFAULT_ENTRY_COUNT; ++i) {
        const DefaultEntry& entry = DEFAULT_ENTRIES[i];
        Add(entry.name, entry.family, entry.genus, entry.species);
    }
}

// Appends a new entry.
// 0x00401db0
void AgentSchema::Add(CString name, int family, int genus, int species)
{
    SchemaEntry* entry = new SchemaEntry(name, family, genus, species);
    try {
        m_entries.AddTail(entry);
    } catch (...) {
        delete entry;
        throw;
    }
    ++m_count;
}

// Removes (and deletes) the first entry with that name.
// 0x00401e50
void AgentSchema::Remove(CString name)
{
    BOOL removed = FALSE;
    POSITION pos = m_entries.GetHeadPosition();

    while (pos != NULL && !removed) {
        SchemaEntry* entry = m_entries.GetAt(pos);
        if (entry->GetName() == name) {
            m_entries.RemoveAt(pos);
            delete entry;
            --m_count;
            removed = TRUE;
        } else {
            m_entries.GetNext(pos);
        }
    }
}

// Deletes every entry, then reads the file again.
// 0x00401f50
void AgentSchema::Reset()
{
    POSITION pos = m_entries.GetHeadPosition();

    while (pos != NULL) {
        POSITION current = pos;
        SchemaEntry* entry = m_entries.GetNext(pos);
        m_entries.RemoveAt(current);
        delete entry;
    }
    m_count = 0;
    Read();
}
