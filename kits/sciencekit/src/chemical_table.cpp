// ScienceKit.exe chemical table (shared kit code; LoadGroups is ScienceKit's own): the names of the game's 256 chemicals
// and the named chemical groups offered by the biochemistry and syringe pages. Declarations: src/chemical_table.h.
#include <windows.h>
#include "chemical_table.h"
#include "kit.h"
#include "locale_file.h"
#include "macro_reply.h"

// RE_CLASS(CChemicalTable)
// RE_HOOK(GetName, 0x00404580)
// RE_HOOK(Load, 0x00405120)
// RE_HOOK(LoadGroups, 0x004052b0)

// The display name of one chemical.
// 0x00404580
CString CChemicalTable::GetName(BYTE chemical) const
{
    return m_names[chemical];
}

// Reads the 256 names from the localised allchemicals*.str file in `directory`; blank names become "<n>".
// 0x00405120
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

// 0x004052b0 (ScienceKit.exe): the chemical groups from the localised "ChemGroups" text file. Group 0 is "all
// chemicals" (string 0x1910, chemicals 1..255); each other line is "name|c|c|...|" (fields as in a macro reply; the
// list ends at the first number <= 0), '#' lines are comments. At most 32 groups; FALSE only if the file can't be opened.
BOOL CChemicalTable::LoadGroups(LPCSTR path)
{
    static const UINT IDS_ALL_CHEMICALS = 0x1910;
    static const int kMaxGroups = 32;
    CStdioFile file;
    // FIXED (was ORIGINAL QUIRK): removed two unused CString locals
    if (!file.Open(path, CFile::modeRead | CFile::typeText))
        return FALSE;

    // FIXED (was ORIGINAL QUIRK): clear existing groups before loading so a second call does not append duplicates
    for (int i = 0; i < kMaxGroups; i++)
    {
        m_groups[i].m_name.Empty();
        m_groups[i].m_members.RemoveAll();
    }
    m_groupCount = 0;

    CString allChemicals;
    allChemicals.LoadString(IDS_ALL_CHEMICALS);
    m_groups[0].m_name = (LPCSTR)allChemicals;
    for (int chemical = 1; chemical < 256; chemical++)
        m_groups[0].m_members.Add(chemical);
    m_groupCount = 1;

    char line[1024];
    while (file.ReadString(line, sizeof line) != NULL && m_groupCount < kMaxGroups)
    {
        if (line[0] == '#')
            continue;
        LPCSTR cursor = line;
        char name[64];
        ReadReplyField(&cursor, name, sizeof name);
        if (name[0] == '\n' || name[0] == '\0')
            continue;

        CChemicalGroup& group = m_groups[m_groupCount];
        group.m_name = name;
        for (int chemical = ReadReplyInt(&cursor); chemical > 0; chemical = ReadReplyInt(&cursor))
        {
            if (chemical < 256)
                group.m_members.Add(chemical);
        }
        m_groupCount++;
    }
    file.Close();
    return TRUE;
}
