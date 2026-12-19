// NornVerter.exe's copy of the Creatures2.exe creature register: one creature's family-history record (name, parents,
// birth, state). The converter fills one from the Creatures 1 register texts. Class declaration: src/creature_register.h.
// Expanded from IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) (MFC 4.2, _AFXDLL).
// Compiler-generated, not reconstructed as source: Creatures2.exe 0x0040cd90 scalar deleting destructor. The class record's
// base-class function is Creatures2.exe 0x0044b0d0 (returns RUNTIME_CLASS(CObject)), shared by every class of the executable.
#include <windows.h>
#include "creature_register.h"

// RE_CLASS(CCreatureRegister)
// RE_HOOK(CreateObject, 0x00403e70)
// RE_HOOK(GetRuntimeClass, 0x00403ed0)
// RE_HOOK(CCreatureRegister, 0x00403f00)
// RE_HOOK(~CCreatureRegister, 0x00404060)
// RE_HOOK(Serialize, 0x00404120)
// (not linked into NornVerter.exe: ParseRecord, Creatures2.exe 0x0040d510)
// (not linked into NornVerter.exe: FormatRecord, Creatures2.exe 0x0040d420)
// (not linked into NornVerter.exe: WriteRecord, Creatures2.exe 0x0040d480)

static CRuntimeClass* __stdcall CCreatureRegister_GetBaseClass()  // Creatures2.exe 0x0044b0d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CCreatureRegister::classCCreatureRegister = {
    "CCreatureRegister", sizeof(CCreatureRegister), 1, &CCreatureRegister::CreateObject, &CCreatureRegister_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCreatureRegister(RUNTIME_CLASS(CCreatureRegister));

// MFC factory used when a register is read from an archive.
// 0x00403e70
CObject* __stdcall CCreatureRegister::CreateObject()
{
    return new CCreatureRegister;
}

// Returns the CCreatureRegister runtime class.
// 0x00403ed0
CRuntimeClass* CCreatureRegister::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCreatureRegister::classCCreatureRegister;
}

// A new record: born now, alive.
// LOGIC NOTE: m_sex, m_genus, m_lifeStage and the creature's own moniker are not set here; m_bytes is not cleared.
// 0x00403f00
// NornVerter.exe also empties the parents' names and m_text20 and zeroes m_value0c / m_value14 (Creatures2.exe does not)
CCreatureRegister::CCreatureRegister()
{
    m_birthTime = CTime::GetCurrentTime();
    m_birthText = m_birthTime.Format("%H:%M %b %d %Y");
    m_mother.Empty();
    m_father.Empty();
    m_value0c = 0;
    m_value14 = 0;
    m_text20.Empty();
    m_state = 0;
    m_value3c = 0;
    m_value54 = 0;
    m_value44 = -1;
}

// Nothing beyond the members' destructors.
// 0x00404060
CCreatureRegister::~CCreatureRegister()
{
}

// Saves or loads every field in declaration order, then 9 reserved zero DWORDs (read and thrown away when loading).
// 0x00404120
void CCreatureRegister::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar << m_value04;
        ar << m_name;
        ar << m_value0c;
        ar << m_mother;
        ar << m_value14;
        ar << m_father;
        ar << m_birthText;
        ar << m_text20;
        ar << m_text24;
        ar << m_text28;
        ar << m_text2c;
        ar << m_text30;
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
    ar >> m_value0c;
    ar >> m_mother;
    ar >> m_value14;
    ar >> m_father;
    ar >> m_birthText;
    ar >> m_text20;
    ar >> m_text24;
    ar >> m_text28;
    ar >> m_text2c;
    ar >> m_text30;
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

