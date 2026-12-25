// InjectorKit.exe chemical table (the same code as BreedersKit.exe's): the names of the game's 256 chemicals, used by
// the Analysis page to say what an agent contains. Declarations: src/chemical_table.h.
#include <windows.h>
#include "chemical_table.h"
#include "kit.h"
#include "locale_file.h"
#include "macro_reply.h"

// RE_CLASS(CChemicalTable)
// RE_HOOK(GetName, 0x00401cd0)
// RE_HOOK(Load, 0x00404c90)
// (not paired in InjectorKit.exe: LoadGroups, ScienceKit.exe 0x004052b0)

// The display name of one chemical.
// 0x00401cd0
CString CChemicalTable::GetName(BYTE chemical) const
{
    return m_names[chemical];
}

// Reads the 256 names from the localised allchemicals*.str file in `directory`; blank names become "<n>".
// 0x00404c90
void CChemicalTable::Load(LPCSTR directory)
{
    CString path;
    try
    {
        if (!FindLocalisedFile(directory, "allchemicals", ".str", path))
        {
            char buffer[512];
            throw CKitException(*(CKitException*)FormatString(buffer, "Error loading chemical list"));
        }

        // The file is an MFC archive: a WORD, then 256 CStrings.
        CFile file(path, CFile::modeRead);
        CArchive ar(&file, CArchive::load);
        WORD header = 0;
        ar >> header;  // the file starts with a 2-byte header
        for (int i = 0; i < 256; i++)
        {
            ar >> m_names[i];
            m_names[i].TrimRight();
            if (m_names[i].IsEmpty())
            {
                m_names[i].Format("<%d>", i);
            }
        }
        ar.Close();
        file.Close();
    }
    catch (CException* e)
    {
        e->Delete();
        char buffer[512];
        throw CKitException(*(CKitException*)FormatString(buffer, "Error loading chemical list"));
    }
}
