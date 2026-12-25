// OwnerKit.exe creature register (the game's own class, shared with Creatures2.exe and the other log kits): one
// creature's life record, saved in its "cr_<moniker>" file and exchanged with the game as a '|'-separated text record.
// Class declaration: src/creature_register.h.
// Expanded from IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00403e90 scalar deleting destructor. The class record's
// base-class function is 0x00404950 (returns RUNTIME_CLASS(CObject)), shared by every class of the executable.
#include <windows.h>
#include "creature_register.h"

// RE_CLASS(CCreatureRegister)
// RE_HOOK(CreateObject, 0x00403ce0)
// RE_HOOK(GetRuntimeClass, 0x00403d40)
// RE_HOOK(CCreatureRegister, 0x00403d70)
// RE_HOOK(ParseRecord, 0x004045a0)
// RE_HOOK(FormatRecord, 0x00404540)
// RE_HOOK(~CCreatureRegister, 0x00403ed0)  // from NornVerter.exe
// RE_HOOK(Serialize, 0x00403f90)  // from NornVerter.exe
// (not paired in OwnerKit.exe: WriteRecord, Creatures2.exe 0x0040d480)

// identical-code folded: the record's base-class function is CGameLog::_GetBaseClass 0x00404950 (game_log.cpp's row)
static CRuntimeClass* __stdcall CCreatureRegister_GetBaseClass()
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CCreatureRegister::classCCreatureRegister = {
    "CCreatureRegister", sizeof(CCreatureRegister), 1, &CCreatureRegister::CreateObject, &CCreatureRegister_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCreatureRegister(RUNTIME_CLASS(CCreatureRegister));

// MFC factory (IMPLEMENT_SERIAL), used when a record is loaded from a file.
// 0x00403ce0
CObject* __stdcall CCreatureRegister::CreateObject()
{
    return new CCreatureRegister;
}

// MFC runtime-class boilerplate: returns this class's record.
// 0x00403d40
CRuntimeClass* CCreatureRegister::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCreatureRegister::classCCreatureRegister;
}

// A new record: born now, alive, no gravestone photo chosen (-1).
// 0x00403d70
CCreatureRegister::CCreatureRegister()
{
    m_value04 = 0;
    m_motherMoniker = 0;
    m_fatherMoniker = 0;
    m_birthTime = CTime::GetCurrentTime();
    m_birthText = m_birthTime.Format("%H:%M %b %d %Y");
    m_state = 0;
    m_sex = 0;
    m_value3c = 0;
    m_value44 = -1;
    m_time48.m_time = 0;
    m_time50.m_time = 0;
    m_value54 = 0;
    m_genus = 0;
    m_lifeStage = 0;
    memset(m_bytes, 0, sizeof(m_bytes));
}

// Members clean themselves up.
// 0x00403ed0
CCreatureRegister::~CCreatureRegister()
{
}

// Saves or loads the record. The format ends with nine unused DWORDs, presumably room for later fields.
// 0x00403f90
void CCreatureRegister::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_value04;
        ar << m_name;
        ar << m_motherMoniker;
        ar << m_mother;
        ar << m_fatherMoniker;
        ar << m_father;
        ar << m_birthText;
        ar << m_text20;
        ar << m_ownerName;
        ar << m_ownerHomepage;
        ar << m_ownerNotes;
        ar << m_ownerEmail;
        ar << m_state;
        ar << m_sex;
        ar << m_value3c;
        ar << m_text40;
        ar << m_value44;
        ar << m_time48;
        ar << m_birthTime;
        ar << m_time50;
        ar << m_value54;
        ar << m_genus;
        ar << m_lifeStage;
        for (int i = 0; i < 256; i++) {
            ar << m_bytes[i];
        }
        ar << (DWORD)0;
        ar << (DWORD)0;
        ar << (DWORD)0;
        ar << (DWORD)0;
        ar << (DWORD)0;
        ar << (DWORD)0;
        ar << (DWORD)0;
        ar << (DWORD)0;
        ar << (DWORD)0;
        return;
    }

    DWORD discard;
    ar >> m_value04;
    ar >> m_name;
    ar >> m_motherMoniker;
    ar >> m_mother;
    ar >> m_fatherMoniker;
    ar >> m_father;
    ar >> m_birthText;
    ar >> m_text20;
    ar >> m_ownerName;
    ar >> m_ownerHomepage;
    ar >> m_ownerNotes;
    ar >> m_ownerEmail;
    ar >> m_state;
    ar >> m_sex;
    ar >> m_value3c;
    ar >> m_text40;
    ar >> m_value44;
    ar >> m_time48;
    ar >> m_birthTime;
    ar >> m_time50;
    ar >> m_value54;
    ar >> m_genus;
    ar >> m_lifeStage;
    for (int i = 0; i < 256; i++) {
        ar >> m_bytes[i];
    }
    ar >> discard;
    ar >> discard;
    ar >> discard;
    ar >> discard;
    ar >> discard;
    ar >> discard;
    ar >> discard;
    ar >> discard;
    ar >> discard;
}

// Writes the editable fields as the '|'-separated record the game's register macro expects (owner page's Apply).
// 0x00404540
int CCreatureRegister::FormatRecord(CString& text)
{
    text.Format("%lu|%s|%lu|%s|%lu|%s|%s|%s|%s|%s|%s|%s|%d|%d|%d|", m_value04, (LPCSTR)m_name, m_motherMoniker, (LPCSTR)m_mother, m_fatherMoniker,
                (LPCSTR)m_father, (LPCSTR)m_birthText, (LPCSTR)m_text20, (LPCSTR)m_ownerName, (LPCSTR)m_ownerHomepage, (LPCSTR)m_ownerNotes,
                (LPCSTR)m_ownerEmail, m_state, m_sex, m_value3c);
    return text.GetLength();
}

// Fills the fields from the '|'-separated record the game sends (the owner page's macro reply).
// 0x004045a0
void CCreatureRegister::ParseRecord(LPCSTR text)
{
    if (text == NULL)
        return;
    m_value04 = strtoul(ReadRecordField(&text), NULL, 10);
    m_name = ReadRecordField(&text);
    m_motherMoniker = strtoul(ReadRecordField(&text), NULL, 10);
    m_mother = ReadRecordField(&text);
    m_fatherMoniker = strtoul(ReadRecordField(&text), NULL, 10);
    m_father = ReadRecordField(&text);
    m_birthText = ReadRecordField(&text);
    m_text20 = ReadRecordField(&text);
    m_ownerName = ReadRecordField(&text);
    m_ownerHomepage = ReadRecordField(&text);
    m_ownerNotes = ReadRecordField(&text);
    m_ownerEmail = ReadRecordField(&text);
    m_state = atoi(ReadRecordField(&text));
    m_sex = atoi(ReadRecordField(&text));
    m_value3c = atoi(ReadRecordField(&text));
}

