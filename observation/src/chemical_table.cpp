// ObservationKit.exe chemical table: the names of the 256 chemicals, used by the Alarms page to show and pick
// the chemicals an alarm watches. Declarations: src/chemical_table.h.
#include <windows.h>
#include "chemical_table.h"
#include "kit.h"
#include "locale_file.h"

// RE_CLASS(CChemicalTable)
// RE_HOOK(GetName, 0x00401a40)
// RE_HOOK(Load, 0x00405c50)

// RECONSTRUCTION NOTE: ScienceKit.exe's LoadGroups (at 0x004052b0 there) has no counterpart in this kit.

// The display name of one chemical.
// 0x00401a40
CString CChemicalTable::GetName(BYTE chemical) const
{
    return m_names[chemical];
}

// Reads the 256 names from the localised allchemicals*.str file in `directory`; blank names become "<n>".
// 0x00405c50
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
