// BreedersKit.exe chemical table (shared kit code, ported from ObservationKit.exe): the game's chemical names.
// Declarations: src/chemical_table.h.
#include <windows.h>
#include "chemical_table.h"
#include "kit.h"
#include "locale_file.h"
#include "macro_reply.h"

// RE_CLASS(CChemicalTable)
// RE_HOOK(GetName, 0x0040ab40)
// RE_HOOK(Load, 0x00405e00)
// (not paired in BreedersKit.exe: LoadGroups, ScienceKit.exe 0x004052b0)

// Reads the 256 chemical names from the game's (localised) allchemicals .str file; blank names become "<n>".
// 0x00405e00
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

        CFile file(path, CFile::modeRead);
        CArchive ar(&file, CArchive::load);
        WORD header;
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

// The name of a chemical.
// 0x0040ab40
CString CChemicalTable::GetName(BYTE chemical) const
{
    return m_names[chemical];
}

