// EcologyKit.exe agent schema: the named classifiers (family / genus / species) of the plants and
// fruits the kit monitors, kept in a text file ("AgentSchema" in the sheet's directory, CEcologySheet 0x00405e80) and
// edited by CAdvancedDialog (src/advanced_dialog.h). Members are in src/agent_schema.cpp and src/schema_entry.cpp; the
// three classes share the first object file of the image (0x00401000..0x00401fc0).
// No runtime class and no vtable of its own: the only vtable stored (0x0040d6ac, 5 slots: CPtrList::GetRuntimeClass,
// the scalar deleting destructor 0x00401fa0, CObject's empty Serialize / AssertValid / Dump) is the list member's,
// a CTypedPtrList<CPtrList, SchemaEntry*> whose implicit destructor is the jump 0x00401720 (CPtrList::~CPtrList).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// One schema line: "name|family|genus|species|".
class SchemaEntry {  // 0x10 bytes, no vtable; implicit destructor (out-of-line copy 0x00401f90: jmp CString::~CString)
public:
    CString m_name;  // +0x00
    int m_family;    // +0x04
    int m_genus;     // +0x08
    int m_species;   // +0x0c

    SchemaEntry(CString name, int family, int genus, int species);  // 0x004019a0
    CString GetName() const;                                        // 0x004011d0
};
VALIDATE_SIZE(SchemaEntry, 0x10);
VALIDATE_OFFSET(SchemaEntry, m_name, 0x0);
VALIDATE_OFFSET(SchemaEntry, m_family, 0x4);
VALIDATE_OFFSET(SchemaEntry, m_genus, 0x8);
VALIDATE_OFFSET(SchemaEntry, m_species, 0xc);

typedef CTypedPtrList<CPtrList, SchemaEntry*> CSchemaEntryList;  // vtable 0x0040d6ac

class AgentSchema {  // 0x28 bytes (operator new 0x28 in CEcologySheet 0x00405e80), no vtable
public:
    CSchemaEntryList m_entries;  // +0x00
    CString m_path;              // +0x1c the schema file
    int m_count;                 // +0x20 entries added minus entries removed by name (never initialised, never read)
    int m_capacity;              // +0x24 constructor argument (CEcologySheet passes 200); never read

    AgentSchema(const CString& path, int capacity);  // 0x004016b0
    ~AgentSchema();                                  // 0x00401730 (not virtual: CEcologySheet calls it directly)
    void Load();                                     // 0x004017b0
    void Read();                                     // 0x004017c0
    void Write();                                    // 0x00401a10
    void LoadDefaults();                             // 0x00401b30
    void Add(CString name, int family, int genus, int species);  // 0x00401db0
    void Remove(CString name);                       // 0x00401e50
    void Reset();                                    // 0x00401f50
};
VALIDATE_SIZE(AgentSchema, 0x28);
VALIDATE_OFFSET(AgentSchema, m_entries, 0x0);
VALIDATE_OFFSET(AgentSchema, m_path, 0x1c);
VALIDATE_OFFSET(AgentSchema, m_count, 0x20);
VALIDATE_OFFSET(AgentSchema, m_capacity, 0x24);
